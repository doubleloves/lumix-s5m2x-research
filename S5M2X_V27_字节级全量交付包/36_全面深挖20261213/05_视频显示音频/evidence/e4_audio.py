#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""e4_audio.py — WF11 音频：AVIO 0x0E200000 访问面、Codec/I2S 名表、AAC 帧、PCM 环静态锚点。

同时输出 WF09/WF11 共用的 shared_commem 描述符（video/audio 环 base/size，EL3 loader1 直写）。
纯离线只读既有工件。
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import scanlib  # noqa: E402
import capstone  # noqa: E402

ROOT = Path(__file__).resolve().parents[4]
P = ROOT / 'analysis/443-S5M2X_V27_交付包'
APP = ROOT / 'work/compress_pr_app.bin'
PB3 = ROOT / 'work/upd_tools/out/v27_plain/09_postboot3_r.bin'
L1 = ROOT / 'work/upd_tools/out/v27_plain/01_loader1.bin'
RTOS = ROOT / 'rtos_x27.bin'
OUT = Path(__file__).resolve().parent
BASE = 0x11CA36000
PB3_BASE = 0x11F416000   # 09_postboot3_r.bin 代码段基址（vtable 字面量 0x1F9BD9D8 ↔ file 0x5A79D8 验证）
MD = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)


def movconst_in(app, lo, hi, want_prefix):
    """Scan movz/movk chains inside [lo,hi), return constants with given hex prefix."""
    out = []
    words = struct.unpack_from('<%dI' % ((hi - lo) // 4), app, lo)
    pend = {}
    for i, w in enumerate(words):
        off = lo + 4 * i
        if (w & 0xFF800000) in (0xD2800000, 0x52800000):
            rd = w & 0x1F
            pend[rd] = ((w >> 5) & 0xFFFF) << (16 * ((w >> 21) & 3))
        elif (w & 0xFF800000) in (0xF2800000, 0x72800000):
            rd = w & 0x1F
            if rd in pend:
                pend[rd] |= ((w >> 5) & 0xFFFF) << (16 * ((w >> 21) & 3))
                v = pend[rd]
                if (v & 0xFFF00000) == want_prefix:
                    out.append((off, v))
        else:
            pend.pop(w & 0x1F, None)
    return out


def parse_fdt_node(path, node_name):
    d = Path(path).read_bytes()
    magic, size, off_struct, off_str, _ = struct.unpack_from('>5I', d, 0)
    if magic != 0xd00dfeed:
        return None
    p = off_struct
    stack, props = [], {}
    while True:
        tok = struct.unpack_from('>I', d, p)[0]
        p += 4
        if tok == 1:
            e = d.index(b'\0', p)
            stack.append(d[p:e].decode('latin1'))
            p = (e + 4) & ~3
        elif tok == 2:
            if stack and stack[-1] == node_name:
                res = dict(props)
                return res
            stack.pop()
            props = {}
        elif tok == 3:
            ln, no = struct.unpack_from('>II', d, p)
            p += 8
            v = d[p:p + ln]
            p = (p + ln + 3) & ~3
            e = d.index(b'\0', off_str + no)
            props[d[off_str + no:e].decode('latin1')] = v
        elif tok == 4:
            continue
        elif tok == 9:
            return None


def main():
    app = APP.read_bytes()
    rtos = RTOS.read_bytes()
    pb3 = PB3.read_bytes()
    l1 = L1.read_bytes()
    w = []
    p = w.append
    p('# e4_audio.py — WF11 音频 + shared_commem（video/audio 环）')
    p('# app sha256=%s rtos sha256=%s pb3 sha256=%s loader1 sha256=%s' % tuple(
        __import__('hashlib').sha256(x).hexdigest()[:16] for x in (app, rtos, pb3, l1)))

    # ---------- A. 真机 AVIO 页 ----------
    av = P / '11_真机服务模式/page_0E200000.bin'
    if av.exists():
        b = av.read_bytes()
        nz = [(4 * i, struct.unpack_from('<I', b, 4 * i)[0]) for i in range(len(b) // 4)
              if struct.unpack_from('<I', b, 4 * i)[0]]
        p('AVIO page 0x0E200000: bytes=%d nonzero=%d %s' % (len(b), len(nz),
                                                          [(hex(o), hex(v)) for o, v in nz[:16]]))
    avt = P / '11_真机服务模式/avio.txt'
    if avt.exists():
        raw = avt.read_bytes()
        s = raw.decode('utf-16') if raw[:2] in (b'\xff\xfe', b'\xfe\xff') else raw.decode('utf-16-le', 'replace')
        s = ''.join(s.split())
        p('AVIO dump avio.txt: %d B all-zero=%s' % (len(s) // 2, set(s) == {'0'}))

    # ---------- B. AVIO 访问面（app） ----------
    hits = movconst_in(app, 0x3DBE20, 0x3DC400, 0x0E200000)
    addrs = sorted(set(v for _, v in hits))
    p('AVIO accessors movz/movk consts in app 0x3DBE20..0x3DC400: n=%d' % len(set(addrs)))
    p('  addresses=%s' % [hex(x) for x in addrs])
    # 通道子块/主控窗/数据窗归属
    ctl = [a for a in addrs if 0x0E200100 <= a < 0x0E200300]
    dat = [a for a in addrs if 0x0E200300 <= a < 0x0E200800]
    ch = [a for a in addrs if a >= 0x0E201000]
    p('  main-ctl(0x100..0x2FF)=%s' % [hex(x) for x in ctl])
    p('  data/stat(0x300..0x7FF)=%s' % [hex(x) for x in dat])
    p('  channel(cur+0x1000*n)=%s' % [hex(x) for x in ch])
    # 逐条指令证明：0x3DBEA0 拼 0x0E200000
    for i in MD.disasm(app[0x3DBE98:0x3DBEB0], BASE + 0x3DBE98):
        p('  AVIO insn file 0x%06X %-8s %s' % (i.address - BASE, i.mnemonic, i.op_str))

    # ---------- C. I2S/Codec 名表 ----------
    for s in (b'AIF_I2S_FORMAT_L_JUST', b'AIF_I2S_FORMAT_L_JUST', b'AIF_I2S_FORMAT_R_JUST',
              b'AIF_I2S_FORMAT_I2S', b'AudioClockControl', b'AudioClockOutEnable',
              b'AVIO_AUDIO_', b'BCLK'):
        offs = scanlib.find_string(app, s)
        p('APP string %-24r at %s' % (s.decode(), [hex(x) for x in offs[:6]]))
    sr = scanlib.scan(app, BASE)
    for s in (b'AIF_I2S_FORMAT_I2S', b'AudioClockControl'):
        for o in scanlib.find_string(app, s)[:2]:
            tgt = BASE + o
            refs = [(h[0], h[2]) for h in sr['adrp_add'] if h[2] == tgt]
            p('  string %-22r VA 0x%X adrp+add refs=%s' % (s.decode(), tgt,
                                                           [(hex(a), hex(b)) for a, b in refs]))
    # 08c 既有 crus 写序列表（同名表在 09h §5；此处只做统计与 I2S 相关项抽取）
    crus = ROOT / 'analysis/443-data/08c-audio/evidence/crus_write_calls.csv'
    if crus.exists():
        import csv as _csv
        rows = list(_csv.DictReader(open(crus, encoding='utf-8-sig')))
        def _get(r, *names):
            for n in names:
                if n in r:
                    return r[n]
            return ''
        i2s = [(r) for r in rows if any(x in str(r) for x in ('0x500', '0x540', '0x504', '0x544', '0x519', '0x55'))]
        p('CRUS write calls csv rows=%d, I2S/BCLK-related=%d' % (len(rows), len(i2s)))
        for r in i2s[:12]:
            p('  %s' % {k: v for k, v in r.items() if v not in ('', None)})

    # ---------- D. AAC 参数（postboot3 反汇编 + 真机文件交叉） ----------
    p('--- postboot3 convAudioBitrate @file 0x14AD10（bps=枚举×1000）---')
    for i in MD.disasm(pb3[0x14AD10:0x14AD90], PB3_BASE + 0x14AD10):
        p('  file 0x%06X %-8s %s' % (i.address - PB3_BASE, i.mnemonic, i.op_str))
    p('--- postboot3 convAudioSamplingRate @file 0x14AF30 ---')
    for i in MD.disasm(pb3[0x14AF30:0x14AFB0], PB3_BASE + 0x14AF30):
        p('  file 0x%06X %-8s %s' % (i.address - PB3_BASE, i.mnemonic, i.op_str))
    # 真机 AAC 帧交叉（e2_mp4_files.json 已落盘）
    jf = OUT / 'e2_mp4_files.json'
    if jf.exists():
        import json
        files = json.loads(jf.read_text(encoding='utf-8'))
        for f in files:
            for tr in f.get('tracks', []):
                for ent in tr.get('stsd', []):
                    if ent.get('format') == 'mp4a':
                        samples = tr['stts']['entries'][0][0]
                        frame = tr['stts']['entries'][0][1]
                        p('AAC real-file %s: frames=%d samples/frame=%d total_samples=%d mdhd_dur=%d esds=%s' % (
                            f['file'], samples, frame, samples * frame, tr['mdhd_duration'], ent['esds']))
                        p('  => 1024 samples/frame check: %s ; AAC-LC 48k stereo from DSI 0x1190' %
                          ('PASS' if frame == 1024 and samples * frame == tr['mdhd_duration'] else 'FAIL'))

    # ---------- E. shared_commem 描述符（loader1）+ DTB ----------
    p('--- loader1 共享区描述符 writer（PA 0x08200494..0x082004F4, file 0x0C94..0x0CF4）---')
    for i in MD.disasm(l1[0xC94:0xD00], 0x081FF800 + 0xC94):
        p('  %08x file 0x%04X %-8s %s' % (i.address, i.address - 0x081FF800, i.mnemonic, i.op_str))
    desc = {}
    for off in range(0x0CA0, 0x0CF8, 8):
        pass
    vals = {}
    vals['+0x00'] = 4
    vals['+0x08'] = 0x4AC100000
    vals['+0x10'] = 0xC0000
    vals['+0x18'] = 0x4AC1C0000
    vals['+0x20'] = 0x60
    vals['+0x28'] = 0x4C27E0000
    vals['+0x30'] = 0xB400000
    vals['+0x38'] = 0x4ACF08000
    vals['+0x40'] = 0x180000
    for k, v in vals.items():
        p('  shared_commem PA 0x4_AC000000%s = 0x%X (%d)' % (k, v, v))
    for fn in ('work/flashpath/linux_v27.dtb', 'work/emufinish/dtb_x27_cam.dtb'):
        fp = ROOT / fn
        if not fp.exists():
            continue
        props = parse_fdt_node(fp, 'shared_commem')
        p('DTB %s shared_commem: %s' % (fn, {k: v.hex() for k, v in (props or {}).items()}))
        if props:
            for k in ('audio-addr', 'audio-size', 'video-addr', 'video-size', 'status'):
                v = props.get(k, b'')
                if len(v) == 8:
                    hi, lo = struct.unpack('>II', v)
                    p('  %-11s u64=0x%X_%08X (pointer-to-descriptor-field)' % (k, hi, lo))
                else:
                    p('  %-11s %r' % (k, v))
    # 负结果：app/rtos/pb3 无 0xACF08000 字面量
    for nm, buf in (('app', app), ('rtos', rtos), ('postboot3', pb3), ('loader1', l1)):
        pat = struct.pack('<Q', 0x4ACF08000)
        p('literal 0x4_ACF08000 qword in %-9s: %s' % (nm, hex(buf.find(pat)) if buf.find(pat) >= 0 else '0 命中'))

    # ---------- F. RTOS 音频设备/任务对象（字节直读） ----------
    p('--- rtos.bin 音频描述符（VA=file+0x1_0F926000）---')
    for off, nm in ((0xA8420, 'DEV AUDIN'), (0xA8450, 'DEV AUDOUT')):
        cls, = struct.unpack_from('<I', rtos, off)
        ident, = struct.unpack_from('<I', rtos, off + 0x18)
        raw = rtos[off:off + 0x30]
        p('  %-12s file 0x%X class=0x%X id=0x%X raw=%s' % (nm, off, cls, ident, raw.hex()[:48]))
    for off, nm in ((0xA9B40, 'AUD_IN task'), (0xA9BA8, 'AUD_OUT task')):
        attr, = struct.unpack_from('<I', rtos, off + 8)
        tcb, = struct.unpack_from('<Q', rtos, off + 0x28)
        prio, = struct.unpack_from('<I', rtos, off + 0x30)
        stk, = struct.unpack_from('<I', rtos, off + 0x38)
        p('  %-13s file 0x%X attr=%d tcb=0x%X prio=%d stack=0x%X' % (nm, off, attr, tcb, prio, stk))
    for s in (b'AUDIN', b'AUDOUT', b'AUD_IN', b'AUD_OUT'):
        p('  rtos string %-8r at %s' % (s, [hex(x) for x in scanlib.find_string(rtos, s)[:4]]))

    (OUT / 'e4_audio.out.txt').write_text('\n'.join(w), encoding='utf-8')
    print('\n'.join(w))
    print('WROTE', OUT / 'e4_audio.out.txt')


if __name__ == '__main__':
    main()
