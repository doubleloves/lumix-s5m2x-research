# 先用手上的 Pico 测固件（不用等 v3 板）

> **v6 起默认映射已改**（`GP0=WP_CTL, GP1=ALE, GP2=RE_N, GP3=D0 … GP14=D7`，见 `nand.h`）。
> 下面的 GP0–GP14 连续映射是 v3/v5 旧板（`-DNAND_PINMAP_V5`），v6 板请勿照此接线。

你手上有 Raspberry Pi Pico（RP2040）就可以先验证固件。Pico 和 v3 板上的 RP2040‑Zero 是**同一颗 RP2040**，
固件按 `-DPICO_BOARD=pico` 编译，引脚映射用到的 GPIO0–GP14 在 Pico 40‑pin 排针上都有。

> ⚠️ 接 NAND 前先看：BGA67（0.8 mm pitch）**不能直接插杜邦线**，需要先有转接板/植球焊到转接板/测试座。
> 如果目前只有 Pico、没有能接出 NAND 球的转接板——先做下面 **A 档**（不接 NAND）也能验证烧录和 USB 协议。

## 本地 Pico 能验证到什么程度（4 级）

| 级别 | 需要什么 | 怎么跑 | 能证明 | 不能证明 |
|---|---|---|---|---|
| L0 | 不用板子 | `cd firmware && bash host_test/run.sh` | 驱动+协议逻辑 20 项（本机已 PASS） | 真实时序/电气 |
| **L1** | **只接 Pico，不接 NAND** | 烧 `nand_reader_v0.9_pico.uf2` → `python3 ../pc_tool/pico_selftest.py` | 烧录成功、USB‑CDC 枚举、协议帧、错误路径、WP/RESET | GPIO 电气、NAND |
| **L2** | Pico + **7 根杜邦线回环** | 接 GP0→GP8, GP1→GP9, …, GP6→GP14（**不接 NAND**）→ `pico_selftest.py --loopback` | GPIO 能正确驱动/读回（引脚与连线通） | NAND 协议/时序 |
| **L3** | Pico + 真 NAND（BGA67 转接板） | `id`→`readpage`→`dump --double` | 真实 NAND 通信（读 ID=98 DA 90 15 76） | — |

> **结论**：没有 NAND 芯片时，本地 Pico 最多验证到 L2。**NAND 时序/电气正确性必须等 L3**（或逻辑分析仪看波形）。
> L1+L2 全过，说明“板子/固件/USB 协议/GPIO 都正常”，剩下风险主要是 NAND 时序，需要真芯片定音。

### L1 一键自检（推荐先跑）

```bash
cd <workdir>/pcb/NAND_RAW_READER_v6/06_上位机_pc_tool
python3 pico_selftest.py                # 自动找 /dev/cu.usbmodem*
python3 pico_selftest.py --port /dev/cu.usbmodemXXXX
```
会依次验证：`PING -> NAND_RAW_READER v0.9`、`INFO -> 2176/64/2048`、`STATUS` 1 字节、
未知命令/超长 len/坏 page → `BADPARAM`、`WP on/off`、`RESET`、reset 后再 `PING`。
（需要 pyserial：`python3 -m pip install pyserial`，本机已装。）

### L2 GPIO 回环自检（先断电接线，不接 NAND）

断电，用 **7 根杜邦线**把 Pico 排针短接：**GP0→GP8、GP1→GP9、GP2→GP10、GP3→GP11、GP4→GP12、GP5→GP13、GP6→GP14**
（对应 Pico 引脚号 1→11、2→12、4→14、5→15、6→16、7→17、9→19），然后上电：

```bash
python3 pico_selftest.py --loopback
# 期望最后几行：
# PASS GPIO loopback (GP0->GP8 ... GP6->GP14)
# PICO SELFTEST: PASS (0 failure)
```
该命令只是临时把 GP0–6 当输出、GP8–14 当输入读两轮 pattern（0x2B / 0x54），跑完自动恢复 NAND 的引脚方向/电平。
**测试完一定要把这 7 根回环线拆掉再接 NAND。**

---

## A 档：只接 Pico（不接 NAND）— 验证「烧录 + USB CDC + 协议」

1. 按住 Pico 的 **BOOTSEL** 键插 USB → 出现 `RPI-RP2` 盘。
2. 拖 `firmware/build/nand_reader.uf2` 进去 → 自动重启。
3. 重新插 USB，macOS 会出现 `/dev/cu.usbmodem...` / `/dev/tty.usbmodem...`。
4. 电脑上：

```bash
python3 ../pc_tool/nandtool.py --port /dev/cu.usbmodem* ping
# 期望：NAND_RAW_READER v0.9
python3 ../pc_tool/nandtool.py --port /dev/cu.usbmodem* info
# 期望：page_raw=2176 pages_per_block=64 blocks=2048   （固件常量，不碰 NAND）
```

通过 = 固件跑起来了、USB‑CDC 协议帧通了。此时 `id` 读到的是浮空总线（不是真 NAND），无意义；
**不要**在没有 NAND 的情况下把 `id` 的返回值当结果。

---

## B 档：把 NAND 接到 Pico（真读）

### 接线表（Pico 40‑pin 排针 → NAND 球位，与 v3 原理图完全一致）

| Pico 引脚号 | Pico GPIO | 信号 | NAND 球位（TC58NVG1S3HBAI6） | 备注 |
|---|---|---|---|---|
| 1  | GP0  | I/O0 | **G3** | 建议串 33Ω |
| 2  | GP1  | I/O1 | **H3** | 建议串 33Ω |
| 4  | GP2  | I/O2 | **J3** | 建议串 33Ω |
| 5  | GP3  | I/O3 | **J4** | 建议串 33Ω |
| 6  | GP4  | I/O4 | **J5** | 建议串 33Ω |
| 7  | GP5  | I/O5 | **H6** | 建议串 33Ω |
| 9  | GP6  | I/O6 | **J6** | 建议串 33Ω |
| 10 | GP7  | I/O7 | **H7** | 建议串 33Ω |
| 11 | GP8  | CLE  | **C4** | 10k 下拉到 GND |
| 12 | GP9  | ALE  | **B3** | 10k 下拉到 GND |
| 14 | GP10 | CE#  | **B5** | 10k 上拉到 3V3 |
| 15 | GP11 | WE#  | **B6** | 10k 上拉到 3V3 |
| 16 | GP12 | RE#  | **C3** | 10k 上拉到 3V3 |
| 17 | GP13 | RY/BY# | **B7** | 10k 上拉到 3V3（固件也开了内部上拉） |
| 19 | GP14 | WP_CTL → WP# | **B2** | 串 33Ω 后接 WP#；WP# 另外 10k 下拉 GND（默认写保护） |
| 36 | 3V3  | VCC  | **G7、H5** | Pico 的 3V3(OUT) 供 NAND；max 30 mA，够 |
| 3/8/13/18/23/28/33/38 | GND | VSS | **B4、J2、J7** | 共地（至少接一个 GND 引脚） |

补充：
- 上表“上拉/下拉”与 v3 板的 R16–R22 一致：RYBY/CE/WE/RE 上拉 3V3；CLE/ALE/WP 下拉 GND。
- v3 板上每条线还有 R1–R15 的 33Ω 串阻；杜邦线直连通常也能读，但**建议串 33Ω**（尤其数据线）以抑制振铃。
- **默认写保护**：WP# 经 10k 下拉到 GND。要做写测试，把 GPIO14 经 33Ω 接到 WP# 并把那个 10k 去掉（或按 v3 用跳线）。
- 没有转接板时不要硬焊芯片：BGA67 球在封装底部，直接飞线极难。

### 上电 → 逐步验证（先只读！）

```bash
python3 ../pc_tool/nandtool.py --port /dev/cu.usbmodem* ping    # NAND_RAW_READER v0.9
python3 ../pc_tool/nandtool.py --port /dev/cu.usbmodem* info    # 2176 / 64 / 2048
python3 ../pc_tool/nandtool.py --port /dev/cu.usbmodem* id      # 期望 98 DA 90 15 76  ← 不对就别往下走
python3 ../pc_tool/nandtool.py --port /dev/cu.usbmodem* readpage 0 0 2048 128 > oob.bin
python3 ../pc_tool/nandtool.py --port /dev/cu.usbmodem* dump dump1.bin --double   # 全片，几分钟
python3 ../pc_tool/nandtool.py --port /dev/cu.usbmodem* verify dump1.bin
```

- `id` 必须是 `98 DA 90 15 76`（5 字节）。若全是 `FF`：总线没接上/没供电/CE# 没拉低；
  若是乱值：查引脚顺序（GP0→I/O0…GP7→I/O7）与 RY/BY# 上拉。
- `dump1.bin` 大小应为 **285,212,672** 字节（2048 块 × 64 页 × 2176）。
- 第一次不需要写；`verify` 一致 → 说明读链路稳定。

---

## 附：Pico 40‑pin 相关的 GPIO 位置速查

- GP0–GP15：pin 1,2,4,5,6,7,9,10,11,12,14,15,16,17,19,20
- GND：pin 3,8,13,18,23,28,33,38
- 3V3(OUT)：pin 36；VSYS pin 39；VBUS pin 40
- 运行条件：USB 5V 供电即可；NAND 3.3V 由 pin 36 提供。

## LED 视觉测试（RP2040-Zero 自带 WS2812，GP16）

`pico_selftest.py --led` 会依次把板载 RGB LED 设为 **红 3s → 绿 3s → 蓝 3s**，最后回待机暗蓝。
肉眼看到颜色变化 → LED 驱动 OK。也可 `python3 nandtool.py --port ... led 255 0 0`（红）/ `led 0 255 0`（绿）/ `led 0 0 32`（待机蓝）。
固件状态灯：暗蓝=待机，绿闪=读取，红=擦写，亮红=错误，ID 正确=绿。

---

## 真机实测记录（2026-12-25 14:10）

- Pico 以 BOOTSEL 接入 → `/Volumes/RPI-RP2`；烧入 `nand_reader_v0.9_pico.uf2`（82,432 B，sha256 `dd1bcd5f…`）→ 重启。
- 枚举为 `/dev/cu.usbmodem1101`（`ioreg` 见 `Pico` 设备）。
- `python3 pico_selftest.py --port /dev/cu.usbmodem1101` → **PICO SELFTEST: PASS (0 failure)**
  - PING / INFO / STATUS / unknown cmd / len>2176 / page=64 / WP on·off / RESET / PING-after-RESET 全 PASS
- 首版用了 zero（WS2812）uf2 烧到标准 Pico → LED 不亮（标准 Pico 无 WS2812，灯在 GP25）。
- 改 `led_set()` 支持双板级后重编：`nand_reader_v0.9_pico.uf2`（Pico/GP25）烧入 → `pico_selftest.py --led` 亮/灭闪烁 3 次；`PASS LED colour commands accepted`；**用户已确认看到灯亮（14:14）**。
- `nandtool.py id`（未接 NAND，浮空总线）→ `00 00 00 00 00`（无意义，预期）；随后 `led 0 0 32` 回待机蓝。
- 待做：L2 loopback（需 7 根杜邦线）、L3 真 NAND。
