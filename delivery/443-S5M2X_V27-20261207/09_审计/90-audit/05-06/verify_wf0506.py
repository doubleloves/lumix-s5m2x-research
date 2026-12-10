#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""verify_wf0506.py — AUD-05/06 只读复核（S5M2X V2.7）

对象：work/compress_pr_app.bin（app）、work/unpacked/rtos/rtos.bin（program#0）、
      work/upd_tools/out/v27_plain/18_eep_fix.bin、00-base/master_rows.csv 的 WF05/WF06 行。
核对：SDM 24 项、40B 描述符、TG 79 索引/78 记录/103 VFR、ims 14+12、CE 面积 14-bit、
      LTM/R2Y 表（rtos+0x135xxx）、3D LUT 指针表、CNR 窗口、类小表/扩展块锚点。
只读；不写 app/源 rows；输出 evidence.txt 到本目录。
"""
import csv
import hashlib
import struct
import sys

sys.stdout.reconfigure(encoding="utf-8")
ROOT = r"<workdir>"
APP = ROOT + r"\work\compress_pr_app.bin"
RTOS = ROOT + r"\work\unpacked\rtos\rtos.bin"
EEP = ROOT + r"\work\upd_tools\out\v27_plain\18_eep_fix.bin"
MASTER = ROOT + r"\analysis\443-data\00-base\master_rows.csv"
OUT = ROOT + r"\analysis\443-data\90-audit\05-06\evidence.txt"
BASE = 0x1_1CA36000
RTBASE = 0x1_0F926000
L = []


def p(s=""):
    L.append(s)


app = open(APP, "rb").read()
rtos = open(RTOS, "rb").read()
eep = open(EEP, "rb").read()
u8 = lambda b, o: b[o]
u16 = lambda b, o: struct.unpack_from("<H", b, o)[0]
s16 = lambda b, o: struct.unpack_from("<h", b, o)[0]
u32 = lambda b, o: struct.unpack_from("<I", b, o)[0]
u64 = lambda b, o: struct.unpack_from("<Q", b, o)[0]
a16 = lambda o: u16(app, o)
a32 = lambda o: u32(app, o)
a64 = lambda o: u64(app, o)
r32 = lambda o: u32(rtos, o)

p("# AUD-05/06 只读复核输出")
p("app  = %s  %d B  sha256=%s" % (APP, len(app), hashlib.sha256(app).hexdigest()[:16]))
p("rtos = %s  %d B  sha256=%s" % (RTOS, len(rtos), hashlib.sha256(rtos).hexdigest()[:16]))
p("eep  = %s  %d B  sha256=%s" % (EEP, len(eep), hashlib.sha256(eep).hexdigest()[:16]))
p("口径：app VA = file + 0x1_1CA36000；PA = VA + 0x3_00000000；RTOS VA = file + 0x1_0F926000")
p()

# ---------------- 1. SDM 24 ----------------
SDM0, SDMN, SDMSZ = 0x20C3120, 24, 0xC0
PTR = 0x20C4320
DESC = 0x20C44B0
p("== 1. SDM：24 项结构体 + 指针表 + 40B 描述符 ==")
p("指针表 file 0x%X（24×16 B，按 id 索引）" % PTR)
ptrs = []
for i in range(24):
    e = PTR + 16 * i
    sid, pad, sptr = a32(e), a32(e + 4), a64(e + 8)
    slot = (sptr - (BASE + SDM0)) // SDMSZ
    ptrs.append((sid, sptr, slot))
    p("  id=%2d entry_id=%2d pad=%d ptr_file=0x%X slot=%d %s" % (
        i, sid, pad, sptr - BASE, slot, "OK" if sid == i and 0 <= slot < 24 else "BAD"))
p("  entry_id==下标 24/24：%s；slot 是 0..23 的置换：%s" % (
    all(x[0] == i for i, x in enumerate(ptrs)),
    sorted(x[2] for x in ptrs) == list(range(24))))

FO = {"H_win": 0x14, "H_start": 0x16, "V_start": 0x18, "V_win": 0x1A,
      "row_pre": 0x1C, "H_total": 0x1E, "H_start2": 0x20, "V_start2": 0x22,
      "h": 0x24, "v": 0x26, "h2": 0x28, "v2": 0x2A, "H_total2": 0x34, "V_total": 0x36,
      "row_off": 0x3C, "Hact": 0x3E, "Vact": 0x40, "H_act_half": 0x42,
      "crop0": 0x44, "crop1": 0x46, "buf_h": 0x82, "class": 0x84, "stride": 0x88,
      "w8c": 0x8C, "w8e": 0x8E, "w90": 0x90, "w9e": 0x9E}
sdm = {}
for i, sptr, slot in ptrs:
    fo = sptr - BASE
    d = {"file": fo, "slot": slot}
    for k, off in FO.items():
        d[k] = a16(fo + off)
    d["desc"] = a64(fo + 0x08)
    d["sensor_type"] = a16(fo + 0x10)
    d["conv68"] = a64(fo + 0x68)
    d["conv70"] = a64(fo + 0x70)
    d["tail"] = [a16(fo + 0xA0 + 2 * j) for j in range(14)]
    sdm[i] = d
p("  24 项直读（id slot file H_win V_win h v Hact Vact class stride desc）")
for i in range(24):
    d = sdm[i]
    p("  %2d %3d 0x%06X %5d %5d %2d %2d %5d %5d %3d %5d 0x%X" % (
        i, d["slot"], d["file"], d["H_win"], d["V_win"], d["h"], d["v"],
        d["Hact"], d["Vact"], d["class"], d["stride"], d["desc"]))
p("  恒等式：H_win*h∈{4164,6084}=%s；Hact*h∈{4160,6060,6064}=%s；class∈{11,12,14}=%s" % (
    all(d["H_win"] * d["h"] in (4164, 6084) for d in sdm.values()),
    all(d["Hact"] * d["h"] in (4160, 6060, 6064) for d in sdm.values()),
    all(d["class"] in (11, 12, 14) for d in sdm.values())))
p("  尾部 tail[14] 非零项：%s" % [(i, d["tail"]) for i, d in sdm.items() if any(d["tail"])])
p("  SDM10：file 0x%X slot=%d" % (sdm[10]["file"], sdm[10]["slot"]))
p("  单条 SDM 结构大小 0xC0，24 项占 0x%X B；结构体数组 [0x%X,0x%X)" % (
    24 * SDMSZ, SDM0, SDM0 + 24 * SDMSZ))

p()
p("40B 描述符 file 0x%X（24×0x28，按 slot）" % DESC)
descs = []
for slot in range(24):
    e = DESC + 0x28 * slot
    descs.append((a64(e), a64(e + 8), a64(e + 0x10), a64(e + 0x18), a64(e + 0x20)))
p("  class_ptr 唯一值：%s" % sorted(set(hex(d[0]) for d in descs)))
p("  gate 全 0：%s" % all(d[1] == 0 for d in descs))
p("  bigcfg 24 项唯一、相邻差 0x530：%s" % (
    len(set(d[2] for d in descs)) == 24 and
    all(d[2] - descs[i - 1][2] == 0x530 for i, d in enumerate(descs) if i)))
p("  timing_ptr 全同：%s；area_ptr 全同：%s" % (
    len(set(d[3] for d in descs)) == 1, len(set(d[4] for d in descs)) == 1))
area_fo = descs[0][4] - BASE
p("  area 模板 file 0x%X 32 B：%s" % (area_fo, app[area_fo:area_fo + 32].hex()))
p("  共享时序头 file 0x%X 前 0x38 B：%s" % (descs[0][3] - BASE, app[descs[0][3] - BASE:descs[0][3] - BASE + 0x38].hex()))

# 对照 master SEN2-* 字段行
rows = list(csv.DictReader(open(MASTER, encoding="utf-8-sig")))
wf = [r for r in rows if r["workflow"] in ("WF05", "WF06")]
import re
n_ok = n_bad = n_skip = 0
bad = []
for r in wf:
    m = re.match(r"SDM\[(\d+)\]\.(\w+)$", r["register"].strip())
    if not m:
        continue
    i, fld = int(m.group(1)), m.group(2)
    if fld not in FO or i not in sdm:
        n_skip += 1
        continue
    try:
        val = int(r["value"].strip(), 0)
    except ValueError:
        n_skip += 1
        continue
    if sdm[i][fld] == val:
        n_ok += 1
    else:
        n_bad += 1
        bad.append((r["rid"], r["register"], val, sdm[i][fld]))
p("  master SDM[x].field 行对照：OK %d / BAD %d / SKIP %d" % (n_ok, n_bad, n_skip))
for b in bad:
    p("    BAD %s %s master=%s read=%s" % b)
# 摘要行
sum_ok = sum_bad = 0
for r in wf:
    if not r["meaning"].startswith("SDM id=") or "class=" not in r["meaning"]:
        continue
    i = int(re.search(r"id=(\d+)", r["meaning"]).group(1))
    d = sdm[i]
    checks = {
        "class": int(re.search(r"class=(\d+)", r["meaning"]).group(1)),
        "H_win": int(re.search(r"H_win=(\d+)", r["meaning"]).group(1)),
        "V_win": int(re.search(r"V_win=(\d+)", r["meaning"]).group(1)),
        "h": int(re.search(r" h=(\d+)", r["meaning"]).group(1)),
        "v": int(re.search(r" v=(\d+)", r["meaning"]).group(1)),
        "Hact": int(re.search(r"Hact=(\d+)", r["meaning"]).group(1)),
        "Vact": int(re.search(r"Vact=(\d+)", r["meaning"]).group(1)),
    }
    ok = all(d[k] == v for k, v in checks.items())
    sum_ok += ok
    sum_bad += not ok
    if not ok:
        p("    BAD %s %s" % (r["rid"], {k: (v, d[k]) for k, v in checks.items() if d[k] != v}))
p("  master SDM 摘要行对照：OK %d / BAD %d" % (sum_ok, sum_bad))

# ---------------- 2. TG ----------------
p()
p("== 2. TG：索引 79 + 记录 78 + VFR 103 + 哨兵 ==")
IDX, VFR, REC = 0x20C4870, 0x20C4D60, 0x20BD1B0
idx = []
for i in range(79):
    e = IDX + 16 * i
    idx.append((i, a32(e), a32(e + 4), a64(e + 8)))
p("  索引 79 条（idx0..78）file 0x%X..0x%X；idx78 = mode=%d fps=%d ptr_file=0x%X（终止项）" % (
    IDX, IDX + 16 * 79, idx[78][1], idx[78][2], idx[78][3] - BASE))
p("  索引 ptr 唯一记录数（含终止项）：%d；不含 idx78：%d" % (
    len(set(x[3] for x in idx)), len(set(x[3] for x in idx[:78]))))
vfr = []
for i in range(103):
    e = VFR + 24 * i
    vfr.append((i, a32(e), a32(e + 4), a64(e + 8), a64(e + 16)))
p("  VFR 103 条 file 0x%X..0x%X" % (VFR, VFR + 24 * 103))
sen = VFR + 24 * 103
p("  VFR 哨兵 file 0x%X：mode=%d fps=%d p1=0x%X p2=0x%X" % (
    sen, a32(sen), a32(sen + 4), a64(sen + 8), a64(sen + 16)))
p("  边界证明：0x%X + 79×16 = 0x%X == VFR 首地址 0x%X" % (IDX, IDX + 79 * 16, VFR))
p("  VFR[0] 按 16B 索引格式解：mode=%d fps=%d ptr_file=0x%X（=p1，故旧扫描多出第 80 条）" % (
    a32(VFR), a32(VFR + 4), a64(VFR + 8) - BASE))
p("  条目总数：79 索引 + 103 VFR = %d（其中 idx78 为 mode=24 终止项；可用 (mode,fps)=78+103=181）" % (79 + 103))

def fps_calc(hd, hd2, vd):
    return 96000.0 * 1000.0 * 100.0 / (hd * vd)

stat = []
for i, mode, fps, pp in idx[:78]:
    if fps == 0:
        continue
    fo = pp - BASE
    hd, hd2, vd = a16(fo + 8), a16(fo + 0xA), a16(fo + 0xC)
    stat.append(("idx%d" % i, mode, fps, fps_calc(hd, hd2, vd), pp - BASE))
for i, mode, fps, p1, p2 in vfr:
    if fps == 0:
        continue
    fo = p2 - BASE
    hd, hd2, vd = a16(fo), a16(fo + 2), a16(fo + 4)
    stat.append(("vfr%d" % i, mode, fps, fps_calc(hd, hd2, vd), p2 - BASE))
ok = [s for s in stat if abs(s[3] - s[2]) / s[2] < 0.01]
out = [s for s in stat if abs(s[3] - s[2]) / s[2] >= 0.01]
p("  fps 自洽：fps>0 共 %d 条；<1%% 共 %d；越界 %d" % (len(stat), len(ok), len(out)))
for s in out:
    p("    越界 %s mode=%d stored=%d calc=%.2f (%.2f%%)" % (
        s[0], s[1], s[2], s[3], (s[3] - s[2]) / s[2] * 100))

# ---------------- 3. ims ----------------
p()
p("== 3. ims：map 24 + 22 描述符 + 14 张主表 ==")
MAP, JUMP, DESCS = 0x20BADC8, 0x1DB73C0, 0x1DB9D40
mp = [app[MAP + i] for i in range(24)]
p("  map[0..23] = %s" % " ".join("%02X" % x for x in mp))
p("  map 不同 preset 数 = %d；preset 集合 = %s" % (len(set(mp)), sorted(set(mp))))
p("  preset 跳转表 file 0x%X（26×s16）：%s" % (JUMP, [s16(app, JUMP + 2 * i) for i in range(26)]))
tabs = []
for i in range(22):
    e = DESCS + 16 * i
    cnt, ptr = a64(e), a64(e + 8)
    tabs.append((i, cnt, ptr - BASE))
main = [t for t in tabs if t[1] >= 100]
p("  ims 描述符 22 项：%s" % [(t[0], t[1]) for t in tabs])
p("  主表 %d 张：%s；合计 %d 条" % (
    len(main), [(t[1], hex(t[2])) for t in main], sum(t[1] for t in main)))
tot = 0
vmax = 0
vzero = 0
vge = 0
for _, cnt, fo in main:
    tot += cnt
    for k in range(cnt):
        v = u16(app, fo + 4 * k + 2)
        vmax = max(vmax, v)
        vzero += (v == 0)
        vge += (v >= 256)
p("  合计 {reg,val} = %d；val max=%d；val==0 共 %d；val>=256 共 %d" % (tot, vmax, vzero, vge))

# ---------------- 4. CE 面积 ----------------
p()
p("== 4. CE 输入面积 14-bit ==")
area_fo = descs[0][4] - BASE
p("  area 模板 file 0x%X：enable[4]=%s pos[4]=%s size[4]=%s" % (
    area_fo, [a32(area_fo + 4 * i) for i in range(4)],
    [a16(area_fo + 0x10 + 2 * i) for i in range(4)],
    [a16(area_fo + 0x18 + 2 * i) for i in range(4)]))
import capstone
md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
p("  0x1087950 前 0x60 字节反汇编（找 bfxil/位宽）：")
for ins in md.disasm(app[0x1087950:0x1087950 + 0x60], BASE + 0x1087950):
    p("    %06X  %-8s %s" % (ins.address - BASE, ins.mnemonic, ins.op_str))
p("  0x1087970 前 0x40 字节反汇编（4 矩形写者）：")
for ins in md.disasm(app[0x1087970:0x1087970 + 0x40], BASE + 0x1087970):
    p("    %06X  %-8s %s" % (ins.address - BASE, ins.mnemonic, ins.op_str))
p("  CE 面积寄存器：pos=0x16000C54+ch*0x200；size=0x16000C58+ch*0x200（MMIO，VA=PA）")

# ---------------- 5. LTM / R2Y 表（RTOS） ----------------
p()
p("== 5. LTM/R2Y 表（program#0 rtos）+ 归属 ==")
for name, off, n, elem in [("R2Y deknee", 0x135230, 257, 2), ("LTM knee", 0x135860, 257, 2),
                           ("LTM YLOG", 0x135A90, 512, 4), ("LTM YLOG 副本", 0x1362A0, 512, 4),
                           ("MAP YLOG A", 0x136AB0, 257, 2), ("MAP YLOG B", 0x136EC0, 257, 2)]:
    blob = rtos[off:off + n * elem]
    p("  %-12s file 0x%06X VA 0x%X  %d×%dB  sha256=%s" % (
        name, off, RTBASE + off, n, elem, hashlib.sha256(blob).hexdigest()[:16]))
p("  YLOG 主表范围 0x%X..0x%X；0x135AB0 是否落在表内：%s（+0x%X）" % (
    0x135A90, 0x135A90 + 512 * 4, 0x135A90 <= 0x135AB0 < 0x135A90 + 512 * 4, 0x135AB0 - 0x135A90))
p("  YLOG 副本范围 0x%X..0x%X；0x135EC0 是否落在主表内：%s" % (
    0x1362A0, 0x1362A0 + 512 * 4, 0x135A90 <= 0x135EC0 < 0x135A90 + 512 * 4))
p("  0x135A90 与 0x1362A0 内容相同：%s" % (rtos[0x135A90:0x135A90 + 512 * 4] == rtos[0x1362A0:0x1362A0 + 512 * 4]))
p("  0x135A90 → VA 0x%X；0x1362A0 → VA 0x%X；0x136AB0 → VA 0x%X；0x136EC0 → VA 0x%X" % (
    RTBASE + 0x135A90, RTBASE + 0x1362A0, RTBASE + 0x136AB0, RTBASE + 0x136EC0))
p("  deknee 前后值：%s ... %s；knee 前后值：%s ... %s" % (
    [r32(0x135230 + 2 * k) for k in (0, 1, 2)], [r32(0x135230 + 2 * 255)],
    [r32(0x135860 + 2 * k) for k in (0, 1, 2)], [r32(0x135860 + 2 * 255)]))
p("  YLOG 前 8 值：%s" % [r32(0x135A90 + 4 * k) for k in range(8)])
p("  MAP A 前 8 值：%s；MAP B 前 8 值：%s" % (
    [r32(0x136AB0 + 2 * k) for k in range(8)], [r32(0x136EC0 + 2 * k) for k in range(8)]))

# ---------------- 6. 3D LUT 指针表 ----------------
p()
p("== 6. 3D LUT 指针表 ==")
LUT = 0x827BD0
ptr36 = [a64(LUT + 8 * i) for i in range(37)]
p("  file 0x%X 起 37×u64（36+1 越界）：" % LUT)
for i in range(37):
    p("    [%02d] 0x%X (file 0x%X)%s" % (i, ptr36[i], ptr36[i] - BASE, "  <-- 第37项" if i == 36 else ""))
p("  旧起点 0x827C40 相对正确起点 = +0x%X（表内第 %d 个 u64）" % (0x827C40 - LUT, (0x827C40 - LUT) // 8))
p("  旧口径 18 组×u64 从 0x827C40 起会漏掉前 %d 个指针，并把 0x827CF0 当表尾" % ((0x827C40 - LUT) // 8))
p("  V-Log id7 三平面 = [%s]" % [hex(ptr36[21 + j]) for j in range(3)])

# ---------------- 7. eep / CNR ----------------
p()
p("== 7. eep_fix / CNR 关键值 ==")
p("  +0x144AC = %d；+0x17B20 = %d；+0x17B28 = %d" % (
    u16(eep, 0x144AC), u8(eep, 0x17B20), u8(eep, 0x17B28)))
p("  CNR 窗口 0xD800..0xE800 = %d B" % (0xE800 - 0xD800))
cnr = [u16(eep, 0xD800 + 2 * k) for k in range(71)]
p("  CNR 主记录半字[0..9] = %s" % cnr[:10])
p("  CNR 主记录半字[32..39] = %s" % cnr[32:40])
p("  +0xE71E k = %d" % u16(eep, 0xE71E))
p("  分区算术：994+2772+104+2+198+26 = %d" % (994 + 2772 + 104 + 2 + 198 + 26))

# ---------------- 8. 类小表 / 扩展块 / 名称表锚点 ----------------
p()
p("== 8. 类小表、TG 扩展块、LVDS 名表锚点 ==")
cls = 0x20C5D50
p("  类小表 file 0x%X 16×u32 = %s" % (cls, [a32(cls + 4 * i) for i in range(16)]))
p("  类小表值域 = 0x%X..0x%X" % (min(a32(cls + 4 * i) for i in range(16)),
                                max(a32(cls + 4 * i) for i in range(16))))
ext = 0x20BDDE0
p("  TG 扩展块 file 0x%X 首 0x40 B = %s" % (ext, app[ext:ext + 0x40].hex()))
p("  24×0x378 = 0x%X B" % (24 * 0x378))
for off in (0xF144F0, 0xF17330, 0xF1A170, 0xF1CFB0):
    blob = app[off:off + 64]
    s = "".join(chr(c) if 32 <= c < 127 else "." for c in blob)
    p("  名表 file 0x%X：%s" % (off, s))
# 数据区中的指针引用（类小表 / 扩展块）
for name, val in [("类小表 0x11EAFBD50", 0x11EAFBD50), ("扩展块0 0x11EAF3DE0", 0x11EAF3DE0)]:
    hits = []
    start = 0
    needle = struct.pack("<Q", val)
    while True:
        j = app.find(needle, start)
        if j < 0:
            break
        hits.append(hex(j))
        start = j + 1
    p("  %s 在 app 内作为 u64 出现的 file 偏移：%s" % (name, hits[:20]))

# ---------------- 9. 关键函数反汇编锚点 ----------------
p()
p("== 9. 关键函数锚点 ==")
for label, fo, size in [("TG 查表 0x9823D0", 0x9823D0, 0x90),
                        ("TG 合成 0x9829A0", 0x9829A0, 0x60),
                        ("描述符消费者 0x97CF90", 0x97CF90, 0x80),
                        ("CE LVDS init 0x10100E0", 0x10100E0, 0x80),
                        ("CE packer 0x108BA90", 0x108BA90, 0x60),
                        ("ims handler 0x97A49C", 0x97A49C, 0x100)]:
    p("  == %s ==" % label)
    for ins in md.disasm(app[fo:fo + size], BASE + fo):
        p("    %06X  %-8s %s" % (ins.address - BASE, ins.mnemonic, ins.op_str))

open(OUT, "w", encoding="utf-8").write("\n".join(L) + "\n")
print("wrote", OUT, len(L), "lines")
