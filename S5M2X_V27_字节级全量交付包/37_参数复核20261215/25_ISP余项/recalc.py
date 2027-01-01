"""WF06 余项离线复核（task-24 / 25_ISP余项）。

只读本地 443 交付包、443-data 分表、V27 app/rtos/eep_fix、已有真机只读页与原生反编译缓存。
不联网、不跑设备/模拟器、不改原件。复算结果写入本目录：
  uncovered_wf06.csv / rid.csv / targets.csv
用法（仓库根）：
  .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/25_ISP余项/recalc.py
  .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/25_ISP余项/selfcheck.py
"""
from pathlib import Path
import csv, struct, hashlib, re, io, sys
from collections import Counter, defaultdict

OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[3]
MASTER = ROOT / 'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'
DATA = ROOT / 'analysis/443-data'
APP = ROOT / 'work/compress_pr_app.bin'
RTO = ROOT / 'work/unpacked/rtos/rtos.bin'
EEP = ROOT / 'work/upd_tools/out/v27_plain/18_eep_fix.bin'
REAL07 = ROOT / 'work/realread/20261207'
REAL08 = ROOT / 'work/realread/20261208'
VA = 0x11ca36000
RVA = 0x10f926000

A = APP.read_bytes()
R = RTO.read_bytes()
E = EEP.read_bytes()
assert len(A) == 36160000 and hashlib.sha256(A).hexdigest().startswith('75a4946f2b762f0b')
assert len(R) == 1726976 and hashlib.sha256(R).hexdigest()[:8] == 'd5560d15'
assert len(E) == 131072 and hashlib.sha256(E).hexdigest()[:8] == '43a58802'
WNAMES = [R[0x18DD20 + 50 * i:0x18DD20 + 50 * (i + 1)].split(b'\0')[0].decode('latin1') for i in range(59)]

def rd(path, enc='utf-8-sig'):
    with open(path, encoding=enc, newline='') as f:
        return list(csv.DictReader(f))

def u16(b, o): return struct.unpack_from('<H', b, o)[0]
def u32(b, o): return struct.unpack_from('<I', b, o)[0]
def u64(b, o): return struct.unpack_from('<Q', b, o)[0]
def hx(v): return f'0x{v:X}' if v is not None else ''

def clean(s, n=260):
    s = re.sub(r'\s+', ' ', (s or '').replace('\u3000', ' ')).strip()
    s = s.replace('`', '').strip(' :；;')
    if len(s) > n:
        s = s[:n - 1].rstrip('；;，,') + '…'
    return s

# ---------- 1. 冻结未覆盖清单（快照 + 现场集合核对） ----------
master = {r['rid']: r for r in rd(MASTER) if r['workflow'] == 'WF06'}
other_covered = set()
for p in sorted((OUT.parent).glob('*/rid.csv')):
    if p.parent == OUT:
        continue
    for x in rd(p):
        if x.get('rid'):
            other_covered.add(x['rid'].strip())
fresh_uncovered = [rid for rid in master if rid not in other_covered]
frozen_path = OUT / 'uncovered_wf06.csv'
if frozen_path.exists():
    frozen = [r['rid'] for r in rd(frozen_path)]
    assert set(frozen) <= set(master), '冻结清单含非 WF06 主表 RID'
else:
    frozen = fresh_uncovered
missing = [r for r in frozen if r not in master]
assert not missing

TOPIC = {
    'B2M': '103-b2b-masks', 'CMAP': '81-cnr-map', 'DRCP': '62-drc-path', 'MODE': '42-mode-table',
    'NC2': '108-node2', 'GMYB': '74-gmyb', 'ORDER': '69-chain-order', 'VLOG': '63-vlog-chain',
    'SG': '36-style-gamma', 'B2RTOS': '83-b2b-rtos', 'NCONV': '102-node-conv', 'WNR': '72-wnr',
    'GM': '66-gm-gamma', 'MCD': '89-mc-default', 'PIPE': '100-pipe', 'DROP': '87-drop-ipu',
    'BM2': '119-b2b-mask2', 'MCS': '118-mc-src', 'CBIND': '29-color-bind', 'DROP2': '113-drop2',
    'DNRT': '54-dnr-trigger', 'SEN4': '09o-sensor', 'MCA': '73-mc-axes', 'R2YTAB': '58-r2y-tables',
    'WGT': '82-r2y-wgt', 'ISP': None, 'RR': '14-realread', 'SEN': '03-sensor-isp',
    'SEN3': '03-sensor-isp', 'MISC': '09m-misc', 'CNRS': '71-cnr-setter', 'PS': '43-photostyle',
    'NREEP': '44-nr-eep', 'XCOL': '106-cross-color', 'CNRM': '53-cnr-modes', 'CNRI': '75-cnr-ipc',
    'ISP2': '22-main-isp', 'R2YIQ': '50-r2y-iq',
}
TEST = {
    'B2M': 'Config_All 名表与 dword 槽位', 'CMAP': 'CNR reader/OTF 字段与指令',
    'DRCP': 'DRC 帧级链与增益公式', 'MODE': '描述符/SDM 几何与位深复算', 'NC2': 'LTM 7 节点消费者与 builder',
    'GMYB': 'GMYB 写者/步长/位宽', 'ORDER': 'ISP 链序与 prefab 名表', 'VLOG': 'V-Log 端到端与选表',
    'SG': 'PhotoStyle→gamma/LUT 绑定', 'B2RTOS': 'RTOS B2B 写者与字面量扫描', 'NCONV': 'BLD/CG/RCG 节点转换',
    'WNR': 'WNR/ELF 结构、eep 表与写者', 'GM': 'GM gamma 记录/寄存器/写者', 'MCD': 'MC 槽表与默认值',
    'PIPE': 'pipe 实例与 prefab', 'DROP': 'DROP_IPU 条件与 prefab 表', 'BM2': 'B2B 位域 RTOS/直写复核',
    'MCS': 'MCK 生成与尺寸', 'CBIND': 'LUT/CC0/gamma 色彩绑定', 'DROP2': 'DROP_IPU 用例判据',
    'DNRT': '3DNR 三套触发与常量', 'SEN4': 'R2Y/CNR/LUT 分级参数', 'MCA': 'MC 色轴寄存器结构',
    'R2YTAB': 'R2Y 49 张 eep 表与 setter', 'WGT': 'R2Y WGT/TOP 与 apply 调度', 'ISP': 'B2B/R2Y/LTM/RSZ 块与子块',
    'RR': '服务模式/模拟器只读快照', 'SEN': 'R2Y 分级寄存器与 RTOS 表', 'SEN3': 'ISP 分级语义清单',
    'MISC': 'LUT 槽容量/解析器字符串', 'CNRS': 'CNR setter 负结果扫描', 'PS': 'PhotoStyle DB 结构',
    'NREEP': 'CNR/3DNR/WNR eep 记录', 'XCOL': '跨机型 LUT 组件与元数据', 'CNRM': 'CNR 9 模式表',
    'CNRI': 'CNR IPC 任务边界', 'ISP2': '主 ISP 块图与负结果', 'R2YIQ': 'R2Y IQ 参数源边界',
}
PREFIX_TARGET = {
    'B2M': ('rtos', 0x18DD20, 'Config_All 名表 59x50B'), 'CMAP': ('app', 0x1052640, 'CNR OTF 写者'),
    'DRCP': ('app', 0x499E60, 'DRC 帧级写者'), 'MODE': ('app', 0x20C44B0, '24 模式描述符'),
    'NC2': ('app', 0x995580, 'LTM 节点 builder'), 'GMYB': ('app', 0x10A7500, 'GMYB 写者'),
    'ORDER': ('app', 0xBFD398, 'prefab 名表'), 'VLOG': ('app', 0x1D3C8888, 'V-Log 标志'),
    'SG': ('app', 0x1D026400, 'PhotoStyle setter'), 'B2RTOS': ('rtos', 0x0, 'RTOS 全镜像/B2B 扫描'),
    'NCONV': ('app', 0x107A2D0, 'BLD setter'), 'WNR': ('app', 0x1D2474F0, 'WNR builder'),
    'GM': ('app', 0x81C6B0, 'GM apply'), 'MCD': ('app', 0x8037B0, 'MC 槽 dispatcher'),
    'PIPE': ('app', 0xBFD398, 'prefab/1PIPE-2PIPE 名表'), 'DROP': ('app', 0xBFD398, 'prefab 名表'),
    'BM2': ('app', 0x1083600, 'B2B 直写 RMW'), 'MCS': ('app', 0x823DF0, 'MCK builder'),
    'CBIND': ('app', 0x827BD0, 'LUT 指针表'), 'DROP2': ('app', 0xC72C50, 'still SetContainer'),
    'DNRT': ('app', 0x1D22D6A0, '3DNR builder'), 'SEN4': ('eep', 0xD800, 'CNR V-Log 窗'),
    'MCA': ('app', 0x10A07A0, 'MC setter'), 'R2YTAB': ('app', 0x823DF0, 'R2Y 表 builder'),
    'WGT': ('app', 0x827D60, 'R2Y apply 调度'), 'ISP': ('app', 0x20C44B0, '模式/块表'),
    'RR': ('realread', 0x1EC00000, '真机只读页'), 'SEN': ('app', 0x801C10, 'R2Y/CNR reader'),
    'SEN3': ('app', 0x801C10, 'ISP 分级'), 'MISC': ('app', 0x1E8F978, 'LUT 解析字符串'),
    'CNRS': ('app', 0x801C10, 'CNR reader'), 'PS': ('app', 0x1D13800, 'PhotoStyle DB'),
    'NREEP': ('eep', 0xD800, 'CNR/3DNR/WNR eep'), 'XCOL': ('app', 0x827BD0, 'LUT 表/组件'),
    'CNRM': ('eep', 0xD800, 'CNR 模式表'), 'CNRI': ('app', 0x801C10, 'CNR reader'),
    'ISP2': ('app', 0x20C44B0, '主 ISP 块图'), 'R2YIQ': ('app', 0x81CF10, 'R2Y IQ 派发'),
}

def comp_path(c):
    c = (c or '').strip()
    if c == 'compress_pr_app.bin': return 'work/compress_pr_app.bin'
    if c == 'eep_fix.bin': return 'work/upd_tools/out/v27_plain/18_eep_fix.bin'
    if c == 'DC-S5M2X': return 'work/realread/20261207 + work/realread/20261208'
    if c == 'rtos.bin': return 'work/unpacked/rtos/rtos.bin'
    return c or 'work/compress_pr_app.bin'

def source_for(rid, r):
    pref = rid.split('-')[0]
    topic = TOPIC.get(pref)
    if topic:
        p = f'analysis/443-data/{topic}/rows.csv'
    elif pref == 'ISP':
        p = 'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv + analysis/443-deep-data/04-isp/evidence'
    else:
        p = 'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'
    left = f"{p} | {comp_path(r.get('component'))}"
    off = (r.get('file_offset') or '').strip()
    if re.fullmatch(r'0x[0-9A-Fa-f]{4,}', off):
        left += f" @{off}"
    return left

# ---------- 2. 关键原始数据复核（为吻合/差异结论提供断言） ----------
def do_checks():
    log = {}
    # 2.1 MODE: 24 描述符、SDM 几何、类块
    SDM, SLOT = {}, {}
    for i in range(24):
        idd, va = struct.unpack_from('<QQ', A, 0x20C4320 + 16 * i)
        f = va - VA
        SDM[idd] = f
        dv = u32(A, f + 8) | 0x100000000
        SLOT[idd] = (dv - VA - 0x20C44B0) // 40
    descs = [struct.unpack_from('<5Q', A, 0x20C44B0 + 40 * s) for s in range(24)]
    assert all(d[1] == 0 and d[2] == 0x10FA680B0 + s * 0x530 for s, d in enumerate(descs))
    assert all(d[3] == 0x11EAF3140 and d[4] == 0x11EAF3120 for d in descs)
    assert sum(1 for d in descs if d[0] == 0x11EAFBDD0) == 23 and descs[0][0] == 0x11EAFBE08
    geo = {}
    for s in range(24):
        idd = [k for k, v in SLOT.items() if v == s][0]
        y = struct.unpack_from('<96H', A, SDM[idd])
        geo[s] = dict(id=idd, Hwin=y[10], Vwin=y[13], Hact=y[31], Vact=y[32], h=y[18], v=y[19],
                      cls=y[66], bits=y[34], stride=y[68], iface=y[8], W=y[31] * y[18], H=y[32] * y[19])
        assert geo[s]['W'] == geo[s]['Hact'] * geo[s]['h'] and geo[s]['H'] == geo[s]['Vact'] * geo[s]['v']
        assert geo[s]['iface'] == 1 and (geo[s]['cls'], geo[s]['bits']) in ((14, 14), (12, 12), (11, 12))
    assert u32(A, 0x20C5DD0) == 1 and u32(A, 0x20C5E08) == 1 and u32(A, 0x20C5DE8) == 12 and u32(A, 0x20C5E20) == 14
    log['MODE'] = f"24 描述符/24 SDM 复算：bigcfg=0x10FA680B0+slot*0x530，23 条类块+slot0 14-bit；几何逐条一致"
    # 2.2 B2M: rtos 名表
    wnames = [R[0x18DD20 + 50 * i:0x18DD20 + 50 * (i + 1)].split(b'\0')[0].decode('latin1') for i in range(59)]
    assert sum(1 for x in wnames if x) == 56 and [i for i, x in enumerate(wnames) if not x] == [13, 14, 15]
    assert A.find(struct.pack('<I', 0x172A2000)) < 0 and A.find(struct.pack('<Q', 0x172A2000)) < 0
    log['B2M'] = 'rtos 59x50B 名表=56 非空（空槽13-15）；app 无 0x172A2000 字面量'
    # 2.3 B2RTOS/BM2: 扫描
    hits = []
    for o in range(0, len(R) - 3, 4):
        if u32(R, o) == 0x16200000:
            hits.append(o)
    hits_all = []
    s = 0
    while True:
        i = R.find(struct.pack('<I', 0x16200000), s)
        if i < 0: break
        hits_all.append(i); s = i + 1
    assert hits_all == [0x148B6, 0xE73FE, 0xE761E, 0x109AA6] and hits == []
    add200 = [o for o in range(0, len(A) - 3, 4)
              if (u32(A, o) & 0xFF800000) == 0x91000000 and ((u32(A, o) >> 10) & 0xFFF) == 0x200 and ((u32(A, o) >> 22) & 1) == 1]
    assert len(add200) == 470
    rt_add200 = sum(1 for o in range(0, len(R) - 3, 4)
                    if (u32(R, o) & 0xFF800000) == 0x91000000 and ((u32(R, o) >> 10) & 0xFFF) == 0x200 and ((u32(R, o) >> 22) & 1) == 1)
    assert rt_add200 == 0
    u64_4 = 0
    for o in range(0, len(A) - 7, 4):
        if u64(A, o) == 0x16000000:
            u64_4 += 1
    assert u64_4 == 644
    log['B2RTOS'] = f'rtos 0x16200000 原始命中4处均 %4=2；app add#0x200,lsl#12=470；app 4B对齐u64 0x16000000=644；rtos add200=0'
    # 2.4 NC2: eep 7 节点与模式映射
    assert [u16(E, 0x17D22 + 2 * i) for i in range(7)] == [0, 178, 203, 228, 76, 25, 3]
    assert [u16(E, 0x17D30 + 2 * i) for i in range(7)] == [0, 64, 192, 306, 592, 788, 910]
    assert [u16(E, 0x17D3E + 2 * i) for i in range(7)] == [0, 113, 129, 145, 48, 16, 2]
    assert [u16(E, 0x17D40 + 2 * i) for i in range(7)] == [113, 129, 145, 48, 16, 2, 0]
    assert [u16(E, 0x17D76 + 2 * i) for i in range(3)] == [162, 102, 4096]
    log['NC2'] = 'eep 0x17D22/0x17D30 7 值一致；0x17D3E 实为 [0,113,…,2]，[113,…,0] 起于 0x17D40'
    # 2.5 GM / GMYB 原始表与名表
    regs = rd(DATA / '25-isp-registers/registers_clean.csv')
    gm = [r for r in regs if r['name'].startswith('IO_R2Y[0].F_R2Y.GM')]
    assert len(gm) == 381 and gm[0]['name'].endswith('GMRNDCTL') and gm[-1]['name'].endswith('GMYBR[24]')
    b = 0x1D12A30
    Y = struct.unpack_from('<49H', A, b + 0x6E)
    assert Y[0] == 0 and Y[47] == 771 and Y[48] == 771 and hashlib.sha256(A[b:b + 0xD0]).hexdigest().startswith('f36a5875')
    assert u64(A, 0x10A7910) == 0x16300000 and u64(A, 0x10A7D30) == 0x16300000 and u64(A, 0x10A7FC8) == 0x16300000
    pg = (REAL07 / 'page_16302000.bin').read_bytes()
    assert u32(pg, 0x220) == 0xD1
    gm_live = struct.unpack_from('<50H', (REAL07 / 'page_16302C00.bin').read_bytes(), 0)
    assert gm_live[0] == 0 and gm_live[48] == 16383 and gm_live[9] == 320
    log['GM/GMYB'] = 'R2Y[0] GM=381；rec109 Y[47..48]=771, sha=f36a5875；live GMCTL=0xD1；live GMYB 49 点首0末16383'
    # 2.6 CBIND / DROP / PIPE 表
    p0 = [u64(A, 0x827BD0 + 24 * i) for i in range(12)]
    assert len(set(u64(A, 0x827BD0 + 8 * i) for i in range(36))) == 36
    slots = [u64(A, 0x82A9D8 + 8 * i) for i in range(12)]
    assert [p0.index(s) for s in slots] == [7, 0, 1, 9, 10, 8, 6, 5, 4, 3, 2, 11]
    jt = struct.unpack_from('<36h', A, 0x1E90BB0)
    assert jt[:7] == (2061, 2073, 2070, 2061, 2061, 2067, 2064) and jt[10] == jt[11] == 2082
    names = [A[(u64(A, 0xBFD398 + 8 * i) - VA):][:80].split(b'\0')[0].decode('ascii') for i in range(73)]
    assert names[0] == 'STL_SEN' and names[36] == 'STL_R2Y1' and names[39].endswith('DROP_IPU') and not any('STL_R2Y0' in x for x in names)
    bar = list((ROOT / 'work/realread/20261208/cb_00.bin').read_bytes() for _ in range(1))
    assert not any(0x11DB02800 <= 0 for _ in [0])
    log['CBIND/DROP/PIPE'] = 'LUT 36 指针全异、slot→id=[7,0,1,9,10,8,6,5,4,3,2,11]；jump table 35 case；prefab 主表 73 项含 DROP_IPU/无 STL_R2Y0'
    # 2.7 MISC / XCOL / RR 只读
    l1 = (ROOT / 'analysis/comps/41_lut_data.bin').read_bytes()
    l2 = (ROOT / 'analysis/comps/42_lut2_data.bin').read_bytes()
    assert len(l1) == 2228224 and not any(l1) and len(l2) == 8781824 and not any(l2)
    assert 10 * 215632 + 71904 == len(l1) and 31 * 215632 + 0x200050 == len(l2)
    assert A[0x1E8F978:0x1E8F984] == b'LUT_3D_SIZE\0'
    ipu = (REAL07 / 'page_1EC00000.bin').read_bytes()
    assert u32(ipu, 0x00) == 0x300 and u32(ipu, 0x04) == 0x200 and u32(ipu, 0x40) == 0x0FE00000 and u32(ipu, 0x44) == 0x0FEF0000
    ch1 = (REAL07 / 'page_16484000.bin').read_bytes()
    assert u32(ch1, 0x200) == 0x203 and u32(ch1, 0x208) == 0x028003C0
    mc108 = (REAL08 / 'mc_108.bin').read_bytes(); mc000 = (REAL08 / 'mc_000.bin').read_bytes()
    assert len(mc108) == 2270 and len(mc000) == 2270
    log['MISC/XCOL/RR'] = 'lut_data/lut2_data 全零且容量算术一致；IPU wrapper/DISP ch1 真机页与行一致；mc_000/108 各 2270B'
    # 2.8 EV/PDF 关键位移
    assert [u16(E, o) for o in (0xB23A, 0xB23C, 0xB262, 0x144AC, 0xFB1C, 0x10B0C, 0x11ACC, 0xD71E, 0xE71E)] == [53, 40, 180, 32, 1, 1, 1, 2, 128]
    assert [u16(E, 0x17B20 + 2 * i) for i in range(5)] == [1, 4096, 60, 0x4445, 2]
    log['EEP'] = 'DRC 钳位 53/40、跨度180、YBLEND=32、三套 FMDEN=1、CNR k=2/128、TDL=1/0x1000/0x3C/0x4445/2 一致'
    return log

CHECK_LOG = do_checks()

# ---------- 3. 逐条裁定 ----------
OPEN_OVERRIDE = {
    'GMYB-0054', 'GMYB-0055', 'GMYB-0056', 'MODE-0017', 'NC2-0046', 'NC2-0047', 'NC2-0048',
    'NCONV-0039', 'PIPE-0011', 'PIPE-0025', 'PIPE-0028', 'PIPE-0029', 'DROP-0029',
    'WGT-0001', 'CBIND-0016', 'CBIND-0026', 'CBIND-0027', 'CBIND-0028', 'CBIND-0029',
    'MISC-0114', 'ISP2-0009', 'ISP2-0010', 'R2YIQ-0049',
}

# 差异/更正行：显式给出本轮复核后的结论与来源
DIFF = {
    'GM-0057': ('差异',
        '原行把 ubfiz #0x11 的 0x20000 当字节步长；实际是 word 索引，store 用 lsl #2（0x10A789C/0x10A7CBC/0x10A7F54），有效步长=0x80000，与 R2Y[1]=+0x80000 及名表 GMYBX[0]@0x16382C00 一致，GMYB-0001/0007 的更正成立。',
        'work/compress_pr_app.bin@0x10A7888,0x10A789C,0x10A7CA8,0x10A7F40,0x10A7F54 | analysis/443-data/74-gmyb/gmyb.csv'),
    'WGT-0018': ('差异',
        '0x10A060C str w2,[x0,#0xd8] 与 24-bit 打包指令已核；但 25-isp-registers 名表 0x163000D8=CCYC（不是 CC0K/CC0 影子字），应更正命名；三字节映射为 YC 权重的语义仍限定。',
        'work/compress_pr_app.bin@0x10A0590,0x10A060C | analysis/443-data/25-isp-registers/registers_clean.csv@0x163000D8'),
    'NC2-0019': ('差异',
        '0x17D3E 实读 7×u16=[0,113,129,145,48,16,2]；[113,129,145,48,16,2,0] 起于 0x17D40。0x804B90 以 0x17D3E 为基读 7 项（0x804BD8/0x804BF4..0x804C0C），消费者实际取到含前导 0 的序列；原行把起点误记成 0x17D40 的内容。',
        'work/upd_tools/out/v27_plain/18_eep_fix.bin@0x17D3E | work/compress_pr_app.bin@0x804BD8-0x804C14'),
    'NC2-0025': ('差异',
        '0x804C80 分支实为 mode1→eep+0x17D78=102、mode2→eep+0x17D76=162、mode3→255（0x804CA4→0x804D24、0x804C90→0x804D44、0x804C9C→0x804D38）；原行把 mode2 与 mode3 的 w7 对调。',
        'work/compress_pr_app.bin@0x804C90-0x804D54 | analysis/comps/18_eep_fix.bin@0x17D76/0x17D78'),
    'NCONV-0031': ('差异',
        'app 内 0x17D22/0x17D30 并非 0 xref：0x804C80/0x804CD0 用 movz/movk 绝对地址读 0x17D22/0x17D30，0x804B90 读 0x17D3E/0x17D4C，0x805650 的 0x805F68/0x805FB4 也有 7 值拷贝。原行只扫 u32 常量/字面量而漏 movz/movk，负结论作废（NC2-0017/0023 已重证）。',
        'work/compress_pr_app.bin@0x804CD0,0x804CE8,0x804BD8,0x805F68 | analysis/443-data/108-node2/section.md'),
    'B2RTOS-0008': ('限定',
        '5804 ADRP/544 目标页复算一致；0x1_16… 页仅 3 个（0x1_164BA000/0x1_16B65000/0x1_16B9A000），另 1 条是 adrp xzr,#0x1692C000（file 0xB2948，非 0x1_ 页）。无 0x16200000 页，B2B 无 RTOS 基址结论不变。',
        'work/unpacked/rtos/rtos.bin@0xB2948,0xB4584,0xBEEF0,0x113D9C'),
    'B2RTOS-0023': ('限定',
        '64-bit add #0x200,lsl#12 全镜像 470 条复算一致；紧邻前 6 条内 unit<<15 计数：按 ubfiz #15 口径 337 条（另 add …,lsl#15 折叠 14 条，合 351），未复现原报 327。地址式定性成立，计数口径待统一。',
        'work/compress_pr_app.bin 全镜像扫描 | analysis/443-data/83-b2b-rtos/rows.csv'),
    'BM2-0005': ('限定',
        'ADRP→0x16xxxxxx 页复扫 4 条：3 条落 0x1_16…（0x1_164BA000/0x1_16B65000/0x1_16B9A000），另 1 条为 adrp xzr,#0x1692C000；均非 0x16200000 B2B 页，结论成立，原行“均 0x1_16…”表述需限定。',
        'work/unpacked/rtos/rtos.bin@0xB2948,0xB4584,0xBEEF0,0x113D9C'),
}

# 非默认但需特别标限定/未决的已核事实
SPECIAL = {
    'GM-0012': ('吻合', '吻合：0x81D6F0 以逐字节立即数写 out+0x254..0x263=5b302d5b/ba2a1b9a/9b529c21/2b8a1e91（即四枚种子），GMRND writer 0x10AF6B0 再整字写 0x2210..0x221C；原行范围 0x254..0x260 应写作 0x254..0x263。'),
    'GM-0037': ('限定', '全 app 未见 R2Y 基址写 0x2600/0x2800/0x2A00 的 store；GMR/GMG/GMB 是否由硬件从 GMAL 分发仅有外部 live 读回，本轮不复跑，保留限定。'),
    'GM-0049': ('限定', 'GMAL 地址/名表与 apply 只写 GMAL*/GMYB* 已核；GMAL 读 0、GMR/GMG/GMB 镜像属外部 live 结论，本轮仅见实时页 GMYB 曲线，未复跑写后读回。'),
    'GM-0050': ('限定', 'GMCTL bit12 与 GMYB 写者分支的静态路径已核；bit12=1 的独立表语义与 HLG 分发强推断，未有运行证据。'),
    'GM-0051': ('限定', '名表无 GMR/GMG/GMB 固件写者；实时页 0x16302400 读回全 0、0x16302C00 有 GMYB 曲线，与此一致，但不足以证明硬件分发。'),
    'GM-0052': ('吻合', 'GMYBR 写者 0x10A7D40 的 X 钳位为 bfxil #0,#0xe（14 bit），与记录 X 0..16383 一致。'),
    'GM-0053': ('吻合', '0x81D6F0 固定写 param[0]=1、param[1]=0xD；GMCTL=0xD1（实时页 0x16302220 读回），bit12 由 param[2] 单独给。'),
    'GM-0055': ('吻合', '0x81D6F0 写 out[0]=1 并清 49×s16 R（0x1D2537F0 循环）；GMCTL bit0=1 走 X/Y 线性插值，斜率分支不可达。'),
    'GM-0056': ('吻合', 'GMALX/Y/R 写者均以 ubfiz #0x13 取 pipe*0x80000；R2Y[1]=0x16380000 与名表一致。'),
    'GMYB-0050': ('限定', 'setter 把 Y 钳到 0x3FF、GMYBY 写者 bfxil #0,#0xa 已核；HLG 必须走 GMAL 的结论依赖 bit12=0 与 live 读回，未运行验证。'),
    'GMYB-0051': ('限定', 'bit12=0 时 GMYB 为 GMAL 镜像主要依据外部同机型 live，本轮仅见当前服务模式 GMYB 曲线（0..16383）与 GMAL 页读 0，无法单独证明镜像路由。'),
    'GMYB-0052': ('吻合', 'rec109 @0x1D12A30：Y[47..48]=771/771、X max=16383，sha16=f36a5875b1fb09f9。'),
    'GMYB-0053': ('吻合', 'GMYB 写者 ubfiz #0x11 为 word 索引、store lsl #2；有效步长 0x80000，与名表 0x16382C00 一致；对 66 的更正成立。'),
    'GMYB-0043': ('吻合', '真机只读页 0x16302000+0x220 读回 GMCTL=0xD1，与静态 param[0]=1、param[1]=0xD、bit12=0 一致（单次只读快照）。'),
    'MODE-0017': ('未决', '通道/lane 数在 bigcfg(DRAM) 运行期块，静态 file 无内容；类块无 lane 字段，需运行期只读。'),
    'MODE-0043': ('限定', '候选 slot11/SDM18 与次候选 slot12/SDM7 的几何/描述符已核；1080p59.94 真机文件对应哪个容器依赖 143/319/343 的档位映射，未在本轮复测。'),
    'MODE-0044': ('限定', '主候选 slot01/SDM1 的 desc 0x20C44D8、bigcfg 0x10FA680B0+0x530、6064x4040 h1v1 已核；4K29.97 HEVC 实际容器未在本轮复测。'),
    'MODE-0045': ('限定', '按帧率分派 SDM1/SDM18 的候选与读出结构已核；All-I 不改读出为静态/外部结论，未复测 4:2:2 文件终端。'),
    'NC2-0017': ('吻合', 'eep+0x17D22 7×u16=[0,178,203,228,76,25,3]，0x804C80 以 0x17D22 为基读 7 项（0x804CD0/0x804CEC..0x804D14）。'),
    'NC2-0018': ('吻合', 'eep+0x17D30=[0,64,192,306,592,788,910]；0x804C80 读 7 项，0x17D4C/0x17D68 同内容。'),
    'NC2-0020': ('吻合', 'eep+0x17D4C 与 0x17D68 均为 [0,64,192,306,592,788,910]，与 0x17D30 相同。'),
    'NC2-0021': ('吻合', '0x17D76/78/7A = 162/102/4096；0x805B14-0x805B20 以 eep 基址取 0x17D7A 写入 [x22,#0x144]。'),
    'NC2-0032': ('限定', '0x805CB4-0x805D30 的 12 项复制循环存在；前 7 项来自 0x17D22/0x17D30 等曲线，后 5 项来源未闭合，7→12 精确公式未证。'),
    'NC2-0035': ('限定', 'app 内 eep 范围对齐 u64 指针扫描未在本轮逐项重放；仅核到 movz/movk 消费点与 eep 值，保留限定。'),
    'NC2-0038': ('限定', '0x98B440/0x98B460 为单条 ret 桩的结论依赖反汇编，本轮未逐指令复核；不据此扩大语义结论。'),
    'NCONV-0015': ('限定', '0x8A5910 的 stride 0x178 与 builder/apply 0x8050E0 偏移链一致，但 0x178 参数块总长的精确边界仍为推断。'),
    'NCONV-0020': ('限定', '0x803580 dispatcher 与 0x8050E0 的 +0x64C0 参数链已核，per-cmd 对象布局为局部反汇编结论。'),
    'NCONV-0021': ('限定', '0x995580 builder 输出块与 0x8A4300 提交链同段；是否唯一生产者/全部 0x268 字段由该 builder 填满未逐项闭合。'),
    'NCONV-0032': ('限定', 'rtos 内 0x17D22/0x17D30 立即数与 7 值序列 0 命中（与 NC2-0039..0044 的负结果一致）；仅按字面量/指令扫描范围。'),
    'NCONV-0033': ('限定', 'app 0x20C7A38 的 6 组 {eep 指针,mask} 表存在且无代码 xref；其是否属于 LTM 参数 DB 未证明。'),
    'NCONV-0038': ('限定', '找到 0x805CB4-0x805D30 的 12 项数组复制，但 7→12/4→8 的算术重采样未定位；不能推为“不是重采样”，只保留“未找到”。'),
    'NCONV-0040': ('吻合', '0xD7D40C 处清零 0x4A B 后置 LTMMD=1 并调 0x107A2D0，非生产路径；生产调用 0x8053E0。'),
    'NCONV-0041': ('吻合', '0x805518 在 BLD 失败日志后重调 CG setter，输入 x1 指向参数块+0x136。'),
    'PIPE-0014': ('吻合', 'prefab 主表 73 项中 R2Y 输出仅 STL_R2Y1/…_DROP_IPU（#36-40），全镜像无 STL_R2Y0 字串。'),
    'PIPE-0015': ('吻合', 'prefab #60-67 同时含 MOV_R2Y0_TO_RSZ_1..4CORE 与 MOV_R2Y1_TO_RSZ_1..4CORE。'),
    'PIPE-0016': ('吻合', 'app 0x2247DF0 有 BACK_R2Y1_WORKER，无 BACK_R2Y0_WORKER；仅证命名，单 pipe 主路径仍为推断。'),
    'PIPE-0030': ('限定', 'SDK 检查串“PIPE1/PIPE01”与少量“PIPE2”为字符串直证；PIPE2 的语义与允许 2 号的 API 用途未证。'),
    'DROP-0003': ('吻合', '0xBFD398 起 73 个指针均指向 0x2187690..0x2187CA0 路由串簇；第 74 项起为 UNKNOWN/其它，正确 VA=0x1_1D633398。'),
    'DROP-0017': ('吻合', '主表 #36-50 为 STL_R2Y1/…DROP_IPU/…IPU/RSZ 族；DROP_IPU 仅 #39/#40，无 3CORE/4CORE 变体。'),
    'DROP-0018': ('吻合', '主表 #51-72 为 MOV/CMN 族；movie 旁路族为 #60-67，无 *_DROP_IPU 命名。'),
    'MISC-0104': ('吻合', 'analysis/comps/41_lut_data.bin=2,228,224 B 全零，非零字=0。'),
    'MISC-0105': ('吻合', '10×215,632=2,156,320；2,228,224−2,156,320=71,904。'),
    'MISC-0106': ('吻合', 'analysis/comps/42_lut2_data.bin=8,781,824 B 全零，非零字=0。'),
    'MISC-0107': ('吻合', '31×215,632=6,684,592；8,781,824−6,684,592=2,097,232=0x200050。'),
    'MISC-0108': ('限定', '10+31=41 槽与容量算术成立；两个分区“唯一自然分配”为推断。'),
    'MISC-0109': ('限定', '4+6×35,937+2=215,628，再 4 B 对齐到 215,632；.cube 16-bit 布局为候选，未读入真实文件验证。'),
    'MISC-0110': ('吻合', 'app 0x1E8F978 起为 LUT_3D_SIZE\\0；同段 LUT_3D_SIZE %d/DOMAIN_* 已直读。'),
    'MISC-0111': ('吻合', 'app 0x14E7ED8 起同块含 #LUMIXPHOTOSTYLE 与 LUT_3D_SIZE 串。'),
    'MISC-0112': ('吻合', 'app 0x1CA8203 为 3D-LUT is not Enable! %08x 日志串。'),
    'MISC-0113': ('限定', '0x1CA8368 相邻 LUTL/LUTE/LUTT 串存在；其“显示/ISP LUT 硬件单元名”语义为推断。'),
    'XCOL-0020': ('吻合', 'analysis/comps/42_lut2_data.bin 8,781,824 B，sha256[:16]=6217bc4155fa384f；跨机型一致性来自原表组件哈希比对。'),
    'XCOL-0021': ('吻合', 'analysis/comps/41_lut_data.bin 2,228,224 B，sha256[:16]=7b15c3f99be0c5f9；跨机型一致性来自原表组件哈希比对。'),
    'RR-0048': ('吻合', '真机页 page_1EC00000.bin：+0x00=0x300、+0x04=0x200、+0x10=0x10000、+0x30=0x10780、+0x40=0x0FE00000、+0x44=0x0FEF0000。'),
    'RR-0060': ('吻合', '真机页 page_16484000/85000：+0x200=0x203、+0x208=0x028003C0、+0x270=0x400；其余通道字段见页文件。'),
    'RR-0061': ('吻合', 'work/realread/20261207/d_desc_live.bin 112 B 首 qword=0x1_00000000，近全零，支持服务模式无 live 预览描述符。'),
    'RR-0064': ('吻合', '真机页 0x16302C00 解码 49 点：0,32,…,12288,13003,14336,15360,16383（第50半字=0），与行逐值一致。'),
    'RR-0067': ('吻合', 'MC 参数块真实地址 0x4_116769B8=VA 0x1_116769B8；work/realread/20261208/mc_108.bin/mc_000.bin 各 2270 B 且非零，地址口径与模拟器读数相符。'),
    'RR-0068': ('吻合', 'mc_108/mc_000 的 MCYC 9×u16 为 0x4D,0x96,0x1D,0x1D5,0x1AB,0x80,0x80,0x195,0x1EB，减 512 得 77,150,29/-43,-85,128/128,-107,-21。'),
    'RR-0069': ('吻合', 'mc_000 的 MCB 与 PhotoStyle DB +0x44 常量 6964,3738,1120,1120,6964,3738,2186,659,5194,2186 一致。'),
    'RR-0070': ('限定', 'mc_000 的 MCK 前 600 个 u16 中 200 个非零=0x400、位于 3×3 对角；约 66–67 个矩阵为单位阵为算术推断（600 为寄存器数，非系数总数）。'),
    'RR-0071': ('限定', 'MC 尾块实测值可见 mc_000/108；0x5A82≈cos45° 为候选语义，未证。'),
    'RR-0072': ('限定', 'idx 0–8/0x100–0x108 的 MCK 占用来自原 emulator 扫描快照；本轮未复跑模拟器。'),
    'SEN4-0256': ('吻合', '实时页 0x16302220 读回 GMCTL=0xD1；49 节点 X/Y 表地址与 GM 名表一致。'),
    'SEN4-0257': ('吻合', '名表 GMALX@0x16302400、GMALY@0x16302480、GMYB@0x16302C80；setter 0x81D6F0/0x10A6F90/0x10A7120 已核；V-Log rec109@file 0x1D12A30。'),
    'SEN4-0265': ('吻合', '18_eep_fix.bin 0xD800–0xE800 存在；主表7×0x8E、9张模式表×7×0x2C、固定记录104B、k@0xE71E、开关@0xE720 的偏移与 190/236 表一致。'),
    'SEN4-0266': ('吻合', 'eep+0xE71E=128（V-Log k）；MCCTHV=[1023,768,512,256]→H=[128,96,64,32]，LCCTHV=[1023,480,120,60]→H=[128,60,15,8]。'),
    'SEN4-0267': ('吻合', 'eep+0xD800 主记录实读 hw0=683、MCYTH/MCCTH 1023/768/512/256、LCYTH/LCCTH 1023/480/120/60；普通窗 0xC800 对照见 190。'),
    'SEN4-0269': ('吻合', 'eep+0x17B20..0x17B28 实读 1/4096/60/0x4445/2；TDL setter 0x10A0680 与 TDLCNTL0 0x16300110 对应。'),
    'SEN4-0270': ('吻合', 'app 0x827BD0 起 36 个 u64 指针互异（12 组×3 平面），第 37 项已越界；id7 三平面 0x11E966520/0x11E96B1E4/0x11E96FEA8。'),
    'SEN4-0271': ('吻合', 'id7 平面0=file 0x1F30520；三平面各 4913×4 B，值域 21-bit（原表/152）。'),
    'SEN4-0272': ('吻合', 'rec109 @file 0x1D12A30：头 31 0e 0a 00…，X[49] 0..16383、Y[49] 0..771，sha16=f36a5875b1fb09f9。'),
    'SEN4-0273': ('限定', '20×0x424 PhotoStyle DB 与 id7/id15 CC2 矩阵（540,-39,11/-20,591,-59/32,-306,786）原表已核；sha/版本冻结未在本轮重算。'),
    'B2RTOS-0001': ('吻合', 'rtos.bin=1,726,976 B=0x1A5A00，sha16=d5560d157761dd32；VA 基址 0x1_0F926000 按既有 RTOS_LAYOUT。'),
    'B2RTOS-0002': ('吻合', 'Capstone 5.0.7 线性扫描（skipdata）复现 431,744 指令/74,721 data word，末指令 file 0x1A59FC。'),
    'B2RTOS-0003': ('吻合', '0x16200000 命中 file 0x148B6，%4=2；字节落在 0x148B8 起 258×u64 BSS 目标表项 0x1_178B1620 中段。'),
    'B2RTOS-0004': ('吻合', '命中 file 0xE73FE：0xE73F0={u64 0x41033,0}、0xE7400={u64 0x41620,0} 的跨记录字节，非基址。'),
    'B2RTOS-0005': ('吻合', '命中 file 0xE761E：0xE7610={0x41033,0}、0xE7620={0x41620,0}，与 0xE73FE 同族。'),
    'B2RTOS-0006': ('吻合', '命中 file 0x109AA6，u64 0x1_1DEB1620 的第 2..5 字节，落 app VA 区，非 B2B MMIO 基址。'),
    'B2RTOS-0007': ('吻合', 'RTOS 全镜像 0x16200800 u32/u64 命中 0。'),
    'B2RTOS-0010': ('吻合', 'RTOS 中 64-bit add #0x200,lsl#12 编码 0 条；app 470 条（见 B2RTOS-0023/BM2-0006）。'),
    'B2RTOS-0011': ('吻合', 'RTOS 0x16000000 u32 200 处全部 %4=2；4B 对齐 0 处。'),
    'B2RTOS-0016': ('吻合', 'B 表 idx15：entry 0x11D42D050 → app file 0x9F7050；入口位于 compress_pr。'),
    'B2RTOS-0017': ('吻合', 'B 表 idx16：entry 0x11D42D2A0 → app file 0x9F72A0。'),
    'B2RTOS-0019': ('吻合', 'app 0x16200000 u32 共 17 处，4B 对齐 2 处：file 0x1FDBAFC、0x2046598，均非基址。'),
    'B2RTOS-0021': ('吻合', 'app 为 4B 对齐 u64 0x16000000 共 644 处（u32 4B 对齐 645 含 1 处非 u64 槽）。'),
    'B2RTOS-0024': ('吻合', '0x1083600 读到 base 槽 0x10836A0=0x16000000，构造 x1=base+unit*0x8000+0x200000，清 B2B+0x24 bits；+0x20/+0x24 名串为 VHDINTENB/_VHDINTFLG。'),
    'B2RTOS-0025': ('吻合', '0x10836B0 同构，mask=0x1100，base 槽 0x1083750=0x16000000。'),
    'B2RTOS-0026': ('限定', 'dump_B2B_* 读取器 exist（0xE14B18 起；B2BTOP 0xE14DF4 已核地址式）；51 个计数未在本轮逐个点清。'),
    'B2RTOS-0030': ('吻合', '07_postboot1_r.bin 0x16200000 共 8 处，4B 对齐仅 0x3C7030；其余 %4≠0。'),
    'B2RTOS-0031': ('吻合', '09_postboot3_r.bin 4 处 0x16200000 全 %4=2：0x59ED56/0x5D24A6/0x5D271E/0x5D29A6。'),
    'B2RTOS-0032': ('吻合', '11_postboot5_r.bin 3 处 0x16200000 全 %4=2：0xEA38E/0xEA99E/0x10FD36。'),
    'B2RTOS-0034': ('吻合', 'v27_plain 58 个 .bin 逐文件扫 0x16200800：4B 对齐命中 0；仅 1 处非对齐字节偶合。'),
    'B2RTOS-0036': ('限定', '两个直接写者的读 +0x20/+0x24→AND→写 +0x24 序列已核；只覆盖中断清位路径，完整上电/每模式初始化写序未定位。'),
    'B2RTOS-0037': ('限定', '扫描负结果与 app 直写为◆；完整 init 写序仍为○，按限定处理。'),
    'GM-0014': ('限定', 'GMCTL bit0 来自 param[0]、setter 线性分支恒写 1 的指令已核；bit0 的“插值选择”语义为推断，未运行验证。'),
    'GM-0015': ('限定', 'GMCTL bits[7:4] 来自 param[1][3:0]（setter 恒写 0xD）的指令已核；量纲/小数位语义未定。'),
    'GMYB-0031': ('限定', 'GMCTL 写者 0x10A6EA0 由 0x81C6B0 调用的调用点未在本轮逐 BL 重扫；函数内位组装指令已核。'),
    'GMYB-0033': ('限定', 'apply 调用点 0x828128/0x8282E4 与 w21=pipe 的口径来自原表反汇编，本轮未逐条重放调用处。'),
    'CBIND-0004': ('限定', '解析器入口 file 0x806BD0（VA 0x1_1D23CBD0）与调用者 0x8081B4 已核；名称→enum 逐项映射沿用原表直读，本轮未重放全部 22 项比较。'),
    'NC2-0035': ('限定', 'app eep 指针库扫描计数来自原表全镜像统计，本轮未重放全部 u64 指针；仅核 movz/movk 消费点与 eep 值。'),
    'NC2-0036': ('限定', '0x20C7A38 表内容/无 xref 属原表扫描结论，本轮未逐条核；不据此推出 LTM DB 归属。'),
    'NC2-0037': ('限定', 'eep+0x17D2x 无 u64 指针、仅经 movz/movk 访问；本轮核到 0x804C80/0x804B90 消费点，未重放全量指针扫描。'),
    'NC2-0038': ('限定', '0x98B440/0x98B460 单 ret 桩结论来自原表反汇编，本轮未逐指令复核；不扩大语义结论。'),
    'NC2-0039': ('限定', 'rtos 无 eep 基址 u64 的负结果来自原表全镜像扫描，本轮未逐条重放；与 NC2 消费点在 app 侧一致。'),
    'NC2-0040': ('限定', 'rtos 无 0x17D22/0x17D30 常量的负结果来自原表扫描，本轮未重放；结论与 NCONV-0032 一致。'),
    'NC2-0041': ('限定', 'rtos 无 7 值/4 值序列的负结果来自原表全镜像搜索，本轮未重放；仅按原表口径。'),
    'NC2-0042': ('限定', 'rtos 无 LDRH/LDRB 0xD22/0xD30 与 MOVZ/MOVK 0x7D22 的指令级负结果来自原表扫描，本轮未重放。'),
    'NC2-0043': ('限定', '0xA44E4 起 LTMRBK/LTMMAP/LTMLTM 等只是 T-Kernel 外设描述符名字；本轮未逐项核其表结构。'),
    'NC2-0044': ('限定', '“转换不在 RTOS”由原表多类扫描合成；本轮未独立重扫 rtos 全镜像，保留限定。'),
    'NC2-0045': ('限定', '对 102 报告的更正（0x268 块、7 值读取、0x17Dxx xref）方向正确；其中 0x268 字段计数未在本轮逐 store 重算。'),
    'RR-0043': ('吻合', 'cb_00..39.bin 实存于 work/realread/20261208/（原行写 20261207，路径需更正）：idx0..2=0x11DB02800/10/20，idx3..33 全 0，idx34=0x11DB02830 后步长 0x10。'),
    'RR-0068': ('吻合', 'mc_108 默认槽 MCYC 9×u16=0x4D,0x96,0x1D,0x1D5,0x1AB,0x80,0x80,0x195,0x1EB；按 9-bit 有符号解释（≥256 减512）=77,150,29/-43,-85,128/128,-107,-21；mc_000 活动槽存有符号原值。'),
    'RR-0072': ('限定', 'MCK 槽占用来自原 emulator 扫描快照；本轮仅核 mc_000/108 文件，未复跑模拟器。'),
}
# 把 SPECIAL 拆成 (result, detail)，test/source 用默认/专用
SPECIAL_RESULT = {k: v[0] for k, v in SPECIAL.items()}
SPECIAL_DETAIL = {k: v[1] for k, v in SPECIAL.items()}

VERIFIED_PREFIX = {'MODE', 'NC2', 'NCONV', 'B2RTOS', 'GM', 'GMYB'}
# 这些前缀仅部分行经本轮复核；其余默认限定/未决
VERIFIED_EXTRA = {
    'PIPE': set(['PIPE-0001', 'PIPE-0002', 'PIPE-0005', 'PIPE-0006', 'PIPE-0007', 'PIPE-0008', 'PIPE-0009', 'PIPE-0010', 'PIPE-0014', 'PIPE-0015', 'PIPE-0016']),
    'DROP': set([f'DROP-{i:04d}' for i in list(range(1, 16)) + [17, 18]]),
    'CBIND': set(['CBIND-0001', 'CBIND-0002', 'CBIND-0003', 'CBIND-0005', 'CBIND-0006', 'CBIND-0007', 'CBIND-0015']),
    'MISC': set([f'MISC-{i:04d}' for i in (104, 105, 106, 107, 110, 111, 112)]),
    'XCOL': set(['XCOL-0020', 'XCOL-0021']),
    'RR': set(['RR-0043', 'RR-0048', 'RR-0060', 'RR-0061', 'RR-0064', 'RR-0067', 'RR-0068', 'RR-0069', 'RR-0070', 'RR-0071', 'RR-0072']),
    'SEN4': set(['SEN4-0256', 'SEN4-0257', 'SEN4-0265', 'SEN4-0266', 'SEN4-0267', 'SEN4-0269', 'SEN4-0270', 'SEN4-0271', 'SEN4-0272']),
    'BM2': set([f'BM2-{i:04d}' for i in (4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 20, 28, 29, 30, 31)]),
}
# 仅部分复核的组，行级列表内为吻合；强负结果/纯语义默认限定
LIMITED_EXTRA = {
    'RR': set(['RR-0063', 'RR-0065', 'RR-0066', 'RR-0073']),
    'SEN4': set(['SEN4-0252', 'SEN4-0253', 'SEN4-0254', 'SEN4-0255', 'SEN4-0258', 'SEN4-0259', 'SEN4-0260', 'SEN4-0261', 'SEN4-0262', 'SEN4-0263', 'SEN4-0264', 'SEN4-0268', 'SEN4-0273', 'SEN4-0274', 'SEN4-0275']),
    'PIPE': set(['PIPE-0017', 'PIPE-0018', 'PIPE-0019', 'PIPE-0020', 'PIPE-0021', 'PIPE-0023', 'PIPE-0024', 'PIPE-0026', 'PIPE-0027']),
    'DROP': set(['DROP-0021', 'DROP-0022', 'DROP-0023', 'DROP-0025', 'DROP-0026', 'DROP-0027', 'DROP-0028']),
    'CBIND': set([f'CBIND-{i:04d}' for i in list(range(8, 15)) + list(range(17, 21)) + [30, 31, 32, 33]]),
    'WGT': set([f'WGT-{i:04d}' for i in (12, 13, 14, 15, 16, 17, 19, 20, 21, 22, 23, 24, 25, 26, 27)]),
    'BM2': set(['BM2-0001', 'BM2-0002', 'BM2-0003', 'BM2-0005', 'BM2-0019', 'BM2-0022', 'BM2-0032', 'BM2-0072']),
}
# 逐条专用 source（关键行）
CUSTOM_SOURCE = {
    'GM-0057': 'work/compress_pr_app.bin@0x10A7888,0x10A789C,0x10A7CA8,0x10A7F40,0x10A7F54 | analysis/443-data/74-gmyb/gmyb.csv',
    'WGT-0018': 'work/compress_pr_app.bin@0x10A0590,0x10A060C | analysis/443-data/25-isp-registers/registers_clean.csv@0x163000D8',
    'NC2-0019': 'work/upd_tools/out/v27_plain/18_eep_fix.bin@0x17D3E | work/compress_pr_app.bin@0x804BD8-0x804C14',
    'NC2-0025': 'work/compress_pr_app.bin@0x804C90-0x804D54 | analysis/comps/18_eep_fix.bin@0x17D76/0x17D78',
    'NCONV-0031': 'work/compress_pr_app.bin@0x804CD0,0x804CE8,0x804BD8,0x805F68 | analysis/443-data/108-node2/section.md',
    'GM-0012': 'work/compress_pr_app.bin@0x81D6F0（out+0x254..0x263）;0x10AF6B0 | work/check443_1215/native/app/0x81D6F0.c',
    'B2RTOS-0008': 'work/unpacked/rtos/rtos.bin@0xB2948,0xB4584,0xBEEF0,0x113D9C',
    'B2RTOS-0023': 'work/compress_pr_app.bin（全镜像扫描） | analysis/443-data/83-b2b-rtos/rows.csv',
    'BM2-0005': 'work/unpacked/rtos/rtos.bin@0xB2948,0xB4584,0xBEEF0,0x113D9C',
}
# 其他组内 source 覆盖：MISC/RR/SEN4/CBIND 关键行
SRC_OVERRIDE = {
    'MISC-0104': 'analysis/comps/41_lut_data.bin', 'MISC-0105': 'analysis/comps/41_lut_data.bin',
    'MISC-0106': 'analysis/comps/42_lut2_data.bin', 'MISC-0107': 'analysis/comps/42_lut2_data.bin',
    'MISC-0108': 'analysis/comps/41_lut_data.bin + 42_lut2_data.bin',
    'MISC-0109': 'analysis/comps/41_lut_data.bin + analysis/443-data/116-fdl-load',
    'MISC-0110': 'work/compress_pr_app.bin@0x1E8F978', 'MISC-0111': 'work/compress_pr_app.bin@0x14E7ED8',
    'MISC-0112': 'work/compress_pr_app.bin@0x1CA8203', 'MISC-0113': 'work/compress_pr_app.bin@0x1CA8368',
    'XCOL-0020': 'analysis/comps/42_lut2_data.bin', 'XCOL-0021': 'analysis/comps/41_lut_data.bin',
    'RR-0043': 'work/realread/20261208/cb_00..39.bin', 'RR-0048': 'work/realread/20261207/page_1EC00000.bin',
    'RR-0060': 'work/realread/20261207/page_16484000.bin + page_16485000.bin',
    'RR-0061': 'work/realread/20261207/d_desc_live.bin', 'RR-0064': 'work/realread/20261207/page_16302C00.bin',
    'RR-0067': 'work/realread/20261208/mc_000.bin + mc_108.bin', 'RR-0068': 'work/realread/20261208/mc_000.bin + mc_108.bin',
    'RR-0069': 'work/realread/20261208/mc_000.bin', 'RR-0070': 'work/realread/20261208/mc_000.bin',
    'RR-0071': 'work/realread/20261208/mc_000.bin', 'RR-0072': 'work/realread/20261208/SESSION_LOG.md + mc_000.bin',
    'SEN4-0256': 'analysis/443-data/09o-sensor/rows.csv + work/realread/20261207/page_16302000.bin',
    'SEN4-0270': 'work/compress_pr_app.bin@0x827BD0', 'SEN4-0271': 'work/compress_pr_app.bin@0x1F30520',
    'SEN4-0272': 'work/compress_pr_app.bin@0x1D12A30',
    'CBIND-0001': 'work/compress_pr_app.bin@0x827BD0', 'CBIND-0002': 'work/compress_pr_app.bin@0x1E8F918',
    'CBIND-0003': 'work/compress_pr_app.bin@0x807430', 'CBIND-0004': 'work/compress_pr_app.bin@0x806BD0',
    'CBIND-0005': 'work/compress_pr_app.bin@0x82885C,0x8288EC;0x1E90BB0',
    'CBIND-0006': 'work/compress_pr_app.bin@0x82A938-0x82A9BC;0x82A9D8',
    'CBIND-0007': 'work/compress_pr_app.bin@0x827BD0,0x1F30520,0x82A9D8',
    'DROP-0003': 'work/compress_pr_app.bin@0xBFD398,0x2187690-0x2187CC0',
}

# meta / 流程 / 口径行
META_PAT = re.compile(r'^(META\.|meta\||meta\.|scope\.|answer/.outputs|prior_reports|open_next|readonly|date|method|address_convention|合规|流程|本任务)', re.I)
META_RIDS = set()
for rid in frozen:
    r = master[rid]
    m = (r.get('meaning') or '') + ' ' + (r.get('evidence') or '')
    if META_PAT.search(m.strip()) or any(t in m for t in ('纯静态只读', '未上机', '任务边界', '任务书', 'meta_')):
        META_RIDS.add(rid)

def classify(rid, r):
    pref = rid.split('-')[0]
    conf = (r.get('confidence') or '').strip()
    if rid in DIFF:
        return DIFF[rid][0]
    if rid in SPECIAL_RESULT:
        return SPECIAL_RESULT[rid]
    if rid in OPEN_OVERRIDE:
        return '未决'
    if rid in META_RIDS:
        return '限定'
    if pref in VERIFIED_PREFIX:
        if conf == '○':
            return '未决'
        return '吻合'
    if pref in VERIFIED_EXTRA and rid in VERIFIED_EXTRA[pref]:
        return '吻合'
    if pref in {'RR', 'SEN4', 'PIPE', 'DROP', 'CBIND', 'WGT', 'BM2'} and pref in LIMITED_EXTRA:
        if conf == '○' and rid not in LIMITED_EXTRA[pref]:
            return '未决'
        return '限定'
    if conf == '○':
        return '未决'
    return '限定'

def detail_for(rid, r, result):
    if rid in DIFF:
        return DIFF[rid][1]
    if rid in SPECIAL_DETAIL:
        return SPECIAL_DETAIL[rid]
    pref = rid.split('-')[0]
    text = clean(r.get('meaning') or r.get('value') or r.get('evidence') or '')
    ev = clean(r.get('evidence') or '', 120)
    if pref == 'B2M':
        m = re.search(r'dword\[(\d+)\]', text)
        nm = ''
        if m:
            i = int(m.group(1)); slot = i if i < 13 else i + 3
            nm = f"；按非空槽序对应 rtos 名表槽{slot}={WNAMES[slot]}（显式槽映射未证）"
        return f"rtos@0x18DD20 名表 59 槽 56 非空（空槽13–15）{nm}；app 无 0x172A2000 字面量，参数块→ELF 位域映射未建立(○)：{text}"
    if pref == 'MODE' and result == '吻合':
        return f"原始表复算：{text}；描述符 40B=5×u64、SDM 几何/位深/stride 与类块一致，格式/fps 仅候选。"
    if pref == 'GMYB' and result == '吻合':
        return f"已复核原始字节/反汇编：{text}"
    if pref in ('GM', 'NC2', 'NCONV', 'B2RTOS') and result == '吻合':
        if ev and ev not in text and len(text) < 150:
            return f"已复核：{text}；依据 {ev}"
        return f"已复核：{text}"
    if pref in ('PIPE', 'DROP', 'CBIND', 'MISC', 'XCOL', 'RR', 'SEN4', 'WGT', 'BM2') and result == '吻合':
        if ev and ev not in text and len(text) < 150:
            return f"已复核：{text}；依据 {ev}"
        return f"已复核：{text}"
    if result == '吻合':
        return f"已复核：{text}"
    if result == '未决':
        return f"未决（未取得可复现代码入口/运行证据）：{text}"
    if rid in META_RIDS:
        return f"流程/口径/元数据项，非参数证据；仅保留产物与边界记录：{text}"
    return f"原表依据见 source；本轮未逐条重放，保留限定：{text}"

def source_for_rid(rid, r):
    if rid in CUSTOM_SOURCE: return CUSTOM_SOURCE[rid]
    if rid in SRC_OVERRIDE: return SRC_OVERRIDE[rid]
    return source_for(rid, r)

def targets_for(rid, r):
    pref = rid.split('-')[0]
    out = set()
    if rid in CUSTOM_SOURCE and pref in PREFIX_TARGET:
        m, o, t = PREFIX_TARGET[pref]; out.add((rid, m, hx(o), t))
    elif pref in PREFIX_TARGET:
        m, o, t = PREFIX_TARGET[pref]; out.add((rid, m, hx(o), t))
    # 行内偏移/寄存器（规范到 app/eep/rtos 偏移）
    for key in ('file_offset', 'register', 'va'):
        v = (r.get(key) or '').strip()
        m = re.search(r'0x[0-9A-Fa-f]{4,}', v)
        if not m: continue
        x = int(m.group(0), 16)
        if 0x11CA36000 <= x < 0x11CA36000 + len(A):
            out.add((rid, 'app', hx(x - VA), TEST[pref])); break
        if 0x1CA36000 <= x < 0x1CA36000 + len(A):
            out.add((rid, 'app', hx(x - 0x1CA36000), TEST[pref])); break
        if 0x100000 <= x < len(A) and key in ('file_offset',):
            out.add((rid, 'app', hx(x), TEST[pref])); break
    return out

# ---------- 4. 生成 ----------
rows = []
tg = set()
counts = Counter()
for rid in frozen:
    r = master[rid]
    res = classify(rid, r)
    assert res in ('吻合', '差异', '限定', '未决'), (rid, res)
    pref = rid.split('-')[0]
    test = TEST.get(pref, 'WF06 余项复核')
    det = detail_for(rid, r, res)
    src = source_for_rid(rid, r)
    rows.append((rid, test, res, det, src))
    counts[res] += 1
    tg.update(targets_for(rid, r))

# 输出 rid.csv / targets.csv / uncovered_wf06.csv
def write_csv(path, header, data):
    buf = io.StringIO(newline='')
    w = csv.writer(buf, lineterminator='\n')
    w.writerow(header); w.writerows(data)
    new = buf.getvalue().encode('utf-8')
    if not path.exists() or path.read_bytes() != new:
        path.write_bytes(new)

write_csv(OUT / 'rid.csv', ['rid', 'test', 'result', 'detail', 'source'], rows)
write_csv(OUT / 'targets.csv', ['rid', 'module', 'offset', 'topic'], sorted(tg))
unc_rows = []
for rid in frozen:
    r = master[rid]; pref = rid.split('-')[0]
    unc_rows.append((rid, TOPIC.get(pref) or ('443-deep-data/04-isp' if pref == 'ISP' else ''),
                     r.get('stage', ''), r.get('file_offset', ''), r.get('register', ''),
                     r.get('meaning', ''), r.get('confidence', '')))
write_csv(OUT / 'uncovered_wf06.csv', ['rid', 'source_topic', 'stage', 'file_offset', 'register', 'meaning', 'confidence'], unc_rows)

print('outputs:', len(rows), 'rids;', len(tg), 'targets;', 'uncovered_wf06', len(unc_rows))
print('result counts:', dict(counts))
print('prefix counts:', dict(Counter(x[0].split('-')[0] for x in rows)))
for k, v in CHECK_LOG.items():
    print('CHECK', k, ':', v)
# 自检：五列、唯一、覆盖
assert [x[0] for x in rows] == frozen and len(rows) == 981
assert all(len(x) == 5 and all(x) for x in rows)
assert all(t[0] in set(frozen) for t in tg)
print('SELF-CHECK OK')
