"""45_管线其余未决：23 条 WF06 未决项的离线复核（task-43 / pipe2）。

输入（本地只读）：
  analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv
  work/compress_pr_app.bin、work/unpacked/rtos/rtos.bin
  work/upd_tools/out/v27_plain/18_eep_fix.bin
  work/alldiff/v11_app.bin、work/upd_tools/out/v12_plain/05_program.bin
  work/realread/20261208/mc_000.bin、mc_108.bin
  work/unpacked/rootfs0/tree、work/unpacked/rootfs1/tree
  analysis/443-data/**、analysis/443-S5M2X_V27_交付包/37_参数复核20261215/{14_影像细表,17_画质,32_未决WF06,33_未决系统}

输出（只写本目录）：
  rid.csv（rid,test,result,detail,source；覆盖所选全集）
  targets.csv（rid,module,offset,topic）

用法（仓库根）：
  .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/45_管线其余未决/recalc.py
  .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/45_管线其余未决/recalc.py --check

性质：本地离线只读；不联网、不运行/连接设备或模拟器、不改原件。
"""
from pathlib import Path
import csv
import hashlib
import os
import struct
import sys

OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[3]
BASE = ROOT / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215'
MAIN = BASE / '全量逐项复核.csv'
APP = ROOT / 'work/compress_pr_app.bin'
RTO = ROOT / 'work/unpacked/rtos/rtos.bin'
EEP = ROOT / 'work/upd_tools/out/v27_plain/18_eep_fix.bin'
V11 = ROOT / 'work/alldiff/v11_app.bin'
V12PROG = ROOT / 'work/upd_tools/out/v12_plain/05_program.bin'
MC0 = ROOT / 'work/realread/20261208/mc_000.bin'
MC108 = ROOT / 'work/realread/20261208/mc_108.bin'

PREFIXES = ('GMYB', 'MCS', 'NC2', 'PIPE', 'B2', 'DRCP', 'ELFB', 'IPUW',
            'LTC', 'MCD', 'MODE', 'ORDER', 'PS', 'R2YIQ', 'R2YTAB', 'SHARP')
EXPECT_RIDS = {
    'B2-0102', 'DRCP-0013', 'ELFB-0021', 'GMYB-0054', 'GMYB-0056', 'IPUW-0030',
    'LTC-0091', 'MCD-0026', 'MCS-0027', 'MCS-0028', 'MODE-0017', 'NC2-0046',
    'NC2-0047', 'NC2-0048', 'ORDER-0036', 'PIPE-0011', 'PIPE-0025', 'PIPE-0028',
    'PIPE-0029', 'PS-0039', 'R2YIQ-0049', 'R2YTAB-0067', 'SHARP-0204',
}
EXPECT_SHA = {
    'compress_pr_app.bin': '75a4946f2b762f0b',
    'rtos.bin': 'd5560d157761dd32',
    '18_eep_fix.bin': '43a58802a3a37536',
}
V12_PAYLOAD_OFF = 0x172B4  # 94900；与 V1.1.2 05_program.bin 的 app 提取基址一致


def sha16(b):
    return hashlib.sha256(b).hexdigest()[:16]


def read_csv(path):
    with open(path, encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))


def load_scope():
    rows = read_csv(MAIN)
    scope = [r for r in rows if r.get('总体结论') == '未决' and r['RID'].startswith(PREFIXES)]
    rids = {r['RID'] for r in scope}
    assert len(scope) == 23, len(scope)
    assert rids == EXPECT_RIDS, (rids ^ EXPECT_RIDS)
    return scope


# ---------- 关键事实复算 ----------
def verify_facts():
    app = APP.read_bytes()
    rt = RTO.read_bytes()
    eep = EEP.read_bytes()
    assert sha16(app) == EXPECT_SHA['compress_pr_app.bin']
    assert sha16(rt) == EXPECT_SHA['rtos.bin']
    assert sha16(eep) == EXPECT_SHA['18_eep_fix.bin']

    # 1) bigcfg：24×0x530 静态模板在 rtos.bin file 0x1420B0（VA 0x1_0FA680B0）
    bbase, bsize = 0x1420B0, 0x530
    assert 0x0F926000 + bbase == 0x0FA680B0
    assert bbase + 24 * bsize <= len(rt)
    slots = [rt[bbase + i * bsize: bbase + (i + 1) * bsize] for i in range(24)]
    desc = [struct.unpack_from('<Q', app, 0x20C44B0 + i * 0x28 + 0x10)[0] for i in range(24)]
    assert desc == [0x1_0FA680B0 + i * 0x530 for i in range(24)]
    varying = [o for o in range(bsize) if len({s[o] for s in slots}) > 1]
    assert varying == [0x0a, 0x0b, 0x2a, 0x2b, 0x4a, 0x4b, 0x6a, 0x6b,
                       0x204, 0x208, 0x20c, 0x210] + list(range(0x262, 0x278)) + [0x524, 0x525]
    htot = {tuple(struct.unpack_from('<H', s, o)[0] for o in (0x0a, 0x2a, 0x4a, 0x6a))
            for s in slots}
    assert htot == {(6104, 6104, 6104, 6104), (4184, 4184, 4184, 4184),
                    (2036, 2036, 2036, 2036), (3052, 3052, 3052, 3052)}
    # SLVS-EC init 读取的常量字段在 24 槽中一致
    for s in slots:
        for ch in range(4):
            assert struct.unpack_from('<I', s, ch * 0x40)[0] == 0
            assert struct.unpack_from('<I', s, ch * 0x40 + 0x20)[0] == 1
            assert s[ch * 0x40 + 0x16] == (0xFF if ch == 0 else 0)
            assert s[ch * 0x40 + 0x36] == 0
        assert struct.unpack_from('<I', s, 0x1b0)[0] == 1
        assert struct.unpack_from('<I', s, 0x2ac)[0] == 0
        assert struct.unpack_from('<6I', s, 0x42c) == (1, 1, 0, 0, 0, 0)
        assert s[0x2e8:0x2ec] == bytes.fromhex('00070100')

    # 2) Linux 用户态（rootfs0+rootfs1）负结果
    pats = {
        'seqA': struct.pack('<7H', 0, 178, 203, 228, 76, 25, 3),
        'seqB': struct.pack('<7H', 0, 64, 192, 306, 592, 788, 910),
        'u32D22': struct.pack('<I', 0x17D22),
        'u32D30': struct.pack('<I', 0x17D30),
        'eep': struct.pack('<Q', 0x10F870000),
    }
    counts = {k: 0 for k in pats}
    nfiles = nbytes = 0
    d30_files = []
    for r in ('work/unpacked/rootfs0/tree', 'work/unpacked/rootfs1/tree'):
        for dp, _, fs in os.walk(ROOT / r):
            for fn in fs:
                p = Path(dp) / fn
                b = p.read_bytes()
                nfiles += 1
                nbytes += len(b)
                for k, pat in pats.items():
                    c = b.count(pat)
                    counts[k] += c
                    if k == 'u32D30' and c:
                        d30_files.append((str(p.relative_to(ROOT / 'work/unpacked')), c))
    assert (nfiles, nbytes) == (707, 61759178), (nfiles, nbytes)
    assert counts['seqA'] == counts['seqB'] == counts['u32D22'] == counts['eep'] == 0
    assert counts['u32D30'] == 5 and len(d30_files) == 4, (counts['u32D30'], d30_files)

    # 3) MC 实测 dumps：1080×u16 全量下两槽均为 360×0x400 + 720×0
    for p in (MC0, MC108):
        d = p.read_bytes()
        mck = struct.unpack_from('<1080H', d, 0x46)
        assert len(mck) == 1080
        assert sum(1 for x in mck if x) == 360 and sum(1 for x in mck if x == 0x400) == 360
        assert sum(1 for x in mck if x == 0) == 720
    d0, d108 = MC0.read_bytes(), MC108.read_bytes()
    mcb0 = struct.unpack_from('<16H', d0, 0x12)
    mcb108 = struct.unpack_from('<16H', d108, 0x12)
    assert mcb0 == (6964, 3738, 1120, 1120, 6964, 3738, 2186, 659,
                    5194, 2186, 2186, 2186, 6964, 5194, 2998, 2998)
    assert mcb108 == (0,) * 16

    # 4) 旧版 GMYB 三写者循环同构（V1.1.2 / V1.2.3）
    v11 = V11.read_bytes()
    v12p = V12PROG.read_bytes()
    assert v11 == (ROOT / 'work/upd_tools/out/v11_plain/05_program.bin').read_bytes()[0x172B4:0x172B4 + len(v11)]
    v12 = v12p[V12_PAYLOAD_OFF:]
    assert v11[:16] == v12[:16] == app[:16]
    # V2.7 GMYBX 循环体（+0xB00 写循环；file 0x10A7888..0x10A78AC）
    loop_b00 = app[0x10A7888:0x10A78AC]
    assert loop_b00 == bytes.fromhex(
        '031c6fd31f2003d5827861b860c0218b00002c91a27820b8210400913f6400f141ffff54')
    for buf, offs in ((v11, (0x13F6AF4, 0x13F6F14, 0x13F71AC)),
                      (v12, (0x1414E94, 0x14152B4, 0x141554C))):
        # 三个 +0xB00/+0xB20/+0xB40 写循环的 add+str 四字组合均出现
        for imm, add_off in zip((0xB00, 0xB20, 0xB40), offs):
            combo = struct.pack('<I', 0x91000000 | (imm << 10)) + bytes.fromhex('a27820b8')
            assert buf[add_off:add_off + len(combo)] == combo, (hex(add_off), hex(imm))
        assert struct.pack('<Q', 0x16300000) in buf[offs[0] - 0x2000: offs[0] + 0x2000]

    # 5) RTOS ipu_remap 表与错误串地址
    assert struct.unpack_from('<5I', rt, 0xADE28) == (5000, 5625, 6250, 10000, 7500)
    assert rt[0xADE40:0xAE040].startswith(b'iefw:[addrconv]IPU port selection')

    # 6) R2Y A/B/C 槽与载入器
    assert [struct.unpack_from('<Q', app, o)[0] for o in (0x81F650, 0x81F658, 0x81F660)] == [
        0x1_1E8C6C88, 0x1_1E8C6D48, 0x1_1E8C6CD8]
    # 7) eep 7 值曲线与 12 项循环前提
    assert struct.unpack_from('<7H', eep, 0x17D22) == (0, 178, 203, 228, 76, 25, 3)
    assert struct.unpack_from('<7H', eep, 0x17D30) == (0, 64, 192, 306, 592, 788, 910)
    assert 0x805650 < 0x805CB4 < 0x805D30


# ---------- 裁定 ----------
VERDICTS = [
    ('B2-0102', 'LUTL/LUTE/LUTT 20 B 元组消费点', '未决',
     '三组 20 B 元组与 app 0x11499C8 起三条 5×u64 记录已复核（首条为 0x11E6DE368/1/0x16484A80/0x16484A94/0x16C8D000）；仍无 0x11499C8 的代码 xref、无 DISP ch+0xA80 只读数据，字段宽度/源表/使用条件不能定论。运行期缺口：DISP ch+0xA80 20 B 只读快照或 0x11499C8 消费者断点/反查；本轮未运行模拟器/真机。',
     'work/compress_pr_app.bin@0x11499C8 | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/22_管线/rid.csv:61 | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/32_未决WF06/rid.csv:7'),
    ('DRCP-0013', 'DRC 配置块 +0x000/+0x004 初值来源', '未决',
     '配置块 0x1_15CA5BD0 在 app 镜像之外（MEM_MAP 中落在 DRAM 窗口 0x1_00000000..0x1_80000000，无独立命名段）；app 内 0x499E60 帧级写者只经 0x3C7278 取该指针并写 cam 影子（+0x2EAC/+0x2EB0 来自 cfg+0/+4，+0x248/+0x24A/+0x24C 另有写者），未见 app 对 +0/+4 的初始化。运行期缺口：RTOS/共享 BSS 初始化或只读快照读 0x1_15CA5BD0+0/+4。',
     'analysis/443-data/62-drc-path/section.md | work/compress_pr_app.bin@0x3C7278,0x499E60 | work/rtos/MEM_MAP.csv'),
    ('ELFB-0021', 'ELFRWNR 位义', '限定',
     '静态已钉死：ELFRWNR 位于 B2B unit0 0x16200818（param dest+0x918），本 builder 三处写点（0x811670、0x81209C、模板 0x808B80 +0x18）全写 0，3022 条指令中无 BFI/BFXIL 位拼装，仅 3 条 UBFX 用于选路；14 影像细表模板与两分支亦见 0。未证：32 位内各位语义、是否 WNR 耦合权重、消费端是否读它。运行期缺口：RTOS 打包器或 0x16200818 真机/模拟器只读（本轮禁止）。',
     'analysis/443-data/85-elf-bits/section.md | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/14_影像细表/README.md | work/compress_pr_app.bin@0x8114F0..0x814428,0x811670,0x81209C'),
    ('GMYB-0054', 'GMCTL bit12=0 硬件分发（GMAL→Yb）', '未决',
     '固件侧静态路径已证：eep+0x144AC=0x20 ⇒ gamma setter 0x81D6F0 置 param[2]=0 ⇒ apply 0x81C6B0 写 GMCTL bit12=0 且不调用 GMYB 三写者；GMAL 写者 0x10A6F90 仍执行。但 bit12=0 时 GMAL→Yb 的硬件路由只能由 live 读回证明，静态无法证。运行期缺口：模拟器/真机只读 GMYB 与 GMAL（及 GMCTL）同帧值；本轮禁止。',
     'analysis/443-data/74-gmyb/section.md | analysis/443-data/66-gm-gamma/section.md | work/compress_pr_app.bin@0x10A6EA0,0x10A6F90,0x81C6B0,0x81D6F0'),
    ('GMYB-0056', '旧版 GMYB setter 同构（V1.1.2/V1.2.3）', '吻合',
     '原“旧版 setter 未对比”缺口已补：在 V1.1.2 提取 app 与 V1.2.3 提取 app 中均找到 GMYBX/Y/R 三个写循环（+0xB00/+0xB20/+0xB40），与 V2.7 GMYBX file 0x10A7888..0x10A78AC 逐指令同构（ubfiz x3,x0,#0x11,#8 + add x0,x0,#imm + str w2,[x5,x0,lsl #2] + 25 次循环；0x16300000 基址字面量在附近）。命中：V1.1.2 app 0x13F6AF4/0x13F6F14/0x13F71AC；V1.2.3 app 0x1414E94/0x14152B4/0x141554C（容器 file 0x142C148/0x142C568/0x142C800，提取基址 0x172B4）。V1.3.0 容器 0x10720F8 亦命中 +0xB00 同构循环。',
     'work/alldiff/v11_app.bin@0x13F6AF4,0x13F6F14,0x13F71AC | work/upd_tools/out/v12_plain/05_program.bin@0x142C148,0x142C568,0x142C800 | work/compress_pr_app.bin@0x10A7888..0x10A78AC,0x10A7920,0x10A7D40'),
    ('IPUW-0030', 'NoC bridge 数值 id / ipu_remap 表', '限定',
     '更正原偏移：0xADE40 起是错误串“iefw:[addrconv]IPU port selection(%d) is unmatched with ipu_remap…”；5×u32 表实际在 RTOS file 0xADE28 = {0x1388,0x15F9,0x186A,0x2710,0x1D4C}={5000,5625,6250,10000,7500}，紧邻该串。表值/位置已静态确认，但无单位、无消费代码；NoC bridge 仍只有名字串（如 0xAD580 的 D_IM_NOC_BRIDGE_ID_ISP_IPU_COMP_IPU_DEC_M）。未证：5 值语义与 NoC bridge 数值 id 映射。运行期/外部缺口：RTOS 定点反汇编或硬件地址映射文档。',
     'work/unpacked/rtos/rtos.bin@0xADE28,0xADE40,0xAD580 | analysis/443-data/35-ipu-wrap/section.md §3'),
    ('LTC-0091', 'LTM setter w1 bank 语义（4 槽）', '未决',
     'setter 0x107AF00/0x107B170 支持 w1=0..3，四槽步距 0x400（表 RAM 0x16A40000+pipe*0x10000+0x8000/0x9000+bank*0x400）；CE 调用实际出现 w1=0/2 与变量 w26/w22，但静态无法判定 4 槽是双缓冲、每模式 bank 还是别的分区。运行期缺口：CE 调用序列只读快照或 RTOS 写序 trace；本轮未运行模拟器/真机。',
     'work/compress_pr_app.bin@0x107AF00,0x107B170,0xA3D3F0 | analysis/443-data/86-ltm-curve/section.md | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/17_画质/ltm_ops.csv'),
    ('MCD-0026', 'MC 槽区 mapper / 清零者', '限定',
     '槽区归属静态定位：base 0x1_10C83000 落在 MEM_MAP 的 hole_B 保留区（0x1_0FACBA00..0x1_1464EE20，79,180,832 B），不属任何加载镜像；app 有 24 个静态 64-bit 全局指针（file 0x803010..0x8049E8）指向该 base，槽内各子块靠有效字节惰性置位，无全局 memset。RTOS 页表 stub（33_未决系统 HW-9031）已把 VA 4–16 GiB 线性映射到 PA 16–28 GiB，覆盖该窗口；但谁在启动时清零/预置该区仍未定位。运行期缺口：loader1/RTOS 启动表或运行期只读 0x1_10C83000 起始槽。',
     'work/compress_pr_app.bin@0x803010..0x8049E8,0x8038B8,0x8049CC | work/rtos/MEM_MAP.csv@id66 | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/33_未决系统/README.md §2.2'),
    ('MCS-0027', 'MCK 生成 bit1 语义 / #0x108 默认槽路径', '未决',
     '0x823DF0 的 MCK 生成链路与四张静态风格表已解，但：(a) ctx/权重 bit1 语义未定；(b) #0x108 默认槽走风格路径还是备用路径未定；(c) 备用表是否运行期填未定。实测默认槽 MCB=0 与静态风格表 MCB 非零矛盾，需运行期读槽或断点确认实际路径。运行期缺口：在 0x823DF0 断点记录默认槽此次构建实际走向/输入源，或读 #0x108 槽完整 0x8DE B；本轮禁止。',
     'work/compress_pr_app.bin@0x823DF0,0x823E28,0x8242E8 | analysis/443-data/118-mc-src/section.md | work/realread/20261208/mc_108.bin'),
    ('MCS-0028', 'MCK 默认槽冲突（复算）', '限定',
     '复算 mc_000.bin/mc_108.bin：MCK 实为 1080×u16（0x46..0x8B5），两槽均为 360 个 0x400 + 720 个 0；原“600×u16/200 非零”是只读 600 项的取样伪影，冲突描述据此更正。真正冲突仍在 MCB：活动槽 #0 的 16 个 u16 与 PhotoStyle +0x44 逐项一致（6964,3738,…,2998），#0x108 默认槽 16 项全 0；两槽 MCYC 均为 BT.601，MCK 均为单位阵。风格/备用两条简单路径均不能同时解释 MCB 与 MCK。运行期缺口：默认槽构建断点/来源寄存器记录；本轮禁止。',
     'work/realread/20261208/mc_000.bin@0x12,0x46 | work/realread/20261208/mc_108.bin@0x12,0x46 | analysis/443-data/118-mc-src/section.md §4'),
    ('MODE-0017', 'slvs_ec_lane_count', '限定',
     '重要更正：24×0x530 bigcfg 不是静态无内容——它静态存在于 rtos.bin file 0x1420B0..0x149D30（VA 0x1_0FA680B0..0x1_0FA6FD30），与 app 24 条描述符 +0x10（file 0x20C44B0+slot*0x28）逐一相等。24 槽仅 36 B 变化：两组通道 H_total u16（+0x0A/+0x2A ch0、+0x4A/+0x6A ch1）取 {6104,4184,2036,3052}；0x204..0x210 的 0/0xF 标志、0x262..0x277 的 22 B 小整数表、0x524/0x525（仅 slot23=0101）。SLVS-EC init 0x1010FF0 读的 +0x00+ch*0x40(=0)/+0x20+ch*0x40(=1)（4 通道全同）、+0x16（仅 ch0=0xFF，其余 0）/+0x36(=0)、+0x1B0(=1,0,0,0)、+0x2AC(=0)、+0x2E8(00 07 01 00..)、+0x42C(=1,1,0,0,0,0) 在 24 槽全同 ⇒ lane 数不是逐模式可变字段。未证：静态 lane 字段的语义/实际 lane 数，以及运行期是否覆盖 bigcfg。运行期缺口：0x1010F60/0xAC2930 语义或 live bigcfg 只读。',
     'work/unpacked/rtos/rtos.bin@0x1420B0..0x149D30 | work/compress_pr_app.bin@0x20C44B0,0x1010FF0 | analysis/443-data/42-mode-table/section.md'),
    ('NC2-0046', 'LTM 7→12 节点算式', '限定',
     '结构已钉死：eep+0x17D22 实为 7×u16={0,178,203,228,76,25,3}、+0x17D30={0,64,192,306,592,788,910}，被 app 0x804C80/0x804B90/0x805650 直接读；0x805650 在 0x805CB4..0x805D30 做 12 次循环，把 sp+0x90/sp+0xB0 两个 12 项缓冲展开成 3 组×12 值（+0x00/+0x18/+0x30），前 7 项来自 eep 曲线。未证：其余 5 项来源、12 项缓冲的上游初始化、以及 0x805650 输出是否被 apply 0x8050E0 消费；不是显式 7→12 算术重采样。运行期缺口：模拟器快照 sp+0x90/sp+0xB0 或继续反汇编 0x805650 初始化路径。',
     'work/compress_pr_app.bin@0x805650,0x805CB4..0x805D30,0x804C80,0x804B90 | work/upd_tools/out/v27_plain/18_eep_fix.bin@0x17D22,0x17D30 | analysis/443-data/108-node2/section.md'),
    ('NC2-0047', 'LTM CG 4→7/8 映射', '未决',
     '0x17D22 被代码按 7 个 u16 读取（不是 4 个）；CGBD 为 7 个 12-bit 子值（CG=8 OF+8 GA+7 BD=23 子值），数量巧合不能当映射。app/rtos 内未找到 4→7/8 节点转换函数或公式；CG setter 0x107A8D0 只从 23 项参数块读位域。运行期缺口：CG setter 上游数据流（0x805650 输出是否进 CG）或运行期快照。',
     'work/compress_pr_app.bin@0x107A8D0,0x995580,0x804C80 | work/upd_tools/out/v27_plain/18_eep_fix.bin@0x17D22 | analysis/443-data/108-node2/section.md'),
    ('NC2-0048', 'LTM Linux 用户态消费者', '限定',
     '本轮补齐扫描：rootfs0/tree + rootfs1/tree 全部 707 个文件、61,759,178 B。7 值序列 {0,178,203,228,76,25,3} 与 {0,64,192,306,592,788,910} 均 0 命中；u32 0x17D22 0 命中；u64 eep 基址 0x10F870000 0 命中。u32 0x17D30 有 5 处命中、4 个文件（libisccfg.so.144.0.0 1、libisc.so.189.1.0 1、librtmp.so 2、libfdisk.so.1.1.0 1），均属 ISC/RTP/fdisk 库，未见 LTM/曲线消费者代码。结论：Linux 用户态未发现直接消费者；消费者候选只剩 app 数据驱动路径（0x20C7A38 无 xref）或其它组件/运行期。',
     'work/unpacked/rootfs0/tree | work/unpacked/rootfs1/tree | analysis/443-data/108-node2/section.md | analysis/443-data/102-node-conv/section.md'),
    ('ORDER-0036', 'ISP 任务通知边', '未决',
     'RTOS 127 条任务表（file 0xA9B00，0x68×127，名单 0xACEF8）只含 name/entry/itskpri/stack/TID/状态位，无等待/通知目标字段；127/127 entry 均在 app。本轮未完成各任务函数级 tk_* 通知边抽取，故“谁等谁”仍不能由表直接给出，也不能由 iefw 连接串单独闭环。运行期缺口：任务入口函数级调用图/通知边静态分析（需逐任务反汇编）或运行期 trace；本轮时间盒未做。',
     'work/unpacked/rtos/rtos.bin@0xA9B00,0xACEF8 | analysis/443-data/51-task-map/section.md | analysis/443-data/69-chain-order/section.md'),
    ('PIPE-0011', '1PIPE/2PIPE 选路', '限定',
     '更正：每模式 0x530 B bigcfg 不是“DRAM 运行时块、静态无内容”，而是静态位于 rtos.bin file 0x1420B0..0x149D30（VA 0x1_0FA680B0..0x1_0FA6FD30），24 槽与 app 描述符 +0x10 逐一相等。24 槽仅 36 B 变化（两组通道 H_total、0x204..0x210 标志、0x262..0x277 列表、0x524/0x525），未见显式“1PIPE/2PIPE”计数字段；1PIPE/2PIPE 档由 73 项 prefab 名表（18 个带 1PIPE/2PIPE 项）和运行时 usecase/container 选择。运行期缺口：package builder 写序或 live bigcfg 读回，确认是否运行期覆盖模板。',
     'work/unpacked/rtos/rtos.bin@0x1420B0..0x149D30 | work/compress_pr_app.bin@0x20C44B0,0xBFD398 | analysis/443-data/100-pipe/section.md'),
    ('PIPE-0025', '2PIPE 双流用途', '限定',
     '静态负结果：73 项 prefab 名表（file 0xBFD398）中 1PIPE/2PIPE 项共 18 个（idx 7–13、16–17、27–34），全部落在 SRO/B2B/TDNR 前段；无 LTM/R2Y/RSZ/DISP/MONI 的 2PIPE 项。监看/取景路径为 CE→MONI→DISP，未见 2PIPE 参与；“录制+监看双流”无直接证据。仍不能完全排除 pipe0 供 HDMI/監看，需运行期工作项/pipe 分配证据。',
     'work/compress_pr_app.bin@0xBFD398,0xBFD000,0x2187690 | analysis/443-data/100-pipe/section.md | analysis/443-data/69-chain-order/section.md'),
    ('PIPE-0028', '24 模式 pipe 分配', '限定',
     '24 条模式描述符（file 0x20C44B0，24×40 B）字段为 5×u64：class/gate/bigcfg/timing/area，无 pipe 字段。bigcfg 静态模板本轮已定位并复算（同 PIPE-0011）：24 槽变化仅 36 B，未见显式 pipe 分配字段。故“每模式 pipe 数”不在描述符/bigcfg 可变字段中静态可读；1PIPE/2PIPE 仍由 prefab/运行时容器选择。运行期缺口：只读 0x1_0FA680B0+slot*0x530 的 live 值并核对是否被 package builder 改写。',
     'work/compress_pr_app.bin@0x20C44B0 | work/unpacked/rtos/rtos.bin@0x1420B0..0x149D30 | analysis/443-data/42-mode-table/section.md | analysis/443-data/100-pipe/section.md'),
    ('PIPE-0029', '模式→prefab 索引映射', '未决',
     '73 项 prefab 名表（file 0xBFD398，串体 0x2187690 起）与 13 份副本已解，但无模式（24 描述符/516 行）→prefab 的静态选择表；选择由运行时 usecase/container 配置给出（setContainer 日志）。本轮新观察：bigcfg 每槽 +0x262..+0x277 有 22 B 小整数列表（值 0..23，如 slot0=[2,3,4,5,0,1,...,23]、slot5=[0,1,2,3,4,5]），疑为 container/usecase 候选但未证。运行期缺口：setContainer 的 usecase_num 来源/运行期 trace，或把该列表与 73 项 prefab 对号；本轮未运行。',
     'work/compress_pr_app.bin@0xBFD398,0xBFD000,0x2187690,0x20C44B0 | work/unpacked/rtos/rtos.bin@0x1420B0+0x262 | analysis/443-data/100-pipe/section.md'),
    ('PS-0039', 'PhotoStyle EG/DRC/NR 载体', '限定',
     '原候选前提更正：0x20F15B0/0x20F15D8 是名字串（ce_imgpipe_r2y_prepare_iq_default / set_iq），不是函数体，不能由它们反查 style 索引表；0x1D13800 的 20×0x424 只含 CC0/CC2 色彩矩阵。真正静态载体：EG/NR/CLPF 值在 eep 0x12C40–0x14B94 的 49 张 R2Y 增益表（A/B/C 描述符 0x1E90C88/0x1E90D48/0x1E90CD8，ISO 轴 gain=ctx+0x1FA）；DRC 不进 style DB，由帧级 0x49A2E0 写 cam 影子（配置块 0x1_15CA5BD0）与 setter 0x10A8020。未证：49 表→EG/NR/CLPF 各寄存器组的一对一绑定。',
     'analysis/443-data/50-r2y-iq/section.md | analysis/443-data/43-photostyle/section.md | analysis/443-data/62-drc-path/section.md | work/compress_pr_app.bin@0x1D13800,0x20F15B0,0x20F15D8,0x49A2E0'),
    ('R2YIQ-0049', 'R2Y IQ 全局设置块写者（0x1_0F870000）', '限定',
     '载体澄清：0x1_0F870000 是 eep_fix 的运行期 128 KiB RAM 副本（MEM_MAP row 29，0x1_0F870000..0x1_0F890000，与组件 18_eep_fix.bin 同偏移，依据 265 §2.5/210/173），不是需要 IQ setter 写入的匿名全局块；其静态内容可直接读 18_eep_fix.bin（R2Y 数据在 0x12C40–0x14B94）。app/rtos 全镜像均无 0x1_0F870000 字面量（0 命中），写入者是 eep 装载/拷贝链而非 IQ 路径；该拷贝代码在 loader1/RTOS 中的具体位置本轮未定位。运行期缺口：loader1/RTOS 的 eep_fix 装载反汇编或运行期只读确认。',
     'work/rtos/MEM_MAP.csv@row29 | analysis/265-低区450MiB未归因内存真相.md §2.5 | analysis/443-data/50-r2y-iq/section.md | work/upd_tools/out/v27_plain/18_eep_fix.bin@0x12C40..0x14B94'),
    ('R2YTAB-0067', 'R2Y map_B 另一调用者（槽 0x81F658）', '未决',
     'A/B/C 三槽已核：0x81F650/0x81F658/0x81F660 分别指向 0x1_1E8C6C88 / 0x1_1E8C6D48 / 0x1_1E8C6CD8；载入器 0x81EA20 只在 A(w3=0) 与 C(w3=1) 间选，B 槽无已定位调用者。本轮对 app 的 ldr/ldp #0x658 直接使用者做初扫，未见 R2Y 相关加载；仍有其它寻址形式可能漏检。运行期缺口：对 0x81F658 槽与 0x81EA20/0x820930 上游做更全 xref，或运行期观察 B 表是否被读；本轮保持未决。',
     'work/compress_pr_app.bin@0x81F650,0x81F658,0x81F660,0x81EA20 | analysis/443-data/58-r2y-tables/section.md §4,§6'),
    ('SHARP-0204', '锐度参数表静态位置', '限定',
     '静态载体已从“未定位”推进到区域级：sharpness/EG 与 NR/CLPF 共用 eep 0x12C40–0x14B94 的 49 张 R2Y 增益表（A/B/C 描述符 0x1E90C88/D48/CD8；键为 ctx+0x1FA 的 ISO gain）；sharp 寄存器组由 setter 库 0x10A8000+ 从打包位域参数块写入，app .rodata 确无 (offset,value) 常量表，唯一运行期表仍是 *0x1_17D20318。未证：49 表中哪些表对应 EG High/Medium/Low（及 SLPF/CLPF），以及运行时选择/风格绑定。',
     'analysis/443-data/50-r2y-iq/section.md §3,§5 | analysis/443-data/58-r2y-tables/section.md | analysis/443-data/41-r2y-sharp/section.md | work/compress_pr_app.bin@0x10A8020,0x10A8FD0'),
]

TARGETS = [
    ('B2-0102', 'app', '0x11499C8', 'LUTL/LUTE/LUTT 三条 5×u64 记录起点（无 xref）'),
    ('DRCP-0013', 'app', '0x499E60', 'R2Y/DRC 帧级写者；配置块 0x1_15CA5BD0 的 cam 影子写入'),
    ('DRCP-0013', 'app', '0x3C7278', 'app 内持有 0x1_15CA5BD0 指针的唯一位置'),
    ('ELFB-0021', 'app', '0x8114F0', 'WNR/ELF builder；ELF 子块 dest+0x900'),
    ('ELFB-0021', 'app', '0x811670', 'ELFRWNR dest+0x918 写点（ctx[0xA8B]≠0 分支，写 0）'),
    ('ELFB-0021', 'app', '0x81209C', 'ELFRWNR dest+0x918 写点（另一分支，写 0）'),
    ('ELFB-0021', 'app', '0x808B80', 'ELF 默认模板 ELFRWNR=0'),
    ('GMYB-0054', 'app', '0x10A6EA0', 'GMCTL 写者（+0x2220，bit12 来自 param[2]）'),
    ('GMYB-0054', 'app', '0x81C6B0', 'gamma apply：param[2] 同时控制 GMCTL bit12 与 GMYB 三写者调用'),
    ('GMYB-0054', 'app', '0x81D6F0', 'gamma setter：eep+0x144AC 比较生成 param[2]'),
    ('GMYB-0054', 'eep', '0x144AC', 'V2.7=0x20（V1.1.2/V1.2.3=0x10）'),
    ('GMYB-0056', 'app', '0x10A7888', 'V2.7 GMYBX 写循环（+0xB00，25 次）'),
    ('GMYB-0056', 'app', '0x10A7920', 'V2.7 GMYBY 写者入口'),
    ('GMYB-0056', 'app', '0x10A7D40', 'V2.7 GMYBR 写者入口'),
    ('GMYB-0056', 'v11_app', '0x13F6AF4', 'V1.1.2 GMYBX +0xB00 写循环（同构）'),
    ('GMYB-0056', 'v11_app', '0x13F6F14', 'V1.1.2 GMYBY +0xB20 写循环（同构）'),
    ('GMYB-0056', 'v11_app', '0x13F71AC', 'V1.1.2 GMYBR +0xB40 写循环（同构）'),
    ('GMYB-0056', 'v12_app', '0x1414E94', 'V1.2.3 GMYBX +0xB00 写循环（容器 0x142C148）'),
    ('GMYB-0056', 'v12_app', '0x14152B4', 'V1.2.3 GMYBY +0xB20 写循环（容器 0x142C568）'),
    ('GMYB-0056', 'v12_app', '0x141554C', 'V1.2.3 GMYBR +0xB40 写循环（容器 0x142C800）'),
    ('IPUW-0030', 'rtos', '0xADE28', 'ipu_remap 5×u32：5000/5625/6250/10000/7500'),
    ('IPUW-0030', 'rtos', '0xADE40', '“iefw:[addrconv]IPU port selection…ipu_remap”错误串'),
    ('IPUW-0030', 'rtos', '0xAD580', 'NoC bridge 名字串区'),
    ('LTC-0091', 'app', '0x107AF00', 'Set_Deknee_Table（w1 bank 0..3，0x16A40000+0x8000+bank*0x400）'),
    ('LTC-0091', 'app', '0x107B170', 'Set_Knee_Table（w1 bank 0..3，0x16A40000+0x9000+bank*0x400）'),
    ('LTC-0091', 'app', '0xA3D3F0', 'ce_imgpipe_ltm 调用点（实际 w1=0/2 与变量 w26/w22）'),
    ('MCD-0026', 'app', '0x803010', '24 个静态 base 全局起点（0x110C83000）'),
    ('MCD-0026', 'app', '0x8049E8', '24 个静态 base 全局末项'),
    ('MCD-0026', 'app', '0x8049CC', '取/放槽访问器（base+idx*0x9A00）'),
    ('MCD-0026', 'memmap', '0x10FACBA00', 'hole_B 起点；槽区 0x110C83000 落在该保留区'),
    ('MCS-0027', 'app', '0x823DF0', 'MC 块构造器（MCYC/MCB/MCID/MCK 写入）'),
    ('MCS-0027', 'app', '0x823E28', '权重计算调用（ctx+0x224 → w7/w5）'),
    ('MCS-0027', 'app', '0x8242E8', 'MCB 备用/eep 路径与风格路径汇合点'),
    ('MCS-0027', 'realread', '0x12', 'mc_108.bin MCB 偏移（默认槽，16×u16）'),
    ('MCS-0028', 'realread', '0x46', 'mc_000.bin/mc_108.bin MCK 起点（1080×u16）'),
    ('MCS-0028', 'realread', '0x8B6', 'MC 块尾（2270 B dump 末端附近）'),
    ('MODE-0017', 'rtos', '0x1420B0', '24×0x530 bigcfg 静态模板（VA 0x1_0FA680B0）'),
    ('MODE-0017', 'app', '0x20C44B0', '24×40 B 模式描述符；+0x10=bigcfg 指针'),
    ('MODE-0017', 'app', '0x1010FF0', 'SLVS-EC init；读 bigcfg 通道/常量字段'),
    ('MODE-0017', 'rtos', '0x1420C0', 'slot0 通道0 H_total(+0x0A)/通道1(+0x4A)'),
    ('NC2-0046', 'app', '0x805650', 'LTM 曲线处理函数（12 项循环与 7 值读取）'),
    ('NC2-0046', 'app', '0x805CB4', '12 项缓冲→3×12 值循环（0x805CB4..0x805D30）'),
    ('NC2-0046', 'app', '0x804C80', 'eep 0x17D22/0x17D30 7 值曲线读取器 #1'),
    ('NC2-0046', 'app', '0x804B90', 'eep 0x17D3E/0x17D4C 7 值曲线读取器 #2'),
    ('NC2-0046', 'eep', '0x17D22', '7×u16 曲线对 #1（0,178,203,228,76,25,3）'),
    ('NC2-0047', 'app', '0x107A8D0', 'CG setter（8 OF+8 GA+7 BD=23 子值）'),
    ('NC2-0047', 'app', '0x995580', 'LTM builder（10-keyframe A/B 表，不读 0x17Dxx）'),
    ('NC2-0047', 'eep', '0x17D22', '被按 7 个 u16 读取（非 4 节点）'),
    ('NC2-0048', 'rootfs', '0x0', 'rootfs0/tree + rootfs1/tree 全量扫描起点（707 文件/61,759,178 B）'),
    ('ORDER-0036', 'rtos', '0xA9B00', '127 条任务表（0x68×127）'),
    ('ORDER-0036', 'rtos', '0xACEF8', '任务名字符串表（127 项）'),
    ('PIPE-0011', 'rtos', '0x1420B0', '24×0x530 bigcfg 静态模板（更正“静态无内容”）'),
    ('PIPE-0011', 'app', '0xBFD398', '73 项 prefab 名表（18 项 1PIPE/2PIPE）'),
    ('PIPE-0025', 'app', '0xBFD398', '73 项 prefab 名表；2PIPE 项全在前段'),
    ('PIPE-0025', 'app', '0x2187690', 'prefab 名字串体起点'),
    ('PIPE-0028', 'app', '0x20C44B0', '24 条 40 B 描述符（无 pipe 字段）'),
    ('PIPE-0028', 'rtos', '0x1420B0', '24 槽 bigcfg 静态模板（仅 36 B 变化）'),
    ('PIPE-0029', 'app', '0xBFD398', '73 项 prefab 名表'),
    ('PIPE-0029', 'app', '0xBFD000', 'prefab stub 区（0xBFD000 起）'),
    ('PIPE-0029', 'rtos', '0x1420B0', 'bigcfg 内 +0x262..0x277 的 22 B 候选列表'),
    ('PS-0039', 'app', '0x1D13800', 'PhotoStyle DB 20×0x424（仅 CC0/CC2 色彩矩阵）'),
    ('PS-0039', 'app', '0x20F15B0', 'ce_imgpipe_r2y_prepare_iq_default 名字串（非函数）'),
    ('PS-0039', 'app', '0x20F15D8', 'ce_imgpipe_r2y_set_iq 名字串（非函数）'),
    ('PS-0039', 'eep', '0x12C40', 'R2Y 增益表区起点（49 表；EG/NR/CLPF 静态载体）'),
    ('PS-0039', 'app', '0x49A2E0', 'DRC 帧级影子起段；配置块 0x1_15CA5BD0'),
    ('R2YIQ-0049', 'memmap', '0x10F870000', 'eep_fix 128 KiB RAM 副本（与组件同偏移）'),
    ('R2YIQ-0049', 'eep', '0x12F40', 'R2Y 表区 A 组键记录起点'),
    ('R2YIQ-0049', 'app', '0x81CF10', 'R2Y IQ 下发核心（读 eep 描述符表）'),
    ('R2YIQ-0049', 'eep', '0x12C40', 'eep R2Y 数据静态可读起点'),
    ('R2YTAB-0067', 'app', '0x81F658', 'R2Y 表组 B 描述符槽（→0x1_1E8C6D48）'),
    ('R2YTAB-0067', 'app', '0x81EA20', 'A/B/C 载入器（只选 A/C）'),
    ('R2YTAB-0067', 'app', '0x81F650', '表组 A 槽（→0x1_1E8C6C88）'),
    ('R2YTAB-0067', 'app', '0x81F660', '表组 C 槽（→0x1_1E8C6CD8）'),
    ('SHARP-0204', 'eep', '0x12C40', '49 张 R2Y 增益表区（EG/NR/CLPF 载体）'),
    ('SHARP-0204', 'app', '0x1E90C88', 'R2Y 表组 A 描述符（5 项）'),
    ('SHARP-0204', 'app', '0x10A8020', 'R2Y DRC/EG 子块 setter 起点'),
    ('SHARP-0204', 'app', '0x10A8FD0', 'EG setter 区（位域读参数块）'),
]


def build_outputs():
    verify_facts()
    scope = load_scope()
    assert {v[0] for v in VERDICTS} == EXPECT_RIDS and len(VERDICTS) == 23
    assert {t[0] for t in TARGETS} == EXPECT_RIDS
    rid_rows = [(rid, test, result, detail, source) for rid, test, result, detail, source in VERDICTS]
    assert all(all(x.strip() for x in r) for r in rid_rows)
    assert all('\n' not in x and '\r' not in x for r in rid_rows for x in r)
    assert all(r[2] in {'吻合', '限定', '差异', '未决'} for r in rid_rows)
    return rid_rows, TARGETS


def write_csv(path, header, rows):
    with open(path, 'w', encoding='utf-8', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(header)
        w.writerows(rows)


def main():
    check = '--check' in sys.argv[1:]
    rid_rows, tgt_rows = build_outputs()
    if check:
        with open(OUT / 'rid.csv', encoding='utf-8', newline='') as f:
            got_rid = list(csv.reader(f))[1:]
        with open(OUT / 'targets.csv', encoding='utf-8', newline='') as f:
            got_tgt = list(csv.reader(f))[1:]
        assert got_rid == [list(map(str, r)) for r in rid_rows], 'rid.csv differs'
        assert got_tgt == [list(map(str, r)) for r in tgt_rows], 'targets.csv differs'
        print('CHECK OK: 23 rid rows, %d target rows' % len(tgt_rows))
        return
    write_csv(OUT / 'rid.csv', ['rid', 'test', 'result', 'detail', 'source'], rid_rows)
    write_csv(OUT / 'targets.csv', ['rid', 'module', 'offset', 'topic'], tgt_rows)
    from collections import Counter
    print('wrote %d rid rows, %d target rows' % (len(rid_rows), len(tgt_rows)))
    print('results:', dict(Counter(r[2] for r in rid_rows)))
    print('SELF-CHECK OK')


if __name__ == '__main__':
    main()
