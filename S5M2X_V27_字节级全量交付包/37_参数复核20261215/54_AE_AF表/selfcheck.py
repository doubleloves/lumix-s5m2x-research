# -*- coding: utf-8 -*-
"""54 自检：rid.csv/targets.csv 完整性 + 关键字节/指令/报告断言（离线只读）。"""
import csv, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
APP = os.path.join(ROOT, 'work', 'compress_pr_app.bin')
MODEL = os.path.join(ROOT, 'work', 'emus5m2x', 's5m2.c')
R226 = os.path.join(ROOT, 'analysis', '226-镜头协议逆向与AF跑通.md')
R227 = os.path.join(ROOT, 'analysis', '227-AF任务创建条件与喂帧.md')
B = 0x11CA36000
RIDS = ['AF-0013','AF2-0014','AF2-0015','AF2-0007','AF4-0334','AF4-0335','AF5-0030','AF4-0287']
d = open(APP, 'rb').read()
ok = True
def chk(cond, msg):
    global ok
    print(('OK  ' if cond else 'FAIL'), msg)
    ok &= bool(cond)
def u32(o): return struct.unpack_from('<I', d, o)[0]
def u64(o): return struct.unpack_from('<Q', d, o)[0]
def bl_target(o):
    w = u32(o)
    if (w & 0xFC000000) != 0x94000000: return None
    imm = w & 0x03FFFFFF
    if imm & 0x02000000: imm -= 0x04000000
    return o + imm * 4
def bl_callers(tf):
    return [o for o in range(0, len(d) - 3, 4) if bl_target(o) == tf]

with open(os.path.join(HERE, 'rid.csv'), encoding='utf-8-sig') as f:
    rows = list(csv.DictReader(f))
chk(len(rows) == 8 and {r['rid'] for r in rows} == set(RIDS), 'rid.csv 8 RID 覆盖')
chk(list(rows[0].keys()) == ['rid', 'test', 'result', 'detail', 'source'], 'rid.csv 五列')
chk(all(r['result'] in ('吻合', '限定', '未决', '差异') for r in rows), 'result 取值合法')
chk({r['rid']: r['result'] for r in rows}['AF4-0287'] == '差异', 'AF4-0287 因 R227 反证判差异')
chk(all(r['detail'].strip() for r in rows), '每条均有 detail/已扫范围')
with open(os.path.join(HERE, 'targets.csv'), encoding='utf-8-sig') as f:
    tg = list(csv.DictReader(f))
chk(list(tg[0].keys()) == ['rid', 'module', 'offset', 'topic'], 'targets.csv 四列')
chk({r['rid'] for r in tg} == set(RIDS), 'targets.csv 覆盖 8 RID')

# 0xACDFB0 / CE_STAT_AEAWB_Ctrl
chk(d[0xACDFB0:0xACDFB4] == bytes.fromhex('f353baa9'), '0xACDFB0 函数序言 stp x19,x20,[sp,#-0x60]!')
chk(bl_callers(0xACDFB0) == [0xcda010, 0xcda654], '0xACDFB0 全 app 仅 2 调用点 0xcda010/0xcda654')
chk(u64(0xACE680) == B + 0x2172428 and d[0x2172428:0x2172450].startswith(b'../camera_element/stat/src/ce_stat.c'), '0xACE680 → ce_stat.c 串')
chk(u64(0xACE688) == B + 0x216F6B0 and b'CE_STAT_AEAWB_Ctrl: unit_num' in d[0x216F6B0:0x216F720], '0xACE688 → CE_STAT_AEAWB_Ctrl: unit_num 串')
chk(u64(0xACE690) == 0x1178B01C0, '0xACE690 → 单元状态对象 0x1178B01C0')
chk(u64(0xACE698) == B + 0x216F6E0 and b'detect_mode' in d[0x216F6E0:0x216F750], '0xACE698 → detect_mode 串')
chk(u64(0xACE6A0) == B + 0x216F710 and b'awb_taget' in d[0x216F710:0x216F780], '0xACE6A0 → awb_taget 串')
chk(u64(0xACE6A8) == B + 0x216F740 and b'window_mode' in d[0x216F740:0x216F7B0], '0xACE6A8 → window_mode 串')
# 调用点返回值消费：cbnz w0 / cbz w0
chk((u32(0xcda014) & 0x7F000000) == 0x35000000, '0xcda014 cbnz w0（错误出口）')
chk((u32(0xcda658) & 0x7F000000) == 0x34000000, '0xcda658 cbz w0（继续）')
# 调用链
chk(bl_callers(0xCD9BD0) == [0xcdf40c], '0xCD9BD0 唯一调用者 0xcdf40c')
chk(bl_target(0xcdf40c) == 0xCD9BD0, '0xcdf40c bl 0x11D70DBD0')
chk(bl_target(0xcda010) == 0xACDFB0 and bl_target(0xcda654) == 0xACDFB0, '两调用点确指 0xACDFB0')
chk(u64(0xCDC020) == 0x117B52470, '0xCDC020 → 配置对象表 0x117B52470')
chk(d.count(struct.pack('<Q', 0x117B52470)) == 3, '0x117B52470 仅 3 处 qword 引用（0xCDC020/0xCDEF08/0xCE0048）')
# 子函数
chk([hex(x) for x in bl_callers(0x109C100)] == ['0xace184'], '0x11DAD2100 调用点 0xace184')
chk(bl_callers(0x1090B30) == [0xace4b0, 0xad2410], '0x11DAC6B30 调用点 0xace4b0/0xad2410')
# iefw 侧名串
chk(b'Isp_common_StatAeAwb' in d and b'Isp_common_calcStatAeAwb' in d, 'iefw Isp_common_StatAeAwb/calcStatAeAwb 名串')
chk(u64(0xCE0228) == B + 0x2192FC0 and d[0x2192FC0:0x2192FD4] == b'Isp_common_StatAeAwb', '0xCE0228 → Isp_common_StatAeAwb 名串指针')
# PD/AF 表
chk(u64(0x38A0F8) == B + 0x1500CE0, '0x38A0F8 → 0x1500CE0（6×20 B 表）')
chk([u32(0x1500DC0 + i * 20) for i in range(7)] == list(range(7)), '0x1500DC0 首列 0..6（7 项 PD 模式表）')
chk([u32(0x1500CE0 + i * 4) for i in range(6)] == [4, 0, 0, 6, 5, 4], '0x1500CE0 u32[0..5] = [4,0,0,6,5,4]')
chk((u32(0x38A05C) & 0xFFC00000) == 0xB9000000 and ((u32(0x38A05C) >> 10) & 0xFFF) * 4 == 0xB8 and ((u32(0x38A05C) >> 5) & 0x1F) == 19 and (u32(0x38A05C) & 0x1F) == 0, '0x38A05C = str w0,[x19,#0xB8]')
chk((u32(0x9370DC) & 0xFFC00000) == 0xB9400000 and ((u32(0x9370DC) >> 10) & 0xFFF) * 4 == 0xD3C and (u32(0x9370DC) & 0x1F) == 23 and ((u32(0x9370DC) >> 5) & 0x1F) == 0, '0x9370DC = ldr w23,[x0,#0xD3C]')
chk((u32(0x9370E0) & 0xFFC00000) == 0xB9400000 and ((u32(0x9370E0) >> 10) & 0xFFF) * 4 == 0xD40 and (u32(0x9370E0) & 0x1F) == 28 and ((u32(0x9370E0) >> 5) & 0x1F) == 0, '0x9370E0 = ldr w28,[x0,#0xD40]')
chk((u32(0x93710C) & 0xFFC00000) == 0xB9400000 and ((u32(0x93710C) >> 10) & 0xFFF) * 4 == 0xD64 and (u32(0x93710C) & 0x1F) == 0 and ((u32(0x93710C) >> 5) & 0x1F) == 1, '0x93710C = ldr w0,[x1,#0xD64]')
chk(b'IO_PRO.STAT.AF[0].AFMAIN[0].AFMTRXRR.word' in d, 'IO_PRO.STAT.AF/AFWIN 字段名表存在')
# MICON / 菜单串负结果
chk(d.count(b'MICON') == 0, 'app 无 MICON 串')
chk(d.count(b'AF-S') == 0 and d.count(b'AF-C') == 0, 'app 无 AF-S/AF-C 菜单标签串')
chk(d[0x20B8108:0x20B8130].startswith(b'sub_micon_ctrl_add.c'), 'app 0x20B8108 = sub_micon_ctrl_add.c 源名')
# 模型与报告
mt = open(MODEL, encoding='utf-8', errors='replace').read()
chk('s5m2_camera_dpad_adc[] = { 0, 0x610, 0x2e2, 0x96a }' in mt, '模型 dpad ADC 表含 0x2e2/0x96a')
chk('Neutral three-position control' in mt and '[1] = 0x800' in mt, '模型 ADC[1] 0x800 = Neutral three-position control')
r226 = open(R226, encoding='utf-8', errors='replace').read()
r227 = open(R227, encoding='utf-8', errors='replace').read()
chk('0x2e2/0x800/0x96a' in r226 and '极可能就是' in r226, 'R226 §6.3 原始推断（◇）')
chk('ADC[1] 不是 AF-S/AF-C/MF 三档开关' in r227 and '逐字节相同' in r227, 'R227 §7.1/#5 反证')
print('\nSELFCHECK', 'PASS' if ok else 'FAIL')
sys.exit(0 if ok else 1)
