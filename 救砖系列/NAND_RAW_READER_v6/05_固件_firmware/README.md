# NAND RAW READER v3 — 固件（RP2040 PIO-less timed-GPIO）v0.9

> **v6（合宙 LuatOS 载板）起默认 GPIO 映射已改**（见 `nand.h` 的 `NAND_D_PINS`）：
> `GP0=WP_CTL, GP1=ALE, GP2=RE_N, GP3=D0, GP4=D1, GP5=D2, GP6=CLE, GP7=D3, GP8=CE_N,
> GP9=D4, GP10=WE_N, GP11=D5, GP12=D6, GP13=RYBY_N, GP14=D7`。
> 本文档里 “GPIO0–GPIO14 连续映射” 是 v3/v5 旧板的映射，只适用于 `-DNAND_PINMAP_V5` 编译的旧板。
> v6 固件：`nand_reader_v6_pico.uf2` / `nand_reader_v6_zero.uf2`。

目标：装在 v3 板（U1 = Waveshare RP2040-Zero）上，通过 USB‑C 把 U2 那颗
KIOXIA **TC58NVG1S3HBAI6**（2Gb SLC NAND，BGA67，8-bit 异步并行，3.3 V）整片读写。

> ⚠️ 状态：**已用 Arm GNU 15.3 + pico-sdk 2.3.1 实编出两个 UF2（0 warning，-Wall -Wextra）；
> 宿主仿真 24/24 通过、PC 侧 selftest 通过；标准 Pico 真机 L1（烧写/USB‑CDC/WP/RESET/LED）已验。
> 尚未接真 NAND 跑 L3 读写**。首次上板请按“上电自检”顺序：先只读 ID → 双 dump → 再考虑写。

## v5 板（裸 RP2040）LED / 诊断

v5 硬件 = 裸 RP2040（C2040）+ 3 颗外部 LED，GPIO 映射与 Pico 版相同（GP0–GP14 → NAND）：

| GPIO | 颜色 | 行为 |
|---|---|---|
| GP16 | 绿 | ID 校验 OK 常亮 |
| GP17 | 黄 | 命令执行中闪烁（~80 ms） |
| GP18 | 红 | 错误闪烁 ~2 s |
| D4 | 绿 | 电源灯，硬件常亮 |

`CMD_DIAG (0x0C)` 回 15 B 健康自检（flags/id[5]/status/sample[8]），位义见 `../pc_tool/protocol.md`。
`CMD_PINSCAN (0x0D)` 只读扫描 GP0..GP14（15 条 NAND 总线）的驱动高/驱动低/释放浮空电平，用于 U2 未焊时的 pad 与外部上下拉检查；**不产生 NAND 命令周期**，详见 `../pc_tool/protocol.md`。PC 端 `../pc_tool/pinscan.py --port ...`。
`CMD_LED (0x0B)` 在 v5 上 r→GP18、g→GP16、b→GP17；手动点灯约 2 s 空闲后自动交还状态机。
编译 v5 用 `PICO_BOARD=pico`（裸 RP2040 与 Pico 同 GPIO/无板载 WS2812 时走外部 LED 路径）。

## 引脚映射（= v3 原理图，已核对网表）

| 信号 | RP2040 GPIO | 说明 |
|---|---|---|
| I/O0–I/O7 | GPIO0–GPIO7 | 8 位双向数据总线（GPIO0=I/O0 … GPIO7=I/O7） |
| CLE | GPIO8 | 命令锁存 |
| ALE | GPIO9 | 地址锁存 |
| CE# | GPIO10 | 片选（低有效） |
| WE# | GPIO11 | 写使能（低有效） |
| RE# | GPIO12 | 读使能（低有效） |
| RY/BY# | GPIO13 | 就绪/忙（低=忙，内部上拉） |
| WP# 控制 | GPIO14 | 经 R15 33Ω → WP_SW → JP1 → NAND_WP_N；**JP1 不插=WP# 由 R22 10k 拉低=写保护** |

## 文件

| 文件 | 作用 |
|---|---|
| `nand.h` / `nand.c` | 时序驱动：reset / read ID / status / read page / erase block / program page / WP 控制 |
| `main.c` | USB‑CDC 二进制命令桥（见 `../pc_tool/protocol.md`） |
| `CMakeLists.txt`, `pico_sdk_import.cmake` | Pico SDK 构建 |

## 编译（已实测：pico-sdk + Arm GNU Toolchain 15.3 → build/nand_reader.uf2）

**本机已实际编出两个（都含 LED 状态灯）**：
- `firmware/nand_reader_v0.9_zero.uf2` → 最终 v3 板的 **RP2040-Zero**（`PICO_BOARD=waveshare_rp2040_zero`，WS2812@GP16）
- `firmware/nand_reader_v0.9_pico.uf2` → 手上的**标准 Raspberry Pi Pico** 测试用（`PICO_BOARD=pico`，板载单色 LED@GP25）
用 Arm GNU Toolchain 15.3.Rel2 + pico-sdk，两版编译均 **0 warning**；`led_set()` 按板级自动分派：
`#if PICO_COLORED_STATUS_LED_AVAILABLE` → WS2812 彩色；`#elif PICO_STATUS_LED_AVAILABLE` → GP25 单色亮/灭。
（注：brew 的 `arm-none-eabi-gcc` 不带 newlib，链接会报 `-lc/-lg` 找不到，别用那个；用 Arm 官方/xpack 完整版。）


```bash
# 一次性：准备工具链
brew install arm-none-eabi-gcc cmake
git clone --recurse-submodules https://github.com/raspberrypi/pico-sdk ~/pico-sdk
export PICO_SDK_PATH=~/pico-sdk

cd firmware
cmake -B build -DPICO_BOARD=waveshare_rp2040_zero   # SDK 自带该板级定义：2MB flash + WS2812@GP16
cmake --build build -j
# 产物：build/nand_reader.uf2   (还有 .elf/.bin/.map)
```

> `PICO_BOARD=pico` 只是给 SDK 一个默认板级配置（flash 大小、时钟等）；我们不用 Pico 的板载 LED/接口。
> RP2040-Zero 的 QSPI flash 走 RP2040 专用 QSPI 引脚，与我们的 GPIO0–14 不冲突。
> 也可以 `arduino-pico` 或直接拿 SDL 的 Pico SDK 走别的构建，只要把 `nand.c` 的 GPIO API 调用对上即可。

### 烧录（USB‑C，同一个口）

1. RP2040‑Zero 上按住 **BOOT** 键，插 USB‑C → 电脑出现 `RPI-RP2` U 盘（或类似）。
2. 把 `build/nand_reader.uf2` 拖进去 → 自动重启，固件生效（一次性）。
3. 之后正常插 USB‑C，主机会出现一个 USB 串口（CDC）；用 `pc_tool/nandtool.py` 通讯。

### 上电自检顺序（第一次务必这样）

```bash
python3 ../pc_tool/nandtool.py --port /dev/tty.usbmodem* id
# 期望：98 DA 90 15 76     ← 不对就别继续，检查方向/焊接/接触
python3 ../pc_tool/nandtool.py dump dump1.bin --double     # 读两遍，逐页比对，输出 sha256
python3 ../pc_tool/nandtool.py verify dump1.bin            # 再读一遍对文件
# 确认 285,212,672 B（2048×64×2176）后，才考虑 write（见 pc_tool/README.md）
```

## 时序与实现要点

- 异步 NAND mode‑0：CLE/ALE 建立 → WE# 低脉冲锁存 → WE# 高保持；读由 RE# 低→数据有效→RE# 高。
- 时序参数保守：T_CLS 30ns / T_WP 60ns / T_WH 40ns / T_REA 50ns / T_RC 120ns（datasheet 读周期 25ns 级，留足余量）。
  代价是慢一些（单页 2176 B 约 0.5–1 ms），但整片 dump 的瓶颈是 USB 全速，不是时序。
- 命令集：
  - Read ID：`90h` + 地址 `00h` → 读 5 字节
  - Read：`00h` + 2 列 + 3 行 → `30h` → 等 RY/BY# 高 → 读数据
  - Erase：`60h` + 3 行 → `D0h` → 等 ready → 查状态
  - Program：`80h` + 2 列 + 3 行 + 数据 → `10h` → 等 ready → 查状态
  - Status：`70h` → 1 字节（bit0=Fail，bit6=Ready）
- 地址：`row = block*64 + page`，列（col）0–2047 主区、2048–2175 OOB（128 B）。
- 坏块：`pc_tool` 的 restore 会跳过 bad block（判定：块内 page0 的 spare 首字节 ≠ 0xFF，**以真机/手册为准**）。

## 写保护（两层）

1. **硬件**：JP1 (WP_EN) 不插 → NAND WP# 被 R22 下拉到低 → 芯片本身拒绝 erase/program。
   固件的 `wp on` 只是把 GPIO14 拉高；**没插跳线它到不了 WP#**。
2. **固件/工具**：`CMD_ERASE` / `CMD_PROGRAM` 检查 WP  GPIO 是否被置高（未置高返回 `PROTECTED`）。
   `pc_tool` 的 erase/restore 前必须先 `wp on` 且物理插上 JP1。

> 写之前务必：① 有完整 dump 且已验证；② 插上 WP_EN；③ 写入过程不断电；④ 用 `verify` 回读；⑤ bad block 别动。

## 已知限制 / 待真机验证

- **未上机**：时序裕量、RY/BY# 判忙、部分 Open‑Drain 行为需实测微调（`nand.c` 顶部宏即可改）。
- RP2040‑Zero 的 GPIO 是 3.3 V；NAND 也是 3.3 V，直连 OK（已通过 33Ω 串阻）。
- 没有 PIO/FPGA 级并行；单页 2176 B 的读是逐字节 GPIO，速度由 USB 全速决定（272 MiB 约几分钟）。
- 未实现 ECC 计算（BCH8/页）。原样读/写（含 OOB）不需要算 ECC；**改明文前**需按 512 B 段重算 BCH8 并写回 OOB 对应位置（下一步软件工作）。
- 固件是命令响应式；没有自动烧录/校验脚本，逻辑在 PC 工具里。

## 宿主端全链路测试（没板子也能跑）

`host_test/` 把**真正的 `nand.c` + `main.c`** 用宿主编译器编起来（`-Dmain=fw_main`），把 GPIO 换成软件 NAND 模拟器
（响应 0x90 / 00 / 30 / 70 / 60 / D0 / 80 / 10 / FF、按地址读页、WP 门控），再用假串口喂协议帧：

```bash
cd firmware && bash host_test/run.sh
# HOST FIRMWARE TEST: ALL 20 CHECKS PASSED
```

覆盖：ID、INFO、读页、读 OOB、STATUS、无 WP 时 ERASE→PROTECTED、WP 开后 ERASE、擦后读全 FF、
无 WP 时 PROGRAM→PROTECTED、PROGRAM 后读回、RESET、未知命令/超长 len/坏 page→BADPARAM、PING。
（这是逻辑与协议级验证；**不能代替真机时序/电气验证**。）

## 先用你手上的 Pico 测（重要）

见 `PICO_TEST.md`：A 档（只接 Pico，不接 NAND）验证烧录+USB‑CDC 协议；B 档给出 **Pico 排针 → GPIO → 信号 → NAND 球位** 的完整接线表与上电验证顺序。

## 本地验证的 4 级（详见 PICO_TEST.md）

- L0 宿主模拟器 `bash host_test/run.sh` → 20/20 PASS（已做）
- L1 只接 Pico：烧 `.uf2` → `python3 pc_tool/pico_selftest.py`（PING/INFO/错误路径/WP/RESET）
- L2 Pico + 7 根杜邦线回环 GP0→GP8 … GP6→GP14 → `pico_selftest.py --loopback`（验证 GPIO 输入输出）
- L3 Pico + 真 NAND（BGA67 转接）→ `id` = `98 DA 90 15 76` → `readpage` → `dump --double`

新增命令 `CMD_LOOP (0x0A)`：台架 GPIO 回环（GP0–6 驱动 / GP8–14 读回，返回 2-bit 结果，0x03=OK；跑完自动恢复 NAND 引脚）。

## 板载 RGB LED 状态指示（RP2040-Zero 的 WS2812，GP16）

RP2040-Zero 模块自带一颗 **WS2812 RGB LED，数据接 RP2040 的 GP16**（没引到排针，但固件直接驱动；无需改母板）。
固件链接 pico-sdk 的 `pico_status_led`，状态含义：

| 状态 | 颜色 | 触发 |
|---|---|---|
| 待机 | 暗蓝 `0x000020`（Pico 单色: 灭） | 上电后；无命令 >300ms 自动回蓝 |
| 读取 | 绿 `0x006000` / `0x009000` 交替 | `CMD_READPAGE`（按 block 奇偶换亮度 → dump 时闪动） |
| 写/擦 | 红 `0x700000` | `CMD_ERASE` / `CMD_PROGRAM` |
| 错误 | 亮红 `0xB00000` | 命令出错 / ID 不是 `98 DA 90 15 76` / 未知命令 |
| ID 正确 | 绿 `0x006000` | `id` 返回 5 字节正确 |

- 还加了 `CMD_LED (0x0B)`：`led r g b` 手动设色（供测试/脚本用），`pico_selftest.py --led` 会红→绿→蓝各 3 秒让你肉眼确认。
- 例：`python3 nandtool.py --port /dev/cu.usbmodem* led 255 0 0` → 红灯；`led 0 0 32` → 待机蓝。
- 亮度过高可改 `main.c` 里的 `LED_*` 常量（0x00RRGGBB）。
