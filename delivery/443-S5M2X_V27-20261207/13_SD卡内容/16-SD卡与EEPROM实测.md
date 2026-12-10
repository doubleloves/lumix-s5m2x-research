# 16 · SD 卡内容与 EEPROM 实测

> 来源：相机 SD 卡（`E:`，exFAT，249 GB）。只读；未修改任何文件。
> 重点：SD 根目录带 **V2.7 官方固件备份** + **5 个 EEPROM 区 dump** + 前几轮读桩落盘；DCIM 有 120 JPG / 17 MP4 / 1 RW2。

## 1. 根目录

| 文件 | 大小 | 说明 |
|---|---:|---|
| `MC8223X.upd.bak` | 179,207,168 | SHA-256 `58603257…21474a`，与 `fw/S5m2XV27.bin` **完全一致** |
| `S5M2XA.TXT` | 356,673 | EEPROM **ADJUST ONLY**，64 KiB 字 |
| `S5M2XF.TXT` | 356,670 | EEPROM **FIX ONLY**，64 KiB 字 |
| `S5M2XK.TXT` | 1,442,112 | EEPROM **KIZU ONLY**，256 KiB 字 |
| `S5M2XU.TXT` | 356,668 | EEPROM **UPDATE**，64 KiB 字 |
| `S5M2XX.TXT` | 178,493 | EEPROM **XTK ONLY**，32 KiB 字 |
| `DISP.BIN` | 512 | 读桩落的 DISP 区 |
| `CE0-3.BIN` | 各 8 | CE 通道 |
| `S10/S14/S18.BIN` | 各 192 | SDM 表 |
| `OBJ.BIN` | 96 | 对象/描述符 |
| `H3.TXT` / `AUTO.TXT.disabled` | 230 / 227 | 读桩 `wr` 命令表 |
| `279b-…md` / `289-…md` | 15 KB / 11 KB | 报告副本 |

## 2. EEPROM TXT 解析

- TXT 每行 16 个 **16-bit 字**；解析后需**按 2 字节交换**才是真实字节序；
- 解析尺寸 = 头部 `DATA SIZE × 2`：
  - A/F/U：64 KiB 字 → 131,072 B；
  - K：256 KiB 字 → 524,288 B；
  - X：32 KiB 字 → 65,536 B。

## 3. 关键发现：F 区与静态 eep_fix 只差 5 B

真机 `S5M2XF.bin` vs `analysis/comps/18_eep_fix.bin`：

| 偏移 | 真机 | 静态 | 含义 |
|---|---|---|---|
| `0x56A0` | `0x41` | `0x50` | 相机特定校准/配置 |
| `0x5C26` | `0x0708` | `0x0320` | **AF 门限 = 1800（F18）**，不是静态 800 |
| `0x1801A` | `0x0001` | `0x0000` | **policy=1：跳过 ECDSA** |
| `0x1C042` | `0x4D` | `0x6D` | 相机特定校准/配置 |

这解释了：

- 14-realread 的 live AF 门限为什么是 `0x0708` 而不是 eep_fix 的 `0x0320`；
- 相机当前处于 **policy=1**（跳过 ECDSA）状态；
- “静态 eep_fix 默认值”不能直接当本机活值，必须用本机 F 区 dump。

> 合规：policy 状态只在本地报告；不写密钥、不写 policy 值、不上传。

## 4. 其它 EEPROM 区

| 区 | 解析大小 | 与本地组件对比 |
|---|---:|---|
| A ADJUST | 131,072 | vs `17_eep_adj.bin` 差异 5,433 B（含区头/布局差） |
| K KIZU | 524,288 | vs `31_kizu_data.bin` 差异 8,419 B |
| U UPDATE | 131,072 | vs `15_eep_ow_a.bin` 差异 7,373 B（不是同一区，不能直接比） |
| X XTK | 65,536 | vs `40_xtk.bin` 为 131,072 B，长度不同 |

A/K/U/X 的差异需要按区布局再对齐，不能直接当“改坏了”；F 区 5 B 是干净对比。

## 5. DCIM

- `107_PANA`：**120 JPG、17 MP4、1 RW2、1 MOV、1 MDT**，约 **2,437.8 MB**；
- 已取：`P1074903.JPG`（9.7 MB）、`P1074777.RW2`（33.3 MB），解析见 `15-photo-live`；
- MP4 未取；下次可拷 1 个 4K/1080p 做 C09/C11 终端。

## 6. 复现

```powershell
python work\eeprom_sd\parse_eep_txt.py
python work\eeprom_sd\build_sd_rows.py
```

## 7. 合规

SD 卡只读；未改文件、未写相机；policy 状态只留本地；无密钥/S9/序列号/公网 IP；未上传。
