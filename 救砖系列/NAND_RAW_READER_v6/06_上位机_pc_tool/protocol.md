# NAND RAW READER v6 — USB‑CDC 二进制协议（固件 ↔ PC 工具）

传输：USB CDC（虚拟串口，115200 仅作配置，实际是全速 USB）。
所有多字节整数 **小端（little endian）**。

本文件对应 `05_固件_firmware/`（默认 v6 pinmap）。**v6 的线上协议字段没有改动**：命令号、帧格式、载荷字段与 v5 相同，也没有新增 CMD；v6 的修正主要在主机端安全检查和文档 pinmap。旧 v3/v5 板用 `-DNAND_PINMAP_V5` 编译。

## v6 pinmap（固件 `nand.h` 默认）

| GPIO | 信号 | 说明 |
|---|---|---|
| GP0 | WP_CTL | 经 R15→WP_SW→JP1→NAND_WP#；JP1 插上才真正解除写保护 |
| GP1 | ALE | |
| GP2 | RE# | |
| GP3 | D0 | |
| GP4 | D1 | |
| GP5 | D2 | |
| GP6 | CLE | |
| GP7 | D3 | |
| GP8 | CE# | |
| GP9 | D4 | |
| GP10 | WE# | |
| GP11 | D5 | |
| GP12 | D6 | |
| GP13 | RY/BY# | |
| GP14 | D7 | |

**速查**：`GP0 WP_CTL / GP1 ALE / GP2 RE / GP3 D0 / GP4 D1 / GP5 D2 / GP6 CLE / GP7 D3 / GP8 CE / GP9 D4 / GP10 WE / GP11 D5 / GP12 D6 / GP13 RYBY / GP14 D7`。

- 旧 v3/v5 的连续映射是 `D0..D7=GP0..GP7, CLE=GP8, ALE=GP9, CE#=GP10, WE#=GP11, RE#=GP12, RYBY#=GP13, WP_CTL=GP14`，**只适用于 `-DNAND_PINMAP_V5`**；v6 不要照旧文档的 GPIO14=WP_CTL 等说法接线。
- 状态灯：GP16 绿 / GP17 黄 / GP18 红（同 v5）。
- RP2040‑Zero 的板载 WS2812 数据脚是 **GP16**（不是 GP25）；标准 Pico 的板载单色灯才是 GP25。

## 帧格式

请求（PC → 固件）:

| 字段 | 长度 | 值 |
|---|---|---|
| sync | 1 | `0xA5` |
| cmd | 1 | 命令号（见下表） |
| arglen | 1 | 后续 args 字节数（0–16） |
| args | arglen | 命令参数 |
| dlen | 2 | 后续 data 字节数（0–4096） |
| data | dlen | 数据（如 Programming 的页数据） |

响应（固件 → PC）:

| 字段 | 长度 | 值 |
|---|---|---|
| sync | 1 | `0x5A` |
| cmd | 1 | 回显请求的 cmd |
| status | 1 | 0=OK，1=ERR，2=BADPARAM，3=TIMEOUT，4=PROTECTED |
| len | 2 | 后续 payload 长度 |
| payload | len | 数据 |

- 固件对每个请求回一帧响应；`CMD_PROGRAM`/`CMD_ERASE` 在 WP 未使能→`4 PROTECTED`。
- 固件按字节状态机解析；参数长度上限 16、数据上限 4096（页原始 2176 B 够用）。
- 固件对非 OK 响应一律回 0 字节 payload；成功响应的长度由命令决定（见「主机端校验」）。
- 固件状态机**没有**帧超时/非法长度回 BADPARAM 的恢复逻辑（超长帧会丢帧）；主机端负责 stale 清理和按 `5A cmd` 重同步，见下。

## 命令

| cmd | 名称 | args | data | 成功 payload |
|---|---|---|---|---|
| 0x01 | CMD_ID | — | — | 5 B（期望 `98 DA 90 15 76`） |
| 0x02 | CMD_READPAGE | `u32 block, u16 page, u16 col, u16 len`（10 B） | — | `len` 字节页数据 |
| 0x03 | CMD_STATUS | — | — | 1 B（bit0 Fail, bit6 Ready） |
| 0x04 | CMD_ERASE | `u32 block`（4 B） | — | — |
| 0x05 | CMD_PROGRAM | `u32 block, u16 page, u16 col, u16 len`（10 B） | `len` 字节 | — |
| 0x06 | CMD_WP | `u8 en`（1 B；1=拉高 WP_CTL） | — | — |
| 0x07 | CMD_RESET | — | — | — |
| 0x08 | CMD_INFO | — | — | 8 B：`u16 page_raw, u16 pages_per_block, u32 blocks` = `2176, 64, 2048` |
| 0x09 | CMD_PING | — | — | ASCII 版本串 `NAND_RAW_READER v0.9`（不碰 NAND，用于先验 USB 链路） |
| 0x0A | CMD_LOOP | — | — | 1 B 位掩码：bit0=模式 0x2B OK，bit1=模式 0x54 OK，`0x03`=全对。**仅 v3/v5 旧 pinmap；v6 已禁用，见下** |
| 0x0B | CMD_LED | `u8 r, u8 g, u8 b`（3 B） | — | —（手动点灯：r→GP18 红、g→GP16 绿、b→GP17 黄；非零=亮。约 2 s 空闲后自动交还固件状态机。RP2040‑Zero 板载 WS2812 在 GP16，按 0x00RRGGBB 设色） |
| 0x0C | CMD_DIAG | — | — | 15 B 健康自检：`u8 flags, u8 id[5], u8 status, u8 sample[8]`（见下） |
| 0x0D | CMD_PINSCAN | — | — | 15 B：`u8 rec[15]`，按 GP0..GP14 顺序，每条线 1 字节（bit0=驱动高采样、bit1=驱动低采样、bit2=释放浮空采样）。只读 pad 电平，不产生 NAND 命令/地址周期（见下） |

### CMD_LOOP（0x0A）只适用于 v3/v5 旧 pinmap —— v6 禁用

固件 `CMD_LOOP` 的实现硬编码 **驱动 GP0..GP6、读回 GP8..GP14**（并要求台架上飞线 `GP0→GP8 … GP6→GP14`，且不接 NAND）。这是 v3/v5 的 pin 顺序。在 **v6** 上：

- GP0..GP6 = WP_CTL / ALE / RE# / D0 / D1 / D2 / CLE
- GP8..GP14 = CE# / D4 / WE# / D5 / D6 / RY/BY# / D7

**不是**回环测试；已经焊了 NAND 时按旧说明飞线还可能把两组信号同时对驱。**v6 不要运行 `CMD_LOOP`、不要飞 GP0→GP8**。`nandtool.py loopback` 与 `pico_selftest.py --loopback` 在 v6 工具里都直接报错 exit 2。v6 只用 `id` / `diag` / `readpage` 做只读健康检查（`CMD_DIAG` 本身不需要回环）。

### CMD_DIAG（0x0C）payload 位义

| 字节 | 含义 |
|---|---|
| `flags` bit0 (0x01) | ID 校验 OK（读到 `98 DA 90 15 76`） |
| `flags` bit1 (0x02) | ID 全 0（总线悬空/未接芯片典型表现） |
| `flags` bit2 (0x04) | ID 全 FF（总线上拉/芯片无响应典型表现） |
| `flags` bit3 (0x08) | 读页 OK |
| `flags` bit4 (0x10) | 曾尝试读页 |
| `flags` bit5 (0x20) | 读回页全 FF |
| `flags` bit6 (0x40) | 读回页全 00 |
| `flags` bit7 (0x80) | STATUS_READY = NAND status bit6（I/O6 Ready） |
| `id[5]` | 最近一次 CMD_ID 读到的 5 字节 |
| `status` | NAND status 寄存器：**bit7 = WP（I/O8）**，bit6 = Ready，bit0 = Fail |
| `sample[8]` | 最近读页的前 8 字节样本 |

### CMD_PINSCAN（0x0D）——只读焊点电平扫描（台架诊断）

`pinscan.py` 调用它；固件依次把 GP0..GP14（即 15 条 NAND 总线）**驱动高→驱动低→设输入并关闭上下拉**，每一步等 50 µs 后经 `sio.gpio_in` 回读 pad 电平，返回 15 字节。**不产生任何 NAND 命令/地址周期**（与 CMD_LOOP 不同），U2 焊上或空着都安全；但它会翻转共享 NAND 网络，**相机接在同一 NAND 上时不要跑**。扫描结束调用 `nand_init()` 恢复总线方向和空闲电平。

| 字节位 | 含义 |
|---|---|
| bit0 | 驱动高时采样为 1（应恒为 1） |
| bit1 | 驱动低时采样为 1（正常应恒为 0；为 1 = 被外部强上拉压住/短路/固件内部上拉未关） |
| bit2 | 释放浮空时采样为 1（**关键位**：1 = 该网有外部上拉到 3V3，0 = 有下拉到 GND 或无外拉） |

v6 网表期望值（`GP0..GP14`）：

```
GP0  WP#    0x01   R22 10k 下拉         GP8  CE#   0x05   R17 10k 上拉
GP1  ALE    0x01   R21 10k 下拉         GP9  D4    0x01   无外部上下拉
GP2  RE#    0x05   R19 10k 上拉         GP10 WE#   0x05   R18 10k 上拉
GP3  D0     0x01   —                    GP11 D5    0x01   —
GP4  D1     0x01   —                    GP12 D6    0x01   —
GP5  D2     0x01   —                    GP13 RY/BY# 0x05（旧固件 0x07）R16 4.7k 上拉
GP6  CLE    0x01   R20 10k 下拉         GP14 D7    0x01   —
GP7  D3     0x01   —
```

2027-01-01 v6 板实测（U1 焊好、U2 未焊）：`01 01 05 01 01 01 01 01 05 01 05 01 01 07 01` —— 全部驱动位正确，浮空位与网表完全一致（CE#/WE#/RE#/RYBY 为 1，CLE/ALE/WP# 与 D0–D7 为 0）。**这只能证明 RP2040 能驱动这些 pad、外部上下拉存在且方向对；不能测电压、不能代替通断/阻值测量、也不能证明 NAND 时序。**

注意：`gpio_get()` 是 `sio.gpio_in` 回读 pad，不是读输出锁存；驱动低时若读到 1，多半是外部上拉（或固件内部上拉的 RY/BY#）压倒驱动器。

### v6 载板 LED 映射（同 v5）

| GPIO | 颜色 | 固件行为 |
|---|---|---|
| GP16 | 绿 | ID 校验 OK 常亮 |
| GP17 | 黄 | 命令执行中闪烁（约 80 ms） |
| GP18 | 红 | 错误闪烁约 2 s（`err_until_ms`） |
| — | 绿（D4） | 电源指示，硬件常亮（不经 GPIO） |

RP2040‑Zero 板载 WS2812 数据脚是 **GP16**（不是 GP25）：暗蓝待机 / 绿闪读取 / 红擦写 / 亮红错误。标准 Pico 的板载单色灯才是 GP25。

## 说明

- `block` 0–2047，`page` 0–63，`col` 0–2175；`col+len ≤ 2176`，`len ≤ 2176`。
- `col` 2048–2175 是 128 B OOB（spare）。`col` 2048（spare 第 0 字节）是坏块标记列：**读出 `0x00` 才是坏块**；合法非 FF 的 OOB 元数据（如 `0x5A`）不是坏块。
- `CMD_ERASE` 会擦整块（64 页）。坏块禁止擦除（手册 Application Note 13, p.60）；主机端 `erase` 会先查坏块表并拒绝，`restore` 会跳过坏块。
- `CMD_WP` 在 v6 是把 **GP0（WP_CTL）** 拉高/拉低（v5 是 GP14）；**不检测 JP1 是否真的插上**。没插跳线时 WP# 仍被下拉，芯片会拒绝写；固件的 `nand_wp_get()` 读的是 GP0 而非 NAND WP#，存在软件层假阳性 → 必须依赖写后 verify（主机 restore/erase 已自动做）。`wp` 参数主机只接受字面 `on` / `off`。
- `CMD_PROGRAM` 固件只检查 `len ≤ dlen` 且允许 `len == 0`；**主机端不发送空/短页**：`restore` 每页固定 `len = 2176`、`dlen = 2176`、`col = 0`，短读在擦当前块前就抛错。
- `CMD_READPAGE` 固件允许 `len == 0`（返回 0 字节）；主机 `readpage` 现拒绝 `LEN=0`（接受 1..2176，`col+len ≤ 2176`）；`LEN` 省略时默认整页 2176。
- 传输若一帧超过 4096 B（本协议不会，因为页原始 2176 B），固件会丢弃该请求（不回复），需重同步等下一个 `0xA5`。
- 固件没有帧 seq/generation；主机端用「请求前清 stale input + 按 `5A cmd` 搜帧 + 按命令校验响应 len」避免迟到响应/坏头错位，见下。

## 主机端校验（`06_上位机_pc_tool/nandtool.py`，不改线上字段）

- `SerialTransport.request()` 发包前 `reset_input_buffer()` 清 stale input；`_read()` 用**一个总 deadline**（默认 5 s，不是每读一次 5 s）；收响应时按 `0x5A` 同步字节查找，并丢弃 cmd 不匹配的迟到帧；响应 payload 长度必须符合命令期望：
  - 成功：`ID=5`、`INFO=8`、`DIAG=15`、`STATUS=1`、`LOOP=1`、`READPAGE=请求的 len`、`ERASE/PROGRAM/WP/RESET/LED=0`、`PING` 可变；
  - 非 OK：期望 0 字节；长度不符立即 `NandError`，不会把下一帧当当前响应。
- `NandTool.require_known_chip()`：`CMD_ID == 98 DA 90 15 76` 且 `CMD_INFO == (2176,64,2048)`；`erase()` / `restore()` 在写前调用，不符拒绝。
- `--blocks N` = 前 N 块（`0..N-1`，1..2048）；`dump` / `verify` / `restore` 同一范围；文件必须精确 `N×64×2176` B（尾部多余字节失败）。
- `restore` 先精确校验文件大小 → 已知芯片 → 坏块表 → 源/设备坏块表一致 → 逐块读满 64×2176 B 后才擦该块 → 写后自动 verify（好块）并默认 `wp off` → 任何校验失败/短读都不擦当前块。`--yes` 是写命令的必需确认（`--dry-run` 可只打印摘要）。
- `dump()` 每页检查响应长度、校验总字节与文件大小，返回总 sha256 + size + blocks + 每块 sha256。
- `FakeSerial`（按真实帧编码/解码，可注入垃圾前缀测重同步）与 `FakeNAND`（默认 2176/64/2048 几何、块 3 坏块、好块 `spare[0]=0x5A`）支撑 `nandtool.py selftest`；`pico_selftest.py` 仅用于真机固件 smoke（`loopback` 在 v6 已禁用）。
