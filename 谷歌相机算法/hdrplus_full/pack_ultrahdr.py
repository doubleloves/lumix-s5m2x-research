#!/usr/bin/env python3
"""pack_ultrahdr.py — 封装标准 Google Ultra HDR JPEG (XMP GContainer + hdrgm v1.0 + MPF)

将 hdrplus_full 输出的 SDR 图像 (<prefix>_hdr_full.ppm) + Gain Map (<prefix>_gainmap.pgm)
+ 元数据 (<prefix>_gainmap.json) 封装为符合 Google Ultra HDR / ISO 21496-1 兼容规范的
单文件 *_ultrahdr.jpg，可在 macOS Preview / Chrome / iOS Photos / Android 14+ 原生点亮 HDR 高光。

用法：
  python pack_ultrahdr.py <prefix> [out_ultrahdr.jpg] [--quality 95] [--verify]
"""
import argparse
import io
import json
import struct
import sys
from pathlib import Path
from PIL import Image


def build_primary_xmp(gainmap_jpeg_len: int) -> bytes:
    xmp = (
        '<?xpacket begin="\xef\xbb\xbf" id="W5M0MpCehiHzreSzNTczkc9d"?>'
        '<x:xmpmeta xmlns:x="adobe:ns:meta/" x:xmptk="LUMIX-GoogleHDRPlus-v9">'
        '<rdf:RDF xmlns:rdf="http://www.w3.org/1999/02/22-rdf-syntax-ns#">'
        '<rdf:Description rdf:about="" '
        'xmlns:hdrgm="http://ns.adobe.com/hdr-gain-map/1.0/" '
        'xmlns:Container="http://ns.google.com/photos/1.0/container/" '
        'xmlns:Item="http://ns.google.com/photos/1.0/container/item/" '
        'hdrgm:Version="1.0">'
        '<Container:Directory><rdf:Seq>'
        '<rdf:li rdf:parseType="Resource">'
        '<Container:Item Item:Semantic="Primary" Item:Mime="image/jpeg"/>'
        '</rdf:li>'
        '<rdf:li rdf:parseType="Resource">'
        f'<Container:Item Item:Semantic="GainMap" Item:Mime="image/jpeg" Item:Length="{gainmap_jpeg_len}"/>'
        '</rdf:li>'
        '</rdf:Seq></Container:Directory>'
        '</rdf:Description></rdf:RDF></x:xmpmeta>'
        '<?xpacket end="w"?>'
    )
    return b"http://ns.adobe.com/xap/1.0/\x00" + xmp.encode("utf-8")


def build_gainmap_xmp(meta: dict) -> bytes:
    xmp = (
        '<?xpacket begin="\xef\xbb\xbf" id="W5M0MpCehiHzreSzNTczkc9d"?>'
        '<x:xmpmeta xmlns:x="adobe:ns:meta/" x:xmptk="LUMIX-GoogleHDRPlus-v9">'
        '<rdf:RDF xmlns:rdf="http://www.w3.org/1999/02/22-rdf-syntax-ns#">'
        '<rdf:Description rdf:about="" '
        'xmlns:hdrgm="http://ns.adobe.com/hdr-gain-map/1.0/" '
        'hdrgm:Version="1.0" '
        f'hdrgm:GainMapMin="{meta["gain_map_min"]:.6f}" '
        f'hdrgm:GainMapMax="{meta["gain_map_max"]:.6f}" '
        f'hdrgm:Gamma="{meta["gamma"]:.6f}" '
        f'hdrgm:OffsetSDR="{meta["offset_sdr"]:.6f}" '
        f'hdrgm:OffsetHDR="{meta["offset_hdr"]:.6f}" '
        f'hdrgm:HDRCapacityMin="{meta["hdr_capacity_min"]:.6f}" '
        f'hdrgm:HDRCapacityMax="{meta["hdr_capacity_max"]:.6f}" '
        'hdrgm:BaseRenditionIsHDR="False"/>'
        '</rdf:RDF></x:xmpmeta>'
        '<?xpacket end="w"?>'
    )
    return b"http://ns.adobe.com/xap/1.0/\x00" + xmp.encode("utf-8")


def make_app_segment(marker: int, payload: bytes) -> bytes:
    length = len(payload) + 2
    if length > 65535:
        raise ValueError(f"JPEG APP segment too large: {length}")
    return struct.pack(">BBH", 0xFF, marker, length) + payload


def build_mpf_segment(primary_size: int, gainmap_size: int, gainmap_offset_from_tiff: int) -> bytes:
    """构造大端 APP2 MPF (Multi-Picture Format) 段（共 2 张图：Primary + GainMap）"""
    # TIFF header (8 bytes): 'MM', 0x002A, IFD offset = 8
    tiff_hdr = b"MM" + struct.pack(">HI", 42, 8)
    # MP Index IFD: 3 entries (MPFVersion, NumberOfImages, MPEntry) + next IFD (0)
    # IFD size = 2 + 3*12 + 4 = 42 bytes -> MPEntry array starts at offset 8 + 42 = 50
    mp_entry_offset = 8 + 2 + 3 * 12 + 4
    ifd = struct.pack(">H", 3)
    # Tag 0xB000: MPFVersion (UNDEFINED, count=4, value='0100')
    ifd += struct.pack(">HHI", 0xB000, 7, 4) + b"0100"
    # Tag 0xB001: NumberOfImages (LONG, count=1, value=2)
    ifd += struct.pack(">HHII", 0xB001, 4, 1, 2)
    # Tag 0xB002: MPEntry (UNDEFINED, count=32, offset=mp_entry_offset)
    ifd += struct.pack(">HHII", 0xB002, 7, 32, mp_entry_offset)
    # Next IFD offset = 0
    ifd += struct.pack(">I", 0)

    # MPEntry 0 (Primary): attr = 0x030000 (Baseline MP Primary Image), size = primary_size, offset = 0
    entry0 = struct.pack(">IIIHH", 0x030000, primary_size, 0, 0, 0)
    # MPEntry 1 (GainMap): attr = 0x000000 (Undefined / dependent), size = gainmap_size, offset = relative to TIFF hdr
    entry1 = struct.pack(">IIIHH", 0x000000, gainmap_size, gainmap_offset_from_tiff, 0, 0)

    payload = b"MPF\x00" + tiff_hdr + ifd + entry0 + entry1
    return make_app_segment(0xE2, payload)


def insert_after_soi(jpeg_bytes: bytes, segments: bytes) -> bytes:
    if not jpeg_bytes.startswith(b"\xFF\xD8"):
        raise ValueError("Invalid JPEG: missing SOI")
    return jpeg_bytes[:2] + segments + jpeg_bytes[2:]


def pack_ultrahdr(sdr_path: Path, gm_path: Path, meta_path: Path, out_path: Path, quality: int = 95) -> dict:
    meta = json.loads(meta_path.read_text(encoding="utf-8"))

    # 1. 编码 Gain Map 灰度 JPEG 并写入 hdrgm XMP
    gm_img = Image.open(gm_path).convert("L")
    gm_buf = io.BytesIO()
    gm_img.save(gm_buf, format="JPEG", quality=90, optimize=True)
    gm_xmp_seg = make_app_segment(0xE1, build_gainmap_xmp(meta))
    gm_jpeg = insert_after_soi(gm_buf.getvalue(), gm_xmp_seg)

    # 2. 编码 Primary SDR JPEG
    sdr_img = Image.open(sdr_path).convert("RGB")
    sdr_buf = io.BytesIO()
    sdr_img.save(sdr_buf, format="JPEG", quality=quality, subsampling=0)
    sdr_raw = sdr_buf.getvalue()

    # 3. 构造 Primary XMP 与 APP2 MPF（精确回填偏移）
    pri_xmp_seg = make_app_segment(0xE1, build_primary_xmp(len(gm_jpeg)))
    # 先用占位长度算一次 MPF 段长度（固定 98 字节）
    mpf_dummy = build_mpf_segment(0, len(gm_jpeg), 0)
    primary_size = len(sdr_raw) + len(pri_xmp_seg) + len(mpf_dummy)
    # MPF TIFF 头部在文件中的起始位置 = 2 (SOI) + len(pri_xmp_seg) + 4 (FFE2+len) + 4 ('MPF\0')
    mpf_tiff_pos = 2 + len(pri_xmp_seg) + 8
    gainmap_offset_from_tiff = primary_size - mpf_tiff_pos
    mpf_seg = build_mpf_segment(primary_size, len(gm_jpeg), gainmap_offset_from_tiff)
    assert len(mpf_seg) == len(mpf_dummy)

    primary_jpeg = insert_after_soi(sdr_raw, pri_xmp_seg + mpf_seg)
    assert len(primary_jpeg) == primary_size

    final_bytes = primary_jpeg + gm_jpeg
    out_path.write_bytes(final_bytes)
    return {
        "out_path": str(out_path),
        "primary_size": primary_size,
        "gainmap_size": len(gm_jpeg),
        "total_size": len(final_bytes),
        "gainmap_offset": primary_size,
        "gain_map_max_ev": meta["gain_map_max"],
    }


def verify_ultrahdr(path: Path) -> bool:
    data = path.read_bytes()
    assert data[:2] == b"\xFF\xD8", "Missing Primary SOI"
    pos = 2
    found_xmp = False
    found_mpf = False
    gm_file_off = None
    gm_len = None

    while pos < len(data) - 4 and data[pos] == 0xFF:
        marker = data[pos + 1]
        if marker == 0xDA:  # SOS
            break
        seg_len = struct.unpack(">H", data[pos + 2:pos + 4])[0]
        payload = data[pos + 4:pos + 2 + seg_len]
        if marker == 0xE1 and payload.startswith(b"http://ns.adobe.com/xap/1.0/\x00"):
            text = payload[29:].decode("utf-8", errors="ignore")
            if "Item:Semantic=\"GainMap\"" in text and "hdrgm:Version=\"1.0\"" in text:
                found_xmp = True
        elif marker == 0xE2 and payload.startswith(b"MPF\x00"):
            tiff_start = pos + 4 + 4
            # MPEntry 1 is at tiff_start + 50 + 16
            attr, sz, off, _, _ = struct.unpack(">IIIHH", data[tiff_start + 66:tiff_start + 82])
            gm_file_off = tiff_start + off
            gm_len = sz
            found_mpf = True
        pos += 2 + seg_len

    assert found_xmp, "Primary GContainer/hdrgm XMP missing"
    assert found_mpf and gm_file_off is not None, "Primary MPF missing"
    gm_slice = data[gm_file_off:gm_file_off + gm_len]
    assert gm_slice[:2] == b"\xFF\xD8" and gm_slice[-2:] == b"\xFF\xD9", "Secondary GainMap JPEG boundaries mismatch"
    assert b"hdrgm:GainMapMax=" in gm_slice, "Secondary GainMap hdrgm XMP missing"
    return True


def main():
    ap = argparse.ArgumentParser(description="Pack Google Ultra HDR JPEG from hdrplus_full outputs")
    ap.add_argument("prefix", help="Output prefix used by hdrplus_full (expects <prefix>_hdr_full.ppm, _gainmap.pgm, _gainmap.json)")
    ap.add_argument("out", nargs="?", default=None, help="Output Ultra HDR JPEG path (default: <prefix>_ultrahdr.jpg)")
    ap.add_argument("--quality", type=int, default=95)
    ap.add_argument("--verify", action="store_true", help="Verify generated Ultra HDR JPEG structure")
    args = ap.parse_args()

    prefix = args.prefix
    sdr_path = Path(f"{prefix}_hdr_full.ppm")
    gm_path = Path(f"{prefix}_gainmap.pgm")
    meta_path = Path(f"{prefix}_gainmap.json")
    out_path = Path(args.out) if args.out else Path(f"{prefix}_ultrahdr.jpg")

    for p in (sdr_path, gm_path, meta_path):
        if not p.exists():
            print(f"ERR missing input: {p}", file=sys.stderr)
            sys.exit(1)

    info = pack_ultrahdr(sdr_path, gm_path, meta_path, out_path, quality=args.quality)
    print(f"[ultrahdr] packed {info['out_path']} ({info['total_size']/1024:.1f} KB = "
          f"Primary {info['primary_size']/1024:.1f} KB + GainMap {info['gainmap_size']/1024:.1f} KB, "
          f"headroom=+{info['gain_map_max_ev']:.2f} EV)")
    if args.verify:
        verify_ultrahdr(out_path)
        print("[ultrahdr] VERIFY OK: Primary XMP (GContainer+hdrgm) + APP2 MPF + Secondary GainMap JPEG all valid!")


if __name__ == "__main__":
    main()
