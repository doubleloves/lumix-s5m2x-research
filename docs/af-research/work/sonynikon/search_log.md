# 检索日志（sonynikon，2026-12-03）

> 目的：证明“联网搜过、访问过哪些仓库/页面、哪些关键词无结果”。不是完整浏览器历史，只记录有信息量的命中。

## 1. 索尼固件/逆向

### 1.1 关键词（中/英/日）

- `Sony camera firmware hack`
- `Sony A7III firmware reverse engineering`
- `Sony firmware unpacker PCK format`
- `Sony firmware decrypt tool`
- `Sony camera root shell`
- `Sony PlayMemories camera apps hack`
- `Sony a7 IV service mode hack`
- `Sony A7 III firmware 4.04 download`
- `Sony FDAT TPZL firmware encryption`
- `Sony-PMCA-RE supported models`
- `ソニー ファームウェア 解析`
- `索尼 固件 破解`
- `索尼 A7M3 固件 下载`
- `Sony ARW firmware decrypt`（用于排除概念错误）
- `SonyUpd firmware tool`（无结果）

### 1.2 命中的仓库/页面

| 页面/仓库 | 命中内容 |
|---|---|
| https://github.com/ma1co/fwtool.py | FDAT 解包；CXD90045（ILCE-7M3/ILCE-7C）、CXD90014、CXD4132 等 |
| https://github.com/ma1co/fwtool.py/pull/52 | CXD90057/CXD90201；A7 IV 6.02、A7R V 4.00、A7S III、α1 等；CXD90045 k8 备注 |
| https://github.com/ma1co/Sony-PMCA-RE | 服务模式/Updater 模式/PlayMemories；CXD90045/CXD90057 有签名 |
| https://github.com/ArcaneLantern/a7iii-open-gate-test | A7 III 4.04 只读服务模式套件；`/system/av-cam.bin` 18 MB；`vcd_firmware.bin` |
| https://github.com/ArcaneLantern/a7c-open-gate-test | A7C 2.03：CXD90045 key、model id 0x91030019、av-cam.bin 17 MB、同 load address/IMX410 driver |
| https://github.com/knowXD/nex7-firmware-research | FDAT→AES→TPZL→内核/根文件系统；UART ash shell；PoP 封装 |
| https://zenodo.org/records/23142465 | A7S III 5.01 静态审计；FDAT 结构/CRC/SSH 私钥/信任边界 |
| https://github.com/leogenot/sony-a7iv-feature-research | A7 IV 6.02 服务模式/快门角/LUT/产品类 `PRODUCT_MODEL_LS` |
| https://www.cined.com/sony-a7-iv-shutter-angle-hack-explained-service-mode-hidden-lut-code-de-squeeze-and-5k-32-scan-mode/ | 服务模式改持久化属性；LUT 代码在但产品类排除；open gate 5016×3344 |
| https://github.com/QAQLeonard/a7c2-fl23-research | A7C II Tools 3.0（A7C II 2.01） |
| https://www.sony.com/electronics/support/software/00257839 | A7 III 4.04 官方页；`Update_ILCE7M3V404.exe` 339,275,208 B |
| https://support.d-imaging.sony.co.jp/download/NEX/NX91cbfdec/Update_ILCE7M3V404.exe?fm=cn | A7 III 4.04 直链（新 installer，fwtool 失败） |
| https://support.d-imaging.sony.co.jp/download/NEX/xCs3Leaf5c/Update_ILCE7M3V300.exe?fm=cn | A7 III 3.00 直链（旧 LZH，fwtool 成功） |
| https://support.d-imaging.sony.co.jp/download/NEX/dnd0aa5880/Update_ILCE7CV203.exe?fm=cn | A7C 2.03 直链（未下载） |

### 1.3 索尼负结果

- **“PCK 是索尼固件容器”**：搜 `PCK Sony firmware`、`Sony PCK container` 只得到无关结果；索尼相机固件实际是 **FDAT**。
- **“SonyUpd”**：无任何可复现发布/仓库。
- **“ARW 固件解密”**：ARW 是 RAW 图像；dcraw/libraw 不是固件工具。
- **“现代索尼机身可刷自制固件”**：未找到；PMCA-RE 明确 CXD90045/CXD90057 有签名；A7 III/A7 IV 研究停在服务模式/只读。
- **A7 III 4.04 EXE 解包**：fwtool 报 `Unknown exe file`；PE 末尾（0x71200 之后）是自定义加密 overlay，0x72000 起抽样熵 8.0；无 `FDAT`/LZH/WinZip/`FirmwareData` 可识别头。

## 2. 尼康固件/逆向

### 2.1 关键词

- `Nikon firmware hack`
- `Nikon Z6 firmware unpacker`
- `Nikon firmware decrypt`
- `Nikon Hacker`
- `Nikon Z8 firmware patch`
- `Nikon Z6 3.60 / 3.80 firmware download`
- `Nikon Z6II 1.70 firmware download`
- `Nikon Z50 2.60 firmware download`
- `Nikon Z8 3.12 firmware download`
- `Nikon firmware XOR encryption`
- `Nikon .bin firmware format`
- `ニコン ファームウェア 解析`
- `尼康 固件 破解`

### 2.2 命中的仓库/页面

| 页面/仓库 | 命中内容 |
|---|---|
| https://github.com/WonderLantern/nikon-fw-key-tool | XOR T1/T2/T3、16 MiB 周期、CRC16-0x1021、SHA-1 K8；Z8/Z9 repack；Zf/Z6III 等新方案不支持 |
| https://github.com/xinmiaozhao/nikonfirmwarepatch | Z8 C 3.11 功能补丁（8.3K open-gate、ProRes、S-Log3 等） |
| https://www.cined.com/nikon-z8-firmware-mod-nikonfirmwarepatch-8-3k-open-gate-n-raw-prores-s-log3/ | NikonFirmwarePatch 0.4.0 细节；仅 C 3.11；离线构建 + 正常升级 |
| https://www.thephoblographer.com/2013/08/04/talking-to-the-masterminds-behind-the-nikon-hacker-project/ | Nikon Hacker 2013：6 人、DSLR、加密模式/校验和/FR 模拟器；不是 Z 系列 |
| https://downloadcenter.nikonimglib.com/ko/download/fw/557.html | Z6 3.80 页面 |
| https://download.nikonimglib.com/archive7/QNX5D00WpAEr07O7lHz19XvAAS75/Z_6_0380.bin | Z6 3.80 直链 34,923,366 B |
| https://downloadcenter.nikonimglib.com/ko/download/fw/560.html | Z6II 1.70 页面 |
| https://download.nikonimglib.com/archive7/TA5Az00xnwoL07w7EnS20bcKMh85/Z6_2_0170.bin | Z6II 1.70 直链 49,002,888 B |
| https://downloadcenter.nikonimglib.com/th/download/fw/561.html | Z7II 1.70 页面 |
| https://download.nikonimglib.com/archive7/G3fi900RGy4W07tdaO920cp0BB90/Z7_2_0170.bin | Z7II 1.70 直链 48,494,024 B |
| https://downloadcenter.nikonimglib.com/ko/download/fw/555.html | Z50 2.60 页面 |
| https://download.nikonimglib.com/archive7/k7ynp00nJpV907gC0Ze18sjuN270/Z_50_0260.bin | Z50 2.60 直链 31,972,272 B |
| https://downloadcenter.nikonimglib.com/zh-cn/download/fw/608.html | Z8 3.12 页面 |
| https://download.nikonimglib.com/archive8/WphVA00IXlZ207yYdC469xBXwm46/Z_8_0312.bin | Z8 3.12 直链 99,051,117 B |
| https://downloadcenter.nikonimglib.com/zh-cn/download/fw/586.html | Zf 3.01 页面（工具不支持） |
| https://downloadcenter.nikonimglib.com/en/download/fw/603.html | D780 1.21 页面（工具不支持） |

### 2.3 尼康负结果

- **Zf 3.01 / Z5II / Z50II / Z6III / ZR**：nikon-fw-key-tool 明确“newer scheme not supported”。
- **D780 1.21**：工具支持列表没有 D780；未测试。
- **Z6/Z6II 重打包**：工具只对 Z8/Z9 提供 `solve_signature_e7.py` + `repack_firmware.py`；Z6 只保证解密。
- **Nikon Hacker 做 Z 系列**：未找到；Nikon Hacker 是 DSLR 时代社区。
- **Z6 函数级 AF 地址**：未找到公开工程；本次只到 `eg` 模块/AF 标签表/PDAF dump 代码区。

## 3. AF 专利/算法

| 关键词 | 命中 |
|---|---|
| `Sony autofocus patent hybrid phase contrast` | US7822334B2（Sony，相位先驱动 + 反差精调） |
| `Sony subject tracking neural network patent` | CN114762316B（Sony，按主体类型/姿态预测运动向量） |
| `Nikon autofocus patent 3D tracking` | US8253800B2（Nikon，测光 + 焦点信息跟踪） |
| `Nikon hybrid autofocus patent` | US20090002543A1（Nikon，相位 + 反差） |
| `Panasonic DFD patent` | JP6137316B2 |
| `depth from defocus research` | ICCV 2025 optical model-driven sharpness mapping；Google Learning to Autofocus (CVPR 2020) |
| `phase detection autofocus algorithm` | IEEE PDAF 论文索引；Sony/Nikon 专利 |

## 4. 本次实际执行的本地步骤

1. 下载 A7 III 4.04 / 3.00 官方 EXE。
2. `fwtool.py unpack`：4.04 失败（Unknown exe file）；3.00 成功。
3. 从 `firmware.tar_unpacked/0700_part_image/dev/nflasha3_unpacked/av-cam.bin` 取 18,276,180 B 裸 ARM 镜像。
4. 用 Capstone 扫 Thumb `LDR literal + ADD Rd,PC`，找 AF 字符串引用；用 `push.w ... sub sp` / `pop.w {...,pc}` 定函数边界。
5. 下载 Z6 3.80、Z6II 1.70、Z7II 1.70、Z50 2.60、Z8 3.12。
6. 用 `nikon-fw-key-tool` 的 `extract_key.py` 从 5 张图恢复 256/256 T3 块（前 2 张只覆盖 224/256；4 张 249/256；5 张 256/256）。
7. `decrypt_firmware.py` 解 Z6 3.80；校验 4 个模块 CRC + 包 CRC。
8. 从解密镜像 0x0008E0B4 切出 `eg1620_038000.bi` 33,502,842 B；扫 AF 标签/字符串/PDAF dump 代码区。
9. 未做：A7C 2.03 本地解包、A7 IV 6.02 本地解包、尼康 Ghidra 函数级分析、任何真机写入。
