# AUD-11 音频审计小结（WF11）

状态：**暂停点落盘**（lead 2026-12-07 中午暂停要求）。本目录只含审计产物，**未改任何源文件**。

## 产物

- `fixes.csv`：58 行（列 `rid,field,old,new,action,reason,evidence,confidence`）
  - 覆盖 `work/audit/ambiguous.csv` 中 WF11 的 **50/50** 条
  - 另附 8 条审计中直接撞见的相邻冲突（`AUD2-0002/0232/0233`、`MED-1050/1052/1053/1054/1055`），reason 已标“审计发现（非原 50 条清单）”
  - action：fix 44 / annotate 7 / downgrade 6 / verify 1；新置信度：◆40 / ◇13 / ○5
- `gen_fixes.py`：生成器（从 `00-base/master_rows.csv` 取 old 原文；可重跑）

## 已核实（可静态定）

1. **AVIO Audio 基址 = `0x0E200000`**：`audio_get_adu_reg` file `0x3DBEA0` 处 `mov x0,#0xE200000`；主控窗 `0x0E200100–0x0E200260`、数据窗 `0x0E200400–0x0E2007FC`、通道子块 `+n*0x1000`。`MED-1100` 的“基址未定”作废。
2. **Codec 控制不是 I2C**：帧 = 4 B 大端地址（bit31=R/W）+2/4 B 数据（6/8 B），是 Cirrus 32-bit SPI 地址帧；app 无 `0xE005xxx` 直写；IOS device `0xC` 是设备号不是 I2C 地址 ⇒ 7-bit 地址 **N/A**（`MED-1078/1079`）。
3. **10 组寄存器**（名称/数量/组标题 file）：CLOCK 11 / INTERFACE 25 / PORT 14 / ROUTE1 25 / ROUTE2 20 / ANALOG_VOL 11 / LHPF 8 / HP_GAIN 4 / SP_GAIN 1 / DRC1_EQ3 26 = 145 个 `CRUS_ADR_*` 名。
4. **名字↔地址**：`codec_read_calls.csv` 的 dump 函数按顺序读 **145** 个寄存器，数量与各组名字数逐组吻合；`group_regmap.csv` 即按此配对（◇）。
5. **写序列**：`CLOCK` 11 + `INTERFACE` 38（36 立即数 + 2 寄存器取值）+ ROUTE2 `0x3E0170` 67 + ROUTE1 45 + ANALOG_VOL 28 + HP_GAIN 21 + …；`PORT`/`LHPF` 本镜像**未捕获写**（只有 dump 读）。09h 表的“203 条”按写者函数分组，内部自洽。
6. **AAC**：`convAudioBitrate` file `0x14AD10`（22 枚举+默认，kbps×1000，32k–12.288M bps）；`convAudioSamplingRate` `0x14AF30`（24/32/44.1/48/96/192 kHz）；`VclAudioEncodeManager` `0x5246C8`、`StcCodecIfEncMovVclAAC` `0x5536C0`、`getAudioEncodeInterval` `0x5253C0`。
7. **25 条 AUDIO_API 字符串**：24 条已由 `xref_verified.csv` 定到函数入口（如 `vAUDIO_init→0x1_1CE02B60`、`HeadPhoneSetVolume→0x1_1CE071CC`、`mon_out_start→0x1_1CE1D0B0`）；`AUD_MusicControl` 458 条 xref **0 命中**，保留 ○ 并补消费者线索。

## 审计中发现的冲突（已写入 fixes.csv，需 lead 决策是否回写各 section）

1. **组标签错配**：按 dump 名字表，`0x880–0x88F` + `0xE10/E11/E26/E27` 属 **ROUTE2**（EQ1MIX/EQ2MIX + EQ1/EQ2 系数），不是 ANALOG_VOL/LHPF；`0x300/0x30C/0x310–0x31D` 属 **ANALOG_VOL**；`0x700/0x708/0x740/0x748`、`0x900–0x9B8/0x890/0x680/0x6B0/0xE01` 属 **ROUTE1**；`0x400/0x409/0x411/0x415` 属 **HP_GAIN**，`0x429` 属 **DRC1_EQ3**。
   - 受影响：`MED-1051`（原 50 条内）与 `MED-1050/1052/1053/1054/1055`、`AUD2-0232`；05-media §9.5 的“ANALOG_VOL/LHPF/DRC1_EQ3 写序列”表建议按 `group_writers.csv` 重标。
2. **单位未钉死**：`AUD2-0233`“48k↔96k 两档重配”与 `MED-1050`“48/96/192 重配”只有枚举 3→4 / 0xD→0xF，具体 Hz、分频比需 datasheet ⇒ 降 ◇。
3. **名字混用**：`AUD2-0002` 把 `0x0E200100` 等同于 `AudioClockControl(0:Slave,1:Master)`；名字表中两条字符串独立且未映射偏移 ⇒ 降 ◇。
4. **ROUTE2 写序列**：`AUD2-0232`“未捕获/仅表驱动”与 `group_writers.csv`（0x3E0170/67 写）冲突 ⇒ 作废并修正。

## 仍未决（gap，已在 fixes.csv 用 annotate/○ 标出）

- AVIO 49 个寄存器名 ↔ `0x0E2001xx` 偏移：无 (地址,名字) 配对表（上机 dump 可解）。
- I2S BCLK/MCLK 具体分频：`0x500/0x540=0xD/0xF` 已写，分频比缺 Cirrus datasheet/实测。
- IOS device `0xC` 的物理总线/片选/时钟：设备表在 RTOS BSS `0x1_17CDF148`，运行时初始化。
- `convAudioFrameInputSize/OutputSize` 入口未定位；`AUD_MusicControl` xref 0 命中；music NAND 读取函数未定位。
- A/V 同步时钟源：只有 `AudioVDSyncControl` 名字锚点。

## 口径/说明

- lead 消息提到的 `work/audit/same_addr.csv` **不存在**；同址冲突在 `work/audit/scan.json` 的 `same_addr` 键（106 条，其中 16 条触及 WF11），另 `dup_reg.csv` 155 条中有 25 条 AUDIO_API（即 MED5-0011…0035）重复。
- 合规：未写密钥/机身序列号/S9/公网 IP；全部本地，未上传。
