#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""WF01 容器核对（纯离线，v2）
输入：fw/S5m2XV27.bin、work/upd_tools/out/v27_plain/(manifest.json + 58 组件)、work/unpacked/*
输出：evidence/upd_program_crosscheck.json
覆盖：头部未记录字段、58 记录 sha 对照、NAND logical 布局/分配粒度/128KiB 块共享、
      program 8x32B T1 与子镜像切片的 sha 交叉、T1 全字段、尾部擦除态。
"""
import struct, json, hashlib, os, zlib

ROOT = "<workspace>"
UPD = ROOT + "/fw/S5m2XV27.bin"
PLAIN = ROOT + "/work/upd_tools/out/v27_plain"
OUT = ROOT + "/analysis/443-deep-data/01-boot/evidence/upd_program_crosscheck.json"
BLK = 0x20000  # 128 KiB NAND 擦除/逻辑分配粒度（由 logical 对齐与 FTL 写单元推断，见 section）

d = open(UPD, "rb").read()
fout = open(UPD, "rb").read(0x1800)
man = json.load(open(PLAIN + "/manifest.json"))

H = {"size": len(d), "size_hex": hex(len(d)),
     "sha256": hashlib.sha256(d).hexdigest()}
H["magic"] = fout[0:4].hex()
for name, off, fmt in [
    ("header_size", 4, "<I"), ("data_align", 8, "<I"),
    ("version", 0x1C, "<H"), ("version_copy", 0x1E, "<H"),
    ("format", 0x20, "<I"), ("build_stamp", 0x24, "<I"),
    ("crc_mode", 0x2C, "<I"), ("field_0x38", 0x38, "<I"),
    ("enc_mode", 0x34, "<I"), ("data_span", 0x3C, "<I"), ("crc32", 0x40, "<I"),
    ("version_at_2BC", 0x2BC, "<H"), ("version_at_2BE", 0x2BE, "<H"),
    ("first_component", 0x2E0, "<I"), ("payload_bytes", 0x2E4, "<I"),
    ("record_count", 0x2E8, "<I")]:
    H[name] = struct.unpack_from(fmt, fout, off)[0]
H["model"] = fout[0x0C:0x1C].split(b"\0")[0].decode()
H["header_copy_equal"] = fout[0x00:0x40] == fout[0x2A0:0x2E0]
H["model_tag"] = fout[0x200:0x210].split(b"\0")[0].decode()
H["sig_nonzero_bytes"] = sum(1 for x in fout[0x220:0x260] if x)
H["header_beyond_0x44_nonzero"] = sum(1 for x in fout[0x44:0x200] if x)
H["gap_17C4_1800_nonzero"] = sum(1 for x in fout[0x17C4:0x1800] if x)
H["crc32_calc"] = zlib.crc32(d[0x200:]) & 0xFFFFFFFF
H["crc32_match"] = H["crc32_calc"] == H["crc32"]
H["records_off"] = 0x2EC
H["records_tail"] = 0x2EC + H["record_count"] * 0x5C
H["records_tail_pad"] = 0x1800 - H["records_tail"]
H["payload_selfconsistent"] = (H["data_span"] - H["first_component"]) == H["payload_bytes"]

# --- 58 records ---
recs = []
for r in man["records"]:
    plain = PLAIN + "/" + r["file"]
    hh = hashlib.sha256(open(plain, "rb").read()).hexdigest()
    recs.append(dict(idx=r["index"], name=r["name"], occurrence=r.get("occurrence"),
                     file_offset=r["file_offset"], abs_offset=r["file_offset"] + 0x200,
                     size=r["size"], logical=r["logical"], flags=r["flags"],
                     status=r["status"], sha256=r["sha256"], plain_sha256=hh,
                     sha_match=(hh == r["sha256"]), iv_nonzero=sum(1 for x in bytes.fromhex(r["iv"]) if x)))
H["records"] = recs
H["sha_match_count"] = sum(1 for r in recs if r["sha_match"])
H["flags_hist"] = {"empty": sum(1 for r in recs if r["status"] == "empty"),
                   "plain": sum(1 for r in recs if r["status"] == "plain"),
                   "aes5": sum(1 for r in recs if r["status"] == "aes5")}
uniq = {}
for r in recs:
    uniq.setdefault(r["name"], []).append(r["idx"])
H["duplicate_names"] = {k: v for k, v in uniq.items() if len(v) > 1}
H["unique_name_count"] = len(uniq)
nz = sorted([r for r in recs if r["size"] > 0], key=lambda r: r["logical"])
H["logical_sorted"] = [dict(idx=r["idx"], name=r["name"], logical=hex(r["logical"]),
                            size=r["size"], end=hex(r["logical"] + r["size"])) for r in nz]
H["logical_last_end"] = nz[-1]["logical"] + nz[-1]["size"]
H["logical_all_64k_aligned"] = all(r["logical"] % 0x10000 == 0 for r in recs)
H["logical_128k_unaligned_names"] = [r["name"] for r in recs if r["logical"] % BLK != 0]
H["logical_granularity"] = "64 KiB（0x10000）；eep_act/eep_exp 小记录占 0x20000 槽"
anom = []
for a, b in zip(nz, nz[1:]):
    gap = b["logical"] - (a["logical"] + a["size"])
    if gap:
        anom.append(dict(prev=a["name"], prev_end=hex(a["logical"] + a["size"]),
                         next=b["name"], next_start=hex(b["logical"]), gap=gap,
                         gap_blocks=gap / BLK))
H["logical_gaps"] = anom
# empty 记录与下一条记录共享 file_offset（边界条件）
H["empty_records_file_offsets"] = [dict(idx=r["idx"], name=r["name"],
                                        file_offset=hex(r["file_offset"]),
                                        next_name=recs[r["idx"] + 1]["name"] if r["idx"] + 1 < len(recs) else None,
                                        next_file_offset=hex(recs[r["idx"] + 1]["file_offset"]) if r["idx"] + 1 < len(recs) else None)
                                   for r in recs if r["size"] == 0]
# NAND flash 绝对逻辑（program base 0x80000 已由 UPD logical 给出；此处列 128K 块编号）
H["logical_blocks"] = {r["name"] + ("" if r["occurrence"] == 1 else "#2"):
                       dict(start_block=r["logical"] // BLK,
                            end_block=(r["logical"] + r["size"] - 1) // BLK,
                            blocks=(r["logical"] + r["size"] + BLK - 1) // BLK - r["logical"] // BLK)
                       for r in recs if r["size"] > 0}
# 关键共享块（rtos/U-Boot/kernel/T1 边界）
H["boundary_blocks"] = {
    "T1+rtos_head": dict(block=4, logical=hex(0x80000), span="0x80000..0x100000",
                         content="T1(0x80000..0x80200) + rtos body 头"),
    "rtos_tail+uboot": dict(block=17, logical=hex(0x220000), span="0x220000..0x240000",
                            content="rtos 尾(0x220000..0x225C00) + U-Boot 头(0x225C00..)"),
    "uboot_tail+kernel": dict(block=19, logical=hex(0x260000), span="0x260000..0x280000",
                              content="U-Boot 尾(0x260000..0x271400) + kernel 头(0x271400..)"),
}

# --- program ---
P = open(PLAIN + "/05_program.bin", "rb").read()
H["program"] = dict(size=len(P), sha256=hashlib.sha256(P).hexdigest(),
                    header_0x100_0x1ff_all_zero=all(x == 0 for x in P[0x100:0x200]))
t1 = []
for i in range(8):
    load, entry = struct.unpack_from("<QQ", P, i * 32)
    start, count, alt_start, alt_count = struct.unpack_from("<IIII", P, i * 32 + 16)
    t1.append(dict(idx=i, load=hex(load), entry=hex(entry), start=start, start_hex=hex(start),
                   count=count, count_hex=hex(count), size=count * 512,
                   prog_off=hex(start * 512), alt_start=alt_start, alt_count=alt_count,
                   alt_size=alt_count * 512))
H["program_t1"] = t1
chain = []
prev_end = None
ok = True
for e in t1:
    off = int(e["prog_off"], 16)
    if prev_end is not None and off != prev_end:
        ok = False
    chain.append(off)
    prev_end = off + e["size"]
H["program_chain_contiguous"] = ok
H["program_data_end"] = prev_end
tail = P[prev_end:]
H["program_tail"] = dict(start=hex(prev_end), length=len(tail),
                         ff_bytes=sum(1 for x in tail if x == 0xFF))
H["t1_sizes_512_multiple"] = all(e["size"] % 512 == 0 for e in t1)
H["t1_alt0_sum_equals_entry1_start"] = (t1[0]["alt_start"] + t1[0]["alt_count"]) == t1[1]["start"]
H["t1_alt_equals_main"] = {e["idx"]: (e["alt_start"] == e["start"] and e["alt_count"] == e["count"])
                           for e in t1}
# 子镜像切出 sha 并与 work/unpacked 交叉
unp = {0: "work/unpacked/rtos/rtos.bin", 2: "work/unpacked/uboot/uboot.bin",
       4: "work/unpacked/dtb/devicetree.dtb", 7: "work/unpacked/image7/image7.bin"}
subs = []
for e in t1:
    off = int(e["prog_off"], 16)
    blob = P[off:off + e["size"]]
    item = dict(idx=e["idx"], off=hex(off), size=e["size"],
                slice_sha256=hashlib.sha256(blob).hexdigest())
    if e["idx"] in unp:
        p = ROOT + "/" + unp[e["idx"]]
        if os.path.exists(p):
            item["unpacked"] = unp[e["idx"]]
            item["unpacked_sha256"] = hashlib.sha256(open(p, "rb").read()).hexdigest()
            item["match"] = item["slice_sha256"] == item["unpacked_sha256"]
    if e["idx"] == 3:
        # gzip → Image
        import gzip, io
        try:
            img = gzip.decompress(blob)
            item["decompressed_size"] = len(img)
            item["decompressed_sha256"] = hashlib.sha256(img).hexdigest()
        except Exception as ex:  # noqa
            item["decompress_error"] = str(ex)
    if e["idx"] in (5, 6):
        item["squashfs_magic"] = blob[:4].decode("latin1")
        item["squashfs_bytes_used"] = struct.unpack_from("<Q", blob, 0x28)[0]
        item["squashfs_block_size"] = struct.unpack_from("<I", blob, 0x0C)[0]
    subs.append(item)
H["program_subimages"] = subs
H["program_subimage_external_match"] = {str(s["idx"]): s.get("match") for s in subs if "match" in s}

# --- 组件画像 ---
def sha(p):
    return hashlib.sha256(open(ROOT + "/" + p, "rb").read()).hexdigest()
H["artifacts"] = {
    "loader1_component": dict(path="work/upd_tools/out/v27_plain/01_loader1.bin",
                              size=os.path.getsize(PLAIN + "/01_loader1.bin"),
                              sha256=sha("work/upd_tools/out/v27_plain/01_loader1.bin")),
    "loader1_payload": dict(path="work/smcentry/bootmon_27_full.bin",
                            size=os.path.getsize(ROOT + "/work/smcentry/bootmon_27_full.bin"),
                            sha256=sha("work/smcentry/bootmon_27_full.bin")),
    "compress_pr_app": dict(path="work/compress_pr_app.bin",
                            size=os.path.getsize(ROOT + "/work/compress_pr_app.bin"),
                            sha256=sha("work/compress_pr_app.bin")),
    "program": dict(path="work/upd_tools/out/v27_plain/05_program.bin",
                    size=os.path.getsize(PLAIN + "/05_program.bin"),
                    sha256=sha("work/upd_tools/out/v27_plain/05_program.bin")),
}
# loader1 组件 = 0x800 头 + payload
l1 = open(PLAIN + "/01_loader1.bin", "rb").read()
pl = open(ROOT + "/work/smcentry/bootmon_27_full.bin", "rb").read()
H["loader1_header"] = dict(first_bytes=l1[:0x14].hex(),
                           version=struct.unpack_from("<I", l1, 0)[0],
                           load=hex(struct.unpack_from("<I", l1, 4)[0]),
                           entry=hex(struct.unpack_from("<I", l1, 8)[0]),
                           size=struct.unpack_from("<I", l1, 0x0C)[0],
                           header_size=struct.unpack_from("<I", l1, 0x10)[0],
                           payload_matches_payload_file=(l1[0x800:] == pl),
                           header_nonzero_0x14_0x800=sum(1 for x in l1[0x14:0x800] if x))

json.dump(H, open(OUT, "w"), indent=1, ensure_ascii=False)
print("wrote", OUT)
for k in ("size", "magic", "header_size", "data_align", "version", "field_0x38", "crc_mode",
          "enc_mode", "data_span", "record_count", "sha_match_count", "flags_hist",
          "unique_name_count", "duplicate_names", "logical_all_64k_aligned", "logical_128k_unaligned_names", "logical_last_end",
          "payload_selfconsistent", "gap_17C4_1800_nonzero", "header_beyond_0x44_nonzero"):
    print(k, "=", H[k])
print("logical gaps:", json.dumps(H["logical_gaps"], ensure_ascii=False)[:800])
print("program:", H["program"])
print("t1 sizes 512x:", H["t1_sizes_512_multiple"], "chain:", H["program_chain_contiguous"],
      "alt0 sum==entry1:", H["t1_alt0_sum_equals_entry1_start"], "tail:", H["program_tail"])
print("subimages:", json.dumps(H["program_subimages"], ensure_ascii=False)[:1200])
print("loader1 header:", H["loader1_header"])
