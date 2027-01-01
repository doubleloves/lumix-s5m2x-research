#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""e2_mp4.py — 真机 3 个视频文件深解析 + postboot3 封装器字符串/xref + app RCP 名表交叉。

纯离线只读：work/videos/{P1061690.MOV,P1061691.MOV,P1074915.MP4}、
work/upd_tools/out/v27_plain/09_postboot3_r.bin、work/compress_pr_app.bin。
输入均为既有工件；不连相机、不跑模拟器。
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import scanlib  # noqa: E402

ROOT = Path(__file__).resolve().parents[4]
OUT = Path(__file__).resolve().parent
PB3 = ROOT / 'work/upd_tools/out/v27_plain/09_postboot3_r.bin'
APP = ROOT / 'work/compress_pr_app.bin'
PB3_VA = 0x11F416000  # 09_postboot3_r.bin 代码段基址；vtable 字面量 0x1F9BD9D8 ↔ file 0x5A79D8 验证
APP_VA = 0x11CA36000

CONTAINERS = {b'moov', b'trak', b'mdia', b'minf', b'stbl', b'dinf', b'edts', b'udta', b'meta', b'ilst'}


def u32(b, o):
    return struct.unpack_from('>I', b, o)[0]


def u64(b, o):
    return struct.unpack_from('>Q', b, o)[0]


def boxes(buf, start=0, end=None):
    end = len(buf) if end is None else end
    o = start
    out = []
    while o + 8 <= end:
        sz = u32(buf, o)
        typ = buf[o + 4:o + 8]
        hdr = 8
        if sz == 1:
            sz = u64(buf, o + 8)
            hdr = 16
        elif sz == 0:
            sz = end - o
        if sz < hdr or o + sz > end:
            break
        out.append((typ, o, sz, hdr))
        o += sz
    return out


def find(buf, start, end, typ):
    for t, o, sz, hdr in boxes(buf, start, end):
        if t == typ:
            return o, sz, hdr
    return None


def parse_ftyp(buf):
    t = find(buf, 0, len(buf), b'ftyp')
    if not t:
        return None
    o, sz, hdr = t
    major = buf[o + hdr:o + hdr + 4].decode('latin1')
    minor = u32(buf, o + hdr + 4)
    compat = [buf[o + hdr + 8 + 4 * i:o + hdr + 12 + 4 * i].decode('latin1')
              for i in range((sz - hdr - 8) // 4)]
    return {'major': major, 'minor': minor, 'compatible': compat}


def iter_boxes(buf, start, end, typ):
    for t, o, sz, hdr in boxes(buf, start, end):
        if t == typ:
            yield o, sz, hdr


def parse_stsd(buf, o, sz, hdr):
    cnt = u32(buf, o + hdr + 4)
    res = []
    p = o + hdr + 8
    for _ in range(cnt):
        esz = u32(buf, p)
        fmt = buf[p + 4:p + 8].decode('latin1')
        ent = {'format': fmt, 'size': esz}
        if fmt in ('avc1', 'hvc1', 'hev1'):
            ent['width'] = struct.unpack_from('>H', buf, p + 32)[0]
            ent['height'] = struct.unpack_from('>H', buf, p + 34)[0]
            ent['depth'] = struct.unpack_from('>H', buf, p + 82)[0]
            for t2, o2, s2, h2 in boxes(buf, p + 86, p + esz):
                if t2 in (b'avcC', b'hvcC'):
                    d = buf[o2 + h2:o2 + s2]
                    if t2 == b'avcC':
                        ent['avcC'] = {'configurationVersion': d[0], 'profile': d[1],
                                       'compat': d[2], 'level': d[3],
                                       'lengthSizeMinusOne': d[4] & 3,
                                       'numOfSPS': d[5] & 0x1F}
                    else:
                        ent['hvcC'] = {'configurationVersion': d[0],
                                       'general_profile_space': d[1] >> 6,
                                       'general_profile_idc': d[1] & 0x1F,
                                       'general_level_idc': d[12],
                                       'tier': (d[1] >> 5) & 1,
                                       'chromaFormat': d[6] & 3,
                                       'bitDepthLuma': (d[7] & 7) + 8}
                elif t2 == b'colr':
                    ent['colr'] = buf[o2 + h2:o2 + s2].hex()
                elif t2 == b'pasp':
                    ent['pasp'] = [u32(buf, o2 + h2), u32(buf, o2 + h2 + 4)]
        elif fmt == 'mp4a':
            ent['channels'] = struct.unpack_from('>H', buf, p + 24)[0]
            ent['sampleSize'] = struct.unpack_from('>H', buf, p + 26)[0]
            ent['sampleRate'] = struct.unpack_from('>I', buf, p + 32)[0] >> 16
            for t2, o2, s2, h2 in boxes(buf, p + 36, p + esz):
                if t2 == b'esds':
                    d = buf[o2 + h2:o2 + s2]
                    ent['esds'] = d.hex()
        res.append(ent)
        p += esz
    return res


def parse_track(buf, o, sz, hdr):
    tr = {}
    t = find(buf, o + hdr, o + sz, b'tkhd')
    if t:
        to, tsz, th = t
        v = buf[to + th]
        if v == 1:
            tr['track_id'] = u32(buf, to + th + 20)
            tr['width'] = u32(buf, to + tsz - 8) / 65536
            tr['height'] = u32(buf, to + tsz - 4) / 65536
        else:
            tr['track_id'] = u32(buf, to + th + 12)
            tr['width'] = u32(buf, to + tsz - 8) / 65536
            tr['height'] = u32(buf, to + tsz - 4) / 65536
    t = find(buf, o + hdr, o + sz, b'mdia')
    if not t:
        return tr
    mo, msz, mh = t
    d = find(buf, mo + mh, mo + msz, b'mdhd')
    if d:
        do, dsz, dh = d
        v = buf[do + dh]
        if v == 1:
            tr['mdhd_timescale'] = u32(buf, do + dh + 20)
            tr['mdhd_duration'] = u64(buf, do + dh + 24)
        else:
            tr['mdhd_timescale'] = u32(buf, do + dh + 12)
            tr['mdhd_duration'] = u32(buf, do + dh + 16)
        tr['seconds'] = round(tr['mdhd_duration'] / tr['mdhd_timescale'], 3) if tr['mdhd_timescale'] else None
    d = find(buf, mo + mh, mo + msz, b'hdlr')
    if d:
        do, dsz, dh = d
        tr['handler'] = buf[do + dh + 8:do + dh + 12].decode('latin1')
    t = find(buf, mo + mh, mo + msz, b'minf')
    if not t:
        return tr
    no, nsz, nh = t
    s = find(buf, no + nh, no + nsz, b'stbl')
    if not s:
        return tr
    so, ssz, sh = s
    d = find(buf, so + sh, so + ssz, b'stsd')
    if d:
        tr['stsd'] = parse_stsd(buf, d[0], d[1], d[2])
    d = find(buf, so + sh, so + ssz, b'stts')
    if d:
        o2, sz2, h2 = d
        n = u32(buf, o2 + h2 + 4)
        tr['stts'] = {'entries': [[u32(buf, o2 + h2 + 8 + 8 * i),
                                   u32(buf, o2 + h2 + 12 + 8 * i)] for i in range(n)]}
    d = find(buf, so + sh, so + ssz, b'stss')
    if d:
        o2, sz2, h2 = d
        n = u32(buf, o2 + h2 + 4)
        ss = [u32(buf, o2 + h2 + 8 + 4 * i) for i in range(n)]
        jumps = [ss[i + 1] - ss[i] for i in range(len(ss) - 1)]
        tr['stss'] = {'count': n, 'first': ss[:8], 'last': ss[-4:],
                      'interval_min': min(jumps) if jumps else None,
                      'interval_max': max(jumps) if jumps else None,
                      'interval_mode': max(set(jumps), key=jumps.count) if jumps else None}
    d = find(buf, so + sh, so + ssz, b'stsz')
    if d:
        o2, sz2, h2 = d
        cnt = u32(buf, o2 + h2 + 8)
        fixed = u32(buf, o2 + h2 + 4)
        sizes = [u32(buf, o2 + h2 + 12 + 4 * i) for i in range(min(cnt, 200000))] if fixed == 0 else []
        tr['stsz'] = {'sample_size': fixed, 'count': cnt,
                      'total_bytes': sum(sizes) if sizes else cnt * fixed,
                      'min': min(sizes) if sizes else None, 'max': max(sizes) if sizes else None}
    d = find(buf, so + sh, so + ssz, b'stco')
    if d:
        o2, sz2, h2 = d
        n = u32(buf, o2 + h2 + 4)
        tr['stco'] = {'chunks': n,
                      'first': [u32(buf, o2 + h2 + 8 + 4 * i) for i in range(min(n, 4))],
                      'last': [u32(buf, o2 + h2 + 8 + 4 * i) for i in range(max(0, n - 3), n)]}
    return tr


def parse_file(p):
    buf = p.read_bytes()
    res = {'file': p.name, 'size': len(buf), 'sha256': hashlib.sha256(buf).hexdigest(),
           'ftyp': parse_ftyp(buf)}
    moov = find(buf, 0, len(buf), b'moov')
    if moov:
        mo, msz, mh = moov
        res['moov'] = {'offset': mo, 'size': msz}
        mv = find(buf, mo + mh, mo + msz, b'mvhd')
        if mv:
            o, sz, h = mv
            v = buf[o + h]
            if v == 1:
                ts = u32(buf, o + h + 20)
                du = u64(buf, o + h + 24)
            else:
                ts = u32(buf, o + h + 12)
                du = u32(buf, o + h + 16)
            res['mvhd'] = {'timescale': ts, 'duration': du,
                           'seconds': round(du / ts, 3) if ts else None}
        res['tracks'] = [parse_track(buf, o, sz, h)
                         for t2, o, sz, h in boxes(buf, mo + mh, mo + msz) if t2 == b'trak']
    res['mdat'] = [{'offset': o, 'size': sz} for t, o, sz, h in boxes(buf) if t == b'mdat']
    return res


def main():
    w = []
    p = w.append
    p('# e2_mp4.py output')
    # ---------- Part 1: real camera files ----------
    vids = ['P1061690.MOV', 'P1061691.MOV', 'P1074915.MP4']
    parsed = []
    for name in vids:
        fp = ROOT / 'work/videos' / name
        if not fp.exists():
            fp = ROOT.parent / 'work/videos' / name
        if not fp.exists():
            # try delivery package
            cand = list(ROOT.glob('S5M2X_V27_交付_20261207/14_视频音频/*'))
            p('MISSING %s (candidates=%s)' % (name, [c.name for c in cand][:5]))
            continue
        r = parse_file(fp)
        parsed.append(r)
        p('FILE %s size=%d sha256=%s' % (r['file'], r['size'], r['sha256'][:16]))
        p('  ftyp=%s' % (r['ftyp'],))
        p('  mvhd=%s mdat=%s' % (r.get('mvhd'), r.get('mdat')))
        for tr in r.get('tracks', []):
            p('  track id=%s handler=%s %sx%s ts=%s dur=%s sec=%s' % (
                tr.get('track_id'), tr.get('handler'), tr.get('width'), tr.get('height'),
                tr.get('mdhd_timescale'), tr.get('mdhd_duration'), tr.get('seconds')))
            for ent in tr.get('stsd', []):
                if ent['format'] in ('avc1', 'hvc1', 'hev1'):
                    p('    stsd %s %sx%s depth=%s avcC=%s hvcC=%s colr=%s pasp=%s' % (
                        ent['format'], ent.get('width'), ent.get('height'), ent.get('depth'),
                        ent.get('avcC'), ent.get('hvcC'), ent.get('colr'), ent.get('pasp')))
                else:
                    p('    stsd %s ch=%s sr=%s esds=%s' % (
                        ent['format'], ent.get('channels'), ent.get('sampleRate'),
                        (ent.get('esds') or '')[:96]))
            if 'stts' in tr:
                p('    stts=%s' % (tr['stts'],))
            if 'stss' in tr:
                p('    stss=%s' % (tr['stss'],))
            if 'stsz' in tr:
                s = tr['stsz']
                p('    stsz count=%d total=%d min=%s max=%s' % (s['count'], s['total_bytes'], s['min'], s['max']))
            if 'stco' in tr:
                p('    stco=%s' % (tr['stco'],))
    (OUT / 'e2_mp4_files.json').write_text(json.dumps(parsed, indent=1, ensure_ascii=False), encoding='utf-8')
    p('WROTE e2_mp4_files.json (%d files)' % len(parsed))

    # ---------- Part 2: postboot3 muxer strings + xrefs ----------
    pb3 = PB3.read_bytes()
    p('PB3 %s size=%d sha256=%s VA=file+0x1_21576000' % (PB3.name, len(pb3),
                                                         hashlib.sha256(pb3).hexdigest()[:16]))
    needles = [b'ftyp', b'moov', b'mdat', b'stss', b'stts', b'avcC', b'hvcC', b'esds',
               b'mp42', b'qt  ', b'IDR', b'GOP', b'FrameRate', b'I-frame', b'PictureRate',
               b'frame_rate', b'Quality', b'Bitrate', b'bitrate', b'AAC', b'Channel',
               b'SampleRate', b'Sample_Num', b'TimeScale', b'Timescale', b'Handler']
    strhits = {}
    for n in needles:
        offs = scanlib.find_string(pb3, n)
        if offs:
            strhits[n.decode('latin1')] = offs
            p('PB3 string %-12r at %s' % (n.decode('latin1'), [hex(x) for x in offs[:10]]))
    sr = scanlib.scan(pb3, PB3_VA)
    p('PB3 scan: adrp_add=%d adrp_ldst=%d movconst=%d' % (
        len(sr['adrp_add']), len(sr['adrp_ldst']), len(sr['movconst'])))
    p('--- PB3 xrefs to muxer/config strings (adrp+add target == string VA) ---')
    for n, offs in strhits.items():
        for o in offs[:6]:
            tgt = PB3_VA + o
            hits = [(h[0], h[2]) for h in sr['adrp_add'] if h[2] == tgt]
            if hits:
                p('  %-12r file 0x%X va 0x%X refs=%s' % (n, o, tgt,
                                                         [(hex(h[0]), hex(h[1])) for h in hits]))
    # ---------- Part 3: app RCP name pool ----------
    app = APP.read_bytes()
    p('APP %s sha256=%s' % (APP.name, hashlib.sha256(app).hexdigest()[:16]))
    pool_lo, pool_hi = 0x11F7DD8, 0x120957A
    p('RCP name pool file 0x%X..0x%X, n_names=%d, n_ptrs=%d' % (
        pool_lo, pool_hi, sum(1 for i in range(pool_lo, pool_hi) if app[i] == 0),
        (0x150A10 - 0x14DFA0) // 8))
    names = []
    o = pool_lo
    while o < pool_hi:
        e = app.find(b'\x00', o)
        names.append(app[o:e].decode('latin1'))
        o = e + 1
    fam = {}
    for nm in names:
        key = nm.split('_')[2] if nm.startswith('RCP_MODE_') and len(nm.split('_')) > 2 else 'other'
        fam[key] = fam.get(key, 0) + 1
    p('RCP families: %s' % dict(sorted(fam.items(), key=lambda kv: -kv[1])))
    want = [b'MP4_1920x1080_60P', b'MOV_1920x1080_60P', b'3840x2160_HEVC_420_IPPP_150M_29p',
            b'FHD_59P', b'1920x1080_59P', b'1920x1080_60P']
    for wnd in want:
        hits = [nm for nm in names if wnd.decode() in nm]
        p('RCP name contains %-34r n=%d sample=%s' % (wnd, len(hits), hits[:6]))
    idx = {nm: i for i, nm in enumerate(names)}
    for nm in ('RCP_MODE_MP4_1920x1080_60P_60P_HIGH_IBBP_CABAC_28M',
               'RCP_MODE_MOV_1920x1080_60P_60P_HIGH_IIII_CAVLC_200M',
               'RCP_MODE_3840x2160_HEVC_420_IPPP_150M_29p_2CORE'):
        i = idx.get(nm)
        if i is not None:
            p('RCP %s idx_=%d ptr=0x%X id=0x%X' % (nm, i, 0x14DFA0 + 8 * i,
                                                   struct.unpack_from('<Q', app, 0x14DFA0 + 8 * i)[0]))

    OUT.joinpath('e2_mp4.out.txt').write_text('\n'.join(w), encoding='utf-8')
    print('\n'.join(w))
    print('WROTE', OUT / 'e2_mp4.out.txt')


if __name__ == '__main__':
    main()
