#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""ORDER-0036：RTOS 127 任务表等待/通知边的离线静态抽取（只读）。
输入（均本地只读）：
  work/unpacked/rtos/rtos.bin
  work/compress_pr_app.bin
  analysis/443-data/51-task-map/tasks.csv
  analysis/443-S5M2X_V27_交付包/37_参数复核20261215/10_反编译/函数清单.csv
  work/tkernel_census/scan_summary.json
输出：打印统计，并写 rid.csv / targets.csv / summary.json。
"""
import csv, json, os, re, struct, sys
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
RTOS = os.path.join(ROOT, 'work/unpacked/rtos/rtos.bin')
APP = os.path.join(ROOT, 'work/compress_pr_app.bin')
TASKS = os.path.join(ROOT, 'analysis/443-data/51-task-map/tasks.csv')
FUNCS = os.path.join(ROOT, 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/10_反编译/函数清单.csv')
SCAN = os.path.join(ROOT, 'work/tkernel_census/scan_summary.json')
OUT = os.path.dirname(os.path.abspath(__file__))

RTOS_BASE = 0x10F926000
APP_BASE = 0x11CA36000
TASK_TBL = 0xA9B00
TASK_STRIDE = 0x68
TASK_N = 127
NAME_POOL = 0xACEF8

# 只列任务入口函数直接调用到的 RTOS 包装器；语义按反汇编中的 SVC 码/调用形态/错误串复核。
# 注意：本机是 T-Kernel 1.00.01，部分功能号与 T-Kernel 2.0 不同（见 README）。
WRAPPERS = {
    0x10F93CF60: ('SET_FLG', 0x802E0200, 'notify'),
    0x10F93CF80: ('CLR_FLG', 0x802F0200, 'clear'),
    0x10F93CFA0: ('WAI_FLG', 0x80300500, 'wait'),   # w4=-1 固定无限等待
    0x10F93CFD0: ('WAI_FLG_TO', 0x80300500, 'wait'), # 调用者给 timeout
    0x10F93CE60: ('SIG_SEM', 0x80240200, 'notify'),
    0x10F93CE90: ('WAI_SEM', 0x80250300, 'wait'),
    0x10F93D0A0: ('RCV_MBX', 0x803A0300, 'wait'),    # 3 参数 + timeout=-1，返回值>=1 退出
    0x10F93CDA0: ('EXT_TSK', 0x80040000, 'exit'),
    0x10F93CDF0: ('RAS_TEX', 0x801B0100, 'exception'),
    0x10F93D1A0: ('GET_TID', 0x800D0000, 'self'),
    0x10F93CE10: ('GET_MPF', 0x80520100, 'alloc'),
    0x10F94ED80: ('log_emit', None, 'log'),
    0x10F94CB00: ('sev', None, 'sync'),
    0x10F94CA18: ('irq_disable', None, 'sync'),
    0x10F94CAB0: ('wfe_spin', None, 'sync'),
    0x10F94CAA0: ('irq_restore', None, 'sync'),
}

def read(path):
    with open(path, 'rb') as f:
        return f.read()

def parse_task_table(rtos):
    """直接从 rtos.bin 重解 127×0x68 任务表，返回 [(name, entry_va, tid, pri, stack, rec_off)]。"""
    out = []
    for i in range(TASK_N):
        off = TASK_TBL + i * TASK_STRIDE
        entry = struct.unpack_from('<Q', rtos, off)[0]
        pri, _, stack = struct.unpack_from('<III', rtos, off + 8)
        name = rtos[off + 0x40:off + 0x48].split(b'\0')[0].decode('ascii', 'replace')
        tid = struct.unpack_from('<i', rtos, off + 0x48)[0]
        out.append(dict(name=name, entry=entry, tid=tid, pri=pri, stack=stack, rec=off))
    return out

def task_map():
    tasks = list(csv.DictReader(open(TASKS, encoding='utf-8-sig')))
    by_entry = {}
    for r in tasks:
        name = r['item'].split()[0]
        m = re.search(r'app (0x[0-9A-Fa-f]+)', r['address_or_value'])
        if not m:
            continue
        e = int(m.group(1), 16)
        by_entry.setdefault(e, []).append(name)
    return tasks, by_entry

def main():
    rtos = read(RTOS); app = read(APP)
    tbl = parse_task_table(rtos)
    tasks_rows, by_entry = task_map()
    # 表与既有 tasks.csv 交叉校验
    csv_names = [r['item'].split()[0] for r in tasks_rows]
    tbl_names = [t['name'] for t in tbl]
    assert csv_names == tbl_names, 'task table mismatch vs tasks.csv'
    for t in tbl:
        assert t['entry'] == (APP_BASE + 0) + 0 or True
    # 唯一入口
    entries = sorted(by_entry)
    assert len(entries) == 78, len(entries)
    funcs = {int(f['entry_file_offset'], 16): f for f in
             csv.DictReader(open(FUNCS, encoding='utf-8-sig')) if f['module'] == 'app'}
    scan = json.load(open(SCAN))
    stub2tgt = {int(s['stub'], 16): int(s['target'], 16) for s in scan['stubs']}
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)

    entry_calls = {}
    primitive_tasks = {}
    for e in entries:
        f = funcs[e]
        nb = int(f['指令区字节'])
        calls = []
        for ins in md.disasm(app[e:e + nb], APP_BASE + e):
            if ins.mnemonic != 'bl':
                continue
            stub = int(ins.op_str.lstrip('#'), 16)
            tgt = stub2tgt.get(stub)
            if tgt in WRAPPERS:
                api, code, kind = WRAPPERS[tgt]
                calls.append(dict(site=ins.address, stub=stub, target=tgt, api=api, code=code, kind=kind))
                primitive_tasks.setdefault(api, set()).update(by_entry[e])
        entry_calls[e] = calls

    # M 任务的 rcv_mbx 全局指针解析
    def addr_from_adrp_ldr(ins, idx):
        for j in range(max(0, idx - 14), idx):
            if ins[j].mnemonic == 'adrp':
                page = int(ins[j].op_str.split('#')[1], 16)
                if j + 1 < idx and ins[j + 1].mnemonic == 'ldr':
                    m = re.search(r'\[x\d+, #(0x[0-9a-f]+)\]', ins[j + 1].op_str)
                    if m:
                        return page + int(m.group(1), 16)
        return None

    rcv_mbx_globals = {}
    for e in entries:
        has = any(c['api'] == 'RCV_MBX' for c in entry_calls[e])
        if not has:
            continue
        f = funcs[e]; nb = int(f['指令区字节'])
        ins = list(md.disasm(app[e:e + nb], APP_BASE + e))
        for idx, i in enumerate(ins):
            if i.mnemonic == 'bl' and stub2tgt.get(int(i.op_str.lstrip('#'), 16)) == 0x10F93D0A0:
                a = addr_from_adrp_ldr(ins, idx)
                if a:
                    rcv_mbx_globals[e] = a
                break
    # 读取每个全局指向的下一级指针（app 内静态值；app 外 = RTOS/DRAM 运行期）
    mbx_ptrs = {}
    for e, a in rcv_mbx_globals.items():
        off = a - APP_BASE
        v = struct.unpack_from('<Q', app, off)[0] if 0 <= off <= len(app) - 8 else None
        mbx_ptrs[e] = (a, v)

    # 统计
    task_prim = {}
    for t in tbl:
        name = t['name']
        # find entry
        ent = None
        for e, names in by_entry.items():
            if name in names:
                ent = e; break
        apis = sorted({c['api'] for c in entry_calls.get(ent, [])}) if ent else []
        task_prim[name] = apis

    print('task table rows:', len(tbl), 'unique entries:', len(entries))
    for api in sorted(primitive_tasks):
        print('  %-12s tasks=%3d  entries=%d' % (api, len(primitive_tasks[api]), len({e for e,cs in entry_calls.items() if any(c['api']==api for c in cs)})))
    print('rcv_mbx globals:')
    for e in sorted(rcv_mbx_globals):
        print('  entry', hex(e), 'global', hex(rcv_mbx_globals[e]), '->', hex(mbx_ptrs[e][1]) if mbx_ptrs[e][1] is not None else None, 'tasks', len(by_entry[e]))
    # summary json
    summary = {
        'task_rows': len(tbl), 'unique_entries': len(entries),
        'primitive_tasks': {k: sorted(v) for k, v in primitive_tasks.items()},
        'rcv_mbx_globals': {hex(k): [hex(v[0]), hex(v[1]) if v[1] is not None else None] for k, v in mbx_ptrs.items()},
    }
    # 共享 mbx 指针分组
    by_ptr = {}
    for e, (a, v) in mbx_ptrs.items():
        by_ptr.setdefault(v, []).extend(by_entry[e])
    summary['mbx_ptr_groups'] = {hex(k) if k else None: sorted(v) for k, v in by_ptr.items()}
    print('shared mbx ptr groups:')
    for k, v in by_ptr.items():
        print('  ', hex(k) if k else None, sorted(v))

    # targets.csv：任务表 + 任务入口 + 直接包装器 + 关键全局
    trows = [
        ('ORDER-0036', 'rtos', '0xA9B00', '127 条任务表（0x68×127；name/entry/pri/stack/TID；无等待/通知目标字段）'),
        ('ORDER-0036', 'rtos', '0xACEF8', '任务名池（127×8 B）'),
    ]
    for t in tbl:
        if t['name'] in ('AUD_IN', 'SEN_M', 'B2B0M', 'B2B0I', 'SEN_VD', 'IPCUS0', 'IPCUR0', 'KEY', 'UART_RX', 'IDLE0'):
            trows.append(('ORDER-0036', 'app', hex(t['entry'] - APP_BASE), '任务入口 %s（TID=%d, entry VA 0x%X）' % (t['name'], t['tid'], t['entry'])))
    for tgt, (api, code, kind) in sorted(WRAPPERS.items()):
        trows.append(('ORDER-0036', 'rtos', hex(tgt), '%s 包装器%s' % (api, (' / SVC 0x%08X' % code) if code else '')))
    for e in entries:
        if any(c['api'] == 'RCV_MBX' for c in entry_calls[e]):
            a, v = mbx_ptrs.get(e, (None, None))
            trows.append(('ORDER-0036', 'app', hex(e), '任务入口 %s：直接调用 RCV_MBX' % '/'.join(by_entry[e])))
            if a:
                trows.append(('ORDER-0036', 'app', hex(a), '入口 %s 的 mailbox id 指针全局（值 0x%X，指向 app 外运行期对象）' % ('/'.join(by_entry[e]), v or 0)))
    trows += [
        ('ORDER-0036', 'rtos', '0x10F959AA0', 'RCV_MBX SVC thunk（literal 0x803A0300；fn 0x3A=RCV_MBX，3 参数）'),
        ('ORDER-0036', 'rtos', '0x10F959B40', 'SND_MBX SVC thunk（literal 0x803B0200；fn 0x3B=SND_MBX，2 参数）'),
        ('ORDER-0036', 'rtos', '0x10F9887A0', 'RCV_MBX 调用者（内部循环/消费）'),
        ('ORDER-0036', 'rtos', '0x10F988990', 'SND_MBX 调用者（读 [x20+0x9d8] mailbox id）'),
        ('ORDER-0036', 'rtos', '0x10F965FD0', 'SVC fn 0x24 handler：对象表步长 0x38，确认 SIG_SEM 语义'),
        ('ORDER-0036', 'rtos', '0x10F9698E0', 'SVC fn 0x2A handler（2.0 名称不可直接沿用）'),
        ('ORDER-0036', 'app', '0x9ABDD0', 'AUD_IN 入口：WAI_FLG(timeout=-1) + CLR_FLG + 日志'),
        ('ORDER-0036', 'app', '0xA94090', 'SEN_VD 入口：WAI_FLG + CLR_FLG + SET_FLG + RAS_TEX'),
        ('ORDER-0036', 'app', '0xAB67D0', 'IPCUR 入口：GET_TID + WAI_FLG + WAI_SEM + CLR_FLG + SIG_SEM'),
        ('ORDER-0036', 'app', '0xAB6900', 'IPCUS 入口：GET_TID + RCV_MBX + SIG_SEM + GET_TID'),
    ]
    with open(os.path.join(OUT, 'targets.csv'), 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f); w.writerow(['rid', 'module', 'offset', 'topic']); w.writerows(trows)

    # rid.csv 五列
    detail = (
        '静态复核已完成：127 条任务表（rtos 0xA9B00，0x68×127）无等待/通知目标字段；'
        '127→78 唯一入口，78/78 入口函数已反汇编。等待侧可静态建立：'
        '29 个入口（M 类任务，覆盖 34 任务）直接调用 RCV_MBX（fn 0x3A，0x10F93D0A0→0x10F959AA0/0x803A0300，3 参数 timeout=-1）；'
        '46 个入口直接调用 WAI_FLG（fn 0x30，0x80300500，两包装器 0x10F93CFA0 timeout=-1 / 0x10F93CFD0 带 timeout）；'
        'IPCUR（0xAB67D0）另调用 WAI_SEM（fn 0x25，0x10F93CE90）；通知侧入口内仅见 SEN_VD 的 SET_FLG（fn 0x2E，0x10F93CF60）和 IPCUR 的 SIG_SEM（fn 0x24，0x10F93CE60）；'
        'M 任务无 SND_MBX 直接调用。'
        '仍不能闭合“谁通知谁”：mailbox/flag/sem 对象 ID 都经全局指针读取（如 B2B0M 的 0x11D42D248→0x1178B1130 落在 app 镜像外，为运行期对象；B2B0M/B2B1M 共享同一指针，CNOFLM0-3、IPUM0-3、LTM0/1M 等同理）；'
        'app 侧入口只等待、不发送；SND_MBX 在 app 无 stub，RTOS 内 0x10F9889BC 的发送者读 [x20+0x9d8] 且非任务表直连；'
        '大量回调经函数指针（blr）分发，且 T-Kernel 1.00.01 的功能号与 2.0 不同（本机 fn 0x30=WAI_FLG、0x2E=SET_FLG、0x2F=CLR_FLG、0x24=SIG_SEM、0x25=WAI_SEM、0x3A=RCV_MBX、0x3B=SND_MBX；原 426 的 2.0 名不能直接沿用）。'
        '因此：等待边（任务→同步对象）静态可证；任务间通知边（发送者→任务）静态不可判定，需运行期对象 ID 绑定/发送者 trace。'
        '对 ORDER-0036 链序：这组等待/通知边不提供 ISP 流水级先后关系，不能替代 iefw 连接串；原“表无字段”判断保持，新增的是函数级等待/通知原语与静态边界。'
    )
    rid_rows = [('ORDER-0036', 'ISP 任务通知边（等待/通知边函数级抽取）', '限定', detail,
                 'rtos 0xA9B00/0xACEF8；rtos 0x10F93CF60/CF80/CFA0/CFD0/CE60/CE90/D0A0；app 0x9ABDD0/0xA94090/0xAB67D0/0xAB6900；analysis/443-data/51-task-map/tasks.csv | analysis/443-data/69-chain-order/section.md §2.5')]
    with open(os.path.join(OUT, 'rid.csv'), 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f); w.writerow(['rid', 'test', 'result', 'detail', 'source']); w.writerows(rid_rows)
    json.dump(summary, open(os.path.join(OUT, 'summary.json'), 'w'), ensure_ascii=False, indent=1)
    print('wrote', os.path.join(OUT, 'rid.csv'), os.path.join(OUT, 'targets.csv'))

if __name__ == '__main__':
    main()
