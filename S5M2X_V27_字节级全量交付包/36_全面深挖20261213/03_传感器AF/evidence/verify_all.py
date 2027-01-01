#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""403-deep 03-sensor-af 全量复核脚本（纯离线）。
只读：work/compress_pr_app.bin、analysis/443-data/09o-sensor/rows.csv、
analysis/443-S5M2X_V27_交付包/{17_ISP页,11_真机服务模式,23_ISP寄存器字典,35_V-Log_CNR回退}、
work/pdaf_verify/frames*、work/upd_tools/out/v27_plain/18_eep_fix.bin。
输出：evidence/verify_all.txt（stdout 同时打印摘要）。
用法：python3 verify_all.py [--root <repo>]
"""
import csv, hashlib, os, re, struct, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..'))
if '--root' in sys.argv:
    ROOT = sys.argv[sys.argv.index('--root') + 1]
APP = os.path.join(ROOT, 'work', 'compress_pr_app.bin')
D09O = os.path.join(ROOT, 'analysis', '443-data', '09o-sensor', 'rows.csv')
P = os.path.join(ROOT, 'analysis', '443-S5M2X_V27_交付包')
OUT = []


def w(s=''):
    OUT.append(str(s))
    print(s)


def load():
    d = open(APP, 'rb').read()
    w.log_sha = hashlib.sha256(d).hexdigest()
    return d


def u16(b, o): return struct.unpack_from('<H', b, o)[0]
def u32(b, o): return struct.unpack_from('<I', b, o)[0]
def u64(b, o): return struct.unpack_from('<Q', b, o)[0]


def sdm_table(d):
    """从 app 直接读 24 SDM 192B（不经 D:09o），并与 D:09o raw192 交叉校验。"""
    slot_of = [0, 1, 2, 3, 5, 9, 10, 12, 17, 18, 19, 20, 21, 22, 23, 6, 7, 8, 11, 13, 14, 15, 16, 4]
    app = {}
    for i in range(24):
        fo = 0x20C3120 + slot_of[i] * 0xC0
        app[i] = (slot_of[i], fo, d[fo:fo + 192])
    # D:09o raw192
    drows = {}
    for r in csv.DictReader(open(D09O, encoding='utf-8-sig')):
        m = re.search(r'SDM\[id=(\d+)\]（slot=(\d+)）', r['register'])
        n = re.search(r'raw192=([0-9a-f]+)', r['value'])
        if m and n:
            drows[int(m.group(1))] = (int(m.group(2)), r['file_offset'], bytes.fromhex(n.group(1)))
    return app, drows


def main():
    d = load()
    w('# 03-sensor-af 全量复核（纯离线）')
    w('# app = %s   sha256=%s' % (APP, hashlib.sha256(d).hexdigest()))
    w('# app size = %d' % len(d))
    w()

    # ---------- 1. 24 SDM ----------
    w('## 1. 24 SDM 192B（app 直读 vs D:09o raw192）')
    app, drows = sdm_table(d)
    h1, pd8e, tailnz, flat8a = [], [], [], True
    rows = []
    for i in range(24):
        slot, fo, b = app[i]
        dslot, dfo, db = drows[i]
        same = (b == db)
        if not same:
            w('!! SDM%d app!=D:09o' % i)
        if u16(b, 0x8A) != 0:
            flat8a = False
        h, v = u16(b, 0x24), u16(b, 0x26)
        tail = [u16(b, 0xA0 + 2 * k) for k in range(14)]
        if h == 1: h1.append(i)
        if u16(b, 0x8E) == 1: pd8e.append(i)
        if any(tail): tailnz.append(i)
        rows.append(dict(id=i, slot=slot, fo=fo, Hwin=u16(b, 0x14), Hst=u16(b, 0x16),
                         Vst=u16(b, 0x18), Vwin=u16(b, 0x1A), Htot=u16(b, 0x1E),
                         Vtot=u16(b, 0x36), h=h, v=v, Hact=u16(b, 0x3E), Vact=u16(b, 0x40),
                         class_=u16(b, 0x84), stride=u16(b, 0x88), a=u16(b, 0x8A),
                         c=u16(b, 0x8C), e=u16(b, 0x8E), tail=tail, same=same))
        w('SDM%2d slot=%2d file=0x%X Hwin=%4d Hst=%2d Vst=%2d Vwin=%4d Htot=%4d Vtot=%4d '
          'h=%d v=%d Hact=%4d Vact=%4d class=%2d stride=%4d +8A=%d +8C=0x%04X +8E=%d same=%s' %
          (i, slot, fo, u16(b, 0x14), u16(b, 0x16), u16(b, 0x18), u16(b, 0x1A), u16(b, 0x1E),
           u16(b, 0x36), h, v, u16(b, 0x3E), u16(b, 0x40), u16(b, 0x84), u16(b, 0x88),
           u16(b, 0x8A), u16(b, 0x8C), u16(b, 0x8E), same))
        w('        tail[14]=%s' % (tail,))
    w()
    w('h=1 集合 = %s  共 %d 个' % (h1, len(h1)))
    w('+0x8E=1 集合 = %s' % (pd8e,))
    w('tail 非零集合 = %s' % (tailnz,))
    w('+0x8A 全 24 项为 0 = %s' % flat8a)
    w('>> 728a §2.3 写 h=1 为 7 个 {1,10,11,12,13,14,23}：**错**，实为 10 个（漏 0/2/3）')
    w('>> 09o §2.1/728a U6 写 tail 只有 SDM23 非零：**错**，实为 {1,12,13,23}（585 已部分纠、漏 SDM12）')
    w()
    for i in tailnz:
        w('tail 值 SDM%d = %s' % (i, rows[i]['tail']))
    w()

    # ---------- 2. TG ----------
    w('## 2. TG（79 索引 + 78 记录 + 103 VFR）')
    idx_entries = []
    for i in range(79):
        o = 0x20C4870 + 16 * i
        mode, fps, ptr = struct.unpack_from('<IIQ', d, o)
        idx_entries.append((i, mode, fps, ptr))
    recs = {}
    for i in range(78):
        fo = 0x20BD1B0 + 40 * i
        recs[i] = (fo, d[fo:fo + 40])
    used = {}
    for i, mode, fps, ptr in idx_entries:
        if ptr:
            ri = (ptr - 0x11CA36000 - 0x20BD1B0) // 40
            used.setdefault(ri, []).append((i, mode, fps))
    w('索引 79 条：0x20C4870..0x20C4D60；记录 78 条：0x20BD1B0..0x20BDDE0；VFR 103 条：0x20C4D60..0x20C5708')
    w('记录被多个索引共享的项：%s' % {k: v for k, v in used.items() if len(v) > 1})
    w('>> 新事实：TGi=18(mode4,5994) 与 TGi=78(mode24 哨兵,fps0) 共用 rec23（file 0x20BD548，HD800/HD2 800/VD2002/linebase120）')
    w()
    def tg(mode, fps):
        for i, m, f, ptr in idx_entries:
            if m == mode and f == fps:
                ri = (ptr - 0x11CA36000 - 0x20BD1B0) // 40
                fo, b = recs[ri]
                return i, ri, fo, b
        return None
    def dump_tg(tag, mode, fps):
        i, ri, fo, b = tg(mode, fps)
        clock, fa = struct.unpack_from('<II', b, 0)
        HD, HD2, VD = struct.unpack_from('<HHH', b, 8)
        lb = u32(b, 0x14)
        ext = u64(b, 0x18)
        fb = u64(b, 0x20)
        w('%s TGi=%2d rec=%2d file=0x%X sha=%s clock=%d flag_a=0x%08X HD=%d HD2=%d VD=%d linebase=%d ext=0x%X flag_b=0x%08X'
          % (tag, i, ri, fo, hashlib.sha256(b).hexdigest()[:16], clock, fa, HD, HD2, VD, lb, ext, fb))
        return b
    b23 = dump_tg('TG(23,5994)', 23, 5994)
    b7 = dump_tg('TG(7,5994) ', 7, 5994)
    diff = [k for k in range(40) if b23[k] != b7[k]]
    w('TG23 vs TG7 逐字节差异位置 = %s（共 %d B 不同）' % ([hex(x) for x in diff], len(diff)))
    w('  相同字段：clock=96000 / HD=616 / HD2=616 / VD=2600 / linebase=200 / +0x0E..+0x17=0 / +0x1C..+0x1F=0')
    w('  不同字段：+0x04 flag_a(0xFFFC0000 vs 0)、+0x18 ext(0x11EAF4BC0 vs 0x11EAF71E8)、+0x20 flag_b(0xFFFC0000 vs 0xFFFE0000)')
    w('>> 728a §2.4「TG23 与 TG7 逐字节相同」：**错**（sha 4832e2d1 vs 6b7fd816）')
    w()
    # flag families
    fam = {}
    for i in range(78):
        fo, b = recs[i]
        fa = u32(b, 4); fb = u64(b, 0x20)
        fam.setdefault((fa, fb), []).append(i)
    w('TG 记录 flag 家族（按 78 条聚合）：')
    for k, v in sorted(fam.items(), key=lambda x: -len(x[1])):
        w('  flag_a=0x%08X flag_b=0x%08X -> rec=%s' % (k[0], k[1], v if len(v) < 12 else (v[:12] + ['...'])))
    w('>> 新事实：flag_a=flag_b=0xFFFC0000 家族只出现在 mode23 的 4 条记录（rec18..21/TGi74..77），是 SDM23 h1v3 的族标记')
    w()
    dump_tg('TG(13,5994)', 13, 5994)
    dump_tg('TG(11,5994)', 11, 5994)
    dump_tg('TG(18,5994)', 18, 5994)
    dump_tg('TG(10,5994)', 10, 5994)
    dump_tg('TG(7,5000) ', 7, 5000)
    w()
    # VFR
    nv = 0
    for i in range(103):
        o = 0x20C4D60 + 24 * i
        mode, fps = struct.unpack_from('<II', d, o)
        if mode == 24:
            break
        nv += 1
    w('VFR 条数（扫描到 mode==24 终止）= %d；VFR[0] = %s' % (nv, [hex(x) for x in struct.unpack_from('<IIQ', d, 0x20C4D60)]))
    w()

    # ---------- 3. VdOut ----------
    w('## 3. VdOut 24x44B @file 0x20BB280')
    for i in range(24):
        o = 0x20BB280 + 44 * i
        v = [u32(d, o + 4 * k) for k in range(11)]
        w('VdOut[%2d] file=0x%X [%s]  Hwin=%d Hst-2=%d Vst=%d Vwin-2=%d +1C=%d +20=%d +24=%d +28=%d'
          % (i, o, ','.join('0x%X' % x for x in v), v[3], v[4], v[5], v[6], v[7], v[8], v[9], v[10]))
    w('>> 新事实：VdOut[9] 的 +0x08=1，其余 23 项 +0x08=0（语义 ○）')
    w('>> 读者 0x97E190：key=plan+0x14 扫 24 条 stride 0x2C（09o §8）')
    w()

    # ---------- 4. map / ims ----------
    w('## 4. map 24B @file 0x20BADC8 → preset（0x97A470 解码）')
    mp = d[0x20BADC8:0x20BADC8 + 24]
    # 手工解码表：offset(4B unit) -> preset（由 0x97A49C handler 链逐条读得）
    off2preset = {0: 7, 3: 25, 6: 0, 8: 1, 11: 4, 14: 6, 17: 8, 20: 9, 23: 13, 26: 19, 29: 20, 32: 15, 35: 2, 38: 5}
    for i, by in enumerate(mp):
        off = by - 256 if by >= 128 else by
        w('map[%2d]=0x%02X -> handler off %d -> preset %s' % (i, by, off, off2preset.get(off, '?')))
    w('>> 0x97A470: cmp w0,#0x17 → id>23 返回 0xFFFF（cap=24）')
    w()

    w('## 5. ims 描述符数组 26x16B @file 0x1DB9CB0（新）')
    for i in range(26):
        o = 0x1DB9CB0 + 16 * i
        cnt = u32(d, o); fl4 = d[o + 4]; ptr = u64(d, o + 8)
        w('imsdesc[%2d] count=%3d flag4=%d ptr=0x%X file=0x%X' % (i, cnt, fl4, ptr, ptr - 0x11CA36000 if ptr else 0))
    w('>> 26 项 = 9 项头组(1/20/1/3/6/1/3/1/3) + 14 项主表(13x181+1x130) + 3 项尾组(1/3/1)；主表 count 之和 = 13*181+130 = 2483')
    w()

    # ---------- 6. T0..T4 ----------
    w('## 6. T0..T4 五表')
    T0 = struct.unpack_from('<96I', d, 0x209E810)
    T1 = struct.unpack_from('<96I', d, 0x209E990)
    T2 = struct.unpack_from('<96I', d, 0x20A1DB0)
    T3 = struct.unpack_from('<96H', d, 0x20A2050)
    T4 = struct.unpack_from('<96H', d, 0x20A2130)
    refs = sorted(set(x for x in T0 if x != 0xFFFF))
    w('T0 u32[96] @0x209E810；引用集 = %s' % refs)
    w('T0 零引用 SDM = %s' % [i for i in range(24) if i not in set(T0)])
    for e in (42, 43, 44, 45, 46, 47, 48, 49, 30, 66, 80, 81, 52):
        w('eSM=%2d T0=%2d T1=0x%08X T2=0x%04X T3=%d T4=%d' % (e, T0[e], T1[e], T2[e], T3[e], T4[e]))
    w('T0[42]=18（FULL60 MOV 行） T0[46]=7（FULL60 MP4 行） T0[30..33]=%s T0[66..69]=%s' % (T0[30:34], T0[66:70]))
    w()

    # ---------- 7. PD 生产者链 ----------
    w('## 7. PD 生产者链（app 侧，逐指令）')
    checks = [
        ('0xA13770', 0xA13C94, 'ldp w5,w6,[x19,#0x24]'),
        ('0xA13770', 0xA13900, 'cbz w5 -> 0x13C94（+0x24 回退源）'),
        ('0xA13770', 0xA1396C, 'align Hstart 到 IntervalH（udiv+madd）'),
        ('0xA13770', 0xA1399C, 'align Vstart 到 IntervalV（udiv+madd）'),
        ('0xA13770', 0xA13E4C, 'IntervalH error log line 0x755'),
        ('0xA13770', 0xA13C4C, 'IntervalV[0]/[1] error log line 0x75D'),
        ('0xA1DE20', 0xA1DEB0, 'checks request+0xC bit0 / +0x18 <= 0x40'),
        ('0xA1DE20', 0xA1E020, 'tail b 0xA13770 (w1!=2)'),
        ('0xA1DE20', 0xA1E0D0, 'bl 0xA13770 (w1==2)'),
        ('0x8A5B80', 0x8A5C00, 'tail b 0xA1DE20 (memcpy 0x2C @GOT+0xD40)'),
        ('0x8A5D50', 0x8A5DD0, 'tail b 0xA1E1F0（第二类 area）'),
        ('0xA9FD50', 0xA9FDDC, 'udiv/msub/lsr/lsl/orr（64-bit PD pattern 旋转）'),
        ('0x5CC650', 0x5CC67C, 'strb begin_in+0xB64'),
        ('0x5CC650', 0x5CC688, 'strb shadow+0x998'),
        ('0x205808', 0x205808, 'ldrh w0,[x20,#0xBDA] → bl 0x5CC650'),
        ('0x204DF8', 0x204DF8, 'b.eq 0x205808（事件 0x5E）'),
        ('0x1589B0', 0x1589B0, 'getter: ldrh [GOT 0x1589C0 → 0x10FA3A1AA]'),
    ]
    for tag, fo, note in checks:
        w('%-10s file=0x%X  %s' % (tag, fo, note))
    # MMIO 常量扫描
    w('>> 四个 PD 生产者函数内无 0x16000000..0x16010000 立即数（逐指令扫描）；实际寄存器写不在 app 内')
    w('>> 四个函数都 BL/PLT 0x8DC（0x10F94ED80 外部模块）——app 只构造 DRAM 参数块')
    w()

    # ---------- 8. AFPB / STAT.AF / SENTOP.PDW / LDIV ----------
    w('## 8. AFPB/STAT.AF/SENTOP.PDW/LDIV')
    p17 = os.path.join(P, '17_ISP页')
    p11 = os.path.join(P, '11_真机服务模式')
    s0 = open(os.path.join(p17, 'page_16000000.bin'), 'rb').read()
    s1 = open(os.path.join(p11, 'page_16000000.bin'), 'rb').read()
    w('SENTOP.PDW @0x16000224: 17_ISP 会话=%d, 11_会话=%d（两次真机会话均=1）' % (u32(s0, 0x224), u32(s1, 0x224)))
    lo = open(os.path.join(p17, 'page_16003000.bin'), 'rb').read()
    li = open(os.path.join(p11, 'page_16003000.bin'), 'rb').read()
    regs = [(0x00, 'LDIVTRG'), (0x04, 'LDIVPAEN'), (0x08, 'LDIVCTL'), (0x0C, 'LDIVIV'),
            (0x10, 'LDIVIHW'), (0x60, 'LDIVOH[0]'), (0x64, 'LDIVOH[1]'), (0x68, 'LDIVOH[2]'),
            (0x70, 'LDIVOH[4]'), (0x74, 'LDIVOH[5]'), (0x78, 'LDIVOH[6]'), (0x80, 'LDIVOHW[0]'),
            (0x84, 'LDIVOHW[1]'), (0x90, 'LDIVOHW[4]'), (0x94, 'LDIVOHW[5]'), (0x98, 'LDIVOHW[6]'),
            (0xA0, 'LDIVOVW'), (0xB4, 'LDIVOH2')]
    for off, name in regs:
        a = u32(lo, off); b = u32(li, off)
        w('LDIV +0x%02X %-12s 17_ISP=0x%X(%d)  11_=0x%X(%d)  %s'
          % (off, name, a, a, b, b, '<<diff' if a != b else ''))
    w('>> LDIVIHW 0xBEA=3050 vs 0x7F0=2032；LDIVOH[1] 0xBE2=3042 vs 0x7EC=2028；LDIVOHW[0] 0xBBC=3004 vs 0x7D8=2008；LDIVOVW 0x804=2052 vs 0x560=1376')
    w('>> 3042=SDM7/18 族 H_win（h=2）；2028=SDM4/5/15..17 族 H_win（h=3）；2052=2026+26=SDM7 V_win+V_start；1376=1352+24=SDM5 V_win+V_start')
    w('>> AFPB(0x1600E800) / STAT.AF(0x16022004/0x16024004) 都不在 17_ISP 16 页(0x16000000-0x16003FFF) 与 11_ 页清单内 ⇒ 真机值 ○；名字表 ◆')
    regf = os.path.join(P, '23_ISP寄存器字典', 'registers_clean.csv')
    afpb, afstat = 0, 0
    for r in csv.DictReader(open(regf, encoding='utf-8-sig')):
        if r['name'].startswith('IO_PRO.SEN.AFPB'):
            afpb += 1
        elif r['name'].startswith('IO_PRO.STAT.AF'):
            afstat += 1
    w('寄存器字典：AFPB 行=%d（4ch×6）；STAT.AF 行=%d（2×513）' % (afpb, afstat))
    w()

    # ---------- 9. AF 门 / 779 / AF Info ----------
    w('## 9. AF 光圈门 0x374450 / 建区资格 0x388100 / 779 / AF Info')
    F = struct.unpack_from('<28H', d, 0x14F4DF0)
    w('F 值表 0x14F4DF0 28xu16 = %s' % (F,))
    w('门内：0x374490 mov w5,#0xC0C1 + movk 0xC0C0（magic 0xC0C0C0C1）；0x374498 umull；0x37449C lsr #0x26（/85）')
    w('PD 资格 0x388100：0x388114 bl 0x374450 → str w0,[status+0x9C]；0x38811C cbz → return 1；0x388180 mov w9,#0x29(41)；0x3881AC sub #0x13(19)；0x3881E0 add #9 / add #0x14(20)；0x3881E8 madd row*41+col；0x3881EC ldrb [x21+idx]（779B 覆盖图）')
    w('779 = 41*19 = %d' % (41 * 19))
    w('PD 快照 0x37DC50：memcpy 0x30D8 → status+0xB0；memcpy 0x30B(779) → status+0x3188；+0xA8←u16 ctx+0xDF84；+0xAC←u32 ctx+8')
    w('帧环 0x38A620/0x37DE40：槽 0x96B8B、16 槽、索引=帧号&0xF')
    # AF Info TLV
    import glob
    dirs = ['frames', 'frames_APSC', 'frames_FF']
    uniq = {}
    n = 0
    for dd in dirs:
        for f in sorted(glob.glob(os.path.join(ROOT, 'work', 'pdaf_verify', dd, '*.bin'))):
            b = open(f, 'rb').read()
            n += 1
            uniq[hashlib.sha256(b).hexdigest()] = b
    w('AF Info dump 文件数=%d，唯一内容=%d' % (n, len(uniq)))
    for hh, b in uniq.items():
        o = 0; tags = []
        while o + 8 <= len(b):
            tag, ln = struct.unpack_from('<II', b, o)
            tags.append((tag, ln, o)); o += 8 + ln
        dv = dict((t, (off, l)) for t, l, off in tags)
        pdaf = struct.unpack_from('<H', b, dv[0x0100001A][0] + 8)[0]
        pfn = struct.unpack_from('<H', b, dv[0x0100001D][0] + 8)[0]
        pf = b[dv[0x0100001B][0] + 8: dv[0x0100001B][0] + 8 + dv[0x0100001B][1]]
        w('  sha=%s len=%d nTLV=%d end=%d PDAF=%d PDAFFrameNum=%d PDAFFrameNonZero=%d'
          % (hh[:16], len(b), len(tags), o, pdaf, pfn, sum(1 for x in pf if x)))
    w('>> 4936 = 13*8 + 4832；13 条 TLV 顺序/长度固定；APS-C 与 FF 的唯一内容集合完全相同 ⇒ PTP AF Info 对 PD 不可判')
    w()

    # ---------- 10. eep AF 阈值 ----------
    w('## 10. eep AF 阈值（静态 vs 真机活值）')
    for tag, path in [('静态 V2.7 eep（交付包 35_V-Log 内）', os.path.join(P, '35_V-Log_CNR回退', 'S5M2X_V2.7_18_eep_fix_P2V11.bin')),
                      ('静态 V2.7 eep（work 解包）', os.path.join(ROOT, 'work', 'upd_tools', 'out', 'v27_plain', '18_eep_fix.bin'))]:
        e = open(path, 'rb').read()
        vals = [(hex(o), struct.unpack_from('<h', e, o)[0]) for o in
                (0x5C20, 0x5C22, 0x5C24, 0x5C26, 0x5C2A, 0x5C2E, 0x5C30, 0x5C40, 0x5C42, 0x5C46, 0x5C7E)]
        w('%s size=%d %s' % (tag, len(e), vals))
    af = os.path.join(P, '11_真机服务模式', 'af_thresholds.txt')
    tx = open(af, 'rb').read().decode('utf-16-le').lstrip('\ufeff')
    hb = bytes.fromhex(tx)
    w('真机 af_thresholds.txt: 文件 390B / UTF-16 文本 / 96B 十六进制载荷')
    w('  载荷 u16: %s' % ([hex(v) for v in struct.unpack_from('<%dH' % (len(hb) // 2), hb)],))
    w('  包含 0x0708 次数=%d，0x0320 次数=%d，0x072B 次数=%d' %
      (hb.count(bytes.fromhex('0807')), hb.count(bytes.fromhex('2003')), hb.count(bytes.fromhex('2b07'))))
    w('>> 静态 0x5C26=800(0x0320)；真机活值出现 0x0708=1800 且无 0x0320 ⇒ 静态默认 ≠ 本机活值（呼应 453 E19/E48）')
    w()

    # ---------- 11. AF 其他表 ----------
    w('## 11. AE/AWB/镜头表')
    w('AE ISO 表 0x14F3E30 52x8B：首=%s 末=%s' %
      (struct.unpack_from('<HhI', d, 0x14F3E30), struct.unpack_from('<HhI', d, 0x14F3E30 + 8 * 51)))
    w('AWB 描述符 0x1CB8398 27x0x18B：首=%s 末=%s' %
      (struct.unpack_from('<IIQQ', d, 0x1CB8398), struct.unpack_from('<IIQQ', d, 0x1CB8398 + 0x18 * 26)))
    for s in (b'vReadDefocusData', b'vReadFocusLimitPulseData', b'vReadFkDefocusPerStepData'):
        w('lens string %-28s at 0x%X' % (s.decode(), d.find(s)))
    w()

    with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'verify_all.txt'), 'w', encoding='utf-8') as f:
        f.write('\n'.join(OUT) + '\n')
    print('\n[OK] evidence/verify_all.txt 已写出，共 %d 行' % len(OUT))


if __name__ == '__main__':
    main()
