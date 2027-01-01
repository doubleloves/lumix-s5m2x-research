#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""443-deep-data/02-core 证据生成器（纯离线只读）。

输入（均只读，不修改）：
  work/compress_pr_app.bin            36,160,000 B  app（compress_pr 解压）
  work/unpacked/rtos/rtos.bin          1,726,976 B  RTOS（program#0）
  work/sdlogic/upd_v27_plain/01_loader1.bin  131,072 B  UPD loader1 记录
  work/unpacked/dtb/devicetree.dtb        26,624 B  program#4 DTB
依赖：python3 + capstone 5.x（本机 .venv-mac 已装）。
产出：本目录 *_*.csv / *.txt / sha256.txt 等；全部路径相对仓库根。
本脚本不联网、不连相机、不跑模拟器、不写任何固件/镜像。
"""
import csv
import hashlib
import json
import os
import struct
import sys

import capstone

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', '..'))
OUT = os.path.dirname(os.path.abspath(__file__))

APP_PATH = os.path.join(ROOT, 'work', 'compress_pr_app.bin')
RTOS_PATH = os.path.join(ROOT, 'work', 'unpacked', 'rtos', 'rtos.bin')
L1_PATH = os.path.join(ROOT, 'work', 'sdlogic', 'upd_v27_plain', '01_loader1.bin')
DTB_PATH = os.path.join(ROOT, 'work', 'unpacked', 'dtb', 'devicetree.dtb')
GPL_CLK = os.path.join(ROOT, 'research', 'web-camera-exploits', 's1m2repo',
                       'lumix-s1m2-research-main', 'analysis', 'sources',
                       'kernel_selected', 'linux-4.19.124', 'drivers', 'clk',
                       'clk-milbeaut.c')

APP_BASE = 0x1_1CA36000     # app VA 基址
RTOS_BASE = 0x1_0F926000    # RTOS VA 基址
L1_BASE = 0x081FF800        # loader1 file -> VA 的偏移（file 0x800 -> PA 0x08200000）
PA_OFF = 0x3_00000000       # PA = VA + 0x3_00000000

md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)


def rd(path):
    with open(path, 'rb') as f:
        return f.read()


def sha(path):
    return hashlib.sha256(rd(path)).hexdigest()


def wcsv(name, header, rows):
    path = os.path.join(OUT, name)
    with open(path, 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f)
        w.writerow(header)
        w.writerows(rows)
    print('wrote', name, len(rows))


def wtxt(name, lines):
    path = os.path.join(OUT, name)
    with open(path, 'w', encoding='utf-8') as f:
        f.write('\n'.join(lines) + '\n')
    print('wrote', name, len(lines))


def u32(b, o):
    return struct.unpack_from('<I', b, o)[0]


def u64(b, o):
    return struct.unpack_from('<Q', b, o)[0]


def disasm(buf, base, off, ln):
    return list(md.disasm(buf[off:off + ln], base + off))


def hexq(v):
    return '0x%X' % v


# ---------------------------------------------------------------- loader1
def parse_loader1():
    l1 = rd(L1_PATH)
    rows_t1 = []
    for i in range(400):
        f = 0xD7F0 + 8 * i
        a, v = struct.unpack_from('<II', l1, f)
        if a == 0:
            break
        tag = 'other'
        if 0xD152000 <= a < 0xD152300:
            tag = 'CCU'
        elif a in (0xD152300, 0xD152400, 0xD152500, 0xD152504, 0xD152508):
            tag = 'CCU'
        elif 0xD153000 <= a < 0xD155000:
            tag = 'CCU_SYS'
        elif 0xDFFE000 <= a < 0xE000000:
            tag = 'PMU/TOP'
        rows_t1.append((i, hex(f), hex(L1_BASE + f), hex(a), hex(v), tag))
    wcsv('loader1_t1_table.csv', ['idx', 'file', 'va', 'addr', 'value', 'block'], rows_t1)

    t2 = []
    for i in range(400):
        f = 0xDC10 + 8 * i
        a, v = struct.unpack_from('<II', l1, f)
        if a == 0:
            break
        t2.append((i, hex(f), hex(L1_BASE + f), hex(a), hex(v)))
    wcsv('loader1_t2_table.csv', ['idx', 'file', 'va', 'addr', 'value'], t2)

    # T2(IPC 描述块) 函数 0x08200464 逐指令（file 0xC64）
    lines = []
    for ins in disasm(l1, L1_BASE, 0xC64, 0xA0):
        lines.append('%06x %s %s' % (ins.address - L1_BASE, ins.mnemonic, ins.op_str))
    wtxt('loader1_ipc_t2_disasm.txt', lines)

    # T1/T2 应用器与 PD 初始化 0x082016A8 逐指令
    lines = []
    for ins in disasm(l1, L1_BASE, 0x1EA8, 0x380):
        lines.append('%06x %s %s' % (ins.address - L1_BASE, ins.mnemonic, ins.op_str))
    wtxt('loader1_pd_init_t1_applier_disasm.txt', lines)

    # 关键指针/表项字面量
    facts = {
        'T1_ptr_literal_file': '0xD7E8', 'T1_ptr': hex(u64(l1, 0xD7E8)),
        'T2_ptr_literal_file': '0xDC08', 'T2_ptr': hex(u64(l1, 0xDC08)),
        'T1_entries': len(rows_t1), 'T2_entries': len(t2),
        'PD_list_file': '0x1F54-0x1F73 (stack sp+0x4d)',
    }
    from collections import Counter
    cnt = Counter(x[5] for x in rows_t1)
    ccu_off = [int(x[3], 16) - 0xD152000 for x in rows_t1 if x[5] == 'CCU']
    facts['block_counts'] = dict(cnt)
    facts['ccu_window_offsets'] = sorted(ccu_off)
    wtxt('loader1_t1_summary.txt', [
        'T1_entries=%d (file 0xD7F0, ptr literal 0xD7E8 -> 0x%X)' % (
            len(rows_t1), u64(l1, 0xD7E8)),
        'T1_block_counts=%s' % json.dumps(dict(cnt)),
        'ccu_offsets=%s' % json.dumps(['0x%X' % o for o in sorted(ccu_off)]),
        'T2_entries=%d (file 0xDC10, ptr literal 0xDC08 -> 0x%X)' % (
            len(t2), u64(l1, 0xDC08)),
        'T1_first=%s T1_last=%s' % (rows_t1[0], rows_t1[-1]),
        'T2_first=%s T2_last=%s' % (t2[0], t2[-1]),
    ])
    with open(os.path.join(OUT, 'loader1_summary.json'), 'w') as f:
        json.dump(facts, f, indent=1, ensure_ascii=False)
    return rows_t1, t2


# ---------------------------------------------------------------- DTB
def parse_dtb():
    d = rd(DTB_PATH)
    (magic, tot, off_struct, off_strings, off_rsv, ver, lastcomp,
     boot, size_str, size_struct) = struct.unpack('>10I', d[:40])
    strings = d[off_strings:off_strings + size_str]

    def s(o):
        e = strings.find(b'\0', o)
        return strings[o:e].decode('latin1')

    p = off_struct
    stack = []
    props = {}
    nodes = []
    while p < off_struct + size_struct:
        tok = struct.unpack('>I', d[p:p + 4])[0]
        p += 4
        if tok == 1:
            name = d[p:d.index(b'\0', p)].decode()
            p += (len(name) + 1 + 3) // 4 * 4
            stack.append(name)
            nodes.append('/' + '/'.join([x for x in stack if x]))
            props.setdefault('/' + '/'.join([x for x in stack if x]), {})
        elif tok == 2:
            stack.pop()
        elif tok == 3:
            ln, no = struct.unpack('>II', d[p:p + 8])
            p += 8
            val = d[p:p + ln]
            p += (ln + 3) // 4 * 4
            props['/' + '/'.join([x for x in stack if x])][s(no)] = val
        elif tok == 4:
            pass
        elif tok == 9:
            break
    allrows = []
    for path in sorted(props):
        for k, v in props[path].items():
            allrows.append((path, k, v.hex()))
    wcsv('dtb_nodes.csv', ['path', 'prop', 'value_hex'], allrows)
    # /shared_commem 属性（值=字段地址，不是字段值）
    sc = props.get('/shared_commem', {})
    rows = []
    for k in ('buf-addr', 'buf-size', 'sync-addr', 'sync-size', 'video-addr',
              'video-size', 'audio-addr', 'audio-size'):
        if k in sc:
            rows.append((k, hex(struct.unpack('>Q', sc[k])[0])))
    wcsv('dtb_shared_commem.csv', ['prop', 'value'], rows)
    key = []
    want = ['/memory@4,03700000', '/shared_commem', '/snipcufs_rtos@0',
            '/soc/clk@d152000', '/soc/reset', '/soc/pinctrl@d151000',
            '/soc/pinctrl@dffb000', '/soc/i3c-master@dff7400/usbcclogic@1d',
            '/soc/i3c-master@dff7400', '/soc/i2c@e005000', '/soc/i2c@e005400',
            '/soc/i2c@e005800', '/soc/i3c-master@e007000', '/soc/watchdog@c86c000',
            '/soc/timer@e0000a0', '/timer', '/chosen', '/clocks/aumclk',
            '/clocks/genclk', '/clocks/uclk48xi', '/clocks/uclk48xi_div2']
    for path in want:
        pr = props.get(path, {})
        for k, v in pr.items():
            if k in ('reg', 'compatible', 'status', 'interrupts', 'clock-frequency',
                     'clock-div', 'clock-mult', 'clocks', 'clock-names', 'bootargs',
                     'clock-frequency'):
                key.append((path, k, v.hex()))
    wcsv('dtb_key_props.csv', ['path', 'prop', 'value_hex'], key)
    # 统计 negative：PMIC/regulator 节点
    pmic_nodes = [n for n in props if any(t in n.lower() for t in ('pmic', 'regulator'))]
    wtxt('dtb_pmic_negative.txt', [
        'nodes_total=%d' % len(props),
        'pmic_or_regulator_nodes=%d %s' % (len(pmic_nodes), pmic_nodes),
        'clk_node_clock_frequencies:',
        '  uclk48xi=%s' % props['/clocks/uclk48xi'].get('clock-frequency', b'').hex(),
        '  aumclk=%s' % props['/clocks/aumclk'].get('clock-frequency', b'').hex(),
        '  genclk=%s' % props['/clocks/genclk'].get('clock-frequency', b'').hex(),
    ])
    return props


# ---------------------------------------------------------------- RTOS
def parse_rtos():
    r = rd(RTOS_PATH)
    # 1) INTID 描述符表 448 x 0x38 @ file 0x1866F0
    off = 0x1866F0
    rows = []
    for i in range(448):
        q0, flags, handler, cpu, q20, extra, cb = struct.unpack_from('<7Q', r, off + i * 0x38)
        rows.append((i, hex(off + i * 0x38), hex(RTOS_BASE + off + i * 0x38),
                     hex(q0 & 0xFFFFFFFF), q0 >> 32, hex(flags), hex(handler),
                     cpu, hex(q20), extra, hex(cb)))
    wcsv('rtos_intid_table.csv', ['intid', 'file', 'va', 'id_u32', 'q0_hi', 'flags',
                                  'handler', 'cpu_mask', 'q20', 'extra', 'callback'], rows)
    skip = sum(1 for x in rows if x[4] == 1)
    cb = sum(1 for x in rows if x[10] != '0x0')
    wtxt('rtos_intid_summary.txt', [
        'table_base_file=0x1866F0 va=0x%X entries=448 stride=0x38' % (RTOS_BASE + off),
        'flags_all_0x20001=%s' % all(x[5] == '0x20001' for x in rows),
        'handlers_all_in_app=%s' % all(
            0x1_1CA36000 <= int(x[6], 16) < 0x1_1CA36000 + 0x227E700 for x in rows),
        'q0_hi=1_skip_entries=%d' % skip,
        'install_entries=%d' % (448 - skip),
        'callbacks_nonzero=%d' % cb,
        'cpu_mask_dist=%s' % json.dumps(_dist(x[7] for x in rows)),
        'extra_dist=%s' % json.dumps(_dist(x[9] for x in rows)),
        'q20_dist=%s' % json.dumps(_dist(x[8] for x in rows)),
        'entry151=%s' % (rows[151],),
        'first=%s' % (rows[0],),
        'last=%s' % (rows[-1],),
        'stub_array_base_file=0xBB5F80 (app) 448x0xF0 end_file=0xBD0380',
        'stub_handler_file(INTID i)=0x%X+i*0xF0; descriptor_lookup=app file 0xBD0380' % 0xBB5FB0,
        'table_end_file=0x%X' % (off + 448 * 0x38),
        'app_descriptor_lookup_literal=app[0xBD03D0]=0x10FAAC6F0 (该表 VA)',
    ])
    # 2) B 表 127 x 0x68 @ 0xA9B00
    bt = []
    for i in range(127):
        f = 0xA9B00 + i * 0x68
        entry = u64(r, f)
        pri = u32(r, f + 8)
        stk = u32(r, f + 0x10)
        name = r[f + 0x40:f + 0x48].rstrip(b'\0').decode('latin1')
        tid = struct.unpack_from('<i', r, f + 0x48)[0]
        nptr = u64(r, f + 0x50)
        attr = u32(r, f + 0x60)
        bt.append((i, hex(f), hex(RTOS_BASE + f), name, tid, pri, stk, hex(entry),
                   hex(entry - APP_BASE), hex(nptr), hex(attr)))
    wcsv('rtos_b_tasks.csv', ['idx', 'file', 'va', 'name', 'tid', 'itskpri', 'stack',
                              'entry_va', 'entry_app_file', 'namepool_ptr', 'attr'], bt)
    wtxt('rtos_b_tasks_summary.txt', [
        'base_file=0xA9B00 entries=127 stride=0x68 (126 tasks + KEY sentinel)',
        'entry_in_app=%d/126' % sum(1 for t in bt[:-1] if 0x1_1CA36000 <= int(t[7], 16)),
        'stack_sum_tasks=%d stack_sum_with_KEY=%d' % (
            sum(t[6] for t in bt[:-1]), sum(t[6] for t in bt)),
        'attr_dist=%s' % json.dumps(_dist(t[10] for t in bt)),
        'tid_range=%d..%d KEY_tid=%d' % (
            min(t[4] for t in bt[:-1]), max(t[4] for t in bt[:-1]), bt[-1][4]),
        'first=%s' % (bt[0],), 'second=%s' % (bt[1],),
        'ipcus0=%s' % ([t for t in bt if t[3] == 'IPCUS0'],),
        'ipcur0=%s' % ([t for t in bt if t[3] == 'IPCUR0'],),
    ])
    # 3) SVC 站与 0x80MMFF00 服务码
    sites = []
    for i in range(len(r) // 4):
        w = u32(r, i * 4)
        if (w & 0xFFE0001F) == 0xD4000001:
            sites.append((i * 4, (w >> 5) & 0xFFFF))
    srows = []
    dead = []
    for f, imm in sites:
        lit = None
        for back in range(4, 0x18, 4):
            if imm not in (6, 9):
                break
            ins = disasm(r, RTOS_BASE, f - back, 4)
            if ins and ins[0].mnemonic == 'ldr' and 'x16' in ins[0].op_str:
                md.detail = True
                ins = disasm(r, RTOS_BASE, f - back, 4)
                lit = ins[0].operands[1].imm
                break
        code = None
        if lit is not None and 0 <= lit - RTOS_BASE < len(r):
            code = u32(r, lit - RTOS_BASE)
        kind = 'gate'
        valid = False
        func = argc = None
        if code is not None:
            kind = 'code'
            func = (code >> 16) & 0x7FFF
            argc = (code >> 8) & 0xFF
            valid = (code & 0x80000000) != 0 and func <= 0x7E and (code & 0xFF) == 0
            if not valid:
                dead.append((hex(f), hex(code)))
        srows.append((hex(f), hex(RTOS_BASE + f), imm, hex(code) if code is not None else '',
                      kind, func if func is not None else '', argc if argc is not None else '',
                      'Y' if valid else ('N' if code is not None else '')))
    wcsv('rtos_svc_sites.csv', ['file', 'va', 'svc_imm', 'code', 'kind', 'func', 'argc', 'valid'], srows)
    tab = [(i, hex(0x342F0 + 8 * i), hex(RTOS_BASE + 0x342F0 + 8 * i),
            hex(u64(r, 0x342F0 + 8 * i))) for i in range(127)]
    wcsv('rtos_svc_table.csv', ['idx', 'file', 'va', 'handler_va'], tab)
    wtxt('rtos_svc_summary.txt', [
        'svc_sites_total=%d' % len(sites),
        'svc_imm_dist=%s' % json.dumps(_dist(x[1] for x in sites)),
        'code_sites=%d valid_84=%d dead=%s' % (
            sum(1 for x in srows if x[4] == 'code'),
            sum(1 for x in srows if x[7] == 'Y'),
            [d[1] for d in dead]),
        'valid_distinct_codes=%d' % len(set(x[3] for x in srows if x[7] == 'Y')),
        'argc_dist=%s' % json.dumps(_dist(int(x[6]) for x in srows if x[7] == 'Y')),
        'handler_table_entries=127 base_file=0x342F0 va=0x%X' % (RTOS_BASE + 0x342F0),
        'handler_table_head=%s tail=%s' % (tab[0], tab[-1]),
        'dispatch_compare_literal_file=0x34CB0 value=0x%X' % u32(r, 0x34CB0),
    ])
    # 4) 资源表（A4）PMUCRSC 与计数
    res = []
    for i in range(330):
        f = 0xA6728 + i * 40
        q = struct.unpack_from('<5Q', r, f)
        name = r[f + 0x20:f + 0x28].rstrip(b'\0').decode('latin1')
        res.append((i, hex(f), hex(q[0]), hex(q[1]), hex(q[2]), hex(q[3]), name))
    wcsv('rtos_resources.csv', ['idx', 'file', 'id', 'ptr', 'flags', 'cnt', 'name'], res)
    wtxt('rtos_resources_summary.txt', [
        'table_base_file=0xA6728 count=330 stride=0x28 sentinel_after=0xA9AB8',
        'pmucrsc_idx=184 file=0xA83E8 name_file=0xA8408 flags=%s' % (res[184][4],),
        'flags_0x100000041=%d' % sum(1 for x in res if x[4] == '0x100000041'),
    ])
    # 5) MCEIS 记录（A2 表 53 条 @0xA5428；MCEIS0 起 0xA58B0）
    mce = []
    for i in range(24):
        f = 0xA58B0 + i * 0x28
        name = r[f + 0x10:f + 0x18].rstrip(b'\0').decode('latin1')
        mce.append((i, hex(f), name, hex(u32(r, f + 0x18))))
    wcsv('rtos_mceis.csv', ['idx', 'file', 'name', 'seq'], mce)
    # 6) 时钟读取函数
    clk = []
    for f in (0x1D100, 0x1D130, 0x1D160, 0x1D190):
        lit = u64(r, f + 0x28)
        reg = None
        for ins in disasm(r, RTOS_BASE, f, 0x28):
            if ins.mnemonic == 'ldr' and ins.op_str.startswith('w0, [x0'):
                reg = ins.op_str
        clk.append((hex(f), hex(RTOS_BASE + f), hex(lit), reg))
    wcsv('rtos_clock_reads.csv', ['file', 'va', 'base_literal', 'reg_load'], clk)
    # 7) BSS 边界字面量（file 0x1E0/0x1E8）
    wtxt('rtos_bss_literals.txt', [
        'file=0x1E0 value=%s' % hex(u64(r, 0x1E0)),
        'file=0x1E8 value=%s' % hex(u64(r, 0x1E8)),
        'file=0x1D8 value=%s' % hex(u64(r, 0x1D8)),
        'file=0x1F0 value=%s' % hex(u64(r, 0x1F0)),
    ])
    # 8) NoC init 记录 6 x 12 B @0x130C58
    noc = []
    f = 0x130C58
    for i in range(6):
        bid = u32(r, f + i * 12)
        a = u32(r, f + i * 12 + 4)
        b = u32(r, f + i * 12 + 8)
        noc.append((i, hex(f + i * 12), hex(bid), hex(a), hex(b)))
    wcsv('rtos_noc_init.csv', ['idx', 'file', 'bid_seq', 'win0', 'win1'], noc)
    return r


def _dist(it):
    from collections import Counter
    c = Counter(it)
    return {str(k): v for k, v in c.items()}


# ---------------------------------------------------------------- app
def parse_app():
    a = rd(APP_PATH)
    n = len(a) // 4
    words = struct.unpack('<%dI' % n, a[:n * 4])

    def bl_map():
        m = {}
        for i, x in enumerate(words):
            if (x & 0xFC000000) == 0x94000000:
                imm = x & 0x3FFFFFF
                if imm & 0x2000000:
                    imm -= 0x4000000
                t = (APP_BASE + i * 4 + (imm << 2)) & 0xFFFFFFFFF
                m.setdefault(t, []).append(i * 4)
        return m

    bl = bl_map()
    # 1) DD_PMU 调用点与 PD 号
    pmu_rows = []
    for name, va in (('DD_PMU_Get_Status', 0x1_1D529510),
                     ('DD_PMU_PD_Off', 0x1_1D529610),
                     ('DD_PMU_PD_On', 0x1_1D5298B0)):
        for site in sorted(bl.get(va, [])):
            pd = None
            maxback = 0x30
            ins = []
            for back in range(4, maxback + 4, 4):
                seg = disasm(a, APP_BASE, site - back, back + 4)
                if len(seg) >= 2 and all(s.mnemonic != 'udf' for s in seg[-2:]):
                    ins = seg
                    break
            last_mov = None
            for x in ins:
                if x.mnemonic == 'mov' and x.op_str.startswith('w0,'):
                    last_mov = x.op_str
            if last_mov:
                try:
                    pd = int(last_mov.split('#')[1], 0)
                except Exception:
                    pd = None
            pmu_rows.append((name, hex(site), hex(APP_BASE + site),
                             hex(va - APP_BASE), pd if pd is not None else ''))
    wcsv('app_pmu_callers.csv', ['api', 'site_file', 'site_va', 'func_file', 'pd_arg'], pmu_rows)
    wtxt('app_pmu_callers_summary.txt', [
        'PD_On sites=%d PD_Off sites=%d Get_Status sites=%d' % (
            sum(1 for x in pmu_rows if x[0] == 'DD_PMU_PD_On'),
            sum(1 for x in pmu_rows if x[0] == 'DD_PMU_PD_Off'),
            sum(1 for x in pmu_rows if x[0] == 'DD_PMU_Get_Status')),
        'PDset_On=%s' % sorted((x[4] for x in pmu_rows if x[0] == 'DD_PMU_PD_On'), key=str),
        'PDset_Off=%s' % sorted((x[4] for x in pmu_rows if x[0] == 'DD_PMU_PD_Off'), key=str),
        'rows=%s' % (pmu_rows,),
    ])
    # 2) INTID 描述符查表函数（0xBD0380）与字面量
    lines = []
    for ins in disasm(a, APP_BASE, 0xBD0380, 0x50):
        lines.append('%06x %s %s' % (ins.address - APP_BASE, ins.mnemonic, ins.op_str))
    lines.append('literal@0xBD03D0=%s' % hex(u64(a, 0xBD03D0)))
    wtxt('app_intid_lookup_disasm.txt', lines)
    # 3) external_irq 安装器 0xBB5D80 与 GIC program 0xBB5E80
    lines = []
    for ins in disasm(a, APP_BASE, 0xBB5D80, 0x100):
        lines.append('%06x %s %s' % (ins.address - APP_BASE, ins.mnemonic, ins.op_str))
    lines.append('--- literal pool ---')
    for f in (0xBB5E70, 0xBB5F70, 0xBB5F78):
        lines.append('literal@%s=%s' % (hex(f), hex(u64(a, f))))
    wtxt('app_irq_installer_disasm.txt', lines)
    lines = []
    for ins in disasm(a, APP_BASE, 0xBB5E80, 0x100):
        lines.append('%06x %s %s' % (ins.address - APP_BASE, ins.mnemonic, ins.op_str))
    wtxt('app_gic_program_disasm.txt', lines)
    # 4) INTID wrapper 样例（INTID 0/30/151/447）
    lines = []
    for i in (0, 30, 151, 447):
        f = 0xBB5F80 + i * 0xF0
        lines.append('==== INTID %d record file=%s' % (i, hex(f)))
        for ins in disasm(a, APP_BASE, f, 0xF0):
            lines.append('%06x %s %s' % (ins.address - APP_BASE, ins.mnemonic, ins.op_str))
    wtxt('app_intid_stub_samples.txt', lines)
    # 5) SVC 跳板（file 0x8FC / 0x1454 等）
    trap = []
    for f in (0x8FC, 0x90C, 0x1454, 0x1444, 0x91C):
        ins = disasm(a, APP_BASE, f, 0x10)
        trap.append((hex(f), '; '.join('%s %s' % (x.mnemonic, x.op_str) for x in ins)))
    wcsv('app_svc_trampolines.csv', ['file', 'insns'], trap)
    # app 内被 BL 调用的 DD_IPCU / DD_PMU 汇总已在上表；补 IPCU 入口
    ipcu = []
    for name, va in (('DD_IPCU_Ctrl', 0x1_1D528A80), ('DD_IPCU_Start', 0x1_1D528E40),
                     ('DD_IPCU_Recv_Ack', 0x1_1D529240)):
        for site in sorted(bl.get(va, [])):
            ipcu.append((name, hex(va - APP_BASE), hex(site), hex(APP_BASE + site)))
    wcsv('app_ipcu_callers.csv', ['api', 'func_file', 'site_file', 'site_va'], ipcu)
    # 6) IPCU 逐指令摘录（Ctrl 0xAF2A80 / 寄存器写 0xAF2C60-0xAF2DE4 / Start 0xAF2E40）
    lines = []
    for f, ln in ((0xAF2A80, 0x1C0), (0xAF2C60, 0x190), (0xAF2E40, 0xD0)):
        lines.append('==== %s' % hex(f))
        for ins in disasm(a, APP_BASE, f, ln):
            lines.append('%06x %s %s' % (ins.address - APP_BASE, ins.mnemonic, ins.op_str))
    wtxt('app_ipcu_disasm.txt', lines)
    # 7) PMIC token 负结果（app/RTOS；DTB 另见 dtb_pmic_negative.txt）
    import re
    tokens = [b'PMIC', b'pmic', b'BD7', b'BD9', b'MAX7', b'MAX8', b'RT5', b'TPS6',
              b'ISL9', b'BQ2', b'PCA9', b'regulator']
    lines = []
    for t in tokens:
        lines.append('%s app=%d rtos=%d' % (
            t.decode(), a.count(t), rd(RTOS_PATH).count(t)))
    wtxt('app_rtos_pmic_tokens.txt', lines)
    # 8) NoC 负结果：app 内 svc#6 数为 0、app->rtos BL 数为 0
    svc_app = [(i * 4, (x >> 5) & 0xFFFF) for i, x in enumerate(words)
               if (x & 0xFFE0001F) == 0xD4000001]
    rtos_lo, rtos_hi = 0x1_0F926000, 0x1_0FACBA00
    into = {t: v for t, v in bl.items() if rtos_lo <= t < rtos_hi}
    wtxt('app_svc_and_crossbl.txt', [
        'app_svc_insn_count=%d sites=%s' % (len(svc_app), svc_app[:10]),
        'app_BL_into_rtos_targets=%d sites=%d' % (len(into), sum(len(v) for v in into.values())),
        'app_BL_total_sites=%d unique_targets=%d' % (
            sum(len(v) for v in bl.values()), len(bl)),
        'app_BL_to_DD_PMU_On=%s' % hex(0x1_1D5298B0 - APP_BASE),
        'note: SVC #6 站全部在 RTOS 镜像内；app 任务通过 rtos 内的 T-Kernel API 桩调用',
    ])
    # 9) 0x0DFF/CCU 常量扫描（app / loader1 / rtos 原始出现次数）
    lines = []
    l1 = rd(L1_PATH)
    r = rd(RTOS_PATH)
    for v in (0x0DFFF000, 0x0DFFF018, 0x0DFFF020, 0x0DFFF040, 0x0DFFF080,
              0x0DFFF00C, 0x0DFFF010, 0x0DFF4000, 0x0DFF4004, 0x0D152000,
              0x0D1520A0, 0x0D1520A4, 0x0D152040, 0x0DFFE100, 0x0DFFE110,
              0x0DFFE140, 0x0DFFE150, 0x0D151014, 0x0C851000):
        lines.append('%s app=%d rtos=%d loader1=%d' % (
            hex(v), a.count(struct.pack('<I', v)), r.count(struct.pack('<I', v)),
            l1.count(struct.pack('<I', v))))
    wtxt('mmio_constant_counts.txt', lines)
    return a


def main():
    print('ROOT=', ROOT)
    rows = []
    rows.append(('# input', 'path', 'sha256', 'size'))
    for p in (APP_PATH, RTOS_PATH, L1_PATH, DTB_PATH):
        rows.append(('sha', os.path.relpath(p, ROOT), sha(p), os.path.getsize(p)))
    wcsv('sha256.csv', ['kind', 'path', 'sha256', 'size'], rows[1:])
    parse_loader1()
    parse_dtb()
    parse_rtos()
    parse_app()
    print('done')


if __name__ == '__main__':
    main()
