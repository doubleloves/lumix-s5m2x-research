# REPORT — C09 encoder chain: postboot3 VCL (2026-12-07)

纯静态只读。未连 QEMU/真机，未改固件。主产物：
`analysis/443-data/25-encoder/vcl.csv`、`analysis/443-data/25-encoder/section.md`。

## 0. 关键结论（一行）

- **VA 基址 = 0x11F416000**（`VA = base + file_off`），载荷 file 0x38，入口 VA 0x11F9F5518。
- **postboot3 内没有编码器 MMIO 基址**：`0x16xxxxxx`/`0x1Fxxxxxx` 常量 0 个；`MCE`/`RCM`/`VENC`/`HENC`/`VCE` 名称 0 个。
- 编码器单元（RCM/MCE）在 **rtos.bin**：`R_RCM_*` 服务名表 file 0x18D008；`MCEIS0..23` file 0xA58C0–0xA5C58。
- 判定为 **IPC/共享内存 + RTOS 服务**，不是本核 MMIO 直写（◇，负证据强）。

## 1. 文件与头

| 项 | 值 |
|---|---|
| 文件 | `analysis/comps/09_postboot3_r.bin` |
| 大小 | 8,257,536 B = 0x7E0000 |
| 魔数 | `LOAD\0\0\0\0` |
| LOAD 记录 | file 0x08–0x37，6 × (u64 value, u64 1) |
| 记录值 | 0x21FBFB18, 0x2221B060, 0x21576000, 0x2221B060, **0x1F416000**, **0x1F9F5518** |
| 解释 | 每个 +0x1_00000000 → VA；0x1F416000 = 文本基址；0x1F9F5518 = 入口 |
| 载荷起点 | file 0x38；首指令 bytes `00 04 00 14 70 29 f8 b0` → `0xB0F82970` (`adrp x16, ...`) |
| 入口 | VA 0x11F9F5518 = file 0x5DF518 |
| 运行期 data 窗口 | 0x121576000 – 0x12221B060（未决） |

## 2. 基址证据（可复现数字）

`analysis/443-data/08f-video/evidence/pb3_base2.py` 输出：

```
BASE=0x11F416000  strptr=1428  inrange=25470
BASE=0x121576000  strptr=0     inrange=10
BASE=0x121FBFB18  strptr=1     inrange=4959
BASE=0x12221B060  strptr=0     inrange=2
BASE=0x11F9F5518  strptr=0     inrange=1
BASE=0x11F416038  strptr=1060  inrange=25469
```

ADRP 统计（本报告 scan.py）：47521 条，模块内 42977（90.4%），与报告 414 一致。

**冲突**：报告 336/353 的 `0x1_21576000` 是 LOAD 第 3 项，但无字符串指针指向（0/10），不作文件映射基址。

## 3. MMIO 扫描

脚本：`work/encoder/scan.py`（ADRP + qword/dword 字面量）、`scan2.py`（MOVZ/MOVK 链）。

| 窗口 | ADRP | MOVZ/MOVK | 字面量 | 结论 |
|---|---|---|---|---|
| 0x16000000–0x17FFFFFF | 0 | 0 | 0 | 排除 ◆ |
| 0x1F000000–0x1FFFFFFF | 0 | – | – | 排除 ◇ |
| 0x10F810000 | – | – | 51（非 LDR 字面量） | 不成立 ○ |

模块外 ADRP 页 top：

```
0x11ECAB000 x889   (file ex 0x12F238)
0x11E7F1000 x650   (file ex 0x1B04)
0x11E7F0000 x263
0x121E0F000..0x122044000 簇 ~1200
0x1120A7000 x22    (file ex 0x35C6CC)
```

抽样反汇编（file 0x1AF0）：

```
0x11F417B00: stp  x19, x20, [sp, #-0x20]!
0x11F417B04: adrp x0, #0x11e7f1000
0x11F417B08: ldr  w20, [x0, #0xcb8]      ; 共享全局变量，非 MMIO
0x11F417B1C: bl   #0x11cf2f790
```

## 4. 字符串命中（全文件 regex）

| 词 | 词边界 | raw substring |
|---|---|---|
| MCE | 0 | 0 |
| RCM | 0 | 4（无关词内） |
| VENC / HENC / VCE | 0 / 0 / 0 | 0 |
| JPEG | 19 | 43 |
| `VCL_` | – | 1855 |

VCL trace 名称池起点 file 0x520FB0（VA 0x11F936FB0），首条：
`virtual VCL_ER VclAVInputManager::changeRateInternal(const VCL_RATE_INFO*, bool, VCL_RATE_INFO*)`。

关键符号 file / VA：

| 符号 | file | VA |
|---|---|---|
| changeRateInternal | 0x520FB0 | 0x11F936FB0 |
| insertIDRInternal | 0x521018 | 0x11F937018 |
| changeRateConfigInternal | 0x521050 | 0x11F937050 |
| convSplitYCInfoH265 | 0x5216D0 | 0x11F9376D0 |
| createRateController | 0x522AC0 | 0x11F938AC0 |
| VclDirector::changeRate | 0x526380 | 0x11F93C380 |
| VclDirector::changeRateConfig | 0x5263D8 | 0x11F93C3D8 |
| VclDirector::insertIDR | 0x5270A8 | 0x11F93D0A8 |
| VclVideoEncodeManager::SetInitParamEncode | 0x5484A8 | 0x11F95E4A8 |

xref：`changeRateInternal` 字符串有 78 处 ADRP+ADD（首处 VA 0x11F428EC4）；其余符号直接 xref 0 —— 名称池按整块/索引引用，不是 `{name_ptr,addr}` dump 表。

## 5. VCL 函数（已确证）

| 函数 | file | VA |
|---|---|---|
| VclRingBuffer::ctor | 0x180530 | 0x11F596530 |
| VclRingBuffer::setRP | 0x180580 | 0x11F5965B8 |
| VclRingBuffer::setWP | 0x1805F0 | 0x11F5965F0 |
| ring setup | 0x176680 | 0x11F58C680 |
| StcRingbuffer::getInPtr | 0x5795F0 | 0x11F9695F0 |
| StcRingBufferManager::ctor | 0x5652B0 | 0x11F97C2B0 |
| ustream consumer | 0x1E6970 | 0x11F608970 |

反汇编抽样（file 0x271184 附近，`StcRingbuffer::getInPtr` 的 trace 包装）：

```
0x11F6871A0: str  x30, [sp, #-0x10]!
0x11F6871A4: mov  w0, #-1
0x11F6871AC: adrp x2, #0x11f98f000
0x11F6871B4: add  x2, x2, #0x5f0
0x11F6871BC: bl   #0x11f682100       ; trace/log
```

## 6. RTOS 侧编码器单元

| 表 | rtos file | 备注 |
|---|---|---|
| `R_RCM_*` 名表 | 0x18D008 | 步长 0x34；RCM_ON/MODE/DEC_START/SOFTRESET/ABORT/STATUS/IN_SFT/OFFSET/GM_1..4 |
| `MCEIS0..23` | 0xA58C0–0xA5C58 | class 0x41，u1=4096，u2=128，24 项 |
| `JPEGC` | 0x674740 | descriptor class=73，u5=67 |

`rtos.bin` raw 计数：`MCE` 24、`RCM` 142、`JPEGC` 1、`VENC` 0。

## 7. 外部调用（BL）取证

模块外 BL top：

```
0x11D3C1440 x702
0x11CA3A8C0 x306   ; app base 0x11CA36000 => app+0x48C0
0x11D3C1460 x246
0x11CA3A6E0 x230   ; app+0x46E0
0x11CA3A680 x147   ; app+0x4680
```

全部落在模块自身 / app 运行时 / 共享区，无外设窗口目标 ⇒ 不是本核 MMIO 直写。

## 8. 复现命令

```powershell
cd <workdir>
python analysis/443-data/08f-video/evidence/pb3_base2.py
python work/encoder/scan.py
python work/encoder/scan2.py
python work/encoder/scan3.py
python work/encoder/scan4.py

# 单点反汇编
python -c "from capstone import *; d=open(r'analysis/comps/09_postboot3_r.bin','rb').read(); md=Cs(CS_ARCH_ARM64,CS_MODE_ARM); [print(hex(i.address),i.mnemonic,i.op_str) for i in md.disasm(d[0x1AF0:0x1B40],0x11F416000+0x1AF0)]"
```

## 9. 边界与遗留

- 未做：rtos.bin 的 RCM/MCE MMIO 基址定位（下一步最优先，`R_RCM_*` dispatch 表 + descriptor 对象可追）。
- 未做：VCL 名称池索引表 → 真实函数体映射（vtable/表项还原）。
- `0x121576000` 语义未决，与 336/353 冲突已在 section.md 记录。
- 所有“◇/○”项均未用于结论强化。
