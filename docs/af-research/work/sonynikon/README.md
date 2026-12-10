# sonynikon — 索尼/尼康固件与 AF 研究成果

> 配套报告：`af-research\docs\001-索尼尼康对焦系统对比.md`
> 日期：2026-12-03
> 合规：XOR 表中间文件与解密镜像仅本地保留，不发布；公开报告不写密钥、不嵌入固件字节。

## 结论速览

| 项 | 结果 |
|---|---|
| 索尼 A7 III 4.04 | 官方 EXE 下载成功（339,275,208 B），但 fwtool 解包失败：新 installer wrapper，`Unknown exe file` |
| 索尼 A7 III 3.00 | 官方 EXE 下载成功（306,089,168 B），fwtool **完全解包**；`av-cam.bin` 18,276,180 B |
| 索尼 A7 III AF 代码 | `determine_defocus_group` 0x87A0–0x910C；SCANLESS 0x7D80–0x81F2；跟踪/IMX410 驱动见 `af_addresses.md` |
| 尼康 Z6 3.80 | 官方 `.bin` 下载成功（34,923,366 B）；5 张图恢复 256/256 XOR 表；**解密 + CRC 通过** |
| 尼康 Z6 AF 代码 | `eg1620_038000.bi`（33,502,842 B）内 `PDAF/CONTAF/AFLENS/AF_AREA/APP_OBJ` 标签表 0x1F737E0；PDAF dump 0x80EEE；**函数级未定位** |
| 索尼 A7 IV | **不是 IMX410**（33MP）；只作 BIONZ XR 代架构参考 |
| 尼康 Z6III | **不是 IMX410**（IMX840AQJ，部分堆叠）；不列入同底对比 |

## 文件

| 文件 | 内容 |
|---|---|
| `evidence.csv` | 表 A 原始行：机型/固件/URL/工具/结果/字节数 |
| `af_addresses.md` | 索尼/尼康/S1R2/S5M2X 的 AF 地址与证据等级 |
| `search_log.md` | 中英日关键词、访问过的仓库/页面、负结果 |
| `Update_ILCE7M3V404.exe` | A7 III 4.04 官方包（339,275,208 B，未解包） |
| `Update_ILCE7M3V300.exe` | A7 III 3.00 官方包（306,089,168 B） |
| `a7m3_v300_unpack/` | fwtool 解包结果 |
| `a7m3_v300_unpack/firmware.tar_unpacked/0700_part_image/dev/nflasha3_unpacked/av-cam.bin` | 索尼 AF 代码分析对象（18,276,180 B） |
| `Z_6_0380.bin` | Nikon Z6 3.80 官方包（34,923,366 B） |
| `Z6_2_0170.bin` / `Z7_2_0170.bin` / `Z_50_0260.bin` / `Z_8_0312.bin` | 用于 XOR 表恢复的官方包 |
| `nikon_decrypt_log.txt` | Z6 模块表/CRC/覆盖率摘要（无密钥） |
| XOR 表中间文件 | 分析后已删除，不发布 |
| `fwtool/` | ma1co/fwtool.py master |
| `nikon_tool/` | WonderLantern/nikon-fw-key-tool main |
| `7zr.exe` / `7za.exe` | 7-Zip 独立版（只用于本地解包） |

## 复现（只读/本地）

```powershell
# 1) 索尼 A7 III 3.00
cd af-research/work/sonynikon/fwtool/fwtool.py-master
python fwtool.py unpack -f af-research/work/sonynikon/Update_ILCE7M3V300.exe `
  -o af-research\work\sonynikon\a7m3_v300_unpack

# 2) 尼康 XOR 表（需要 5 张官方 .bin；不要在公网分发 key.json）
cd af-research\work\sonynikon\nikon_tool\nikon-fw-key-tool-main
python extract_key.py --firmware-dir af-research\work\sonynikon `
  --out <本地私有目录>\key.json

# 3) 解密 Z6 3.80（key.json 用完删除）
python decrypt_firmware.py --key <本地私有目录>\key.json `
  --firmware af-research/work/sonynikon/Z_6_0380.bin `
  --out <本地私有目录>\Z_6_0380.dec

# 4) 扫 AF 字符串/函数边界
python af-research/work/sonynikon/avcam_thumb_xref_filter.py
python af-research/work/sonynikon/avcam_disasm_af.py
```

## 边界

- 索尼函数地址是 `av-cam.bin` **文件偏移**；`VA(0x63000000)` 只是候选映射。上真机/模拟器前先确认加载基址。
- 尼康只到模块/标签表/PDAF dump 代码区，**没有 PDAF 视差函数地址**；不要拿 `AF_AREA` 标签表冒充函数地址。
- A7 III 3.00 与 4.04 的 AF 代码可能有差异；4.04 未解包。
- A7C 2.03、A7 IV 6.02 未本地解包，只引用公开研究。
- Zf/D780 不被当前公开工具支持；Z6III 是不同传感器。
