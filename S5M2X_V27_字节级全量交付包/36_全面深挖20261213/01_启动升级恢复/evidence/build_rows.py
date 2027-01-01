#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""生成 rows.csv（18 列）与 relations.csv（7 列）。
数据来源全部为本次离线直读/反汇编（见 evidence/*.json、evidence/dis_boot_chain.txt），
旧报告只作为交叉引用写在 evidence 列。
"""
import csv
import os

ROOT = "<workspace>"
OUTDIR = ROOT + "/analysis/443-deep-data/01-boot"
EV = "analysis/443-deep-data/01-boot/evidence"

# rid, workflow, stage_seq, stage, lane, layer, component, file_offset, length,
# va, pa, register, bits, value, meaning, evidence, confidence, tags
R = []
A = "◆"   # 直证
S = "◇"   # 强推断
O = "○"   # 未验证


def add(rid, wf, seq, stage, lane, layer, comp, foff="", ln="", va="", pa="",
        reg="", bits="", val="", meaning="", ev="", conf=A, tags=""):
    R.append([rid, wf, seq, stage, lane, layer, comp, foff, ln, va, pa, reg,
              bits, val, meaning, ev, conf, tags])


# ============================ WF01 容器 ============================
add("BOOT-0001", "WF01", 1, "UPD 文件", "HOST", "container", "fw/S5m2XV27.bin",
    "0x0", 179207168, "", "", "", "", "0xAAE7C00",
    "V2.7 官方 UPD 包本体：179,207,168 B，SHA-256 58603257…474a",
    f"本表实测 sha256sum；{EV}/upd_program_crosscheck.json", A, "boot;upd;container")
add("BOOT-0002", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x0", 4, "", "", "", "[31:0]", "55 50 44 00",
    "容器 magic = 'UPD\\0'；引擎 parse 唯一接受的入口标识",
    "本表实测；dis_boot_chain.txt [app] 0x7CF410", A, "boot;upd;magic")
add("BOOT-0003", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x4", 4, "", "", "", "[31:0]", "0x200",
    "header_size=0x200；引擎 0x7CF440 要求 <=0x200 否则 0x80000006",
    "本表实测；dis_boot_chain.txt [app] 0x7CF440", A, "boot;upd;header")
add("BOOT-0004", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x8", 4, "", "", "", "[31:0]", "0x200",
    "data_align=0x200；同时决定 TOC 记录步长：>0x1FF 用 92 B/条，否则 24 B/条",
    "本表实测；dis_boot_chain.txt [app] 0x7CFE88-0x7CFEB4", A, "boot;upd;toc;boundary")
add("BOOT-0005", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0xC", 16, "", "", "", "", "4D 43 38 32 32 33 58 00",
    "model='MC8223X'（NUL 填充 16 B）；与身份缓冲 strcmp，失配 → 0x80000064",
    "本表实测；dis_boot_chain.txt [app] 0x7D14FC", A, "boot;upd;model")
add("BOOT-0006", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x1C", 2, "", "", "", "[15:0]", "0x0274",
    "version=0x0274（V2.7.4）；引擎要求 > 配置最低版本，否则 0x80000064",
    "本表实测；dis_boot_chain.txt [app] 0x7D1504", A, "boot;upd;version")
add("BOOT-0007", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x1E", 2, "", "", "", "[15:0]", "0x0274",
    "版本冗余副本 #1；另两处在 +0x2BC/+0x2BE，四处实测一致（抗单点损坏）",
    "本表实测（0x1C/0x1E/0x2BC/0x2BE=0x274）", A, "boot;upd;version")
add("BOOT-0008", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x20", 4, "", "", "", "[31:0]", "0x00010004",
    "format=0x00010004；低 nibble=4 决定是否执行 model strcmp（低 nibble=0 跳过）",
    "本表实测；dis_boot_chain.txt [app] 0x7D14B8/0x7D14F8", A, "boot;upd;format")
add("BOOT-0009", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x24", 4, "", "", "", "[31:0]", "0x02102019",
    "build_stamp=0x02102019（BCD 02/10 20:19）",
    "本表实测", A, "boot;upd;stamp")
add("BOOT-0010", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x2C", 4, "", "", "", "[31:0]", "3",
    "crc_mode=3；引擎只接受 {0,2,3}（1<<mode & 0xD），3 走 CRC 流 0x7CE758",
    "本表实测；dis_boot_chain.txt [app] 0x7D1528/0x7CE6D8", A, "boot;upd;crc")
add("BOOT-0011", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x34", 4, "", "", "", "[31:0]", "3",
    "enc_mode=3；引擎只接受 {0,2,3}，3 走 AES 流 0x7CF030（5 轮 AES-128-CBC）",
    "本表实测；dis_boot_chain.txt [app] 0x7D1560/0x7CE738", A, "boot;upd;aes")
add("BOOT-0012", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x38", 4, "", "", "", "[31:0]", "0x200",
    "443/09d 未记录的字段：+0x38=0x200（与 header_size/data_align 同值）；引擎未发现读取点，语义 ○",
    "本表实测；dis_boot_chain.txt [app] 0x7D1400-0x7D15F4 全段无 [hdr+0x38] 访问", A, "boot;upd;unrecorded")
add("BOOT-0013", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x3C", 4, "", "", "", "[31:0]", "0x0AAE7A00",
    "data_span=文件长-0x200=179,206,656；组件校验 0x7CF630 用它做 span 上限",
    "本表实测；dis_boot_chain.txt [app] 0x7CF654-0x7CF684", A, "boot;upd;span")
add("BOOT-0014", "WF01", 1, "UPD 头", "HOST", "container", "fw/S5m2XV27.bin",
    "0x40", 4, "", "", "", "[31:0]", "0x752E308D",
    "crc32=zlib.crc32(file[0x200:]) 实测相等（整包 CRC）",
    "本表实测 zlib.crc32；upd_program_crosscheck.json crc32_match=true", A, "boot;upd;crc")
add("BOOT-0015", "WF01", 1, "UPD 签名区", "HOST", "container", "fw/S5m2XV27.bin",
    "0x200", 32, "", "", "", "", "panasonic",
    "厂商 tag='panasonic'（9 B+NUL）；签名/公钥本体不入报告",
    "本表实测", A, "boot;upd;signature")
add("BOOT-0016", "WF01", 1, "UPD 签名区", "HOST", "container", "fw/S5m2XV27.bin",
    "0x220", 64, "", "", "", "", "指纹 6601f80a…",
    "ECDSA P-256 r||s = 64 B @0x220（63 B 非零）；只记指纹不抄字节",
    "本表实测（sig_nonzero_bytes=63）", A, "boot;upd;signature")
add("BOOT-0017", "WF01", 1, "UPD 头副本", "HOST", "container", "fw/S5m2XV27.bin",
    "0x2A0", 64, "", "", "", "", "==header[0:0x40]",
    "头副本 @0x2A0 与 file[0:0x40] 逐字节相同（双份头，抗单点损坏）",
    "本表实测 header_copy_equal=true", A, "boot;upd;header")
add("BOOT-0018", "WF01", 1, "UPD TOC", "HOST", "container", "fw/S5m2XV27.bin",
    "0x2E0", 4, "", "", "", "[31:0]", "0x1600",
    "first_component=0x1600（相对数据区）；绝对首组件 = 0x1600+0x200 = 0x1800",
    "本表实测；upd_program_crosscheck.json", A, "boot;upd;toc")
add("BOOT-0019", "WF01", 1, "UPD TOC", "HOST", "container", "fw/S5m2XV27.bin",
    "0x2E4", 4, "", "", "", "[31:0]", "0x0AAE6400",
    "payload_bytes=0xAAE6400 = data_span-0x1600，与文件长自洽",
    "本表实测 payload_selfconsistent=true", A, "boot;upd;toc")
add("BOOT-0020", "WF01", 1, "UPD TOC", "HOST", "container", "fw/S5m2XV27.bin",
    "0x2E8", 4, "", "", "", "[31:0]", "58",
    "record_count=58；记录表紧接其后 0x2EC，92 B/条 → 表尾 0x17C4",
    "本表实测；dis_boot_chain.txt [app] 0x7CFE00", A, "boot;upd;toc")
add("BOOT-0021", "WF01", 1, "UPD 记录", "HOST", "container", "fw/S5m2XV27.bin",
    "0x2EC", 92, "", "", "", "", "name[12]/off/size/logical/flags/sha/iv",
    "单条记录 92 B：+0 name[12]、+0xC file_offset、+0x10 size、+0x14 logical、+0x18 flags(2/3)、+0x1C sha256[32]、+0x3C iv[16]",
    "本表实测；upd_program_crosscheck.json", A, "boot;upd;record")
add("BOOT-0022", "WF01", 1, "UPD TOC 尾部", "HOST", "container", "fw/S5m2XV27.bin",
    "0x17C4", 60, "", "", "", "", "全 0",
    "记录表尾 0x17C4..0x1800 共 0x3C B 全 0；可用于检测 record_count 被改大/改小",
    "本表实测 gap_17C4_1800_nonzero=0", A, "boot;upd;toc;boundary")
add("BOOT-0023", "WF01", 1, "UPD 记录校验", "HOST", "container", "58 组件（v27_plain）",
    "", "", "", "", "", "", "58/58 SHA 匹配",
    "58 条记录的 sha256 字段与解密后明文组件 SHA-256 全部相等（0 例外）",
    "本表实测 sha256sum；upd_program_crosscheck.json sha_match_count=58", A, "boot;upd;verify")
add("BOOT-0024", "WF01", 1, "UPD 记录分类", "HOST", "container", "fw/S5m2XV27.bin",
    "", "", "", "", "", "", "4 空/11 明文/43 AES",
    "58 条 = 4 条 size=0（boot/loader2/loader3/storage）+ 11 条 flags=2 明文 + 43 条 flags=3 AES",
    "本表实测 flags_hist={empty:4,plain:11,aes5:43}", A, "boot;upd;record")
add("BOOT-0025", "WF01", 1, "UPD 记录边界", "HOST", "container", "fw/S5m2XV27.bin",
    "", "", "", "", "", "", "空记录 offset 与后继相同",
    "4 条空记录不占包内空间：其 file_offset 与下一条非空记录相同（如 boot/loader1 均 0x1600；loader2/3/storage+program 均 0x21800）",
    "本表实测 empty_records_file_offsets", A, "boot;upd;boundary")
add("BOOT-0026", "WF01", 1, "UPD 记录边界", "HOST", "container", "fw/S5m2XV27.bin",
    "", "", "", "", "", "", "4 组重名/54 唯一",
    "记录名可重复：postboot1_r[7,12]、postboot3_r[9,13]、postboot5_r[11,14]、dsp_eisldc_[45,46]；引擎按 index 遍历，不按名字定位",
    "本表实测 duplicate_names；dis_boot_chain.txt [app] 0x7CFE40 入参 w1=index", A, "boot;upd;boundary")
add("BOOT-0027", "WF01", 2, "NAND 逻辑布局", "STORAGE", "container", "UPD logical 字段",
    "", "", "", "", "", "", "64 KiB 对齐",
    "58 条 logical 全部 64 KiB(0x10000) 对齐；分配粒度 = 64 KiB",
    "本表实测 logical_all_64k_aligned=true", A, "boot;nand;layout")
add("BOOT-0028", "WF01", 2, "NAND 逻辑布局", "STORAGE", "container", "UPD logical 字段",
    "", "", "", "", "", "", "3 条仅 64 KiB 对齐",
    "dsp_kizu_d(0x9F90000)/dsp_eisldc_#2(0x9FB0000)/raw_kizu_d(0x9FD0000) 只 64 KiB 对齐，其余按 128 KiB 槽",
    "本表实测 logical_128k_unaligned_names", A, "boot;nand;layout")
add("BOOT-0029", "WF01", 2, "NAND 逻辑布局", "STORAGE", "container", "UPD logical 字段",
    "", "", "", "", "", "", "eep 小记录占 0x20000 槽",
    "eep_act_a(512B)/eep_act_b(512B)/eep_exp_a/b(12288B) 均各占 0x20000 槽（与 eep 类 128 KiB 擦除块写入一致）",
    "本表实测 logical_gaps 0.99/0.91 块", A, "boot;nand;layout;boundary")
add("BOOT-0030", "WF01", 2, "NAND 逻辑布局", "STORAGE", "container", "UPD logical 字段",
    "", "", "", "", "", "", "2 处 64 KiB 空洞",
    "hr_c_prog→hr_d_prog（0x93B0000..0x93C0000）与 pzm_data→xtk（0x94D0000..0x94E0000）各留 64 KiB 空洞",
    "本表实测 logical_gaps gap=0x10000", A, "boot;nand;layout")
add("BOOT-0031", "WF01", 2, "NAND 逻辑布局", "STORAGE", "container", "UPD logical 字段",
    "", "", "", "", "", "", "末尾 0xABE0000",
    "全部非空记录 logical 空间末尾 = 0xABE0000（180,224,000 B ≈172 MiB）；相对 250 MiB 逻辑容量余量约 70 MiB",
    "本表实测 logical_last_end；容量口径 R290 §5.1（◇）", A, "boot;nand;layout")

# program 容器
add("BOOT-0032", "WF01", 3, "program 容器", "HOST", "container", "05_program.bin",
    "0x0", 46923776, "", "", "", "", "sha 965f7129…",
    "program 组件 46,923,776 B（0x2CC0000），SHA-256 965f7129…46da（与 443 §2.2 一致）",
    "本表实测 sha256；upd_program_crosscheck.json", A, "boot;program;container")
add("BOOT-0033", "WF01", 3, "program T1", "HOST", "container", "05_program.bin",
    "0x0", 32, "", "", "", "", "8×32 B",
    "T1 = 8×32 B 子镜像描述符：+0 load(u64)/+8 entry(u64)/+0x10 start_sector(u32)/+0x14 count(u32)/+0x18 alt_start/+0x1C alt_count",
    "本表实测；dis_boot_chain.txt [boot] 0x20A8 段；09d §2.5", A, "boot;program;t1")
add("BOOT-0034", "WF01", 3, "program 保留区", "HOST", "container", "05_program.bin",
    "0x100", 256, "", "", "", "", "全 0",
    "T1 之后 0x100..0x1FF 全 0：无第二份表、无名字表、无 checksum（与 09d 一致）",
    "本表实测 header_0x100_0x1ff_all_zero", A, "boot;program;t1")
for i, name, off, cnt, size, load, extra in [
    (0, "rtos", "0x200", "0xD2D", 1726976, "0x4_0F926000", "entry=0x4_0F926000；alt=0x5FF/0x72F"),
    (1, "linux_entry", "0x1A5C00", "0", 0, "0x4_03700000", "size=0 的空占位"),
    (2, "uboot", "0x1A5C00", "0x25C", 309248, "0x4_00180000", ""),
    (3, "kernel", "0x1F1400", "0x2AEC", 5625856, "0x4_00200000", "gzip"),
    (4, "devicetree", "0x74EC00", "0x34", 26624, "0x4_01290000", "FDT v17"),
    (5, "rootfs_slram0", "0x755400", "0x1AB0", 3497984, "0x4_012A0000", "squashfs"),
    (6, "rootfs_slram1", "0xAAB400", "0x92B0", 19226624, "0x4_016A0000", "squashfs"),
    (7, "image7", "0x1D01400", "0x250", 303104, "0（不加载）", "u32 地址/值流"),
]:
    add(f"BOOT-{35+i:04d}", "WF01", 3, "program T1 项#" + str(i), "HOST", "container",
        "05_program.bin", off, 32, "", "", "", "", f"start={cnt} count={cnt} load={load}",
        f"T1[{i}] {name}：program 内偏移 {off}、{cnt} 扇区={size} B、load={load}；{extra}",
        f"本表实测；upd_program_crosscheck.json program_t1[{i}]", A, "boot;program;t1")
add("BOOT-0043", "WF01", 3, "program T1 自洽", "HOST", "container", "05_program.bin",
    "", "", "", "", "", "", "512 整除/无 gap",
    "8 项 count*512 == size 且 size 全为 512 倍数；8 段首尾相接无 gap（rtos 0x200→0x1A5C00→…→0x1D4B400）",
    "本表实测 t1_sizes_512_multiple=true、program_chain_contiguous=true", A, "boot;program;t1")
add("BOOT-0044", "WF01", 3, "program T1 alt", "HOST", "container", "05_program.bin",
    "", "", "", "", "", "", "#0 alt=0x5FF/0x72F",
    "只有 T1[0] 的 alt_start/alt_count 与 start/count 不同，且 0x5FF+0x72F=0xD2E=T1[1].start ⇒ 描述 rtos 自身范围的第二段（热启动只重载该段）",
    "本表实测 t1_alt0_sum_equals_entry1_start=true；dis_boot_chain.txt [boot] 0x21F8-0x2210", A, "boot;program;t1;warm")
add("BOOT-0045", "WF01", 3, "program 尾部", "HOST", "container", "05_program.bin",
    "0x1D4B400", 16206848, "", "", "", "", "全 0xFF",
    "数据区止于 0x1D4B400，其后 16,206,848 B 全 0xFF（擦除态），program 容器无 checksum/签名",
    "本表实测 program_tail ff_bytes=16206848", A, "boot;program;container")
add("BOOT-0046", "WF01", 4, "子镜像交叉核对", "HOST", "container", "05_program.bin",
    "0x200", 1726976, "", "", "", "", "==rtos.bin",
    "T1[0] 切片 SHA-256 == work/unpacked/rtos/rtos.bin（独立解包器交叉验证）",
    "本表实测；upd_program_crosscheck.json program_subimages[0]", A, "boot;program;verify")
add("BOOT-0047", "WF01", 4, "子镜像交叉核对", "HOST", "container", "05_program.bin",
    "0x1A5C00", 309248, "", "", "", "", "==uboot.bin",
    "T1[2] 切片 SHA-256 == work/unpacked/uboot/uboot.bin（db60b0cc…）",
    "本表实测；program_subimages[2]", A, "boot;program;verify")
add("BOOT-0048", "WF01", 4, "子镜像交叉核对", "HOST", "container", "05_program.bin",
    "0x74EC00", 26624, "", "", "", "", "==devicetree.dtb",
    "T1[4] 切片 SHA-256 == work/unpacked/dtb/devicetree.dtb（d7d5db72…）",
    "本表实测；program_subimages[4]", A, "boot;program;verify")
add("BOOT-0049", "WF01", 4, "子镜像交叉核对", "HOST", "container", "05_program.bin",
    "0x1D01400", 303104, "", "", "", "", "==image7.bin",
    "T1[7] 切片 SHA-256 == work/unpacked/image7/image7.bin（3a589041…）",
    "本表实测；program_subimages[7]", A, "boot;program;verify")
add("BOOT-0050", "WF01", 4, "子镜像交叉核对", "HOST", "container", "05_program.bin",
    "0x1F1400", 5625856, "", "", "", "", "gzip→13,834,248 B",
    "T1[3] 切片解 gzip → 13,834,248 B，SHA-256 671b7dcf…7f52（＝kernel Image）",
    "本表实测 gzip.decompress；program_subimages[3]", A, "boot;program;verify")
add("BOOT-0051", "WF01", 4, "子镜像交叉核对", "HOST", "container", "05_program.bin",
    "0x755400", 3497984, "", "", "", "", "hsqs/bytes_used 3494565",
    "T1[5] squashfs：magic 'hsqs'、bytes_used=3,494,565、block_size=131072",
    "本表实测 program_subimages[5]", A, "boot;program;verify")
add("BOOT-0052", "WF01", 4, "子镜像交叉核对", "HOST", "container", "05_program.bin",
    "0xAAB400", 19226624, "", "", "", "", "hsqs/bytes_used 19226570",
    "T1[6] squashfs：magic 'hsqs'、bytes_used=19,226,570、block_size=131072",
    "本表实测 program_subimages[6]", A, "boot;program;verify")

# ============================ WF02 启动 ============================
add("BOOT-0053", "WF02", 1, "loader1 组件头", "BOOTROM", "boot", "01_loader1.bin",
    "0x0", 4, "", "", "", "[31:0]", "1",
    "loader1 组件头 version=1",
    "本表实测 loader1_header.version=1", A, "boot;loader1")
add("BOOT-0054", "WF02", 1, "loader1 组件头", "BOOTROM", "boot", "01_loader1.bin",
    "0x4", 8, "", "0x08200000", "", "[31:0]", "0x08200000",
    "load=0x08200000；entry=0x08200000（两字段相同）",
    "本表实测 loader1_header", A, "boot;loader1")
add("BOOT-0055", "WF02", 1, "loader1 组件头", "BOOTROM", "boot", "01_loader1.bin",
    "0xC", 8, "", "", "", "[31:0]+[31:0]", "size=0x1F800/header=0x800",
    "payload size=0x1F800=129,024 B、header_size=0x800；两值之和 0x20000=组件全长（新精确化）",
    "本表实测 loader1_header.size/header_size", A, "boot;loader1")
add("BOOT-0056", "WF02", 1, "loader1 载荷", "BOOTROM", "boot", "bootmon_27_full.bin",
    "0x0", 129024, "0x08200000", "0x08200000", "", "", "SHA 382274de…acb8",
    "bootmon_27_full.bin 即 loader1 载荷，file 0 = PA 0x08200000；sha 382274de…",
    "本表实测；upd_program_crosscheck.json artifacts.loader1_payload", A, "boot;loader1")
add("BOOT-0057", "WF02", 2, "EL3 入口", "EL3", "boot", "bootmon_27_full.bin",
    "0x0", 4, "0x08200000", "0x08200000", "", "", "mov x0,xzr",
    "EL3 入口首指令清 x0（随后 x1–x30 连清），随后 0x082000D8 调 cache/内存初始化",
    "本表实测；09d §3.2；dis_boot_chain.txt [boot] 0x1E0", A, "boot;el3")
add("BOOT-0058", "WF02", 2, "按核分发", "EL3", "boot", "bootmon_27_full.bin",
    "0x218", 0x24, "0x08200218", "0x08200218", "MPIDR_EL1",
    "", "mpidr&3", "读 MPIDR_EL1 取 core id：0→main、1/2→eret EL1、3→quickboot 魔数检查",
    "本表实测；dis_boot_chain.txt [boot] 0x218-0x238", A, "boot;el3")
add("BOOT-0059", "WF02", 2, "core0 main", "EL3", "boot", "bootmon_27_full.bin",
    "0x20A8", 0x1B0, "0x082020A8", "0x082020A8", "", "", "",
    "core0 调 main 0x082020A8：读 NAND T1 → 载 RTOS → 载 compress_pr → 交接 RTOS",
    "本表实测；dis_boot_chain.txt [boot] 0x20A8", A, "boot;loader1;main")
add("BOOT-0060", "WF02", 2, "串口初始化", "EL3", "boot", "bootmon_27_full.bin",
    "0x20E0", 8, "0x082020E0", "0x082020E0", "", "w0=6,w1=0x1C200", "115200",
    "main 早期以 115200 波特率初始化调试串口（w1=0x1C200）",
    "本表实测；dis_boot_chain.txt [boot] 0x20E0-0x20EC", A, "boot;uart")
add("BOOT-0061", "WF02", 2, "启动状态块清零", "EL3", "boot", "bootmon_27_full.bin",
    "0x22E8", 0x10, "0x082022E8", "0x082022E8", "", "", "0x4_00080000/0x100",
    "main 调 0x082022DC：memset(PA 0x4_00080000, 0, 0x100)，即清 loader1↔RTOS 状态块",
    "本表实测；dis_boot_chain.txt [boot] 0x22DC-0x22F4", A, "boot;status;warm")
add("BOOT-0062", "WF02", 2, "T1 读取", "EL3", "boot", "bootmon_27_full.bin",
    "0x214C", 0x14, "0x0820214C", "0x0820214C", "", "", "part=0,cnt=4,off=0",
    "main 读 NAND 分区 0 的 4 个 512 B 扇区（2 KiB）到 sp+0x60，即 program T1（含 0x100 表+0x700 零区）",
    "本表实测；dis_boot_chain.txt [boot] 0x213C-0x2160", A, "boot;nand;t1")
add("BOOT-0063", "WF02", 2, "冷/热判决", "EL3", "boot", "bootmon_27_full.bin",
    "0x2168", 8, "0x08202168", "0x08202168", "", "", "mode=0/非0",
    "main 调 0x08201550 取 boot mode；写状态块 byte[+0x108]；mode!=0 时走热启动增量载入并跳过 compress_pr",
    "本表实测；dis_boot_chain.txt [boot] 0x2168/0x222C/0x2230", A, "boot;warm;mode")
add("BOOT-0064", "WF02", 2, "RTOS 冷载入", "EL3", "boot", "bootmon_27_full.bin",
    "0x2188", 0x10, "0x08202188", "0x08202188", "", "", "start=1,count=0xD2D",
    "cold：从 T1[0]+0x10/+0x14 取 start/count，读 1,726,976 B → PA 0x4_0F926000（T1[0].load）",
    "本表实测；dis_boot_chain.txt [boot] 0x218C-0x2210", A, "boot;rtos;cold")
add("BOOT-0065", "WF02", 2, "RTOS 热载入", "EL3", "boot", "bootmon_27_full.bin",
    "0x21F8", 0x14, "0x082021F8", "0x082021F8", "", "", "alt=0x5FF/0x72F",
    "warm：改用 T1[0]+0x18/+0x1C（0x5FF/0x72F），目标 = load+(alt_start-start)*512 = PA 0x4_0F926000+0xBFC00，只重载 rtos 第二段（新解）",
    "本表实测；dis_boot_chain.txt [boot] 0x21F4-0x2210", A, "boot;rtos;warm")
add("BOOT-0066", "WF02", 2, "状态块写者", "EL3", "boot", "bootmon_27_full.bin",
    "0x222C", 0x4C, "0x0820222C", "0x0820222C", "", "", "0x4_00080100/104/108",
    "loader1 写 PA 0x4_00080108=mode、0x4_00080100=compress_pr[0]、0x4_00080104=compress_pr[4]（写者定位，新）",
    "本表实测；dis_boot_chain.txt [boot] 0x2220-0x2278", A, "boot;status;warm;writer")
add("BOOT-0067", "WF02", 2, "compress_pr 头", "EL3", "boot", "bootmon_27_full.bin",
    "0x2248", 0x14, "0x08202248", "0x08202248", "", "", "sector 0x16600,cnt 4",
    "cold 路径读 program 相对扇区 0x16600（=逻辑 0x2D40000，compress_pr 起点）4 个扇区到暂存 PA 0x4_2D0E0000",
    "本表实测；dis_boot_chain.txt [boot] 0x2234-0x2254", A, "boot;compress_pr")
add("BOOT-0068", "WF02", 2, "compress_pr 载荷", "EL3", "boot", "bootmon_27_full.bin",
    "0x2268", 0x1C, "0x08202268", "0x08202268", "", "", "sector 0x16604",
    "读 compress_pr 载荷到暂存 PA 0x4_2D0E0000（扇区数=(packed+0x1FF)>>9；packed=[暂存+4]）",
    "本表实测；dis_boot_chain.txt [boot] 0x2264-0x2284", A, "boot;compress_pr")
add("BOOT-0069", "WF02", 2, "RTOS 交接", "EL3", "boot", "bootmon_27_full.bin",
    "0x228C", 0x10, "0x0820228C", "0x0820228C", "", "", "entry=T1[0].entry",
    "main 取 T1[0]+0x08(entry=0x4_0F926000) 调 0x08201DF4：写 PA 0x08400200 后经 0x08200408 eret",
    "本表实测；dis_boot_chain.txt [boot] 0x228C-0x2298/0x1DF4", A, "boot;rtos;handoff")
add("BOOT-0070", "WF02", 2, "core0-2 eret", "EL3", "boot", "bootmon_27_full.bin",
    "0x408", 0x38, "0x08200408", "0x08200408", "SCR_EL3/SPSR_EL3/ELR_EL3", "",
    "SCR=0x400;SPSR=0x3C5;ELR=[0x08400200]",
    "core1/2（及 core0 经 0x08201DF4）eret 到 EL1h：ELR 取 SRAM 0x08400200（=RTOS entry 写入点）",
    "本表实测；dis_boot_chain.txt [boot] 0x408-0x440", A, "boot;el3;handoff")
add("BOOT-0071", "WF02", 3, "core3 quickboot", "EL3", "boot", "bootmon_27_full.bin",
    "0x248", 0x48, "0x08200248", "0x08200248", "", "", "0x4_00080C08",
    "core3 读 PA 0x4_00080C08 与 0xDEADCAFE_0001BEEF 比较；相等→清魔数、跳 [0x4_00080C00]；不等→冷路径",
    "本表实测；dis_boot_chain.txt [boot] 0x248-0x288", A, "boot;quickboot")
add("BOOT-0072", "WF02", 3, "core3 冷路径", "EL3", "boot", "bootmon_27_full.bin",
    "0xB46C", 0x18, "0x0820B46C", "0x0820B46C", "", "", "entry=[0x840001F8]",
    "core3 冷路径：entry=[0x084001F8]、arg=[0x084001F0]，经 0x0820B3D0 交接（U-Boot 由上层预置）",
    "本表实测；dis_boot_chain.txt [boot] 0xB468-0xB480", A, "boot;quickboot;handoff")
add("BOOT-0073", "WF02", 3, "core3 交接写入者", "EL3", "boot", "bootmon_27_full.bin",
    "0x1D84", 0x60, "0x08201D84", "0x08201D84", "", "", "写 0x840001F8/F0",
    "函数 0x08201D84(entry,arg) 写 [0x084001F8]=entry、[0x084001F0]=arg，并把 0xD154244 置 8（新：core3 交接写者）",
    "本表实测；dis_boot_chain.txt [boot] 0x1D84-0x1DE8", A, "boot;quickboot;handoff;writer")
add("BOOT-0074", "WF02", 3, "core3 交接调用者", "EL3", "boot", "bootmon_27_full.bin",
    "0xBE7C", 0x14, "0x0820BE7C", "0x0820BE7C", "", "", "x19==3",
    "0x0820BE7C 处当 SMC 功能号 x19==3 时调 0x08201D84(x0=entry,x1=x4) ⇒ loader1 的 EL3 服务面（SMC 分发表 @0x0820BE34）",
    "本表实测；dis_boot_chain.txt [boot] 0xBE58-0xBE90", A, "boot;el3;smc")
add("BOOT-0075", "WF02", 3, "EL3 park 服务", "EL3", "boot", "bootmon_27_full.bin",
    "0xBF80", 0x30, "0x0820BF80", "0x0820BF80", "", "", "写 {entry,magic} + wfi",
    "EL3 服务分支 0x0820BF80：先对 PA 0x4_00080400 做 cache 维护(0x08204FDC)，再把 {x19,0xDEADCAFE0001BEEF} 写 PA 0x4_00080C00/08 后 wfi —— quickboot 魔数对的原生写者（新）",
    "本表实测；dis_boot_chain.txt [boot] 0xBF70-0xBFB0", A, "boot;quickboot;writer;smc")
add("BOOT-0076", "WF02", 3, "app 写魔数", "RTOS", "boot", "compress_pr_app.bin",
    "0x131F40", 0x48, "0x1_1D3D9F40", "0x4_1D3D9F40", "", "", "写 PA 0x4_00080C08",
    "app 函数 0x131F40：memcpy(PA 0x4_00080C08, &0xDEADCAFE0001BEEF, 8) 并置成功标志 [x19+0x10]（第二个写者，新）",
    "本表实测；dis_boot_chain.txt [app] 0x131F40", A, "boot;quickboot;writer")
add("BOOT-0077", "WF02", 3, "app 重启序列", "RTOS", "boot", "compress_pr_app.bin",
    "0x131F90", 0x60, "0x1_1D3D9F90", "0x4_1D3D9F90", "", "", "魔数+flush+状态3",
    "app 0x131F90：写魔数 → 0x1319C0(空桩) → 全局置 3 → 0x7D2A80 对 PA 0x4_00080C00 做 cache 维护 → 置标志 2（重启到 quickboot）",
    "本表实测；dis_boot_chain.txt [app] 0x131F90/0x7D2A80", A, "boot;quickboot;writer")
add("BOOT-0078", "WF02", 3, "app 清魔数", "RTOS", "boot", "compress_pr_app.bin",
    "0x132170", 0x18, "0x1_1D3DA170", "0x4_1D3DA170", "", "", "memset 8 B=0",
    "app 重启状态机 state0 分支：memset(PA 0x4_00080C08,0,8)，随后调 loader 0x7D27E0（新：魔数清除者）",
    "本表实测；dis_boot_chain.txt [app] 0x132160-0x1321C0", A, "boot;quickboot;writer")
add("BOOT-0079", "WF02", 3, "0x4_036FFFC 标记", "RTOS", "boot", "compress_pr_app.bin",
    "0x1320FC", 0x1C, "0x1_1D3DA0FC", "0x4_1D3DA0FC", "", "", "u16 写入/比对",
    "app state4：把全局 u16 写入 PA 0x4_036FFFC（kernel 区前的标记字），不一致时先调 0x7D29A0 loader（新）",
    "本表实测；dis_boot_chain.txt [app] 0x132094-0x132140", A, "boot;quickboot;marker")
add("BOOT-0080", "WF02", 3, "0xD154244 双值", "BOOTROM", "boot", "bootmon_27_full.bin",
    "", "", "0x08201E38", "0x08201E38", "0xD154244", "[31:0]", "6 / 8",
    "同一寄存器 0xD154244：RTOS 交接路径写 6（0x08201E34-38），core3/U-Boot 交接路径写 8（0x08201DD4-D8）——跨域事实，WF04 可复用",
    "本表实测；dis_boot_chain.txt [boot] 0x1DD4/0x1E34", A, "boot;handoff;cross-domain")
add("BOOT-0081", "WF02", 4, "RTOS LZ4 门控", "RTOS", "boot", "rtos.bin",
    "0x32060", 0x54, "0x1_0F958060", "0x4_0F958060", "", "", "读 0x4_00080108",
    "RTOS loader 0x1_0F958060：读状态块 byte[+8]=mode，非 0 直接 ret（热启动不解压）；再取 [0x100]/[0x104]",
    "本表实测；dis_boot_chain.txt [rtos] 0x32060", A, "boot;rtos;warm;reader")
add("BOOT-0082", "WF02", 4, "LZ4 三道门", "RTOS", "boot", "rtos.bin",
    "0x32088", 0x44, "0x1_0F958088", "0x4_0F958088", "", "", "cap 0x2380000",
    "门1 packed-1<=0x7DFFFFFF；门2 LZ4(src=0x1_2D0E0000,dst=0x1_1CA36000,cap=0x2380000)>0；门3 输出==状态块[0]=36,160,000；任一失败 b .",
    "本表实测；dis_boot_chain.txt [rtos] 0x32078-0x320D0", A, "boot;rtos;lz4")
add("BOOT-0083", "WF02", 4, "app 入口跳转", "RTOS", "boot", "rtos.bin",
    "0x320D4", 0x10, "0x1_0F9580D4", "0x4_0F9580D4", "", "", "—",
    "解压成功后 bl 0x1_0F9373D4 并尾跳 0x1_0F937294 → 最终 br 到 app 入口 VA 0x1_1D5E6280（04 号报告口径）",
    "本表实测；dis_boot_chain.txt [rtos] 0x320D4-0x320DC；R236-a §7", A, "boot;rtos;app")
add("BOOT-0084", "WF02", 4, "T1 消费边界", "EL3", "boot", "bootmon_27_full.bin",
    "0x213C", 0x1B0, "0x0820213C", "0x0820213C", "", "", "只消费 T1[0]",
    "勘误：loader1 main 只读 T1[0] 的 start/count/alt/load/entry 并载 RTOS，再单独载 compress_pr；T1[1..7] 在本函数内无消费者（443 §2.3“loader1 DMA 8 镜像”不成立）",
    "本表实测：全函数仅 [sp+0x150/0x154/0x158/0x15C/0x60/0x68] 访问；dis_boot_chain.txt [boot] 0x20A8", A, "boot;t1;errata")
add("BOOT-0085", "WF02", 4, "T1 信任边界", "EL3", "boot", "bootmon_27_full.bin",
    "0x21E8", 0x28, "0x082021E8", "0x082021E8", "", "", "load/entry 不校验",
    "T1 无 magic/CRC/签名：load PA 与 entry 被直接使用（load 作 DMA 目的、entry 作 ELR），损坏只会被分区范围检查拦截",
    "本表实测；dis_boot_chain.txt [boot] 0x21EC-0x2210", A, "boot;t1;boundary")
add("BOOT-0086", "WF02", 5, "U-Boot 头", "LINUX", "boot", "program#2 uboot",
    "0x1A5C00", 0x30, "", "", "", "", "b #0x28",
    "U-Boot 段首 0x30 B 自定义头（b #0x28/nop/load=0x4_00180000/size/FDT offset=0x4AC00/mem 0x51208，09d §4.1 已列；本轮切片 SHA 与 uboot.bin 一致仅作复核)",
    "本表实测切片 SHA；09d §4.1（◇ 字段语义）", A, "boot;uboot")
add("BOOT-0087", "WF02", 5, "U-Boot bootcmd", "LINUX", "boot", "program#2 uboot",
    "", "", "", "", "", "", "unzip+booti",
    "bootcmd='unzip 0x400200000 0x403700000; booti 0x403700000 - 0x401290000'；bootdelay=-2（09d §4.2）",
    "09d §4.2；R236-a §6", S, "boot;uboot")
add("BOOT-0088", "WF02", 6, "kernel Image", "LINUX", "kernel", "work/unpacked/kernel/Image",
    "0x0", 13834248, "0xffffff8008080000", "", "", "", "SHA 671b7dcf…",
    "gzip 解出 Image 13,834,248 B（SHA 671b7dcf…7f52），_head 落 PA 0x4_03880000（booti 重定位口径见 09d §4.3）",
    "本表实测 decompress+sha；09d §4.3/§5.1", A, "boot;kernel")
add("BOOT-0089", "WF02", 6, "kernel 命令行", "LINUX", "kernel", "program#4 devicetree",
    "0x5CB4", 157, "", "", "", "", "rdinit/root/slram",
    "DTB /chosen bootargs：rdinit=/sbin/finit root=/dev/mtdblock0 slram0 4MiB slram1 0x2060000 rootwait nr_cpu=1 nokaslr loglevel=0 console=null",
    "09d §5.2；DTB 原始字节（本表未重读，标 ◇）", S, "boot;dtb;cmdline")
add("BOOT-0090", "WF02", 7, "rootfs0 装载", "LINUX", "kernel", "program#5 rootfs0",
    "0x755400", 3497984, "", "", "", "", "hsqs",
    "squashfs 4.0/LZO、block 128 KiB、bytes_used 3,494,565；载 PA 0x4_012A_0000（slram0=4 MiB 窗口）",
    "本表实测 superblock；09d §7", A, "boot;rootfs")
add("BOOT-0091", "WF02", 7, "rootfs1 装载", "LINUX", "kernel", "program#6 rootfs1",
    "0xAAB400", 19226624, "", "", "", "", "hsqs",
    "squashfs 4.0/LZO、bytes_used 19,226,570；载 PA 0x4_016A_0000，由 netstart 手动 mount /mnt/rfs2",
    "本表实测 superblock；09d §7", A, "boot;rootfs")
add("BOOT-0092", "WF02", 8, "DDR 参数表", "EL3", "boot", "bootmon_27_full.bin",
    "0xD3D0", 0x30, "0x0820D3D0", "0x0820D3D0", "", "", "u16 序列 0x26,0x29,0x33,0x3A…",
    "DDR PHY 参数表 @file 0xD3D0（首 0x30 B：0x26/0x29/0x33/0x3A/0x43/0x4A/0x4D/0x54/0xD3/0xD4/0xD9/0xDC/0x101/0x102/0x111/…），由 0x08201D5C 初始化函数消费（新）",
    "本表实测；dis_boot_chain.txt [boot] 0x1D5C 段与 0xD3D0 数据", A, "boot;ddr;el3")
add("BOOT-0093", "WF02", 9, "image7 结构", "HOST", "data", "program#7 image7",
    "0x1D01400", 303104, "", "", "", "", "75,776 u32",
    "image7 = 75,776 个 u32（0x4A000 B）：首字 0xA0000002，0x10000 起为 (addr,value) 对，末对含 0xF0000000 结束标记；T1 load=0 ⇒ loader1 不加载（本轮复核切片 SHA=image7.bin）",
    "本表实测 + work/unpacked/image7/README.md", A, "boot;image7")
add("BOOT-0094", "WF02", 9, "image7 消费者", "RTOS", "data", "program#7 image7",
    "", "", "", "", "", "", "未定位",
    "image7 的加载/消费方未定位：loader1 main 不加载、T1 load=0；RTOS/U-Boot/内核侧引用亦未找到（◇=DSP 初始化数据假设）",
    "本表实测 + 09d 未决；work/unpacked/image7/README.md", O, "boot;image7;gap")

# ============================ WF16 升级恢复 ============================
add("BOOT-0095", "WF16", 1, "盲刷扫描入口", "RTOS", "app", "compress_pr_app.bin",
    "0x988710", 0x154, "0x1_1D3BE710", "0x4_1D3BE710", "", "", "—",
    "盲刷扫描函数 0x988710（154 条指令）；唯一 BL 调用者 0x73F0AC（启动任务 0x73E110 内）",
    "本表实测；dis_boot_chain.txt [app] 0x988710", A, "upgrade;blindflash")
add("BOOT-0096", "WF16", 1, "有界等待", "RTOS", "app", "compress_pr_app.bin",
    "0x2718", 0x28, "0x1_1D3BE718", "0x4_1D3BE718", "", "", "500×0x697 tick",
    "上电等待：外层 500 轮，每轮忙等 tick 差 >0x697（约 1.7 s 量级/轮，具体换算依赖 RTOS tick）",
    "本表实测；dis_boot_chain.txt [app] 0x988718-0x98873C", A, "upgrade;blindflash")
add("BOOT-0097", "WF16", 1, "机型身份", "RTOS", "app", "compress_pr_app.bin",
    "0x988744", 0x8, "0x1_1D3BE740", "0x4_1D3BE740", "", "", "→'MC8223X'",
    "调 0x7CE430 生成机型身份串 'MC8223X' 填入扫描结果结构",
    "本表实测；R335 §2.4；dis_boot_chain.txt [app] 0x988740", A, "upgrade;blindflash")
add("BOOT-0098", "WF16", 1, "卡槽就绪判定", "RTOS", "app", "compress_pr_app.bin",
    "0x988764", 0x1C, "0x1_1D3BE764", "0x4_1D3BE764", "", "", "0xA002/0xA601",
    "探卡槽 a:（0x5032D0 入参 w1=0），返回 0xA002/0xA601 视为 ready；不 ready 才探 b:",
    "本表实测；dis_boot_chain.txt [app] 0x988764-0x98877C", A, "upgrade;blindflash")
add("BOOT-0099", "WF16", 1, "文件名模板", "RTOS", "app", "compress_pr_app.bin",
    "0x20C70E8", 0x40, "0x1_1EAFD0E8", "0x4_1EAFD0E8", "", "", "a:%s.upd/a:%se.upd",
    "四条路径模板 'a:\\%s.upd'、'a:\\%se.upd'、'b:\\%s.upd'、'b:\\%se.upd'（0x20C70E8 起）",
    "本表实测 strings；R335 §2.1", A, "upgrade;blindflash")
add("BOOT-0100", "WF16", 1, "e 文件优先", "RTOS", "app", "compress_pr_app.bin",
    "0x988798", 0x30, "0x1_1D3BE798", "0x4_1D3BE798", "", "", "mode=3",
    "两次 sprintf（'a:\\%s.upd' 到 sp+0x58、'a:\\%se.upd' 到 sp+0x38）后**先查 e 文件**存在（0x7C7AD0）：存在即 mode=3；不存在再查普通文件 → mode=2",
    "本表实测；dis_boot_chain.txt [app] 0x988798-0x9887C4", A, "upgrade;blindflash")
add("BOOT-0101", "WF16", 1, "引擎调用", "RTOS", "app", "compress_pr_app.bin",
    "0x9887C8", 0x40, "0x1_1D3BE7C8", "0x4_1D3BE7C8", "", "", "cfg @sp+0x78",
    "盲刷 cfg 结构：+0x00 文件名指针、+0x0C mode、+0x10/+0x11 标志=1、+0x14 最低版本=0、+0x28 暂存=0；0x988800 bl 引擎 0x7D12C0",
    "本表实测；dis_boot_chain.txt [app] 0x9887C8-0x988800", A, "upgrade;blindflash;engine")
add("BOOT-0102", "WF16", 1, "mode=3 拒绝", "RTOS", "app", "compress_pr_app.bin",
    "0x7D151C", 0xC, "0x1_1D20751C", "0x4_1D20751C", "", "", "cfg.mode==3→0x80000064",
    "引擎校验 cfg+0x0C==3 直接返回 0x80000064：盲刷 e 文件命中即被拒且不回退普通文件（K 卡只放普通 .upd）",
    "本表实测；dis_boot_chain.txt [app] 0x7D151C-0x7D1524；09c §7.4", A, "upgrade;engine;mode")
add("BOOT-0103", "WF16", 2, "引擎入口", "RTOS", "app", "compress_pr_app.bin",
    "0x7D12C0", 0x140, "0x1_1D2072C0", "0x4_1D2072C0", "", "", "栈 0x210、x0=cfg",
    "更新引擎 0x7D12C0：x0=cfg、x1=callback；cfg+0x28=0 时暂存区=PA 0x4_2D0E0000、上限 0x1_D2F00000",
    "本表实测；dis_boot_chain.txt [app] 0x7D12C0-0x7D1390", A, "upgrade;engine")
add("BOOT-0104", "WF16", 2, "全局校验开关", "RTOS", "app", "compress_pr_app.bin",
    "0x7D12E0", 0x8, "0x1_1D2072E0", "0x4_1D2072E0", "", "", "RTOS VA 0x1_0FA54050",
    "引擎入口读 RTOS 全局字节 VA 0x1_0FA54050 作 w23：非 0 时强制 data_align>0x1FF + 机型 strcmp 等检查（新：写者/读者关系见 relations）",
    "本表实测；dis_boot_chain.txt [app] 0x7D12DC-0x7D12E4", A, "upgrade;engine;flag")
add("BOOT-0105", "WF16", 2, "头解析", "RTOS", "app", "compress_pr_app.bin",
    "0x7CF3B4", 0x88, "0x1_1D2053B4", "0x4_1D2053B4", "", "", "read(0x200)→staging+0x8000",
    "解析：读 0x200 B 头到 staging+0x8000；magic 'UPD\\0'、header+4<=0x200、header+8<=0x200；置 ctx+0x1B/ctx+0x88",
    "本表实测；dis_boot_chain.txt [app] 0x7CF3B4-0x7CF498", A, "upgrade;engine;parse")
add("BOOT-0106", "WF16", 2, "头反相分支", "RTOS", "app", "compress_pr_app.bin",
    "0x7CF3E4", 0x24, "0x1_1D2053E4", "0x4_1D2053E4", "", "", "ctx+0x18!=0→mvn",
    "ctx+0x18（由 0x7CF290 设置）非 0 时，对已读 0x200 头逐 32 位取反再解析（未记录的第二形态，○ 用途）",
    "本表实测；dis_boot_chain.txt [app] 0x7CF3E4-0x7CF408", A, "upgrade;engine;unrecorded")
add("BOOT-0107", "WF16", 2, "记录步长", "RTOS", "app", "compress_pr_app.bin",
    "0x7CFE88", 0x38, "0x1_1D205E88", "0x4_1D205E88", "", "", "92 B / 24 B",
    "记录取出 0x7CFE40：header+8>0x1FF → 步长 0x18+8? 实测步长 0x5C(92 B)；否则 0x18(24 B)——24 B 紧凑记录只有 name/offset/size/logical（无 flags/sha/iv）",
    "本表实测；dis_boot_chain.txt [app] 0x7CFEA4-0x7CFF60", A, "upgrade;engine;toc;boundary")
add("BOOT-0108", "WF16", 2, "紧凑格式限制", "RTOS", "app", "compress_pr_app.bin",
    "0x7D15C8", 0x2C, "0x1_1D2075C8", "0x4_1D2075C8", "", "", "data_align<=0x1FF && enc==0 → 0x80000006",
    "紧凑 24 B 记录 + enc_mode=0 且 w23!=0 被拒：无逐记录 SHA，要求至少加密层提供完整性（边界条件，新）",
    "本表实测；dis_boot_chain.txt [app] 0x7D15C8-0x7D15F0", A, "upgrade;engine;toc;boundary")
add("BOOT-0109", "WF16", 2, "版本/模式门", "RTOS", "app", "compress_pr_app.bin",
    "0x7D1504", 0x20, "0x1_1D207504", "0x4_1D207504", "", "", "ver>cfg.min;mode!=3",
    "版本 u16(header+0x1C) 必须 > cfg+0x14；cfg.mode==3 拒绝；crc/enc 白名单 {0,2,3}；header+0x30 必须 0",
    "本表实测；dis_boot_chain.txt [app] 0x7D1504-0x7D15B8", A, "upgrade;engine;validate")
add("BOOT-0110", "WF16", 2, "错误码", "RTOS", "app", "compress_pr_app.bin",
    "0x7D17A0", 0x4, "0x1_1D2077A0", "0x4_1D2077A0", "", "", "0x80000064",
    "错误码直证：0x80000064(版本/mode/magic/对齐)、0x80000006(格式/字段)、0x80000005(未解析)、0x80000003(索引越界)、0x80000002(空指针)、0x8000000B(读错)、0x8000000C(eep 标志冲突)",
    "本表实测；dis_boot_chain.txt [app] 0x7CF5DC/0x7CFE2C/0x7CFF70/0x7D187C/0x7D1CA8", A, "upgrade;engine;error")
add("BOOT-0111", "WF16", 3, "AES 密钥缓冲", "RTOS", "app", "compress_pr_app.bin",
    "0x7CF2E0", 0x40, "0x1_1D2052E0", "0x4_1D2052E0", "", "", "RTOS VA 0x1_0F9E6B90",
    "引擎把 RTOS VA 0x1_0F9E6B90 的 16 B 拷到 ctx+0x60 作 AES key 缓冲（只记地址/长度，不记值）",
    "本表实测；dis_boot_chain.txt [app] 0x7D15F4/0x7CF2E0", A, "upgrade;aes;keyloc")
add("BOOT-0112", "WF16", 3, "policy 门", "RTOS", "app", "compress_pr_app.bin",
    "0x7CEB00", 0x14, "0x1_1D204B00", "0x4_1D204B00", "eep_fix+0x1801A", "[15:0]", "==1 跳过 ECDSA",
    "读 eep_fix+0x1801A（u16）：==1 跳过 ECDSA 调用 0x7C4650；不改其他校验",
    "本表实测；dis_boot_chain.txt [app] 0x7CEB00-0x7CEB30；R63/R77", A, "upgrade;policy;signature")
add("BOOT-0113", "WF16", 4, "keep-alive 跳过表", "RTOS", "app", "compress_pr_app.bin",
    "0x7D2110", 0x48, "0x1_1D208110", "0x4_1D208110", "", "", "8 个名字",
    "特殊记录遍历按名 strcmp 跳过：loader1/loader2/loader3/program/storage/eep_ow_a/eep_ow_b/eep_adj（8 个字符串实体 @0x1E2CF58 起）",
    "本表实测；dis_boot_chain.txt [app] 0x7D1924-0x7D19BC", A, "upgrade;eep;keepalive")
add("BOOT-0114", "WF16", 4, "eep_fix 保活", "RTOS", "app", "compress_pr_app.bin",
    "0x7D1DDC", 0x70, "0x1_1D207DDC", "0x4_1D207DDC", "", "", "+0x1C020/+0x1C040/+0x17E00/+0x1FE00",
    "eep_fix 记录特例：从运行期 eep 影子拷 16 B→+0x1C020、6 B→+0x1C040、512 B→+0x17E00、512 B→+0x1FE00；+0x1801A 不在保活范围 ⇒ 整包安装后 policy 复位",
    "本表实测；dis_boot_chain.txt [app] 0x7D1DDC-0x7D1E50；09c §4.2", A, "upgrade;eep;policy")
add("BOOT-0115", "WF16", 4, "eep 状态字", "RTOS", "app", "compress_pr_app.bin",
    "0x7D1E50", 0x18, "0x1_1D207E50", "0x4_1D207E50", "eep_fix+0x1939E", "[15:0]", "1/2",
    "提交阶段读新 eep_fix+0x1939E：==1 走 0x7D1F2C，==2 继续，其他继续主流程（语义仍未定）",
    "本表实测；dis_boot_chain.txt [app] 0x7D1E50-0x7D1E64", A, "upgrade;eep")
add("BOOT-0116", "WF16", 5, "写基址常量", "RTOS", "app", "compress_pr_app.bin",
    "0x7D18CC", 0x8, "0x1_1D2078CC", "0x4_1D2078CC", "", "", "0x80000",
    "写记录初始化分支（0x7D18A8-0x7D18D4）把 [sp+0x9c] 置 0x80000（恰等于 UPD program.logical）；另一分支 0x7D1BD4 会把 [sp+0x9c] 改写为某条记录的 logical（分支归属 ◇）",
    "本表实测；dis_boot_chain.txt [app] 0x7D18CC-0x7D18D4", A, "upgrade;nand;write")
add("BOOT-0117", "WF16", 5, "逐记录写偏移", "RTOS", "app", "compress_pr_app.bin",
    "0x7D1CBC", 0x1C, "0x1_1D207CBC", "0x4_1D207CBC", "", "", "sector=(logical-0x80000)>>9",
    "写记录 B：w0=(record.logical-[sp+0x9c])>>9、w1=size>>9、x2=记录数据缓冲 → 0x7E4E40；[sp+0x9c] 在 0x7D18D4 初始化为 0x80000、在 0x7D1BD4 分支可被改写为记录 logical；写记录 A（0x7D1C10）用 0x7E4DF0 从分区 0 偏移 0 起写",
    "本表实测；dis_boot_chain.txt [app] 0x7D1CBC-0x7D1D14/0x7D1C10", A, "upgrade;nand;write")
add("BOOT-0118", "WF16", 5, "写路径层级", "RTOS", "app", "compress_pr_app.bin",
    "0x7E4DF0", 0x50, "0x1_1D21ADF0", "0x4_1D21ADF0", "", "", "size→(size+0x1FF)>>9→0x1003140",
    "写原语：0x7E4DF0(size,buf) 向上取整 512 后调 0x1003140(part=0,count,buf,0)；0x7E4E40(sector,count,buf) 同层；加锁用 0x1002F70/0x1002F00",
    "本表实测；dis_boot_chain.txt [app] 0x7E4DF0-0x7E4E88", A, "upgrade;nand;write")
add("BOOT-0119", "WF16", 5, "分区表", "STORAGE", "driver", "compress_pr_app.bin",
    "0x1003140", 0x100, "0x1_1DA39140", "0x4_1DA39140", "", "", "dev+0x60, 4×12 B",
    "分区写 0x1003140：设备对象 dev=[[0x1003000+0x248]]；dev+0x60 起 4 项×12 B {+0=base_sector,+4=size_sectors}；越界/空 buf → 返回 3；转 0x1101590(base+sector,count,buf)",
    "本表实测；dis_boot_chain.txt [app] 0x1003140-0x100323C", A, "upgrade;storage;partition")
add("BOOT-0120", "WF16", 5, "FTL 几何", "STORAGE", "driver", "compress_pr_app.bin",
    "0x1101590", 0xC0, "0x1_1DB37590", "0x4_1DB37590", "", "", "+0x0C/+0x10/+0x18",
    "FTL 扇区写 0x1101590：几何 struct=[[0x1101000+0x6B8]]，用 +0x18(扇区/块?)/+0x0C/+0x10 计算块号上限 (C-C%1000)*B 做越界判定，失败 -2；成功后转块写 0x1100380",
    "本表实测；dis_boot_chain.txt [app] 0x1101590-0x1101650", A, "upgrade;nand;ftl")
add("BOOT-0121", "WF16", 5, "FTL 块写/页编程", "STORAGE", "driver", "compress_pr_app.bin",
    "0x1100380", 0x100, "0x1_1DB36380", "0x4_1DB36380", "", "", "+0x14/+0x18/+0x1C",
    "块写 0x1100380：几何 +0x14/+0x18/+0x1C 求块内偏移/剩余；逐段调页编程 0x10FFD60；0x11021E0 取时间戳/序列",
    "本表实测；dis_boot_chain.txt [app] 0x1100380-0x110047C", A, "upgrade;nand;ftl")
add("BOOT-0122", "WF16", 5, "写后回读", "STORAGE", "driver", "compress_pr_app.bin",
    "", "", "", "", "", "", "未发现",
    "全链未发现“写后从 NAND 读回并 memcmp”的指令序列：0x7E4E90 的读只用于非对齐头/尾 RMW；回读校验按 ○",
    "本表实测（0x7E4DF0/0x7E4E40/0x1003140/0x1101590/0x1100380 全段）", O, "upgrade;nand;verify;gap")
add("BOOT-0123", "WF16", 6, "条件1", "RTOS", "app", "compress_pr_app.bin",
    "0x747410", 0x44, "0x1_1D17D410", "0x4_1D17D410", "", "", "(flag==0||u16==3)&&prop(0x89)==1",
    "盲刷条件1 = (全局 byte==0 || 全局 u16==3) && prop(0x89)==1；实测两全局：byte@0x747458 指针、u16@0x747460",
    "本表实测；dis_boot_chain.txt [app] 0x747410-0x747454；R335 §8", A, "upgrade;blindflash;gate")
add("BOOT-0124", "WF16", 6, "条件2", "RTOS", "app", "compress_pr_app.bin",
    "0x771CE0", 0x50, "0x1_1D1A7CE0", "0x4_1D1A7CE0", "", "", "拨盘==3 && ADC<=0x4D9 && prop(0x43)==0",
    "盲刷条件2：先 0x743EA0 去抖；拨盘解码==3；ADC(ch 0x11)<=0x4D9；prop(0x43)==0",
    "本表实测；dis_boot_chain.txt [app] 0x771CE0-0x771D2C", A, "upgrade;blindflash;gate")
add("BOOT-0125", "WF16", 6, "去抖", "RTOS", "app", "compress_pr_app.bin",
    "0x743EA0", 0x40, "0x1_1D179EA0", "0x4_1D179EA0", "", "", "prop(0x78)/prop(0x7C) 轮询",
    "去抖函数 0x743EA0：轮询 prop(0x78)/prop(0x7C) 各 10 次、w20 3→1；恒返 1（249 勘误在代码层确认）",
    "09c §2.2；R249 §5（未本轮逐指令复核，◇）", S, "upgrade;blindflash;debounce")
add("BOOT-0126", "WF16", 6, "拨盘解码", "RTOS", "app", "compress_pr_app.bin",
    "0x770320", 0x9C, "0x1_1D1A6320", "0x4_1D1A6320", "", "", "ADC ch 0x1C",
    "拨盘 ADC(ch 0x1C) 解码：|adc-0|<=0xDF→2；|adc-0x270|<=0xDF→0；0x4F7→7；0x7AA→8；0xA29→4；0xCC2→3；否则 2（默认）",
    "本表实测；dis_boot_chain.txt [app] 0x770320-0x7703C0", A, "upgrade;blindflash;dial")
add("BOOT-0127", "WF16", 6, "拨盘档 3 区间", "RTOS", "app", "compress_pr_app.bin",
    "0x7703AC", 0x14, "0x1_1D1A63AC", "0x4_1D1A63AC", "", "", "ADC 0xBE3–0xDA1",
    "档 3 的 ADC 窗 = [0xCC2-0xDF, 0xCC2+0xDF] = [0xBE3,0xDA1]（代码算式）；对应物理档位仍 ○（需机身/原理图）",
    "本表实测算式；物理映射 ○", A, "upgrade;blindflash;dial")
add("BOOT-0128", "WF16", 6, "prop(0x89)", "RTOS", "app", "compress_pr_app.bin",
    "0x7F2C80", 0x150, "0x1_1D228C80", "0x4_1D228C80", "0xD151034", "bit5 取反", "prop(0x89)=!bit5",
    "prop(0x89)=对 MMIO 0xD151034 bit5 取反（value_table[0x89]=0xC5→描述符 0x3E→指针表[0xC]=0xD151034→bit5；反相表[0x89]=1）",
    "本表实测；prop_registry.json；dis_boot_chain.txt [app] 0x7F2C80/0x7F2DF4", A, "upgrade;prop;gate")
add("BOOT-0129", "WF16", 6, "prop(0x43)", "RTOS", "app", "compress_pr_app.bin",
    "0x7F2C80", 0x150, "0x1_1D228C80", "0x4_1D228C80", "0xD15101C", "bit7", "prop(0x43)=bit7",
    "prop(0x43)=MMIO 0xD15101C bit7（value 表=0x67、指针表[6]=0xD15101C、无反相）；与 prop(0x40)=bit4 同寄存器",
    "本表实测；prop_registry.json", A, "upgrade;prop;gate")
add("BOOT-0130", "WF16", 6, "prop(0x78/0x7C)", "RTOS", "app", "compress_pr_app.bin",
    "0x7F2C80", 0x150, "0x1_1D228C80", "0x4_1D228C80", "0xD151030", "bit0/bit4", "prop(0x78)=bit0; prop(0x7C)=bit4",
    "去抖轮询的两个 prop 落在同一寄存器 0xD151030：bit0（0x78）与 bit4（0x7C）",
    "本表实测；prop_registry.json", A, "upgrade;prop;debounce")
add("BOOT-0131", "WF16", 6, "真机 prop 值", "EL3", "data", "page_0D151000.bin",
    "", 1024, "", "", "0xD15101C/0xD151030/0xD151034", "", "0xF8F/0x7BE/0x53",
    "真机服务模式页实测：0xD15101C=0xF8F、0xD151030=0x7BE、0xD151034=0x53 ⇒ prop(0x43)=1、prop(0x78)=0、prop(0x7C)=1、prop(0x89)=1",
    "本表实测读 443 交付包 11_真机服务模式/page_0D151000.bin：0x1C/0x30/0x34", A, "upgrade;prop;realtime")
add("BOOT-0132", "WF16", 6, "条件2 实机判定", "RTOS", "app", "compress_pr_app.bin",
    "", "", "", "", "", "", "prop(0x43)=1 ⇒ 不成立",
    "普通模式实机会话中 prop(0x43)=1（0xD15101C bit7）⇒ 盲刷条件2 的 prop 子条件不成立；而 prop(0x89)=1 ⇒ 条件1 的 prop 子条件成立。结论：prop(0x89) 不是盲刷门槛，prop(0x43) 才是普通模式下的否决位（新，推翻 443 未决#1 的提问方式）",
    "本表实测 + prop_registry.json；443 §5 未决#1", A, "upgrade;blindflash;prop")
add("BOOT-0133", "WF16", 7, "恢复边界-T1 块", "STORAGE", "boot", "program 头/rtos",
    "", "", "", "", "", "", "block 4 共享",
    "T1(逻辑 0x80000..0x80200) 与 rtos 头同处 128 KiB 块 4（0x80000..0x100000）：写 program#0 或块级操作伤到该块 = loader1 解析失败 = 不可救（边界量化，新）",
    "本表实测 logical_blocks/boundary_blocks", A, "upgrade;recovery;nand")
add("BOOT-0134", "WF16", 7, "恢复边界-U-Boot 块", "STORAGE", "boot", "program#2/#3",
    "", "", "", "", "", "", "block 17/19 共享",
    "U-Boot 起点逻辑 0x225C00 与 rtos 尾同块 17（0x220000..0x240000，共享 23,552 B）；kernel 起点 0x271400 与 U-Boot 尾同块 19（0x260000..0x280000）；块级 RMW 缺失即可能连带 #0 = 不可救",
    "本表实测 boundary_blocks；09c §5.5（R338 §3.5）", A, "upgrade;recovery;nand;boundary")
add("BOOT-0135", "WF16", 7, "恢复矩阵", "STORAGE", "boot", "三级链", "", "", "", "", "", "", "见 section.md",
    "三级链 loader1→program#0→compress_pr 任一坏=无软件通道；program#2–#7、postboot1–5、eep 资源类可由整包盲刷重写（前提：写入完成 + 不伤 #0/头共享块）",
    "09c §5/§6；R335；本表 BOOT-0133/0134 量化", S, "upgrade;recovery")
add("BOOT-0136", "WF16", 7, "失败指示", "RTOS", "app", "compress_pr_app.bin",
    "0x9888D4", 0x40, "0x1_1D3BE8D4", "0x4_1D3BE8D4", "", "", "LED 6×200 ms",
    "盲刷失败：LED 6 闪（200 ms 周期）；成功：释放卡槽并进度循环 1..0x135 后回主流程",
    "09c §2.1/§6；R335 §2.6（本轮未逐指令复核，◇）", S, "upgrade;blindflash;ui")

# ---------------- 写 CSV ----------------
HEADER = ["rid", "workflow", "stage_seq", "stage", "lane", "layer", "component",
          "file_offset", "length", "va", "pa", "register", "bits", "value",
          "meaning", "evidence", "confidence", "tags"]
os.makedirs(OUTDIR, exist_ok=True)
with open(OUTDIR + "/rows.csv", "w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(HEADER)
    for r in R:
        w.writerow(r)

# ---------------- relations.csv ----------------
REL = []
def rel(rid, subject, writer, reader, cond, ev, conf=A):
    REL.append([rid, subject, writer, reader, cond, ev, conf])

rel("BOOT-0066", "loader1↔RTOS 启动状态块 +0x108(mode)",
    "loader1 main 0x0820222C strb w0,[x20,#8] → PA 0x4_00080108",
    "RTOS loader 0x1_0F958070 ldrb w0,[x19,#8]（x19=PA 0x4_00080100）",
    "每次冷/热启动；非 0 ⇒ 跳过 LZ4 解压（热启动）",
    "本表实测；dis_boot_chain.txt [boot] 0x222C/[rtos] 0x32070", A)
rel("BOOT-0066", "启动状态块 +0x100(compress_pr 头[0])",
    "loader1 main 0x08202264 str w0,[x20] → PA 0x4_00080100（=36,160,000）",
    "RTOS loader 0x1_0F9580C0 ldr w1,[x19] 与 LZ4 返回值比较",
    "仅冷启动（热启动不解压）",
    "本表实测；dis_boot_chain.txt [boot] 0x2260/[rtos] 0x320C0", A)
rel("BOOT-0066", "启动状态块 +0x104(compress_pr packed size)",
    "loader1 main 0x08202274 str w1,[x20,#4] → PA 0x4_00080104",
    "RTOS loader 0x1_0F95807C ldr w2,[x19,#4] 作为 LZ4 输入长度",
    "仅冷启动", "本表实测；dis_boot_chain.txt [boot] 0x2270/[rtos] 0x3207C", A)
rel("BOOT-0062", "program T1（NAND 逻辑 0x80000）",
    "UPD 更新引擎写 program 记录（逻辑=0x80000，见 BOOT-0116/0117）",
    "loader1 main 0x0820215C bl 0x08205E08(part=0,count=4,off=0)",
    "每次冷启动；无 CRC/签名，仅分区范围检查", "本表实测；R136", A)
rel("BOOT-0044", "T1[0] alt 字段（0x5FF/0x72F）",
    "UPD program 记录内 T1[0]+0x18/+0x1C（官方值固定）",
    "loader1 main 0x082021F8-0x082021FC（仅 mode!=0 热启动分支）",
    "热启动：只重载 rtos 第二段到 PA+0xBFC00", "本表实测；dis_boot_chain.txt [boot] 0x21F4-0x2210", A)
rel("BOOT-0071", "quickboot 魔数 PA 0x4_00080C08",
    "写者1=EL3 park 服务 0x0820BF9C stp {entry,magic}（含 0x4_00080C00 entry）",
    "core3 分发 0x0820024C-0x0820026C ldr x0,[0x4_00080C08] 与魔数比较",
    "下次上电 core3 走 quickboot：清魔数→跳 [0x4_00080C00]", "本表实测；dis_boot_chain.txt [boot] 0xBF9C/0x248", A)
rel("BOOT-0076", "quickboot 魔数 PA 0x4_00080C08",
    "写者2=app 0x131F40 memcpy(魔数,8)（0x131F90 序列后置状态 2）",
    "同 core3 分发 0x0820024C", "app 主动重启进 quickboot；0x7D2A80 对 0x4_00080C00 做 cache 维护",
    "本表实测；dis_boot_chain.txt [app] 0x131F40/0x131F90", A)
rel("BOOT-0078", "quickboot 魔数清理",
    "清除者1=app 状态机 0x132170 memset(0x4_00080C08,0,8)",
    "core3 分发读 0x4_00080C08（读到 0 即走冷路径）",
    "app state0；清除者2=loader1 cold 0x08201D48 stp xzr,xzr,[0x4_00080C00]",
    "本表实测；dis_boot_chain.txt [app] 0x132170/[boot] 0x1D3C", A)
rel("BOOT-0073", "core3 交接 entry/arg PA 0x084001F8/0x084001F0",
    "loader1 0x08201D84 stp x20→[0x840001F8]、x19→[0x840001F0]",
    "core3 冷路径 0x0820B46C-0x0820B47C ldr x0/x1 → 0x0820B3D0(entry,arg)",
    "EL3 服务功能号 x19==3 时（0x0820BE7C-0x0820BE88）",
    "本表实测；dis_boot_chain.txt [boot] 0x1DB8-0x1DC0/0xBE7C", A)
rel("BOOT-0069", "core0-2 交接 entry PA 0x08400200",
    "loader1 0x08201DF4 str x19,[0x84000200]",
    "0x0820041C ldr x0,[0x8200448=0x08400200] → msr elr_el3 → eret",
    "core0 main 末尾（0x08202290 调用）与 core1/2 分发",
    "本表实测；dis_boot_chain.txt [boot] 0x1E20/0x418-0x440", A)
rel("BOOT-0067", "compress_pr 头/载荷暂存区 PA 0x4_2D0E0000",
    "loader1 0x08202248/0x08202268 bl 0x08205E08 写暂存区",
    "RTOS loader 0x1_0F9580B4 LZ4 输入（VA 0x1_2D0E0000 = PA+0x3_00000000）",
    "仅冷启动", "本表实测；dis_boot_chain.txt [boot] 0x2248-0x2284/[rtos] 0x320A0", A)
rel("BOOT-0081", "compress_pr 解压目标 VA 0x1_1CA36000",
    "RTOS loader LZ4_decompress_safe(dst=VA 0x1_1CA36000)",
    "app 入口 br VA 0x1_1D5E6280（compress_pr+0xBB0280）",
    "冷启动且三道门通过", "本表实测；04 报告口径；dis_boot_chain.txt [rtos] 0x320A0-0x320D8", A)
rel("BOOT-0104", "RTOS 全局字节 VA 0x1_0FA54050（引擎 w23）",
    "app 0x68F0E0-0x68F0EC strb #1 / 0x68F0F4-0x68F0FC strb #0（指向该 VA 的指针池 @0x68F110）",
    "更新引擎入口 0x7D12E4 ldrb w23,[x0]（x0=[0x7D20D8]=0x1_0FA54050）",
    "引擎/盲刷共用；官方 rtos.bin file 0x12E050 初值=1 ⇒ 默认开启严格检查",
    "本表实测；dis_boot_chain.txt [app] 0x7D12E4/0x68F0E0", A)
rel("BOOT-0111", "AES key 缓冲 ctx+0x60",
    "RTOS 全局 VA 0x1_0F9E6B90（16 B）",
    "引擎 0x7CF2E0 拷贝 → ctx+0x60；0x7C27A0 以 key_len=0x80 bit 装载",
    "每次更新/盲刷", "本表实测；dis_boot_chain.txt [app] 0x7D15F4/0x7CF2E0/0x7CF788", A)
rel("BOOT-0112", "policy eep_fix+0x1801A",
    "eep_fix 组件（UPD 记录 18）/运行期 EEPROM 写回",
    "引擎 0x7CEB00 ldrh → ==1 跳过 ECDSA 0x7C4650",
    "每次更新；整包安装后该字段被新包 eep_fix 覆盖（不在保活段）",
    "本表实测；R63/R77；09c §4.2", A)
rel("BOOT-0117", "UPD 记录 logical → NAND 写偏移",
    "TOC 记录 +0x14 logical（更新引擎 0x7CFE40 读出为 out+0x1C）",
    "写记录 0x7D1CBC 以 (logical-0x80000)>>9 作分区 0 内扇区偏移 → 0x7E4E40 → 0x1003140 → 0x1101590",
    "逐记录写入；0x80000 常量见 0x7D18CC",
    "本表实测；dis_boot_chain.txt [app] 0x7D18CC/0x7D1CBC/0x7CFE74", A)
rel("BOOT-0114", "eep_fix 保活 4 段",
    "运行期 eep 影子 VA 0x1_F887E00(512B)/0x1_F88FE00(512B) 与两个常量指针对",
    "新 eep_fix 记录偏移 +0x17E00/+0x1FE00 与 +0x1C020/+0x1C040（0x7D1DDC-0x7D1E48 memcpy）",
    "eep_fix 记录写入时", "本表实测；dis_boot_chain.txt [app] 0x7D1DDC-0x7D1E50", A)
rel("BOOT-0131", "盲刷门 prop 寄存器",
    "硬件/PMIC 状态 → MMIO 0xD15101C / 0xD151030 / 0xD151034（misc_top 区）",
    "prop() 0x7F2C80 → bit 抽取/反相 → 条件1 0x747410 / 条件2 0x771CE0 / 去抖 0x743EA0",
    "实时状态位；真机普通模式实测 0xD15101C=0xF8F、0xD151030=0x7BE、0xD151034=0x53",
    "本表实测；prop_registry.json", A)
rel("BOOT-0126", "拨盘 ADC ch 0x1C",
    "RTOS ADC 采样 0x744460(ch=0x1C)",
    "拨盘解码 0x770320（±0xDF 窗）→ 条件2 0x771CE0 比较 ==3",
    "每次上电/拨盘变化", "本表实测；dis_boot_chain.txt [app] 0x770320", A)
rel("BOOT-0113", "特殊记录名表",
    "app rodata 名称实体 0x1E2CF58('loader1'…'eep_fix') + 指针表 0x7D2110",
    "引擎特殊记录遍历 0x7D1924 / 0x7D19BC / eep_fix 比较 0x7D1DBC",
    "记录名 strcmp；跳过 8 个 keep-alive 白名单记录",
    "本表实测；dis_boot_chain.txt [app] 0x7D1924/0x7D1DBC", A)
rel("BOOT-0084", "program T1[1..7]",
    "UPD 更新引擎整包写（不区分记录）",
    "loader1 不消费；app 侧 loaders 0x7D27E0…0x7D2A80 候选（本轮未逐项证实对应关系）",
    "T1[1..7] 的读取者在 loader1 之外（○）",
    "本表实测：loader1 main 无 T1[1..7] 访问；09c §5.2 提 compress_pr 五个 loader", O)
rel("BOOT-0094", "image7（program#7，逻辑 0x1D81400）",
    "UPD 更新引擎写 program 记录",
    "未知消费者（loader1 不加载；T1 load=0）",
    "消费方 ○；DSP 初始化数据为假设",
    "本表实测 + work/unpacked/image7/README.md", O)
rel("BOOT-0080", "MMIO 0xD154244",
    "loader1 交接路径：0x08201E34-0x08201E38 写 6（RTOS 交接）、0x08201DD4-0x08201DD8 写 8（core3/U-Boot 交接）",
    "读取者 ○（misc_top 内部/PMU 状态机）",
    "两条交接路径互斥值", "本表实测；dis_boot_chain.txt [boot] 0x1DD4/0x1E34", A)

REL_HEADER = ["rid", "subject", "writer", "reader", "condition", "evidence", "confidence"]
with open(OUTDIR + "/relations.csv", "w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(REL_HEADER)
    for r in REL:
        w.writerow(r)

conf = [r[16] for r in R]
print(f"rows={len(R)} relations={len(REL)}")
print("confidence:", {c: conf.count(c) for c in set(conf)},
      "◆ratio=%.1f%%" % (100.0 * conf.count("◆") / len(conf)))
print("workflows:", {w: sum(1 for r in R if r[1] == w) for w in sorted(set(r[1] for r in R))})
