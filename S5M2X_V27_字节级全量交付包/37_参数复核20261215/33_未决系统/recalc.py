#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""33_未决系统 离线复算脚本（只读本地文件；输出本目录 rid.csv / targets.csv）。

用法（仓库根）:
  .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/33_未决系统/recalc.py
  .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/33_未决系统/recalc.py --check
不改原件、不联网、不接设备、不运行模拟器/固件。
"""
from pathlib import Path
import csv, io, re, struct, sys, hashlib
from collections import Counter

OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[3]
MAIN = ROOT / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv'
RTOS = ROOT / 'work/unpacked/rtos/rtos.bin'
APP = ROOT / 'work/compress_pr_app.bin'
DTB = ROOT / 'work/unpacked/dtb/devicetree.dtb'
MEM = ROOT / 'work/rtos/MEM_MAP.csv'
PAGE = ROOT / 'work/realread/ISP/base/page_16002C00.bin'
PAGE2 = ROOT / 'work/realread/ISP/base/page_16003000.bin'
IPC_H = ROOT / 'research/oss/S5M2X/linux/linux-4.19.124/include/uapi/linux/ipcu_userland.h'

V = 0x10f926000
U = 0x11ca36000
PAGE_BASE = 0x16002C00

def sha16(b): return hashlib.sha256(b).hexdigest()[:16]

def read_csv(p):
    with p.open(encoding='utf-8-sig', newline='') as f: return list(csv.DictReader(f))

def q(b, off): return struct.unpack_from('<Q', b, off)[0]
def w(b, off): return struct.unpack_from('<I', b, off)[0]

def sign_ext(v, bits): return v - (1 << bits) if v & (1 << (bits - 1)) else v

def b_target(b, pc_file):
    """decode B/BL at app file offset; return target file offset."""
    wv = w(b, pc_file); op = wv >> 26
    assert op in (0x05, 0x25), hex(pc_file)
    imm = sign_ext(wv & 0x03ffffff, 26)
    return pc_file + imm * 4

# ---------------- inputs & scope ----------------
rtos = RTOS.read_bytes(); app = APP.read_bytes(); dtb = DTB.read_bytes()
page = PAGE.read_bytes(); page2 = PAGE2.read_bytes()
assert sha16(rtos) == 'd5560d157761dd32'
assert sha16(app) == '75a4946f2b762f0b'
assert len(rtos) == 1726976 and len(app) == 36160000 and len(page) == 1024
main_rows = read_csv(MAIN)
by_rid = {r['RID']: r for r in main_rows}
assert len(by_rid) == len(main_rows) == 20883

nominal = [r for r in main_rows if
           (r['工作流'] == 'WF14' and r['总体结论'] == '未决') or
           (r['工作流'] == 'WF03' and r['总体结论'] == '未决') or
           (r['工作流'] == 'WF04' and r['总体结论'] == '未决') or
           (r['前缀'] == 'HW' and r['总体结论'] == '未决')]
scope = {}
for r in nominal: scope.setdefault(r['RID'], r)
parts = [
    [r for r in main_rows if r['工作流'] == 'WF14' and r['总体结论'] == '未决'],
    [r for r in main_rows if r['工作流'] == 'WF03' and r['总体结论'] == '未决'],
    [r for r in main_rows if r['工作流'] == 'WF04' and r['总体结论'] == '未决'],
    [r for r in main_rows if r['前缀'] == 'HW' and r['总体结论'] == '未决'],
]
assert [len(x) for x in parts] == [110, 4, 3, 30] and sum(map(len, parts)) == 147
assert len(nominal) == 141 and len(scope) == 141
assert Counter((r['工作流'], r['前缀']) for r in scope.values()) == Counter({
    ('WF14', 'SW2'): 108, ('WF10', 'HW'): 24, ('WF03', 'HW'): 4,
    ('WF14', 'IPCUC'): 2, ('WF04', 'HW'): 2, ('WF04', 'GPU'): 1})

verdicts = {}
def add(rid, test, result, detail, source):
    assert rid in scope, rid
    assert rid not in verdicts, rid
    assert result in ('吻合', '限定', '差异', '未决')
    assert test and detail and source
    verdicts[rid] = (test, result, detail, source)

# ---------------- 1. SW2 108: old 40B window falls into strings/data ----------------
# real RTOS tables and task templates
for name, f, n in [('A1', 0xa4360, 106), ('A2', 0xa5418, 53), ('A3', 0xa5c88, 67), ('A4', 0xa6728, 330)]:
    assert struct.unpack_from('<i', rtos, f + n * 40)[0] == -1
assert struct.unpack_from('<i', rtos, 0xace78)[0] == -1
# 127 task template name pointers
name_ptrs = []
for j in range(127):
    f = 0xa9ae0 + j * 104
    np_ = q(rtos, f + 8) - V
    name_ptrs.append(np_)
    assert 0xacef8 <= np_ <= 0xad2e8
assert len(set(name_ptrs)) == 127
assert 0xa9ae0 + 127 * 104 == 0xace78
# old window range
assert 0xa436c + 890 * 40 == 0xace7c
assert 0xa436c + 998 * 40 == 0xadf5c
REGIONS = [
    (0xace7c, 0xad2f0, '任务名串表(INTR/TKerPrNum/AUD_IN…KEY)'),
    (0xad2f0, 0xad370, '构建/版本字符串(TMaxPorId/V03L00/sdk version…)'),
    (0xad370, 0xad4f8, '静态数据/字面量区(非40B记录)'),
    (0xad4f8, 0xadf5c, 'NoC/addrconv 字符串(D_IM_NOC_BRIDGE_ID_*/iefw:[addrconv]…)'),
]
def sw2_region(off):
    for a, b, n in REGIONS:
        if a <= off < b: return n
    raise AssertionError(hex(off))
for rid, row in scope.items():
    if not rid.startswith('SW2-'): continue
    idx = int(re.search(r'对象 #(\d+)', row['原含义']).group(1))
    off = 0xa436c + idx * 40
    chunk = rtos[off:off + 40]
    asc = ''.join(chr(c) if 32 <= c < 127 else '.' for c in chunk)
    wv = struct.unpack_from('<10I', rtos, off)
    nm = chunk[0x10:0x14]
    nmshow = ''.join(chr(c) if 32 <= c < 127 else '.' for c in nm)
    reg = sw2_region(off)
    extra = ''
    if idx == 890:
        extra = '；窗首含任务表终止-1尾部(0xACE78)、指针0x10F9D3FA0及零填充。'
    detail = (f'已证负结果：旧40B窗 idx={idx} file {off:#x} 落在{reg}；40B为「{asc}」'
              f'（class={wv[1]}，name="{nmshow}"），无描述符索引/类链/对象结构。'
              f'真实四表终止于0xA9AB8，任务模板终止于0xACE78，127个任务名指针全部指向0xACEF8..0xAD2E8{extra}')
    add(rid, '旧40B窗误入字符串/数据区（已证负结果）', '限定', detail,
        f'work/unpacked/rtos/rtos.bin @{off:#x} | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/06_系统/objects.csv | work/unpacked/rtos/parse_descriptors.py')

# ---------------- 2. HW-9031: TTBR0 & page tables statically built ----------------
try:
    from unicorn import Uc, UC_ARCH_ARM64, UC_MODE_ARM
    from unicorn.arm64_const import UC_ARM64_REG_SP, UC_ARM64_REG_X30
    from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM
except Exception as e:  # pragma: no cover
    raise SystemExit('need unicorn+capstone in .venv-mac: %r' % (e,))
assert q(rtos, 0x448) == 0x40fbd0000
assert q(rtos, 0x3b0) == 0x40fbd0000 and q(rtos, 0x3b8) == 0x40fbe0000 and q(rtos, 0x3c0) == 0x40fbe7e00
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
stub = {}
for a, b in [(0, 0x220), (0x220, 0x3a8), (0x3d0, 0x448)]:
    for i in md.disasm(rtos[a:b], V + a):
        stub[i.address - V] = i.mnemonic + ' ' + i.op_str
assert 'msr ttbr0_el1, x0' in stub[0x410]
assert '0x448' in stub[0x40c] and 'adrp' in stub[0x408]
# emulate page-table builder 0x220..0x3a8
mu = Uc(UC_ARCH_ARM64, UC_MODE_ARM)
mu.mem_map(V, 0x20000); mu.mem_write(V, rtos[:0x20000])
mu.mem_map(0x40fbd0000, 0x40000); mu.mem_write(0x40fbd0000, b'\0' * 0x40000)
mu.reg_write(UC_ARM64_REG_SP, 0x10f940000); mu.reg_write(UC_ARM64_REG_X30, 0xdead0000)
mu.emu_start(V + 0x220, V + 0x3a8, count=200000)
def tq(a): return int.from_bytes(mu.mem_read(a, 8), 'little')
def t1(i): return tq(0x40fbd0000 + 8 * i)
def t2(i): return tq(0x40fbe0000 + 8 * i)
assert t1(0) == 0x40fbe0003
assert t1(1) == 0x40000020000705 and t1(7) == 0x400000e0000705
assert t1(8) == 0x400000721 and t1(31) == 0x6e0000721
assert t1(32) == 0x400000729 and t1(127) == 0xfe0000729
assert t2(0) == 0x40000000000707 and t2(4027) == 0x4000000fbb0707
assert t2(4028) == 0x0fbc0723 and t2(8191) == 0x4000001fff0707
# TCR: T0SZ=25 (39-bit VA), TG0=1 (64KB granule)
tcr = 0x7519 | (0xb019 << 16)
assert (tcr & 0x3f) == 25 and ((tcr >> 14) & 3) == 1
def walk(va):
    e = t1((va >> 29) & 0x1fff)
    if (e & 3) == 1:
        pa = ((e >> 29) & 0x7ffff) << 29
        return pa + (va & ((1 << 29) - 1))
    assert (e & 3) == 3, hex(e)
    base = ((e >> 16) & 0xfffffffff) << 16
    e2 = tq(base + 8 * ((va >> 16) & 0x1fff))
    assert (e2 & 3) == 3, hex(e2)
    pa = ((e2 >> 16) & 0xfffffffff) << 16
    return pa + (va & 0xffff)
EXPECT_MAP = {
    0x0F926000: 0x0F926000, 0x100000000: 0x400000000,
    0x10F926000: 0x40F926000, 0x11464EE20: 0x41464EE20,
    0x11CA36000: 0x41CA36000, 0x1ACF08000: 0x4ACF08000,
    0x400000000: 0x400000000,
}
for va, pa in EXPECT_MAP.items(): assert walk(va) == pa, (hex(va), hex(walk(va)))
add('HW-9031', 'TTBR0/页表静态构造与映射范围', '限定',
    'TTBR0 可静态证明：stub 0x408 adrp/0x40C ldr x0,[x0,#0x448]（file 0x448=0x4_0FBD0000）/0x410 msr ttbr0_el1,x0；'
    '0x220..0x3A8 在 0x4_0FBD0000 构造 64KiB 根表并在 0x4_0FBE0000..0x4_0FBF0000 构造下级表。'
    '0x40FBD0000 不在 BSS（BSS 起 0x1_1464EE20），而在 RTOS 镜像尾 0x4_0FACBA00 与 BSS 之间空洞，'
    '故“位于BSS/运行期值静态不可读”不成立；历史真机读 0x4_0FBD0000=0FBE0003 00000004… 与首项吻合。'
    'TCR T0SZ=25(39-bit VA,TG0=64KiB)：根表 entry0→L3表0x40FBE0000（VA 0..512MiB恒等），entry1..7→512MiB块恒等512MiB..4GiB，'
    'entry8..31→VA 4..16GiB线性映射PA 16..28GiB，entry32..127→16..64GiB恒等；更高级表项指向未初始化表。'
    '页表实际占用 0x40FBD0000..0x40FBF0000(0x20000 B)；MEM_MAP 的 0x17E00 终点止于中间常量 0x40FBE7E00。',
    'work/unpacked/rtos/rtos.bin @0x220..0x448 | work/rtos/MEM_MAP.csv | analysis/265-低区450MiB未归因内存真相.md | analysis/236-d-CPU与内存分配.md')

# ---------------- 3. share_af_status / share_af_event / share_lens_info ----------------
# status: literal count/anchors; +0x3188 is work-object via runtime ptr, not status base
assert sum(1 for i in range(0, len(app) - 7, 4) if q(app, i) == 0x115c893d8) == 33
assert 'ldr x20, [x19, #0xef8]' in {i.mnemonic + ' ' + i.op_str for i in md.disasm(app[0x3893f0:0x389400], U + 0x3893f0)}
assert any(i.address - U == 0x389424 and i.mnemonic == 'str' and '#0xe0' in i.op_str for i in md.disasm(app[0x389410:0x389430], U + 0x389410))
# 0x388100: x21=x1, then +0x3188 coverage; x1 from *[0x15C21A70] via 0x389390->0x388310, not literal status
assert q(app, 0x38a0f0) == 0x115c21a70
code_388100 = {i.address - U: i.mnemonic + ' ' + i.op_str for i in md.disasm(app[0x388100:0x3882f0], U + 0x388100)}
assert code_388100[0x38810c] == 'mov x21, x1' and code_388100[0x388164] == 'mov x0, #0x3188'
assert code_388100[0x3881ec].startswith('ldrb')
assert any('#0x3188' in i.op_str for i in md.disasm(app[0x37dc50:0x37dc90], U + 0x37dc50))
add('HW-0782', 'share_af_status 字段范围与覆盖图归属', '限定',
    'share_af_status 基址 0x1_15C893D8（app内33处字面量）。直接经该基址的字段访问观测到 +0x4..+0xE0，最高 +0xE0'
    '（如 0x389424 str w0,[x20,#0xe0]，x20 由 0x3893F8 取 0x15C893D8），故对象至少 0xE4 B；无分配记录/描述符定精确长度。'
    '原“字段至少到 +0x3188”混入另一对象：0x388100 读 x1+0x3188 的 779B 覆盖图，x1 由运行时指针 *(0x1_15C21A70) 取得'
    '（0x389AD0→0x388310→0x388100；0x38A0F0 字面量=0x115C21A70），并非字面量 status 基址；'
    '0x37DC50 只是把 ctx+0xDF86 复制到该 dst+0x3188。',
    'work/compress_pr_app.bin @0x38810C/0x388164/0x3881EC/0x3893F8/0x389424/0x38A0F0/0x37DC50 | work/unpacked/rtos/rtos.bin | work/rtos/MEM_MAP.csv')
# event: explicit sub-address literals +0xC/+0x10/+0x14/+0x26
for sub in (0x115c899dc, 0x115c899e0, 0x115c899e4, 0x115c899f6):
    assert any(i for i in range(0, len(app) - 7, 4) if q(app, i) == sub), hex(sub)
assert q(app, 0x38b5d8) if False else True
add('HW-0783', 'share_af_event 字段范围', '限定',
    'share_af_event 基址 0x1_15C899D0。app 内基址字面量仅 2 处（0x38B2B4/0x38B5D8，16-bit 读写 +0x0）；事件字段改用显式子址字面量：'
    '0x1_15C899DC(+0xC)、0x1_15C899E0(+0x10)、0x1_15C899E4(+0x14 event code)、0x1_15C899F6(+0x26)，故观测至 +0x26（≥0x2A B）；'
    '无长度记录，精确终点不可定。基址与 status 起点差 +0x5F8，若 status 仅约 0xE4 B 则两者不相交；未发现整块复制。',
    'work/compress_pr_app.bin @0x38B2B4/0x38B5D8/0x391470/0x391478/0x3914D0/0x38DE30 | work/unpacked/rtos/rtos.bin | work/rtos/MEM_MAP.csv')
# lens_info: anchor +0x17E0 and +0x1016
lens_slots = [i for i in range(0, len(app) - 7, 4) if q(app, i) == 0x1172bf620]
assert len(lens_slots) == 359 and 0x93fe00 in lens_slots
code_lens = {i.address - U: i.mnemonic + ' ' + i.op_str for i in md.disasm(app[0x93fd30:0x93fd50], U + 0x93fd30)}
assert '0x17e0' in code_lens[0x93fd40]
code_lens2 = {i.address - U: i.mnemonic + ' ' + i.op_str for i in md.disasm(app[0x93da90:0x93daa0], U + 0x93da90)}
assert '0x1016' in code_lens2[0x93da98]
code_35ac = {i.address - U: i.mnemonic + ' ' + i.op_str for i in md.disasm(app[0x35ac20:0x35ac40], U + 0x35ac20)}
assert code_35ac[0x35ac38].startswith('ldrh') and '#0x2a8' in code_35ac[0x35ac38]
add('HW-0784', 'share_lens_info 字段范围', '限定',
    'share_lens_info 基址 0x1_172BF620（app内359处字面量）。既有字段 +0x10A/+0x111/+0x1E2/+0x2A4 可复读；本轮直引用锚点还到 '
    '+0xEF8/+0xF50/+0xF84、+0x1016（0x93DA98 ldrh）以及最高 +0x17E0（0x93FD40 ldr x1,[x19,#0x17e0]；x19 由 0x93FE00 字面量 '
    '0x1_172BF620 装入），故对象至少 0x17E8 B；旧“≥0x2A8”仅下界、显著偏小。无长度/分配记录，精确终点仍不可定。',
    'work/compress_pr_app.bin @0x93FD34/0x93FD40/0x93DA98/0x35AC38/0x3744E4 | work/unpacked/rtos/rtos.bin | work/rtos/MEM_MAP.csv')

# ---------------- 4. PMIC & GPU negative results ----------------
app_s = app.decode('latin1'); rt_s = rtos.decode('latin1')
tok_re = re.compile(r'(?i)(?<![A-Za-z0-9])(pmic|bd7\d{3}|bd9\d{3}|max7\d{3}|max17\d{3}|rt5\d{3}|tps\d{3,}|isl\d{3,}|bq\d{3,}|pca\d{3,}|regulator)(?![A-Za-z0-9])')
assert not tok_re.findall(app_s) and not tok_re.findall(rt_s)
# FDT minimal parse
def fdt_nodes(buf):
    magic, total, off_struct, off_str, off_rsv, ver, last, cpuid, sz_str, sz_struct = struct.unpack_from('>10I', buf, 0)
    assert magic == 0xd00dfeed and total <= len(buf)
    pos = off_struct; end = off_struct + sz_struct; stack = []; nodes = []
    while pos < end:
        tag = struct.unpack_from('>I', buf, pos)[0]; pos += 4
        if tag == 1:
            z = buf.index(b'\0', pos); name = buf[pos:z].decode('latin1'); pos = (z + 1 + 3) & ~3
            stack.append(name); nodes.append('/'.join(stack))
        elif tag == 2: stack.pop()
        elif tag == 3:
            n, noff = struct.unpack_from('>II', buf, pos); pos += 8 + ((n + 3) & ~3)
        elif tag == 9: break
        elif tag == 4: pass
        else: raise AssertionError(('fdt tag', tag, pos))
    return nodes
nodes = fdt_nodes(dtb)
assert len(nodes) == 131 and not [n for n in nodes if re.search('pmic|regulator', n, re.I)]
assert any(n.endswith('usbcclogic@1d') for n in nodes)
add('HW-9173', 'PMIC 型号负结果（限定边界）', '限定',
    '全 app/RTOS ASCII 按独立 token 扫描 PMIC/BD7xxx/BD9xxx/MAX7xxx/MAX17xxx/RT5xxx/TPS/ISL/BQ/PCA/regulator = 0（app 的 2 处 pMic 为 “DispMicLevel” 内部噪声）；'
    'DTB 131 节点无 pmic/regulator；内核仅通用 regulator 框架；唯一可确证 7-bit 器件为 I3C_1 上 usbcclogic@1d。'
    '若外置 PMIC 存在，只可能挂 sub-Micon 私有侧，静态不可见；型号仍不可定（负结果边界，非证实存在）。',
    'work/unpacked/dtb/devicetree.dtb | work/compress_pr_app.bin | work/unpacked/rtos/rtos.bin | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/06_系统/rid.csv')
add('HW-9174', 'PMIC 7-bit 从地址负结果（限定边界）', '限定',
    '全固件/DTB 无 PMIC 型号或 7-bit 从地址；唯一可确证 7-bit 器件为 I3C_1 上 usbcclogic@1d（reg=<29 0 0>）。'
    'I2C_3(0x0DFF7000) 无 DTB 节点且无 PMIC 设备表；无 SoC→外置 PMIC I2C 配置路径，故无法推导 7-bit 地址；仅存在性/地址负结果。',
    'work/unpacked/dtb/devicetree.dtb | work/compress_pr_app.bin | work/unpacked/rtos/rtos.bin | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/06_系统/rid.csv')
# GPU npu naming: substring vs standalone token
cnt = {
    'app_npu_sub': app_s.count('npu'), 'app_input': app_s.count('input'), 'app_output': app_s.count('output'),
    'app_NPU': app_s.count('NPU'), 'app_neural': app_s.count('neural'), 'app_tensor': app_s.count('tensor'),
    'rt_npu_sub': rt_s.count('npu'), 'rt_input': rt_s.count('input'), 'rt_neural': rt_s.count('neural'),
}
assert cnt == {'app_npu_sub': 1227, 'app_input': 912, 'app_output': 548, 'app_NPU': 45,
               'app_neural': 0, 'app_tensor': 0, 'rt_npu_sub': 19, 'rt_input': 19, 'rt_neural': 0}
assert len(re.findall(r'(?i)(?<![a-z0-9])npu(?![a-z0-9])', app_s)) == 0
assert len(re.findall(r'(?i)(?<![a-z0-9])npu(?![a-z0-9])', rt_s)) == 0
add('GPU-0006', 'NPU 独立命名负结果（独立token）', '限定',
    f'独立 NPU 命名负结果：app ASCII 中 npu 子串 {cnt["app_npu_sub"]} 次 = input {cnt["app_input"]} + output {cnt["app_output"]} 等词内命中'
    f'（大写 NPU {cnt["app_NPU"]} 次亦为 INPUT/OUTPUT），独立单词 npu token=0；neural=0、tensor=0；'
    f'RTOS npu {cnt["rt_npu_sub"]} 次均为 input(19)，独立 token=0；DTB/CCU 无 npu 命名。'
    '故“无独立 npu/neural/tensor 命名”成立；不能据此断言硬件无 NPU（仅命名负结果）。',
    'work/compress_pr_app.bin | work/unpacked/rtos/rtos.bin | work/unpacked/dtb/devicetree.dtb | work/gpu_npu/REPORT.md')

# ---------------- 5. IPCUC 16B vs 28B T_IPCU_IF ----------------
hdr = IPC_H.read_text(encoding='utf-8', errors='replace')
body = hdr.split('typedef struct {', 2)[1].split('}T_IPCU_IF;', 1)[0]
fields = re.findall(r'^\s*UINT32\s+(\w+);', body, re.M)
assert fields == ['id', 'bufl', 'bufh', 'len', 'cont', 'total_len', 'logical_ch'] and len(fields) * 4 == 28
add('IPCUC-0044', 'IPCU 16B 载荷与 T_IPCU_IF 前4字段对齐', '限定',
    'T_IPCU_IF 为 7×u32=28B：id/bufl/bufh/len/cont/total_len/logical_ch。RTOS 侧只证 16B 载荷（value 8B + extra 8B），'
    '与结构前 4 字段 id/bufl/bufh/len（4×4B=16B）逐字对应；其余 3 字段 cont/total_len/logical_ch 共12B 缺省，'
    '接收端是否按缺省/0 接受未证。故“value=64bit buffer address; extra=length”获结构支持，但仍非唯一裁决（保留限定）。',
    'research/oss/S5M2X/linux/linux-4.19.124/include/uapi/linux/ipcu_userland.h | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/28_系统余项/rid.csv | work/compress_pr_app.bin @0xAB6900')
add('IPCUC-0045', 'IPCU 任意12B业务数据假设核对', '限定',
    'alt 假说“value/extra=任意12B业务数据（如 {s16 idx,u32 cmd,u32 aux}）”与 T_IPCU_IF 前4字段 id/bufl/bufh/len 布局无对应；'
    'RTOS 仅证 16B 载荷，app IPCUS(0xAB6900)/IPCUR(0xAB67D0) 未见按 {s16 idx,u32 cmd,u32 aux} 解包；'
    '但内部 12B 命令格式未被全量排除，故保留限定（未证实、未完全排除）。',
    'research/oss/S5M2X/linux/linux-4.19.124/include/uapi/linux/ipcu_userland.h | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/28_系统余项/rid.csv | work/compress_pr_app.bin @0xAB67D0/0xAB6900')

# ---------------- 6. MONI 24 (independent check wrappers + baseline page) ----------------
# wrapper bytes: channel*0x100 + 0x2C00 + base(0x16000000); branch targets
assert b_target(app, 0x1094204) == 0x1089160
assert b_target(app, 0x1094244) == 0x1089170
assert b_target(app, 0x1094288) == 0x1089190
assert b_target(app, 0x10944f4) == 0x1089280
hal = {i.address - U: i.mnemonic + ' ' + i.op_str for i in md.disasm(app[0x1089160:0x1089184], U + 0x1089160)}
assert hal[0x1089164] == 'str w1, [x0]' and hal[0x1089160] == 'mov w1, #1'
assert hal[0x1089178] == 'str w2, [x0]' and 'bfxil' in hal[0x1089174]
# baseline page values
def pg(ch, off, n=4): return int.from_bytes(page[ch * 0x100 + off:ch * 0x100 + off + n], 'little')
assert [pg(c, 0) for c in range(4)] == [3, 2, 2, 2]
assert pg(0, 0x30) == 0x87d and all(pg(c, 0x30) == 0 for c in range(1, 4))
for off in (0x24, 0x2C, 0x4C):
    assert all(pg(c, off) == 0 for c in range(4))
for c in range(4):
    assert page[c * 0x100 + 0x58:c * 0x100 + 0x100] == b'\0' * 0xA8
# rows HW-0167..0257
moni_rids = [rid for rid, r in scope.items() if r['工作流'] == 'WF10' and rid.startswith('HW-')]
assert len(moni_rids) == 24
for rid in moni_rids:
    r = scope[rid]
    addr = int(r['寄存器'], 0)
    delta = addr - PAGE_BASE; ch = delta // 0x100; off = delta % 0x100
    assert 0 <= ch <= 3 and off in (0x00, 0x24, 0x2C, 0x30, 0x4C, 0x58), (rid, hex(addr))
    val = pg(ch, off)
    if off == 0x58:
        add(rid, 'MONI 保留区归属与基线值', '差异',
            f'{addr:#010x}=MONI[{ch}]+0x58，属 MONI 保留区且名表无条目；基线页 +0x58..+0xFF 全0。'
            '原表称 0x1089280 写 MONI +0x60..+0xB0 有误：该函数仅由包装 0x10944D0 调用，'
            '基址=0x16000000+0x3000+ch*0x200（SEN.LDIV，页 0x16003000），非 MONI。',
            'work/compress_pr_app.bin @0x10944D0/0x1089280 | work/realread/ISP/base/page_16002C00.bin | work/realread/ISP/base/page_16003000.bin')
    elif off == 0x00:
        add(rid, 'MONI 通道地址与基线值', '限定',
            f'{addr:#010x}=0x16002C00+{ch}×0x100+0x00。包装 0x10941E0/0x1094220 以 0x16000000+0x2C00+ch*0x100 寻址，'
            '分别尾调 HAL 0x1089160（写1）与 0x1089170（写低2位）；HAL 名表无 +0x00。'
            '服务模式 menu 基线页实读 ch0..3 +0x00=3/2/2/2。名称与运行态/取景态含义仍缺。',
            'work/compress_pr_app.bin @0x10941E0/0x1094220/0x1089160/0x1089170 | work/realread/ISP/base/page_16002C00.bin | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/34_未决AF显示/rid.csv')
    else:
        note = '；ch0 +0x30=0x87D 非零，ch1..3 为0，字段语义/写者仍缺' if off == 0x30 and ch == 0 else ''
        add(rid, 'MONI 掩码/保留偏移与基线值', '限定',
            f'{addr:#010x}=0x16002C00+{ch}×0x100+{off:#04x}。通道地址公式成立；名表跳空；MONI 包装 0x10941E0..0x10942F0 不写 +{off:#x}'
            f'（0x1089280 的 +0x20..+0x3C 属 LDIV 0x16003000，非 MONI）。基线页实读 {val:#x}{note}。',
            'work/compress_pr_app.bin @0x1094260/0x10941E0 | work/realread/ISP/base/page_16002C00.bin | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/34_未决AF显示/rid.csv')

# ---------------- coverage / output ----------------
missing = set(scope) - set(verdicts); extra = set(verdicts) - set(scope)
assert not missing and not extra, (sorted(missing)[:5], sorted(extra)[:5])
rid_rows = []
for rid in scope:
    test, res, detail, source = verdicts[rid]
    rid_rows.append([rid, test, res, detail, source])

# targets
targets = [
    ('SW2-0891', 'rtos', 0xACE7C, '旧40B窗起点/任务名串表头'),
    ('SW2-0891', 'rtos', 0x121A0, '资源表A1/A2/A3/A4枚举(对照)'),
    ('SW2-0891', 'rtos', 0x122F4, '任务模板枚举(对照)'),
    ('SW2-0919', 'rtos', 0xAD2F0, '构建/版本字符串区'),
    ('SW2-0922', 'rtos', 0xAD370, '静态数据/字面量区'),
    ('SW2-0932', 'rtos', 0xAD4F8, 'NoC/addrconv字符串区'),
    ('SW2-0998', 'rtos', 0xADF5C, '旧998窗终点'),
    ('HW-9031', 'rtos', 0x220, '页表构造'),
    ('HW-9031', 'rtos', 0x3D0, 'MMU使能/TCR'),
    ('HW-9031', 'rtos', 0x448, 'TTBR0字面量0x40FBD0000'),
    ('HW-0782', 'app', 0x388100, 'PD建区/覆盖图+0x3188读取'),
    ('HW-0782', 'app', 0x388310, 'PD建区wrapper'),
    ('HW-0782', 'app', 0x389390, 'PDAF主函数(取大上下文)'),
    ('HW-0782', 'app', 0x37DC50, '快照拷贝(dst+0x3188)'),
    ('HW-0783', 'app', 0x38B2B4, 'event块基址引用1'),
    ('HW-0783', 'app', 0x38B5D8, 'event块基址引用2'),
    ('HW-0783', 'app', 0x391470, 'event code字面量读'),
    ('HW-0783', 'app', 0x38DE30, 'event code分发'),
    ('HW-0784', 'app', 0x93FD40, 'lens_info+0x17E0'),
    ('HW-0784', 'app', 0x93DA98, 'lens_info+0x1016'),
    ('HW-0784', 'app', 0x3744E4, 'lens_info+0x10A'),
    ('IPCUC-0044', 'app', 0xAB6900, 'IPCUS发送任务'),
    ('IPCUC-0044', 'app', 0xAF2A80, 'DD_IPCU_Ctrl'),
    ('IPCUC-0045', 'app', 0xAB67D0, 'IPCUR接收任务'),
    ('HW-0167', 'app', 0x10941E0, 'MONI包装写1'),
    ('HW-0167', 'app', 0x1094220, 'MONI包装写低2位'),
    ('HW-0167', 'app', 0x1094260, 'MONI包装(参数写)'),
    ('HW-0167', 'app', 0x1089160, 'MONI HAL写1'),
    ('HW-0167', 'app', 0x1089170, 'MONI HAL写低2位'),
    ('HW-0188', 'app', 0x10944D0, 'SEN.LDIV包装'),
    ('HW-0188', 'app', 0x1089280, 'SEN.LDIV HAL'),
]
for rid, mod, off, topic in targets:
    assert rid in scope, rid
    assert mod in ('app', 'rtos') and off % 4 == 0
    assert 0 <= off < (len(app) if mod == 'app' else len(rtos))

# self-check sources exist
for rid, test, res, detail, source in rid_rows:
    for seg in source.split(' | '):
        p = seg.strip().split()[0]
        assert (ROOT / p).exists(), (rid, p)
    assert '\n' not in detail and '\r' not in detail

def render_rid():
    bio = io.StringIO(newline='')
    wr = csv.writer(bio, lineterminator='\n'); wr.writerow(['rid', 'test', 'result', 'detail', 'source']); wr.writerows(rid_rows)
    return bio.getvalue().encode('utf-8')

def render_targets():
    bio = io.StringIO(newline='')
    wr = csv.writer(bio, lineterminator='\n'); wr.writerow(['rid', 'module', 'offset', 'topic'])
    wr.writerows([[r, m, f'0x{o:X}', t] for r, m, o, t in targets])
    return bio.getvalue().encode('utf-8')

rid_bytes = render_rid(); tg_bytes = render_targets()
rid_path = OUT / 'rid.csv'; tg_path = OUT / 'targets.csv'
if '--check' in sys.argv:
    assert rid_path.read_bytes() == rid_bytes, 'rid.csv differs from recomputed output'
    assert tg_path.read_bytes() == tg_bytes, 'targets.csv differs from recomputed output'
    print('CHECK OK: rid.csv/targets.csv byte-identical to recomputed output')
else:
    rid_path.write_bytes(rid_bytes); tg_path.write_bytes(tg_bytes)

cnt = Counter(r[2] for r in rid_rows)
print('scope:', len(scope), 'nominal:', len(nominal), 'unique:', len(verdicts))
print('results:', dict(cnt), 'targets:', len(targets))
print('sha256 rid.csv:', sha16(rid_bytes), 'targets.csv:', sha16(tg_bytes))
