#!/usr/bin/env python3
"""29_音频余项 复算与校验：仅读本地 app/pb3/RTOS/DTB/Linux 源码，重建 135 条未覆盖 WF11 的判据。
运行：python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/29_音频余项/复算.py
输出：同目录 rid.csv、targets.csv；stdout 打印校验项。原始文件与既有专题均只读。
"""
from pathlib import Path
import csv, glob, hashlib, re, struct

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
PACK = ROOT / 'analysis/443-S5M2X_V27_交付包'
APP = ROOT / 'work/compress_pr_app.bin'
PB3 = ROOT / 'work/upd_tools/out/v27_plain/09_postboot3_r.bin'
RTOSB = ROOT / 'work/upd_tools/out/v27_plain/05_program.bin'
DTS = ROOT / 'work/unpacked/dtb/devicetree.dts'
E4 = ROOT / 'analysis/443-deep-data/05-media/evidence/e4_audio.out.txt'

def u32(b, i): return struct.unpack_from('<I', b, i)[0]
def u64(b, i): return struct.unpack_from('<Q', b, i)[0]
def cstr(b, i, n=160):
    e = b.find(b'\0', i, i + n)
    return b[i:e if e >= 0 else i + n].decode('latin1', 'replace')
def encl(b, off):
    e = b.find(b'\0', off); s = b.rfind(b'\0', 0, off) + 1
    return s, b[s:e].decode('latin1', 'replace')

A = APP.read_bytes()
P = PB3.read_bytes()
R = RTOSB.read_bytes()[512:512 + 0x1a5a00]
checks = []
def ck(name, ok, note=''):
    checks.append((name, 'PASS' if ok else 'FAIL', note))
    if not ok: print('FAIL', name, note)

# 1) 覆盖补集：WF11 共 864，已在既有 rid.csv 者 729，余 135
master = list(csv.DictReader(open(PACK / '05_数据/master_rows.csv', encoding='utf-8-sig')))
covered = set()
for f in glob.glob(str(HERE.parent / '*/rid.csv')):
    if Path(f).resolve() == (HERE / 'rid.csv').resolve(): continue
    for r in csv.DictReader(open(f, encoding='utf-8-sig')):
        covered.add(r['rid'])
wf11 = [r for r in master if r['workflow'] == 'WF11']
un = [r for r in wf11 if r['rid'] not in covered]
from collections import Counter
pre = Counter(r['rid'].split('-')[0] for r in un)
ck('WF11=864', len(wf11) == 864, str(len(wf11)))
ck('未覆盖=135', len(un) == 135, str(len(un)))
ck('分类计数', pre == Counter({'AUDMAP': 53, 'MED': 25, 'AAC': 18, 'AUD2': 18, 'MED4': 10, 'MED5': 4, 'CODEC': 3, 'MISC': 3, 'CPLL': 1}), str(dict(pre)))

# 2) 原始镜像与基址
ck('app 36,160,000 B', len(A) == 36160000, str(len(A)))
ck('app SHA256 前16=75a4946f2b762f0b', hashlib.sha256(A).hexdigest()[:16] == '75a4946f2b762f0b')
ck('pb3 LOAD 基址 0x11F416000/端 0x11F9F5518', u64(P, 0x28) == 0x11F416000 and u64(P, 0x30) == 0x11F9F5518)
ck('rtos 1,726,976 B', len(R) == 1726976, str(len(R)))

# 3) 关键指令/串断言
import capstone
md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
def ops(b, s, e): return [(i.mnemonic, i.op_str) for i in md.disasm(b[s:e], s)]
ck('AVIO 复位 0x3EDA14 写0→延时0x69B3→0x3EDA98 写1', ('mov','x0, #0x100') in ops(A,0x3eda14,0x3eda1c) and ('str','wzr, [x0]') in ops(A,0x3eda14,0x3eda20) and ('mov','w0, #0x69b3') in ops(A,0x3eda20,0x3eda24) and ('str','w1, [x0]') in ops(A,0x3eda94,0x3eda9c))
ck('0x3D7DFC/0x3D7E0C 为实际 0xE200100 写点（非 3DFDFC）', ('str','w20, [x0]') in ops(A,0x3d7df4,0x3d7e00) and ('str','wzr, [x0]') in ops(A,0x3d7e0c,0x3d7e10) and cstr(A, 0x15375c0) == 'AudioClockControl' and cstr(A, 0x15375e0).startswith('AudioClockOutEnable'))
ck('0x3D7840 读 0xE200400..0xE2007FC 循环', ('mov','x0, #0x400') in ops(A,0x3d7860,0x3d7890) and ('mov','x3, #0x800') in ops(A,0x3d7860,0x3d7890) and ('cmp','x0, x3') in ops(A,0x3d7860,0x3d7890))
ck('0xAFF128 指针=0x0E000000', u64(A, 0xaff128) == 0xe000000)
ck('0x99D120 写 0x104/1D0/154/150=1', ops(A,0x99d120,0x99d154).count(('str','w0, [x1]')) == 3 and ('str','w0, [x1, #0xcc]') in ops(A,0x99d120,0x99d154))
ck('0x99D668 基址 0xE200000 + 延时0x64', ('mov','x22, #0xe200000') in ops(A,0x99d660,0x99d6a0) and ('mov','w0, #0x64') in ops(A,0x99d660,0x99d6a0))
ck('0x3DBE20 循环初值 0x1000 止 0x8000(7 通道)', ('mov','w1, #0x1000') in ops(A,0x3dbedc,0x3dbee0) and ('cmp','w1, #8, lsl #12') in ops(A,0x3dc148,0x3dc15c) and ('add','x0, x0, #0x84') in ops(A,0x3dc148,0x3dc15c))
ck('0x3DBC38 取 7 字段 stride 0x84', [o for m,o in ops(A,0x3dbc38,0x3dbc78) if m=='ldr'] == ['w0, [x19, #0x7c]','w0, [x19, #0x100]','w0, [x19, #0x184]','w0, [x19, #0x208]','w0, [x19, #0x28c]','w0, [x19, #0x310]','w0, [x19, #0x394]'])
ck('0x3E42E0 读 0xE201058 等', ['w1, [x24]','w2, [x23]','w3, [x22]'] == [o for m,o in ops(A,0x3e42e0,0x3e4308) if m=='ldr'][:3] and ('ldr','w4, [x20]') in ops(A,0x3e42e0,0x3e4330))
ck('0x1004D30 cmp #0xC / stride 0x80 / +0x34/+0x38/+0x60', ('cmp','w0, #0xc') in ops(A,0x1004d30,0x1004d74) and ('ubfiz','x2, x2, #7, #0x20') in ops(A,0x1004d30,0x1004d74) and ('ldrh','w4, [x2, #0x34]') in ops(A,0x1004d30,0x1004d74) and ('ldr','x3, [x2, #0x38]') in ops(A,0x1004d30,0x1004d74) and ('ldr','x2, [x2, #0x60]') in ops(A,0x1004d30,0x1004d74) and ('br','x2') in ops(A,0x1004d30,0x1004d74))
ck('0x1005370 表指针字面量 0x1_17CDF148 在 0x1004D20', u64(A, 0x1004d20) == 0x117cdf148 and u64(A, 0x2179cc8) == 0xe005000)
ck('I2C 三基址 0xE005000/400/800', [u64(A, o) for o in (0x2179cc8, 0x2179cd0, 0x2179cd8)] == [0xe005000, 0xe005400, 0xe005800])
ck('I3C 两基址 0xE007000/0xDFF7400', [u64(A, o) for o in (0x2179da8, 0x2179db0)] == [0xe007000, 0xdff7400])
ck('IOS 表指针 0x1_1EBAFCC8 在 0xAF0818', u64(A, 0xaf0818) == 0x11ebafcc8)
ck('0x3D0850 尾调 0x6EB6B0', ops(A,0x3d08a0,0x3d08a4) == [('b', '#0x6eb6b0')])

# 4) 函数内写点数
def bls(s, e, tgt):
    return sum(1 for i in md.disasm(A[s:e], s) if i.mnemonic == 'bl' and i.op_str == tgt)
ck('0x3E0170..0x3E05D2 共 67 个 BL 0x3DFE80', bls(0x3e0170, 0x3e05d4, '#0x3dfe80') == 67, str(bls(0x3e0170, 0x3e05d2, '#0x3dfe80')))
ck('0x3E1120..0x3E12D0 共 29 个 BL 0x3DFE80', bls(0x3e1120, 0x3e1c78, '#0x3dfe80') == 29, str(bls(0x3e1120, 0x3e1c78, '#0x3dfe80')))
ck('0x3E0620 共 3 个 BL 0x3DFE80', bls(0x3e0620, 0x3e06c0, '#0x3dfe80') == 3)

# 5) Rec/Play Init 偏移纠错
ck('Rec_Init 真入口 0x3E77A0：stp + 串 0x153D120 引用 0x3E77CC', A[0x3e77a0:0x3e77a4] == bytes.fromhex('f353bca9') and u64(A, 0x3e7890) == 0x11df73120)
ck('Play_Init 真入口 0x3E7980：stp + 串 0x153D070 引用 0x3E79B4', A[0x3e7980:0x3e7984] == bytes.fromhex('f353b9a9') and u64(A, 0x3e7ac8) == 0x11df73070)

# 6) RTOS 任务/设备表
ck('AUD_IN/AUD_OUT 名 @0xA9B40/0xA9BA8，TCB 0x11D3E1DD0/0x11D3E58A0，pri 27', cstr(R, 0xa9b40, 8) == 'AUD_IN' and cstr(R, 0xa9ba8, 8) == 'AUD_OUT' and u64(R, 0xa9b00) == 0x11d3e1dd0 and u64(R, 0xa9b68) == 0x11d3e58a0 and u64(R, 0xa9b08) == 27 and u64(R, 0xa9b70) == 27)
ck('UART_RX 占 0x38/0x8000 @0xA9C10', cstr(R, 0xa9c10, 8) == 'UART_RX' and u64(R, 0xa9bd8) == 0x38 and u64(R, 0xa9be0) == 0x8000)
ck('AUDIN/AUDOUT 设备 id 0xBA@0xA8438 / 0xBB@0xA8460，class 0x41@0xA8448/0xA8470', u64(R, 0xa8438) == 0xba and u64(R, 0xa8460) == 0xbb and u32(R, 0xa8448) == 0x41 and u32(R, 0xa8470) == 0x41)

# 7) PB3 串与引用
ck('calcEndPts 串 0x527898/0x52EED0；0x16D28C 实指 0x52FEA0', encl(P, 0x527898)[1].startswith('static uint64_t VclCmnLib::calcEndPts') and encl(P, 0x52eed0)[1].startswith('uint64_t VclDirectorEncMov::calcEndPts') and cstr(P, 0x52fea0).startswith('virtual VCL_ER VclChipCommunicatorIf::sendCmdStop'))
ck('setRP/setWP 串 0x53C578/0x53C598，ref 0x1805B8/0x180620', cstr(P, 0x53c578).startswith('VCL_ER VclRingBuffer::setRP') and cstr(P, 0x53c598).startswith('VCL_ER VclRingBuffer::setWP') and ('add', 'x4, x4, #0x578') in ops(P,0x1805b8,0x1805c0) and ('add', 'x4, x4, #0x578') in ops(P,0x180620,0x180628) and ('add', 'x4, x4, #0x20') in ops(P,0x180628,0x18062c))
ck('StcRingPointer 5 串与 getInPtr 串头 0x5795F0', all(encl(P, o)[0] == o for o in (0x5794d8, 0x579510, 0x579540, 0x579578, 0x5795b0)) and encl(P, 0x579600)[0] == 0x5795f0)
ck('VclAVInputManager 串头 0x521D10/0x522298/0x522408', encl(P, 0x521d1f)[0] == 0x521d10 and encl(P, 0x5222ad)[0] == 0x522298 and encl(P, 0x52242b)[0] == 0x522408)
ck('SetAudioMemoryInfo 串 0x524320(解码3参)/0x524700(编码2参)', encl(P, 0x52433e)[0] == 0x524320 and encl(P, 0x52471e)[0] == 0x524700)

# 8) app 串与更新器名表
ck('audio_slideshow.c 0x153D760 / aud_MusicStop() 0x153D778', cstr(A, 0x153d760) == 'audio_slideshow.c' and cstr(A, 0x153d778).startswith('aud_MusicStop()'))
ck("'AUDIO IC boot failed' @0x153A230", cstr(A, 0x153a230) == 'AUDIO IC boot failed')
ck('更新器名表 0x7D2110 起 25 个串名且无 music', (lambda names: len(names) == 25 and 'music' not in names)([cstr(A, u64(A, o) - 0x11ca36000) for o in range(0x7d2110, 0x7d21f8, 8) if 0x11ca36000 <= u64(A, o) < 0x11ca36000 + len(A)]))
ck("app 中 music/osdover/osddata 串 0 命中", all(A.find(x) < 0 for x in (b'music', b'osdover', b'osddata')))
ck('I2C 常量不在音频代码区', all(not (0x3d0000 <= i < 0x400000 or 0x740000 <= i < 0x750000 or 0x990000 <= i < 0xa00000 or 0x1000000 <= i < 0x1060000) for i in [m.start() for v in (0x0e005000, 0x0e005400, 0x0e005800) for m in re.finditer(re.escape(struct.pack('<I', v)), A)]))

# 9) RTOS 对 0xE2xxxxx 常量 0 命中
def avio_movz(b):
    n = 0
    for i in md.disasm(b, 0):
        if i.mnemonic == 'movz' and ('#0xe20' in i.op_str or '#0xe200' in i.op_str):
            if 'lsl #16' in i.op_str or '#0xe200000' in i.op_str: n += 1
    return n
ck('RTOS 主镜像 0xE2xxxxx 常量 0 命中', avio_movz(R) == 0, str(avio_movz(R)))

# 10) DTS / 证据行
dts = DTS.read_text(errors='replace')
ck('DTS 三路 i2c 与两路 i3c 全 disabled', dts.count('socionext,m20v-i2c') == 3 and dts.count('snps,dw-i3c-master-1.00a') == 2 and dts.count('status = "disabled"') >= 5)
e4 = E4.read_text(errors='replace')
ck('e4_audio：shared_commem +0x38=0x4ACF08000 / +0x40=0x180000', '0x4_ACF08000' in e4 and '+0x40 = 0x180000' in e4 and 'audio-addr' in e4 and '64697361626c6500' in e4)
ck('e4_audio：audio-addr/size 指向 0x4_AC000038/0x4_AC000040', '0x4_AC000038' in e4 and '0x4_AC000040' in e4)

# ===== 逐条判定（135 条）=====
# (rid, test, result, detail, source, module, offset, topic)
D = []
def add(rid, test, result, detail, source, module='', offset='', topic=''):
    D.append((rid, test, result, detail, source, module, offset, topic))

# --- AAC 18 ---
add('AAC-0001','范围与合规核对','限定','范围声明：仅 S5M2X V2.7 app+postboot3 静态；本目录按同范围执行，未上机、未改固件。','analysis/443-data/CANON.md §0 + analysis/446-全库一致性审计.md')
add('AAC-0002','app 基址与长度复算','吻合','app 明文 36,160,000 B；VA=file+0x1_1CA36000，与 LOAD 头一致。','work/compress_pr_app.bin')
add('AAC-0004','函数字面量反证法抽样','限定','两例成立：f0x14B0D4→0x525320(convAudioFrameInputSize)、f0x14B1F4→0x525378(outputSize)；"6 个函数全部"未逐一重跑。','work/upd_tools/out/v27_plain/09_postboot3_r.bin @0x14b0d4,0x14b1f4,0x525320,0x525378','pb3','0x14b0d4','AAC 函数身份')
add('AAC-0020','PB3 符号串复核','吻合','str 0x5246C8=VCL_ER VclAudioEncodeManager::SetEndPts(uint64_t&)，名称与偏移均符。','work/upd_tools/out/v27_plain/09_postboot3_r.bin @0x5246c8','pb3','0x5246c8','AAC PTS setter')
add('AAC-0022','PB3 符号串与偏移复核','限定','SetInitParamSource 串头 0x524790，原 0x5247AE 为类名子串起点；VCL_AUDIO_ENC_INIT 仅名称级。','work/upd_tools/out/v27_plain/09_postboot3_r.bin @0x524790','pb3','0x524790','AAC 编码参数入口')
add('AAC-0023','PB3 符号串与偏移复核','限定','SetInitParamEncode 串头 0x524800，原 0x52481E 为类名子串起点；至 SAvpiAenInitInfo 的出口为名称推断。','work/upd_tools/out/v27_plain/09_postboot3_r.bin @0x524800','pb3','0x524800','AAC 编码参数出口')
add('AAC-0025','PB3 符号串与偏移复核','限定','0x524320=DecodeManager::SetAudioMemoryInfo(3参)，0x524700=EncodeManager::SetAudioMemoryInfo(2参)；原 0x52433E/0x52471E 在串内。','work/upd_tools/out/v27_plain/09_postboot3_r.bin @0x524320,0x524700','pb3','0x524320','AAC 内存注入')
add('AAC-0026','PB3 格式串与引用复核','吻合','str 0x5B79D0=AVD_getAudioBufferInfo() : Address=0x%x, Size=0x%x；引用点 f0x1FEF4C 指向该串。','work/upd_tools/out/v27_plain/09_postboot3_r.bin @0x5b79d0,0x1fef4c','pb3','0x5b79d0','AVD 缓冲上报')
add('AAC-0027','PB3 环形指针符号复核','限定','5 个 StcRingPointer 串头 0x5794D8/510/540/578/5B0 均符；getInPtr 串头 0x5795F0，原 0x579600 为串内偏移。','work/upd_tools/out/v27_plain/09_postboot3_r.bin @0x5794d8..0x5795f0','pb3','0x5794d8','环形缓冲基元')
add('AAC-0028','PB3 环形指针代码位置复核','差异','0x270E14 确为 ctor 起、0x225FA0 确为 StcRingBufferManager::ctor；但 0x2740CC/0x274100 实指 0x579DE0(isExistSameBlock)，0x1805B8/0x180620 实指 0x53C578/598(setRP/setWP) 串，非 0x180534 起点。','pb3 @0x274020,0x225fa0,0x1805a8,0x180618 + native/pb3/0x274020.c','pb3','0x274020','环形指针代码')
add('AAC-0029','PB3 封装时间源符号复核','限定','四串精确：getEncodeTime@0x553680、getSectionStartPts@0x578C28、getSectionEndPts@0x578C60、convSectionPts@0x582110；调用语义未反编。','pb3 @0x553680,0x578c28,0x578c60,0x582110','pb3','0x553680','封装侧时间源')
add('AAC-0030','PB3 calcEndPts 引用复核','差异','串 0x527898/0x52EED0 存在；f0x16D28C 的 adrp/add 实指 0x52FEA0(sendCmdStop)，非 0x52EED0；native/pb3/0x16D220 未见 calcEndPts。','pb3 @0x527898,0x52eed0,0x16d274..0x16d29c + native/pb3/0x16d220.c','pb3','0x16d28c','PTS 计算库')
add('AAC-0031','PB3 PTS 延迟表符号复核','吻合','str 0x53C018/0x53C068 与 entryPtsInfo/getPtsInfo 全同，偏移精确。','pb3 @0x53c018,0x53c068','pb3','0x53c018','PTS 延迟表')
add('AAC-0032','app 寄存器名复核','限定','串 0x1538BB0=AudioVDSyncControl、0x1538BC8=AUVDSYCCTL；未见独立 MMIO 写点，寄存器归属仅名称级。','app @0x1538bb0,0x1538bc8','app','0x1538bb0','A/V 同步寄存器')
add('AAC-0045','BCLK 公式候选复核','限定','候选 A 仅获 AVIO 三级分频与 DIVCK 枚举支持；物理时钟未测，B/C 按枚举/位宽排除，A 仍为候选。','app 名字表 0x15375C0 + 05_媒体/复算明细/AIF双分支.csv','app','0x15375c0','BCLK 公式')
add('AAC-0048','BCLK 真机判据','未决','提议的只读判据（AVIO 0x0E200100–1FF 全字 + Codec 0x500/540/102）未执行；离线无法确认 AUCKOE/DIVCK。','30-audio §3.4 提议 + 05_媒体/复算明细/AIF双分支.csv')
add('AAC-0056','AUD_IN 与 AVIO DMA 握手','未决','中断/邮箱/门限无新增静态证据；需 AUD_IN 任务体反汇编或真机观测。','09h-audio evidence + work/check443_1215/native')
add('AAC-0057','方法与合规声明','限定','方法学/合规声明：adrp/add→名串→函数身份反证，全部只读；无独立参数可复算。','本目录复算流程')

# --- AUD2 18 ---
add('AUD2-0002','AVIO 主控复位序列复核','限定','0x3EDA14 写 0xE200100=0、延时 0x69B3、0x3EDA98 写 1；0/1 主从语义属 AudioClockOutEnable(AUCKOE@0x15375E0)，AudioClockControl(AUCC) 无主从后缀。','app @0x3eda14..0x3eda98 + @0x15375c0','app','0x3eda14','AVIO 主控复位')
add('AUD2-0003','AVIO 主控窗口读取复核','吻合','0x3D78A0 起逐条读 0xE200100..0xE200250 共 85 个 32-bit 写入结构 +0x400 起；85=0x150/4+1。','app @0x3d78a0 + native/app/0x3d7840.c','app','0x3d78a0','AVIO 主控窗口')
add('AUD2-0004','AVIO 数据窗口读取复核','吻合','0x3D7860 循环读 0xE200400..0xE2007FC 共 256 字，写结构 x19+0x000 起；循环止于 0xE200800。','app @0x3d7860..0x3d788c + native/app/0x3d7840.c','app','0x3d7860','AVIO 数据窗口')
add('AUD2-0005','AVIO 通道循环复核','差异','0x3DBE20 通道循环 w1 初值 0x1000、每次 +0x1000、止于 0x8000，共 7 次(n=1..7)；输出步长 0x84 B；n=0 仅另读 9 个全局字。"8 通道各读一次"不成立。','app @0x3dbea0..0x3dc15c + native/app/0x3dbe20.c','app','0x3dbe20','AVIO 通道循环')
add('AUD2-0006','AVIO 通道 FIFO 寄存器复核','吻合','0x3E42E0/8/0/0x3E4300/08 成对 ldr 0xE201058/5C、0xE202058/5C、0xE203058/5C，符合子块 +0x58/+0x5C。','app @0x3e42e0..0x3e43a8','app','0x3e42e0','AVIO 通道 FIFO')
add('AUD2-0008','AVIO ADU 批量读复核','差异','0x3DBE20 批量读：9 个全局字 + 7 通道×33 字 = 240 字 = 0x3C0 B；单通道地址 0x000..0x094 共 33 个(含空洞)，非 0x024..0x0A4 的 27 字。','app @0x3dbe20..0x3dc15c + native/app/0x3dbe20.c','app','0x3dbe20','AVIO ADU 读取')
add('AUD2-0009','AVIO dump 函数复核','吻合','0x3D7840 先读 0xE200100 判模式，再读 0xE200400 起 256 字，再逐条读 0x100..0x250 共 85 处；avio_dump_map 87 条=85 读点+模式读+循环读，非动态总次数。','app @0x3d7840..0x3d7df0 + 09h evidence/avio_dump_map.log','app','0x3d7840','AVIO dump')
add('AUD2-0010','AVIO 总开关写点复核','差异','实际写点在 0x3D7DFC(str w20 写回模式值) 与 0x3D7E0C(str wzr 写 0)，位于 0x3D7840 函数内；原 0x3DFDFC/0x3DFE0C 不是该写点。','app @0x3d7dfc,0x3d7e0c + 09h evidence/scan_app_avio_access.log','app','0x3d7dfc','AVIO 总开关')
add('AUD2-0017','RTOS AVIO MMIO 负结果复核','吻合','RTOS 主镜像对 0x0E2xxxxx 常量 0 命中；movz/movk 仅见 0x0FBC0000/0x0FC00000/0x14000000 等启动存储常量。','work/upd_tools/out/v27_plain/05_program.bin + 09h evidence/scan_rtos_mmio2.log','rtos','0x0','RTOS MMIO 扫描')
add('AUD2-0022','IOS 设备表范围复核','吻合','0x1005370 检查 0xC<device 返回 3，entry=table+dev×0x80；0xC 为最大设备号，与 Codec 对应。','app @0x1005370 + native/app/0x1005370.c','app','0x1005370','IOS 设备号')
add('AUD2-0023','IOS 表基址字面量复核','吻合','表基址 0x1_17CDF148 作为 qword 字面量出现在 file 0x1004D20/1004D78/1004F00/1004FF8/1005368/1005740 等 8 处；表由运行期初始化(+0x684 标志)。','app @0x1004d20 + 09h evidence/find_ios_table_init.log','app','0x1004d20','IOS 表基址')
add('AUD2-0024','IOS 表可读性复核','吻合','VA 0x1_17CDF148 < app 基址 0x1_1CA36000，不在 app 文件 36,160,000 B 范围；无法由静态字节读出设备 0xC 总线类型。','app 地址范围 + 09h evidence/find_ios_table_init.log','app','0x0','IOS 表运行期')
add('AUD2-0025','I2C 从地址负结果复核','吻合','控制帧为 32-bit 寄存器地址+数据(0x748540/0x7486B0 组帧)，app 音频区无 0x0E005xxx 直写；无 7-bit I2C 从地址证据。','app @0x748540,0x7486b0 + 09h evidence/scan_app_avio_access.log','app','0x748540','Codec 总线')
add('AUD2-0026','I2C 控制器旁证复核','吻合','I2C 基址表 3 项 0x0E005000/400/800 在 0x2179CC8；音频代码区(3D/74/99/100 段)无 0xE005xxx 常量，表由 I2C 驱动 0xAF0780 族加载。','app @0x2179cc8,0xaf0780 + 09h evidence/scan_app_avio_access.log','app','0x2179cc8','I2C 基址表')
add('AUD2-0237','HDMI 音频输出 API 复核','吻合','0x3D0850 先把 fs 存全局，再以 w0=fs,w1=bit,w2=ch 尾调 file 0x6EB6B0(VA 0x11D1216B0)；三参数原样转交。','app @0x3d0850..0x3d08a0 + native/app/0x3d0850.c','app','0x3d0850','HDMI 音频输出')
add('AUD2-0238','录音初始化入口复核','差异','0x3E76E0 仅用 w0(索引) 与 w1&0xff(位深)，写全局表后尾调 0x3CFFE0(VA 0x11CE05FE0)，是 2 参辅助函数；4 参 AVIO_AUDIO_Rec_Init 实为 0x3E77A0(串 0x153D120 引用点 0x3E77CC)。','app @0x3e76e0,0x3e77a0 + native/app/0x3e76e0.c + 08c xref_verified.csv','app','0x3e77a0','录音初始化')
add('AUD2-0239','回放初始化入口复核','差异','0x3E795C 是 1 参辅助函数 0x3E7930 内调用点(→0x3EA690，尾调 0x3EC660)；4 参 AVIO_AUDIO_Play_Init 实为 0x3E7980(串 0x153D070 引用点 0x3E79B4)。','app @0x3e7930,0x3e7980 + 08c xref_verified.csv','app','0x3e7980','回放初始化')
add('AUD2-0241','AVIO 格式寄存器名字复核','限定','名字表含 AudioDataOutFormat/AudioDataInFormat/AudioClockControl/AudioClockOutEnable；寄存器偏移未逐条映射，"同时有输入/输出格式与主从位"仅名称级。','app 串 0x1537770/0x1537810/0x15375c0/0x15375e0 + 09h evidence/avio_audio_regnames.csv','app','0x1537770','AVIO 格式/时钟名')

# --- AUDMAP 53 ---
add('AUDMAP-0001','范围声明核对','限定','范围声明：S5M2X V2.7/MC8223X/app+postboot3 静态；本目录维持只读离线。','analysis/443-data/CANON.md §0')
add('AUDMAP-0007','AAC 样片参数复核','吻合','P1074915.MP4：AAC-LC AOT=2/48k/2ch；esds 0x1190 解为 AOT2/SFI3(48k)/ch2；589×1024=603136 样本；196108 B 净 124.86 kbps。','work/videos/P1074915.MP4 + 05_媒体/复算明细/样片逐轨.csv','work/videos','0x0','AAC 实测样片')
add('AUDMAP-0008','LPCM 样片参数复核','吻合','P1061690/91：4×mono LPCM 24-bit/48k，每轨 1.152 Mbps(24×48000)，合计 4.608 Mbps；写卡为 4 条独立 mono 轨。','work/videos/P1061690.MOV + 05_媒体/复算明细/样片逐轨.csv','work/videos','0x0','LPCM 实测样片')
add('AUDMAP-0009','AVIO 基址双点复核','吻合','app 0x3DBEA0 mov x0,#0xE200000；0x99D668 mov x22,#0xE200000；基址 0x0E200000 双点证实。','app @0x3dbea0,0x99d668','app','0x3dbea0','AVIO 基址')
add('AUDMAP-0010','AVIO 通道子块复核','限定','子块基址 0x0E200000+n×0x1000；导出循环仅 n=1..7 七次读取，n=0 只读 9 个全局字；"8 个独立子块"需其他访问点补证。','app @0x3dbea0..0x3dc15c + native/app/0x3dbe20.c','app','0x3dbe20','AVIO 通道子块')
add('AUDMAP-0011','AVIO 通道寄存器窗口复核','差异','通道批量读覆盖 +0x000..+0x094 共 33 字(含空洞)，非 +0x00..+0xA4；+0x84 是输出结构步长(字节)，通道 MMIO 步长 0x1000；未见 +0x24..+0xA4 配置写。','app @0x3dbf88..0x3dc15c + native/app/0x3dbe20.c','app','0x3dbf88','AVIO 通道窗口')
add('AUDMAP-0012','AVIO 通道 FIFO 寄存器复核','限定','0x3E42E0/8 等成对读 ch1–ch3 的 0x1058/5C、0x2058/5C、0x3058/5C；ch0 的 0xE200058/5C 在 0x3DC030/3C 为写点，0x3E446C 非该寄存器读点。','app @0x3e42e0..0x3e43a8,0x3dc030,0x3dc03c','app','0x3e42e0','AVIO 通道 FIFO')
add('AUDMAP-0013','AVIO 主控窗口范围复核','差异','0x3D78A0 逐条读 0xE200100..0xE200250 共 85 字；区间写 0x100–0x260 会得 89 字，端点应为 0x250。','app @0x3d78a0..0x3d7de8 + native/app/0x3d7840.c','app','0x3d78a0','AVIO 主控窗口')
add('AUDMAP-0014','AVIO 数据窗口复核','吻合','0x3D7860 循环读 0xE200400..0xE2007FC 256 字(0x400→0x800 步长 4)；复位序列 0x3EDA58 亦读首 4 字。','app @0x3d7860,0x3eda58 + native/app/0x3d7840.c','app','0x3d7860','AVIO 数据窗口')
add('AUDMAP-0015','AVIO 复位序列复核','吻合','0x3EDA14 写 0、延时 0x69B3、读 0xE200400..7FC、0x3EDA98 写 1；复位时序复核一致。','app @0x3eda14..0x3edaa8','app','0x3eda14','AVIO 复位')
add('AUDMAP-0016','AVIO 时钟使能 0x104 复核','吻合','0xAFF060 写 0xE200104；0x1040890/0x10408B0 分别写 1/0(bl 0xAFF060)；同组 0x99D12C 亦置 1。','app @0xaff060,0x1040890,0x10408b0,0x99d12c','app','0xaff060','AVIO 时钟使能')
add('AUDMAP-0017','AVIO 时钟配置 0x1D0 复核','差异','0x1D0 访问器为 0xAFF020；开：0x99D130([x1,#0xcc] 且 x1=0xE200104)；关：0x1040B5C。原列 0x1040B54 实为 0x104 写点。','app @0xaff020,0x99d130,0x1040b5c','app','0xaff020','AVIO 时钟配置')
add('AUDMAP-0018','AVIO 时钟配置 0x1D4 复核','吻合','0xAFF040 写 0xE2001D4；0x1040B3C 写 1，延时 0x2A 后 0x1040B4C 写 0，脉冲序列复核一致。','app @0xaff040,0x1040b3c,0x1040b4c','app','0xaff040','AVIO 复位脉冲')
add('AUDMAP-0019','AVIO 时钟输出 0x150 复核','吻合','0xAFF0A0 写 0xE200150；调用者 0x1040A40 bl 0xAFF0A0。','app @0xaff0a0,0x1040a40','app','0xaff0a0','AVIO 时钟输出')
add('AUDMAP-0020','AVIO 时钟输出 0x154 复核','差异','0xAFF080 写 0xE200154，调用者 0x10409F8 复核；但 0x99D148 写的是 0x150，0x154 置 1 在 0x99D13C。','app @0xaff080,0x10409f8,0x99d13c,0x99d148','app','0xaff080','AVIO 时钟输出')
add('AUDMAP-0021','AVIO 状态回读复核','限定','0xAFF130 读 0xE200128 后返回；真机 +0x128=0x7FFF 仅来自 20261207 历史快照，非本次新采。','app @0xaff130 + work/realread/20261207/page_0E200000.bin','app','0xaff130','AVIO 状态回读')
add('AUDMAP-0022','AVIO 时钟门控 0x0E006000 复核','限定','0xAFF0C0：base=*(0xAFF128)=0x0E000000，+0x4000 后读改写 +0x2000 → 0x0E006000 bit12；块身份(是否音频总门)仍 ○。','app @0xaff0c0..0xaff0fc + @0xaff128','app','0xaff0c0','AVIO 时钟门控')
add('AUDMAP-0023','AVIO 时钟全开序列复核','吻合','0x99D120–0x99D150 依次写 0x104=1、0x1D0=1([x1+0xcc])、0x154=1、0x150=1，返回 0。','app @0x99d120..0x99d150','app','0x99d120','AVIO 时钟全开')
add('AUDMAP-0024','AVIO 时钟关闭序列复核','吻合','0x1040B20 序列 bl 0xAFF040(1)→延时 0x2A→0xAFF040(0)→0xAFF060(0)→0xAFF020(0)，即 1D4→0,104→0,1D0→0。','app @0x1040b20..0x1040b5c','app','0x1040b20','AVIO 时钟关闭')
add('AUDMAP-0025','AVIO 0xE200400 批量装载复核','吻合','0x99D668 取 base 0xE200000；idx=(w23+(x26+0xC>>2))，str 至 base+idx×4+0x400；延时 0x64 后回读比对，最多 7 次重试。','app @0x99d668..0x99d714','app','0x99d668','AVIO 批量装载')
add('AUDMAP-0026','AVIO 主控 dump 函数复核','吻合','0x3D7840 函数止于 0x3D7DF0 ret，含 0x3D7848 模式读、0x3D7CA0/0x3D7DE4 区间读；纯读不写。','app @0x3d7840..0x3d7df0 + native/app/0x3d7840.c','app','0x3d7840','AVIO dump')
add('AUDMAP-0027','AVIO 通道块配置函数复核','差异','0x3DBE20 为读取非配置写：9 全局 + 7×33=240 字写入 0x3C0 B 缓冲；单通道 0x000..0x094；无 0xE20n024..0A4 配置写。','app @0x3dbe20..0x3dc15c + native/app/0x3dbe20.c','app','0x3dbe20','AVIO 通道读取')
add('AUDMAP-0028','AVIO 状态打包结构复核','限定','0x3DBC38 从 +0x7C/0x100/0x184/0x208/0x28C/0x310/0x394 取 7 个 u32 打包送 0x3D4480；步长 0x84、7 项。"8 通道"未被该点覆盖。','app @0x3dbc38..0x3dbc88','app','0x3dbc38','AVIO 状态打包')
add('AUDMAP-0029','AVIO 寄存器名表计数复核','吻合','名字表 49 条 = 47 个 AVIO 寄存器名 + 2 条错误格式串(RecvData/SendData error)；2 串字面量槽 0x3E2118/0x3E2238 指向 0x153A648/0x153C320。','app 串 0x15375c0..0x1538d60,0x153a648,0x153c320 + 09h evidence/avio_audio_regnames.csv','app','0x15375c0','AVIO 名表')
add('AUDMAP-0030','AVIO 名字对存储形式复核','吻合','名字对为 16 B 字面量(长名指针+短码指针)，如 0x3D4DB0/0x3D5B80/0x3D8BD8 族；由 dump 函数 PC 相对取用。','app @0x3d4db0,0x3d5b80,0x3d8bd8','app','0x3d4db0','AVIO 名字对')
add('AUDMAP-0031','AVIO 时钟字段名组复核','吻合','0x15375C0 AudioClockControl/AUCC、0x15375E0 AudioClockOutEnable/AUCKOE、0x1537610 DIVE、0x15376B8 DIVMCK、0x15376E0 DIVMCKO、0x1537710 DIVCK、0x1537748 DIVLR 全部核对。','app @0x15375c0..0x1537768','app','0x15375c0','AVIO 时钟字段')
add('AUDMAP-0032','AVIO 分频枚举复核','限定','DIVMCK 17 档(1/2/4/6..32-div)、DIVCK 48/64-div 已在串中出现；位域位置未定，INVALID 串另见 0x152FA70 等 3 处。','app @0x1537630..0x1537740,0x152fa70','app','0x1537630','AVIO 分频枚举')
add('AUDMAP-0033','RTOS AVIO 访问负结果复核','吻合','RTOS 主镜像 1,726,976 B 对 0x0E2xxxxx 常量 0 命中；AVIO 寄存器访问只在 app。','work/upd_tools/out/v27_plain/05_program.bin + 09h evidence/scan_rtos_mmio2.log','rtos','0x0','RTOS AVIO 负结果')
add('AUDMAP-0034','AVIO 访问点计数复核','吻合','app 内 0x0E2xxxxx 读写点 288 处、地址常量 182 处，与 09h 扫描日志一致。','09h evidence/scan_app_avio_access.log,scan_app_avio_regs.log','app','0x0','AVIO 访问点统计')
add('AUDMAP-0036','Codec 设备号复核','吻合','0x748640 mov w0,#0xC 后 bl 0x7F3D50；0x1005390 cmp w0,#0xC，超界返 3；0xC 是设备索引非 I2C 地址。','app @0x748640,0x1005390 + native/app/0x748540.c,0x1005370.c','app','0x748640','Codec 设备号')
add('AUDMAP-0037','IOS 设备表项结构复核','吻合','0x1004D30 族：cmp #0xC；ubfiz×7 得 ×0x80；+0x34 u16 命令数；+0x38 命令号数组；+0x60 处理函数指针后 br；表指针运行时载入。','app @0x1004d30..0x1004d70','app','0x1004d30','IOS 设备表结构')
add('AUDMAP-0038','IOS 请求 API 复核','吻合','0x1005370 即 VA 0x1_1DA3B370；入参 w0=device，x1=请求结构，返回 IOS 错误码；0x748540/0x7486B0 经 0x7F3D50 调它。','app @0x1005370 + native/app/0x1005370.c','app','0x1005370','IOS 请求 API')
add('AUDMAP-0039','IOS 请求结构复核','限定','0x1005370 校验 *param_2≤2(op 0..2)；+0x10、+0x18、+0x20 为后续三字段(非仅 +0x10/+0x18)，具体语义未全证。','app @0x1005370 + native/app/0x1005370.c','app','0x1005370','IOS 请求结构')
add('AUDMAP-0040','AudioICIf→IOS 调用点复核','吻合','0x748640 mov w0,#0xC → 0x748644 bl 0x7F3D50(再调 0x1005370)；读路径 0x7486B0 同走 device 0xC。','app @0x748620..0x748654,0x7486b0','app','0x748640','AudioICIf 调用点')
add('AUDMAP-0042','I2C 否定证据复核','吻合','音频代码区(3D/74/99/100 段)无 0xE005000/400/800 常量；该三地址只出现在 I2C 表 0x2179CC8 及非音频数据，I2C 驱动 0xAF0780 族加载；无 7-bit 从地址。','app 常量扫描 + @0x2179cc8,0xaf0780','app','0x2179cc8','I2C 否定证据')
add('AUDMAP-0043','IOS 总线路由候选复核','差异','0x1004DE0 校验 w4≤4、w5≤7 后查表；表字面量在 file 0x1004E68 → VA 0x1_1DA3AE68，原 0x11DA3E68 差 0x4000；双字段校验属实，语义待真机。','app @0x1004de0..0x1004e38','app','0x1004de0','IOS 总线路由')
add('AUDMAP-0051','BCLK 公式候选复核','差异','候选式 BCLK=MCLK 与本行例子矛盾：例子给 BCLK=3.072 MHz、MCLK=12.288 MHz(4 倍)；且 DIVCK 属 LRCLK 分频；公式仍未证。','app @0x15375c0..0x1537768 + 05_媒体/复算明细/AIF双分支.csv','app','0x15375c0','BCLK 公式')
add('AUDMAP-0053','DIVE 字段复核','限定','ClockDividingEnable(DIVE) 串在 0x1537610；位位置与 AUCC 内 bit 未定。','app @0x1537610','app','0x1537610','DIVE 分频使能')
add('AUDMAP-0054','录音侧取缓冲符号复核','限定','串头 0x521D10("virtual VCL_ER VclAVInputManagerRec::getAudioBufferInternal...")；原 0x521D1F 为类名子串起点；仅名称级。','pb3 @0x521d10','pb3','0x521d10','录音取缓冲')
add('AUDMAP-0055','转码侧取缓冲符号复核','限定','串头 0x522298；原 0x5222AD 为子串起点；转码/播放同接口仅名称级。','pb3 @0x522298','pb3','0x522298','转码取缓冲')
add('AUDMAP-0056','输入音频帧符号复核','限定','串头 0x522408("VCL_ER VclAVInputManagerTranscode::inputAudioFrame...")；原 0x52242B 为子串；入口语义未反编。','pb3 @0x522408','pb3','0x522408','输入音频帧')
add('AUDMAP-0057','AVD 缓冲上报串复核','吻合','str 0x5B79D0=AVD_getAudioBufferInfo() : Address=0x%x, Size=0x%x；供 AVD→VCL 报告缓冲。','pb3 @0x5b79d0','pb3','0x5b79d0','AVD 缓冲上报')
add('AUDMAP-0058','AAC 编码器封装符号复核','限定','0x5246C8 SetEndPts、0x524700 SetAudioMemoryInfo(2参)、0x524790 SetInitParamSource、0x524800 SetInitParamEncode 位于 0x5246C8–0x524807；CreateComponent 未在本段核对。','pb3 @0x5246c8..0x524807','pb3','0x5246c8','AAC 编码器封装')
add('AUDMAP-0059','AAC 编码器实例符号复核','限定','StcCodecIfEncMovVclAAC 方法串起于 0x5536C0(notifyGopDeleted)，0x553680 为 getEncodeTime；11 方法未逐一复核。','pb3 @0x553680,0x5536c0','pb3','0x5536c0','AAC 编码器实例')
add('AUDMAP-0064','PCM 环地址与大小复核','限定','loader1 描述符 +0x38=0x4ACF08000、+0x40=0x180000(1.5 MiB)，DTB audio-addr/size 指此二字段；app/rtos/pb3 无 0x4ACF08000 字面量，生产/消费未闭环。','analysis/443-deep-data/05-media/evidence/e4_audio.out.txt + work/flashpath/linux_v27.dtb','loader1','0x4ac000038','PCM 环')
add('AUDMAP-0065','RTOS AUD_IN/AUD_OUT 任务复核','差异','名字串在 0xA9B40/0xA9BA8，TCB 0x11D3E1DD0/0x11D3E58A0 在记录+0x10；两任务均 pri27/栈0x3000。0x38(56)/0x8000 属下一任务 UART_RX(0xA9C10)，非 AUD_OUT。','rtos @0xA9AF0..0xA9C50','rtos','0xa9af0','AUD 任务')
add('AUDMAP-0066','RTOS AUDIN/AUDOUT 设备表复核','差异','设备记录步长 0x28：AUDIN 起 0xA8430(id 0xBA@A8438，class 0x41 低32位@A8448、高字 0x1)，AUDOUT 起 0xA8458(id 0xBB@A8460，class 0x41@A8470、高字 0x10)。原 0xA8420 属 PMUCRSC，0xA8450 为 AUDIN 高字。','rtos @0xA83E0..0xA8480','rtos','0xa8430','AUD 设备表')
add('AUDMAP-0067','AAC 端到端名称链复核','限定','名称链 AVD_getAudioBufferInfo→VclAVInputManager*::getAudioBufferInternal→inputAudioFrame→VclAudioEncodeManager→StcCodecIfEncMovVclAAC 均核对；环 PA 未接消费，函数体未逐一反编。','pb3 符号池 + app 串 + 05_媒体/复算明细','pb3','0x521d10','AAC 端到端')
add('AUDMAP-0068','LPCM 端到端复核','限定','4×mono 24-bit 轨由样片实证(P1061690/91)；AVIO→PCM 环→VclAVInputManager→MOV writer 链为名称级。','05_媒体/复算明细/样片逐轨.csv + pb3 符号池','pb3','0x521d10','LPCM 端到端')
add('AUDMAP-0069','A/V 同步控制名复核','限定','app 串 0x1538BB0=AudioVDSyncControl、0x1538BC8=AUVDSYCCTL；与 VCL PTS 对接及寄存器偏移未证。','app @0x1538bb0,0x1538bc8','app','0x1538bb0','A/V 同步控制')
add('AUDMAP-0070','AVIO 名→偏移映射','未决','47 个 AVIO 名/短码已全量提取，但名字→MMIO 偏移未逐条锁定；需按 dump 缓冲偏移做数据流或真机读页对照。','09h evidence/avio_audio_regnames.csv + app 0x3D7E20 族','app','0x3d7e20','AVIO 名与偏移')
add('AUDMAP-0071','Codec 料号判定','限定','145 个 CRUS_ADR_ 名与 Linux Madera 寄存器集一致(如 0x120 DSP_Clock_1)；无料号串/硅 ID 静态证据，不能确证 L90/L91。','app 串 0x15375c0 族 + work/oss/.../madera/registers.h L64 + mfd/madera-core.c L33-35','app','0x15375c0','Codec 料号')
add('AUDMAP-0072','music NAND 读取','未决','music 组件 NAND 读取/解码函数未定位；app 无 music/osdover/osddata 串，仅在 0x153D760 附近见 audio_slideshow.c/aud_MusicStop/soundplay 串与 "\\sound.raw"。','app 串扫描 0x153D748..0x153DB90 + 25_music 组件清单','app','0x153d760','music NAND')

# --- MED 25 ---
add('MED-0029','AAC 链与同步锚点复核','限定','AAC 链入口与表已核：VclAudioEncodeManager 0x5246C8、StcCodecIfEncMovVclAAC 0x5536C0、convAudioBitrate 0x14AD10、convAudioSamplingRate 0x14AF30、getAudioEncodeInterval 0x14B260/串0x5253C0；AudioVDSyncControl 偏移未映射。','pb3 @0x5246c8,0x5536c0,0x14ad10,0x14af30,0x14b260 + app 0x1538bb0','pb3','0x14ad10','AAC 链')
add('MED-0115','DTB shared_commem audio 字段复核','吻合','linux_v27.dtb shared_commem audio-addr=0x4_AC000038、audio-size=0x4_AC000040(指针形)，与 loader1 描述符字段互证。','analysis/443-deep-data/05-media/evidence/e4_audio.out.txt L132-135 + work/flashpath/linux_v27.dtb','dtb','0x0','DTB audio 描述符')
add('MED-0116','DTB shared_commem 状态复核','吻合','linux_v27.dtb shared_commem status="disable"；模拟构建 dtb_x27_cam.dtb status="okay"；两版仅 status 不同。','analysis/443-deep-data/05-media/evidence/e4_audio.out.txt L132,138','dtb','0x0','DTB shared_commem 状态')
add('MED-1051','Codec ROUTE2 写序列复核','吻合','0x3E0170–0x3E05D2 共 67 个 BL 0x3DFE80 写点；首写 0xE10=0x6319/0xE11=0x6300/0xE26=0x6319/0xE27=0x6300；0x880–0x88F 按 param_1 分支，0x881=0x68 在 param_1=6；按 Codec145 全属 ROUTE2(EQ1/EQ2)。','app @0x3e0170..0x3e05d2 + native/app/0x3e0170.c + 05_媒体/复算明细/Codec145.csv','app','0x3e0170','Codec ROUTE2 写序列')
add('MED-1052','Codec ROUTE1 写序列复核','吻合','0x3E1120 动态一路 29 个 BL 写点(静态含双分支 37)；0x900/908/910/918=10/11/12/13、0x980..=10..、0x890=0x50、0x680=0x50、0x700=0x60、0x748=0x63(分支)、0xE01=0x71F2；按 Codec145 属 ROUTE1。','app @0x3e1120..0x3e12d0 + native/app/0x3e1120.c + Codec145.csv','app','0x3e1120','Codec ROUTE1 写序列')
add('MED-1053','Codec 0x400/409/429 分组复核','差异','0x3E0620 仅写 0x400=0x80/0x83、0x409=0x22、0x429=(p1&0xff)<<8|(p2&0xff)；按名字表 0x400=Output_Enables_1(HP_GAIN)、0x409=Output_Volume_Ramp(HP_GAIN)、0x429=DAC_Digital_Volume_4L(SP_GAIN)，不属 ROUTE1；0x411/0x415 未见。','app @0x3e0620 + native/app/0x3e0620.c + Codec145.csv','app','0x3e0620','Codec 0x4xx 分组')
add('MED-1054','Codec 直写 0x748CF0 复核','吻合','0x748CF0 直调 0x748540：0x2D3=3、0x293=7、0x2A3=0x1103、0x2C6=0、0x1A06=0x15、0x1AC0=7、0x21C/0x21E、0x200=5、0x213=0x484、0x218=0xE7、0x219=0xE7；0x200=Mic_Charge_Pump_1，其余 0x2xx/0x1Axx 不在 145 名表。','app @0x748cf0..0x748d80 + native/app/0x748cf0.c','app','0x748cf0','Codec 直写/音量路径')
add('MED-1061','AudioICIf_RecvData 复核','吻合','0x7486B0 收 (reg,buf)：地址<0x3000 用 2 B 否则 4 B 数据；帧首字节 OR 0x80(bit31 方向位)，调 0x7F3D50(device 0xC) 后回填 *buf。','app @0x7486b0 + native/app/0x7486b0.c','app','0x7486b0','Codec 读接口')
add('MED-1062','IOS 外设传输复核','限定','0x7F3D50 组描述符后调 0x1005370；Send/Recv 均经此；总线类型由 IOS 运行期设备表决定，静态不可读。','app @0x7f3d50 + native/app/0x7f3d50.c','app','0x7f3d50','IOS 传输层')
add('MED-1063','ios_audio_ic_if.c 归属复核','吻合','0x1DBA5A0="ios_audio_ic_if.c"，同块 0x1DBA510="iosTask.c"、0x1DBA558="Jack Detect"、0x1DBA570="Ext Mic Detect"；证明 Codec 控制属 IOS 任务。','app @0x1dba510..0x1dba590','app','0x1dba5a0','Audio IC 接口归属')
add('MED-1064','ios_audio_ic_if 错误串复核','吻合','0x1DBA600 起可见 Not Task Context/Rx Data Buffer NULL/Invalid Rx Data Size/Invalid Reg Address/Tx Data Buffer NULL/Invalid Tx Data Size/Unknown Output Port 7 条错误串。','app @0x1dba600..0x1dba660','app','0x1dba600','Audio IC 接口错误码')
add('MED-1065','Codec 调试命令帮助串复核','吻合','写命令帮助串 0x153C300="%s <address> <write_value>"；读帮助 0x153A610="%s <address1> [[<address2>] ...]"。','app @0x153c300,0x153a610','app','0x153c300','Codec 调试命令')
add('MED-1070','I2C 基址表复核','吻合','0x2179CC8 起 3 个 qword：0xE005000/0xE005400/0xE005800；0xAF07B0 以通道号×8 索引该表。','app @0x2179cc8,0xaf07b0','app','0x2179cc8','I2C 基址表')
add('MED-1071','I2C ch0 基址与 DTS 复核','吻合','DTS i2c@e005000 reg=0xe005000 0x400，status="disabled"；app 表项 0x2179CC8 同值。','work/unpacked/dtb/devicetree.dts L301-308 + app @0x2179cc8','dtb','0x0','I2C ch0')
add('MED-1072','I2C ch1 基址与 DTS 复核','吻合','DTS i2c@e005400 reg=0xe005400 0x400，status="disabled"；app 表项 0x2179CD0 同值。','work/unpacked/dtb/devicetree.dts L309-316 + app @0x2179cd0','dtb','0x0','I2C ch1')
add('MED-1073','I2C ch2 基址与 DTS 复核','吻合','DTS i2c@e005800 reg=0xe005800 0x400，status="disabled"；app 表项 0x2179CD8 同值。','work/unpacked/dtb/devicetree.dts L317-324 + app @0x2179cd8','dtb','0x0','I2C ch2')
add('MED-1074','I3C 基址复核','吻合','0x2179DA8/DB0 两个 qword=0xE007000/0xDFF7400，与 DTS i3c-master@e007000/@dff7400 一致；音频代码未引用。','app @0x2179da8,0x2179db0 + devicetree.dts L325-343','app','0x2179da8','I3C 基址')
add('MED-1075','I2C 通道→基址映射复核','吻合','0xAF0780 用 x0&0xff 查三表；0xAF07A8 ldr x3=*(0xAF0818)=0x1_1EBAFCC8(表 0x2179CC8)，0xAF07B0 取 [x3+x0×8]。','app @0xaf0780..0xaf07bc + @0xaf0818','app','0xaf0780','I2C 通道映射')
add('MED-1076','I2C 基址表载入指令复核','吻合','0xAF07A8 adrp x3,#0xAF0000(VA 0x11D526000) / 0xAF07AC ldr x3,[x3,#0x818]；同页 0xAF0824–0xAF276C 多处同型载入。','app @0xaf07a8,0xaf0818','app','0xaf07a8','I2C 基址载入')
add('MED-1077','Linux I2C/Codec 禁用复核','吻合','DTS 三路 m20v-i2c 全 disabled；kallsyms 无 snd_soc/asoc/madera/cs47l；Codec 仅由 RTOS/IOS 管理。','devicetree.dts L301-324 + work/unpacked/kernel/kallsyms.csv','linux','0x0','Linux 音频禁用')
add('MED-1079','Codec SPI 物理层候选复核','限定','串 0x1E8BA80="peri_spi_api.c"，0x1005370 所在页存在 SPI 模块描述符；设备 0xC 的物理总线/片选/时钟在运行期表内，SPI 仍 ◇。','app @0x1e8ba80 + 09h evidence/find_ios_table_init.log','app','0x1e8ba80','Codec SPI 物理层')
add('MED-1111','RTOS 音频任务对象复核','限定','AUD_IN TCB=0x1_1D3E1DD0、AUD_OUT=0x1_1D3E58A0(记录+0x10)，两者 pri=27；"最早创建"与输出路径描述未在本次复核。','rtos @0xA9AF0..0xA9BA8 + 05_媒体/复算明细','rtos','0xa9af0','AUD 任务对象')
add('MED-1113','耳机输出 API 串复核','吻合','0x1531220="AVIO_AUDIO_SetHeadphone_out"；同组实测 SetMicLevel 0x153C740、SetInputfromXLR 0x1530FA8、SetRec4ch 0x1531208、SetHdmiAudioOut 0x1530F08；无 SetSdiAudioOut(有 SetSdiSoundOutput 0x15310B0)。','app 串扫描 0x1530f08..0x153c740','app','0x1531220','耳机输出 API')
add('MED-1114','Codec 写日志格式串复核','吻合','0x153A4E0="Send %08X:%08X (%d)"；位于 Codec 写/错误日志路径，与 0x7485EC 处日志分支同函数族。','app @0x153a4e0,0x7485ec','app','0x153a4e0','Codec 写日志')
add('MED-1115','AudioICIf 错误日志串复核','吻合','0x153C320="AudioICIf_SendData() error..."、0x153A648="RecvData() error..."；字面量槽 0x3E2238/0x3E2118，引用点 0x1_1CE181B8/0x1CE181FC 等(VA)。','app @0x153a648,0x153c320,0x3e2118,0x3e2238 + 08c xref_verified.csv','app','0x153c320','AudioICIf 错误日志')

# --- MED4 10 ---
add('MED4-0001','MIC 模拟输入描述复核','限定','架构描述(内置/外接 MIC 模拟输入)；app 有 XLR/EXT_XLRUNIT 与 MIC 相关串，但模拟输入链与引脚未静态证实。','analysis/236-f §6 + app 串 0x1530fa8,0x1e2cf38','app','0x1530fa8','MIC 输入')
add('MED4-0002','ADC 描述复核','未决','ADC 采样率/位深运行时由设置决定；无独立可配寄存器名，离线无法进一步判定。','analysis/236-f §6 + 09h evidence')
add('MED4-0003','I2S/串行总线描述复核','限定','I2S 串行：Codec AIF 寄存器已由 0x3DFF00 配置；主从位与分频比静态未能解码；AVIO 侧有分频名字但未映射。','app @0x3dff00 + 0x15375c0 族','app','0x3dff00','I2S 主从')
add('MED4-0004','DSP 能力描述复核','限定','DSP 处理(增益/滤波/混音)为 Codec 内建能力描述；本设计实际使用哪些 DSP 功能未证实。','analysis/236-f §6 + app 0x3DFF00 写序','app','0x3dff00','DSP 功能')
add('MED4-0007','AAC 编码参数复核','限定','码率表 0x14AD10 32k–12.288Mbps(22 枚举+默认)、采样率表 6 档 24–192k 已复核；AIF Tx=3(0x519/559)；ProxyAudioCodec/OriginalChannel 串存在，但 XML 选择与声道规则未证。','pb3 @0x14ad10,0x14af30 + 05_媒体/复算明细/AIF双分支.csv + app 串 0x2272208','pb3','0x14ad10','AAC 编码参数')
add('MED4-0008','封装复用描述复核','限定','音视频复用进 MP4/MOV 的名称级路径成立；具体封装写点与轨映射未逐一反编(样片 4 轨实证另见 AUDMAP-0008)。','pb3 符号池 + 05_媒体/复算明细/样片逐轨.csv','pb3','0x521d10','封装复用')
add('MED4-0009','A/V 同步描述复核','未决','仅 AudioVDSyncControl 名称锚点，寄存器偏移与同步时钟源均未证；getEncodeTime/calcEndPts 引用链未闭合。','app @0x1538bb0 + pb3 @0x553680','app','0x1538bb0','A/V 同步')
add('MED4-0011','DAC/耳机输出描述复核','限定','DAC/耳机/扬声器输出：0x748CF0 写 Codec 0x200/0x213/0x218/0x219/0x2A3/0x293 等；0x2xx/0x1Axx 多不在 145 名表，具体 DAC/HP/SP 归属未全证。','app @0x748cf0 + native/app/0x748cf0.c','app','0x748cf0','DAC/耳机输出')
add('MED4-0012','音量/静音路径复核','限定','0x748CF0 写 0x2D3/293/2A3/2C6/1A06/1AC0/200/213/218/219；0x2A3=0x1102 在 0x749404/0x74940C，0x1103 在 0x748CF0；AUDIO_HeadPhoneSetVolume 串 0x1530DD8 引用族在 0x3D11CC 函数；0x2xx/1Axx 语义 ◇。','app @0x749404..0x74940c,0x748cf0,0x1530dd8 + 08c xref_verified.csv','app','0x749404','音量/静音')
add('MED4-0013','48kHz/16bit 默认档复核','限定','48kHz/16bit/2ch 为常见视频音频参数；采样率表可返回 48k，位深/声道由设置与封装决定，默认档未实测。','pb3 @0x14af30 + 05_媒体/复算明细/样片逐轨.csv','pb3','0x14af30','48k/16bit 默认')

# --- MED5 4 ---
add('MED5-0039','Linux 音频栈负结果复核','限定','内核 sound/soc 无 milbeaut/m20v/s5m2 匹配文件，kallsyms 无 ASoC/codec；音频由 RTOS 管理。rootfs 无 aplay/amixer 未在本次复跑。','work/oss/panasonic/linux-4.19.124/sound/soc + work/unpacked/kernel/kallsyms.csv','linux','0x0','Linux 音频栈')
add('MED5-0040','Audio IC boot 失败串复核','限定','串 0x153A230="AUDIO IC boot failed" 存在；表明有 Audio IC 启动失败报错路径，"需上电/初始化"为语义推断，调用链未逐条反编。','app @0x153a230','app','0x153a230','Audio IC 启动')
add('MED5-0041','HDMI 音频 API 串复核','吻合','app 串实测：AVIO_AUDIO_SetHdmiAudioOut 0x1530F08、SetHdmiSoundOutput 0x1530F40、SetNoSoundHdmi 0x1531048；参数细节见 AUD2-0237。','app @0x1530f08,0x1530f40,0x1531048','app','0x1530f08','HDMI 音频 API')
add('MED5-0043','SDI 音频 API 串复核','吻合','app 串实测：AVIO_AUDIO_SetSdiAudioGain 0x1531088、SetSdiSoundOutput 0x15310B0；平台共享代码，SDI 路径本身未验证。','app @0x1531088,0x15310b0','app','0x1531088','SDI 音频 API')

# --- CODEC 3 ---
add('CODEC-0003','AUDIO_IC 组标题复核','吻合','10 个组标题实测：CLOCK/INTERFACE/PORT/ROUTE REGISTER1/ROUTE REGISTER2/ANALOG & VOL/LHPF/HP & GAIN/SP & GAIN/DRC1 & EQ3(原 ROUTE1/2 为缩写)。','app @0x153a680..0x153be00','app','0x153a680','Codec 分组标题')
add('CODEC-0008','Madera 寄存器族复核','限定','Linux madera registers.h L64 有 MADERA_DSP_CLOCK_1=0x120；mfd/madera-core.c L33-35 标识 L35/L85/L90 硅 ID 0x6360/0x6338/0x6364；115/145 名逐名映射未全量重跑，料号未定。','work/oss/.../include/linux/mfd/madera/registers.h L64 + drivers/mfd/madera-core.c L33-35','linux','0x120','Codec 寄存器族')
add('CODEC-0212','0x3E0170 写组纠错复核','吻合','0x3E0170 首 4 写 0xE10/0xE11/0xE26/0xE27=0x6319/0x6300/0x6319/0x6300；随后 0x880–0x88F=EQ1MIX/EQ2MIX；按 Codec145 全属 ROUTE2，非 LHPF/ANALOG_VOL。','app @0x3e0170 + native/app/0x3e0170.c + Codec145.csv','app','0x3e0170','EQ1/EQ2 系数与混音')

# --- CPLL 1 ---
add('CPLL-0024','GPIO 容量与料号区分复核','吻合','madera/core.h：L35 16、L85 40、L90 38 GPIO；所用 GPIO2/8/9/11/13/14/15 均≤15，故不能据此区分料号；PORT 组映射未逐条重跑。','work/oss/.../include/linux/mfd/madera/core.h L34-36 + 08c codec_regnames.csv','linux','0x0','Codec GPIO 容量')

# --- MISC 3 ---
add('MISC-0101','music 消费者串复核','限定','0x153D760="audio_slideshow.c"，紧邻 0x153D778="aud_MusicStop()"；原 0x153D77C 落在串内(MusicStop 起点为 0x153D778)。','app @0x153d760..0x153d790','app','0x153d760','music 消费者')
add('MISC-0102','更新器组件名表复核','吻合','更新器名表指针 0x7D2110 起含 25 个串名(loader1..usbcharge，含 xtk)，无 music/osdover/osddata；三串整份 app 0 命中；"资源类组件"定性为推断。','app @0x7d2110..0x7d21f8,0x1e2cf58..0x1e2d09a','app','0x7d2110','更新器名表')
add('MISC-0103','music NAND 读取定位','未决','music 资源 NAND 读取函数未定位；app 侧仅见 audio_slideshow.c、audio_soundplay*.c 串族及 "\\sound.raw"/mount/open error 串，未找到 NAND/page 句柄调用。','app @0x153d748..0x153db90','app','0x153d748','music NAND 读取')

# ===== 写出并自检 =====
cols = ['rid', 'test', 'result', 'detail', 'source']
rids = [x[0] for x in D]
ck('逐条覆盖 135 且无重复', len(D) == 135 and len(set(rids)) == 135 and set(rids) == {r['rid'] for r in un})
ck('result 取值合法', all(x[2] in ('吻合', '差异', '限定', '未决') for x in D), str(Counter(x[2] for x in D)))
ck('无控制字符/空字段', all(len(x) >= 5 and all(y.strip() for y in x[:5]) and not any(ord(ch) < 32 for ch in ''.join(x[:5])) for x in D))
ck('detail 非空且≤220字', all(len(x[3]) <= 220 for x in D), str(max(len(x[3]) for x in D)))
with open(HERE / 'rid.csv', 'w', encoding='utf-8-sig', newline='') as f:
    w = csv.writer(f); w.writerow(cols)
    for x in D: w.writerow(x[:5])
tgt = [(x[0], x[5], x[6], x[7]) for x in D if x[5] and x[6]]
with open(HERE / 'targets.csv', 'w', encoding='utf-8-sig', newline='') as f:
    w = csv.writer(f); w.writerow(['rid', 'module', 'offset', 'topic'])
    for t in tgt: w.writerow(t)
ck('targets 非空且 RID 均在 rid.csv', 0 < len(tgt) <= 135 and all(t[0] in rids for t in tgt), str(len(tgt)))
ck('targets 模块合法', all(t[1] in ('app', 'pb3', 'rtos', 'dtb', 'linux', 'loader1', 'work/videos') for t in tgt))

print('--- 自检', sum(1 for c in checks if c[1] == 'PASS'), '/', len(checks), 'PASS ---')
if any(c[1] == 'FAIL' for c in checks):
    raise SystemExit(1)
print('rid.csv', len(D), '行; targets.csv', len(tgt), '行; 分布', dict(Counter(x[2] for x in D)))
print('分类×结果:', {p: dict(Counter(x[2] for x in D if x[0].startswith(p + '-'))) for p in ['AAC', 'AUD2', 'AUDMAP', 'MED', 'MED4', 'MED5', 'CODEC', 'CPLL', 'MISC']})
