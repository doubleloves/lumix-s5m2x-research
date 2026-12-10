# 11f — S5M2X（x27）模拟器：启动 / 补丁 / 观测链路与可复现基线

> 日期：2026-12-08
> 对象：LUMIX DC-S5M2X V2.7（MC8223X）的 QEMU 模拟器，`s5m2` 机器模型
> 手段：只读脚本 + 模拟器启动 + QMP + gdbstub 断点计数 + 原始 LZ4 载荷注入
> 边界：**只在模拟器上操作；没有碰真机，没有改/写任何固件包，没有上传**
> 口径：◆ 实测 / ◇ 推断 / ○ 未验证
> 产物：`analysis\AI识别全景\drafts\11f\`（一键脚本、串口/QEMU 日志、QMP 结果、首屏截图）
> 脱敏：本文与全部产物不含口令、公网 IP、SSH 账号名、密钥；路径统一写成 `/home/<user>/…`

---

## ① 一页结论

| # | 问题 | 结论 | 证据 |
|---|---|---|---|
| 1 | x27 能否启动到首屏？ | **能。4/4 次完整基线 PASS**（另有 3 次 live 起机）。首屏 = “Please set the time zone”页，不是实时取景 | `embase1-uart.log`、`embase1.ppm`（与 172 的 `x6.ppm` **逐字节相同**） |
| 2 | 需要的组件 | RTOS + kernel + DTB(cam) + rfs1 + rfs2 + `compress_pr` 容器 + 整份 S5M2X NAND，共 7 件 | §②.2 表 |
| 3 | QEMU 10.0.13 兼容吗？ | **不兼容（落地层面）**：系统 10.0.13 **没有 `s5m2` 机器**，报 `unsupported machine type: "s5m2"`。基线必须用仓库自建的 **9.2.4**；要用 10.0.13 得先把机器模型移植过去 | 两条 `-M` 实测见 §②.3 |
| 4 | 启动到首屏耗时 | **39.4 s** 到 `PSM:… bootup done`（4 次：38.94 / 39.42 / 39.43 / 39.44 s）；`run-x27.sh` 默认再等 100 s 才截图，总墙钟约 110 s | `emlz4-baseline.json` / `emfinal2-baseline.json` `timing.bootup_s` |
| 5 | 补丁能否注入 | **能，两条路都实测 PASS**：`--rtos-payload`（容器，QEMU 走 foreign-header 分支）与 `--rtos-lz4`（原始 LZ4 块 + `S5M2_RTOS_UNPACKED=0x227C200`） | §④；`foreign compress_pr container` / `custom RTOS block SHA-256` 日志 |
| 6 | 能否观测 `0x391E30`/`0x395020`/`0x388100` | **能下断点、能读寄存器/内存、能单步**，但**它们自然路径上不执行**：首屏与待机取景页 2 s 内均 **0 hit**；直接调用 `0x388100` 可拿到 `w0`/`status+0x9C`（0/1、0/2），`0x374450` 可拿到 0/2；唯一自然能跑的是控制地址 idle（39.5–41.6/s）和首屏的 `0x33F920`（4.7/s） | `bp_counts.json`、`aperture-emdc1.log` |
| 7 | AF/AI 任务真的跑吗？ | **不跑，只到 UI**。`IAFPTSK` 入口 0；AI 发布 `0x6FFC50` 0；主体估计/格点/PD 门全 0。根因是无镜头握手 + 无 sensor/ISP 帧，不是补丁或调度器 | §⑤.4；227 / 283 / 215 |
| 8 | 若 AF 不跑，怎么验证补丁？ | **函数级验证**：直接调用 harness / cave stub / QEMU TCB 插件三选一，判据是“目标函数命中次数 + 返回码 + 输出内存变化”。端到端半按对焦在当前模型**不可验证** | §⑥ |

**一句话**：x27 的“启动→首屏→截图→QMP 读状态”已经完全可复现；补丁注入链路可行；但 AF/AI 业务链在这台模拟器上**没有自然入口**，后续 AF 补丁只能做函数级/桩级验证，不能宣称“模拟器里对焦跑通了”。

---

## ② x27 启动链路

### ②.1 `run-x27.sh` 的参数与默认行为

脚本：`~/emus5m2x/x27/run-x27.sh`（1,133 B）。关键默认值：

| 变量 | 默认 | 含义 |
|---|---|---|
| `TAG` | `x27` | 日志/截图/临时 socket 的名字 |
| `WAIT` | `100` | QMP 连上后**再等 100 s**（不是启动超时） |
| `NAND` | `~/emus5m2x/nand/s5m2x-pristine.raw` | 整份 S5M2X NAND，276,824,064 B |
| `APP` | `~/emus5m2x/06_compress_pr.v27x.bin` | 主程序容器，16,777,216 B；头 `{unpacked=36,160,000, block=14,783,531}` |
| `X27_DIR` | `~/emus5m2x/x27` | 六组件目录 |

实际执行（◆ 从 QEMU 命令行抓取）：

```bash
cd ~/emus5m2x
S5M2_RTOS_ANY=1 exec python3 drive.py "$TAG" --wait "$WAIT" --screen -- \
  --nand-raw  "$NAND" \
  --rtos      "$X27_DIR/rtos_x27.bin" \
  --rtos-payload "$APP" \
  --kernel    "$X27_DIR/kernel_x27.img" \
  --dtb       "$X27_DIR/dtb_x27_cam.dtb" \
  --rootfs1   "$X27_DIR/rfs1_x27.image" \
  --rootfs2   "$X27_DIR/rfs2_x27.image" \
  --camera-ui
```

`drive.py` 最后拼出的 QEMU 关键参数（◆）：

```
-M s5m2 -m 4041M -smp 4 -display none
-kernel kernel_x27.img -dtb dtb_x27_cam.dtb
-append root=/dev/mtdblock0 slram=... rootwait nr_cpu=1 nokaslr loglevel=7
        console=ttyUSI0,115200n8 mem=160M rootdelay=30
-device loader,file=rfs1_x27.image,addr=0x4012a0000
-device loader,file=rfs2_x27.image,addr=0x4016a0000
-no-reboot -monitor none -qmp unix:/tmp/qmp-<tag>.sock,server=on,wait=off
```

注意：
- `S5M2_RTOS_ANY=1` 在 2026-12-02 的 build 上是必须的（用来绕 V3.7 LZ4 SHA 闸门）；**当前 2026-12-06 后的 build 已改成“foreign container header”分支，源码里不再有 `S5M2_RTOS_ANY` 检查**（◆ grep 0 命中）。保留它无害，但不再是必要条件（§④.1）。
- 默认 `--camera-ui` 会额外加 `-drive if=sd,index=0,file=work/sd/slot1.raw`；这个 SD 槽在 `--full/--camera-ui` 下**不产生 `/dev/mmcblk*`**（AGENTS 事实 9），对首屏无影响。
- 首屏是 **“Please set the time zone”**（960×640，26 色），不是实时取景。实时取景（P 模式、BODY）需要再走两步键（见 §⑤.4）。

### ②.2 七件组件（◆ 远端实际文件）

| 组件 | 文件 | 大小 | SHA-256 前 16 位 |
|---|---|---|---|
| RTOS | `x27/rtos_x27.bin` | 1,726,976 | `d5560d15…` |
| kernel | `x27/kernel_x27.img` | 13,834,248 | `671b7dcf…` |
| DTB（相机模式） | `x27/dtb_x27_cam.dtb` | 26,024 | `8e3542c1…` |
| rootfs1 | `x27/rfs1_x27.image` | 3,494,565 | `7b95d51d…` |
| rootfs2 | `x27/rfs2_x27.image` | 19,226,570 | `6c020ca0…` |
| 主程序容器 | `06_compress_pr.v27x.bin` | 16,777,216 | 内部 image `75a4946f…` |
| NAND | `nand/s5m2x-pristine.raw` | 276,824,064 | 整份 S5M2X |

> 主程序 image 的 SHA-256 `75a4946f2b762f0b…` 与本地 `work/emus5m2x/app_x.bin` **完全一致**（◆ 本地算 + 远端 `mkapp.py unpack` 算，两次相同）。这意味着本地的 `app_x.bin` / `patch_*.json` 可以直接复用。

### ②.3 QEMU 版本：9.2.4 可用，10.0.13 不可直接用

| 项 | 实测 |
|---|---|
| 仓库自建 QEMU | `~/s5m2-emulator/work/qemu-s5m2/build/qemu-system-aarch64`，104,192,968 B，`QEMU emulator version 9.2.4` |
| `-M help` | 含 `s5m2  Panasonic DC-S5M2 (Socionext Milbeaut M20V / sc2006)`，另有 `uboot-s5m2` |
| 系统 QEMU | `/usr/bin/qemu-system-aarch64`，`QEMU emulator version 10.0.13 (Debian 1:10.0.13+ds-0+deb13u1)` |
| 系统 QEMU 跑 `-M s5m2` | ❌ `qemu-system-aarch64: unsupported machine type: "s5m2"` |

⇒ **10.0.13 是“宿主系统自带的通用 QEMU”，不含 Milbeaut 机器模型**。`run.sh` 支持 `QEMU=<path>` 覆盖；如果一定要上 10.0.13，需要把 `hw/arm/s5m2.c` + `s5m2-jpeg.c` 移植到 QEMU 10 的 API（内存区、GICv3、chardev、QOM 都有改动），属于数人日级工作，不是换一个二进制的事。本轮基线固定用 9.2.4，避免版本变量。

### ②.4 启动时间线（◆ 串口时间戳）

```
0.0 s      QEMU 启动
0.42 s     Linux 开始解压/引导
33.8 s     icc driver version 1.3.0 (major 123)
38.0 s     PSM 创建 socket / BT bootup successful
39.4 s     PSM:… bootup done          ← PASS 判据
~41 s      LCD 稳定在 960×640 首屏
100 s      drive.py 默认截图点（WAIT=100）
```

RTOS 侧的 `S5M2_RTOS_DELAY_MS=4000`：CPU1–3 在虚拟时间 4 s 后从 `0x4_0F926000` 进入 RTOS；这与 Linux 的 33.8 s 无关（两个时间轴不同）。

---

## ③ 基线复现（PASS = 到首屏）

### ③.1 命令

```bash
# 远端，仓库根
cd ~/emus5m2x
TAG=embase1 WAIT=100 ./x27/run-x27.sh
grep "bootup done" ~/emus5m2x/logs/embase1-uart.log
ls -l ~/emus5m2x/shots/embase1.ppm
```

或用本轮的一键脚本（§⑦）：

```bash
python3 ~/emus5m2x/x27_baseline.py embase1 --settle 3
```

### ③.2 PASS 判据（全部满足才算 PASS）

| # | 判据 | 实测值 | 区分能力 |
|---|---|---|---|
| 1 | UART 含 `Machine model: Socionext pvc04v MC8223X` | ✅ | 区分“起了 Linux 但 DT 不对” |
| 2 | UART 含 `PSM:… bootup done` | ✅ 39.44 s | 区分“Linux 到了但 PSM/AF 栈没起来” |
| 3 | `screendump` 为 960×640 且唯一颜色 > 1 | ✅ 960×640，26 色 | 区分“黑屏/尺寸不对” |
| 4 | RTOS 数据区非 0（`PA 0x4178B1058` 的 8 B ≠ 0） | ✅ `0x0100003601000035` | 区分“RTOS 完全没跑” |
| 5 | 首屏与既有基线逐字节相同 | ✅ 与 `x6.ppm` **0 字节差** | 区分“首屏内容漂移” |

> 判据 4 的地址是历史口径（172 的 V3.7 boot-info 全局）。x27 在这个地址读到的是 `0x01000036_01000035`，**不是** V3.7 的 `0x0D152200`，说明 x27 的 `.data` 布局/该槽语义与 V3.7 不同。因此本基线只把它当“RTOS 数据区非 0”的弱判据；**强判据是 1+2+3+5**。这是本轮新增的一个小勘误（◇：该 qword 更像 T-Kernel 对象 ID，不是 boot-info 指针；未继续追）。

### ③.3 基线结果

| 项 | 结果 |
|---|---|
| 串口日志 | `embase1-uart.log`，12,871 B，236 行；末尾 `PSM:1785321939 bootup done` |
| QEMU 日志 | `embase1-qemu.log`，15,868 B；含 `foreign compress_pr container: unpacked 36160000, block 14783531`、`staged RTOS LZ4 payload`、`loaded rtos_x27.bin (1726976 bytes)` |
| QMP | `{"status":"running","running":true}`，4 CPU |
| 首屏 | 960×640，26 色，PPM 1,843,215 B；与 172 的 `x6.ppm` **SHA-256 完全相同**（`4e4fef11…`） |
| 耗时 | 39.44 s 到 bootup；`run-x27.sh` 默认再等 100 s 才截图（总墙钟 ≈ 110 s）；`x27_baseline.py` 在 bootup 后 3 s 截屏（总墙钟 ≈ 42 s）。最终脚本自检 `emfinal2`：PASS，38.94 s，26 色，OSD 回读 (572,4097) |

![x27 首屏（960×640，26 色）](<analysis/AI识别全景/drafts/11f/embase1.png>)

### ③.4 QMP 状态（+3 s 采样，◆）

| CPU | PC | 解释 |
|---|---|---|
| CPU0 | `0xffffff8008117090` | Linux idle（EL1h） |
| CPU1 | `0x11daf0cb8` | RTOS 业务/驱动代码 |
| CPU2 | `0x10f959c0c` | RTOS 中断/驱动 |
| CPU3 | `0x11d5e6598` | RTOS per-CPU idle 循环 |

这正是 215 描述的“三核在跑，但大部分时间在 idle/ISR”的形态；**不是卡死**。

---

## ④ 补丁加载：x27 支持哪条路，怎么把改过的 `compress_pr` 送进去

### ④.1 `--rtos-payload`：容器路径（推荐，当前 build 已支持 foreign header）

QEMU 源码 `s5m2_stage_rtos_payload()`（◆ 远端 `s5m2.c` 7008–7121 行）：

```
读文件头 8 B：u32 unpacked, u32 packed
if 0x100000 <= unpacked <= 0x4000000 and 0x100000 <= packed <= 0x1000000:
    header_trusted = true
    offset = 0x800
    描述符 PA 0x400080100 = {unpacked, packed, 0}
    把 packed 字节从 offset 0x800 拷到 PA 0x42D0E0000
    （RTOS 启动时解到 PA 0x41CA36000）
else if 头等于 V3.7/V3.6 已知值：走原 stock 路径
```

x27 的容器头正好是 `{36160000, 14783531}`，落在 foreign 分支。实测 QEMU 日志：

```
s5m2: foreign compress_pr container: unpacked 36160000, block 14783531
s5m2: staged RTOS LZ4 payload from /home/<user>/emus5m2x/06_compress_pr.v27x.bin
```

⇒ **不需要 `S5M2_RTOS_ANY=1`**（当前源码无此检查；保留也不影响）。这是 2026-12-02 之后 QEMU 侧的一处改进，172 报告里的“必须 `S5M2_RTOS_ANY`”已过时（◇ 该环境变量现在被忽略）。

**发送改过的 `compress_pr`（容器）**：

```bash
# 1) 本地改 app_x.bin（或 unpack 原容器）
python work/emus5m2x/mkapp.py unpack 06_compress_pr.v27x.bin app_x.bin
#    改字节 / 用 patch_*.json
# 2) 重新打包成 16 MiB 容器（HC9，头自动写 {image_len, block_len}）
python work/emus5m2x/mkapp.py pack app_x.bin app_patched.bin
# 3) 上传到模拟器主机（脚本走既有连接参数，不打印凭据）
python work/emus5m2x/emu_ctl.py --put app_patched.bin /home/<user>/emus5m2x/app_patched.bin
# 4) 启动时替换 APP
APP=/home/<user>/emus5m2x/app_patched.bin TAG=myrun ./x27/run-x27.sh
```

也可以用 `mkapp.py patch <容器> <输出> patch.json` 一步完成“解包→按 offset 写→重打包”，`patch_arri.json`/`patch_dfd2.json` 等就是这种格式。

### ④.2 `--rtos-lz4`：原始 LZ4 块路径（已实测 PASS）

`run.sh` 对 `--rtos-lz4` 的限制：必须同时有 `--rtos`，且与 `--rtos-payload` 互斥。QEMU 的 `raw_block=true` 分支：

```
size = 文件长度（≤ 16 MiB）
unpacked_size = 环境变量 S5M2_RTOS_UNPACKED（x27 必须 0x227C200）
不做 SHA 闸门
把整块拷到 PA 0x42D0E0000，描述符 PA 0x400080100 = {unpacked_size, size, 0}
```

实测（◆）：用未修改的 `app_x.bin` 压一个原始 LZ4 块（14,783,531 B，SHA-256 `985033cf…`），启动：

```bash
cd ~/s5m2-emulator
S5M2_RTOS_UNPACKED=0x227C200 \
  ./emulator/run.sh --camera-ui --display none \
    --nand-raw ~/emus5m2x/nand/s5m2x-pristine.raw \
    --rtos ~/emus5m2x/x27/rtos_x27.bin --rtos-lz4 ~/emus5m2x/app_x.lz4 \
    --kernel ~/emus5m2x/x27/kernel_x27.img --dtb ~/emus5m2x/x27/dtb_x27_cam.dtb \
    --rootfs1 ~/emus5m2x/x27/rfs1_x27.image --rootfs2 ~/emus5m2x/x27/rfs2_x27.image
```

QEMU 日志：

```
s5m2: RTOS unpacked size overridden to 36160000
s5m2: staged RTOS LZ4 payload from /home/<user>/emus5m2x/app_x.lz4
s5m2: custom RTOS block SHA-256 985033cfc36111b7d6085918cf291ff73ef1a17f4fbd5469751e9e03d2970a92
```

结果：**PASS**，39.42 s 到 bootup，960×640，25 色；与容器首屏只差电池图标 3,861 B（1,287 px）。

> 本地压块：`lz4.block.compress(image, store_size=False, mode='high_compression', compression=12)`；远端可用 `~/emus5m2x/h1/lz4tool.py` 的 `enc(image, 12)`。**关键是 raw LZ4 block，不是 `.lz4` 帧格式**；不要带 frame header。

### ④.3 改过的 `compress_pr` 送进去后，先验什么

1. **QEMU 日志**：必须出现 `staged RTOS LZ4 payload`（容器）或 `custom RTOS block SHA-256`（raw），且 `unpacked` 是 36,160,000；
2. **QMP 读回**：`PA 0x41CA36000 + offset` 的字节 == 本地 image 的 offset（本基线已对 `0x388100`/`0x391E30`/`0x395020`/`0x33F920`/`0x6FFC50` 五点验证，全部一致）；
3. **执行证明**：对目标地址下断点，命中次数 > 0；或者对入口 `0x6EF114` 这类 cave 写 canary，读 canary；
4. **首屏回归**：截图与 `embase1.ppm` 比对，差异只允许电池图标区域。

### ④.4 NAND / raw 镜像替换

- 唯一入口：`--nand-raw FILE`（`run.sh` 转成 `S5M2_NAND_RAW` + `S5M2_NAND_CMD=1`）；文件必须是 276,824,064 B 的整份 raw（2048+64 spare × 64 page × 2048 block）。
- 模拟器的 NAND **只读**：写命令立即完成但不回写镜像（172 §7 用 `prime-a.raw` vs `v37-pristine.raw` 逐字节相同证明）。所以“在 guest 里写 NAND 再重启”不成立，必须**宿主机换 raw**。
- 造 raw：
  - 从 UPD 重建：`work/emus5m2x/s5m2x-nand.py`（本地，含密钥；**不要把该文件内容贴到任何输出/报告**）或仓库 `emulator/tools/v37-nand.py` 的 S5M2X 版；
  - 只换若干组件块：`x27/src/hybrid.py` 按 `program/compress_pr/postboot1/3/5/osdover` 的块表拷贝；
  - **postboot1/3/5 必须与主程序同版本**，否则 `bootup=0`（172 §3.5 的混血实验）。
- 本基线用 `s5m2x-pristine.raw`，不改 NAND；改主程序优先走 `--rtos-payload`/`--rtos-lz4`，只有改 postboot/eep/osd 时才需要换 raw。

---

## ⑤ 观测能力：能看到什么、怎么看到

### ⑤.1 QMP（外部、不需要 guest 进程）

| 能力 | 命令 | 备注 |
|---|---|---|
| 状态 | `query-status`、`query-cpus-fast` | 4 CPU，`running/paused` |
| 读物理内存 | `pmemsave {val, size, filename}` | 任意 PA；4 GiB 约 5.5 s（212） |
| 读寄存器/PC | `human-monitor-command {"command-line":"info registers","cpu-index":N}` | N=0..3；输出含 PC/SP/PSTATE |
| 截图 | `screendump {filename, format:"ppm"}` | 960×640 RGB8 |
| 按键 | `input-send-event` | `key` qcode / `btn`；本机 `ret` 在部分对话框不生效，`spc`/`f` 更可靠（见 §⑤.4） |

### ⑤.2 gdbstub（断点/单步/寄存器/内存）

启动加 `--qemu-args -gdb tcp:127.0.0.1:<port>`。本基线用的 recipe：

- 连接后先 `qSupported:multiprocess+;swbreak+;hwbreak+`；
- 读/写物理内存：`Qqemu.PhyMemMode:1`，然后 `m<pa>,<len>` / `M<pa>,<len>:<hex>`；
- 读寄存器：`g`（34×8 B）或 `p<reg>`（`p20` = PC）；写：`G`/`P`；
- 断点：`Z0,<va>,4`（软件）或 `Z1,<va>,4`（硬件）；**必须逐线程 arm**：
  ```
  qfThreadInfo → Hg<thread> → Z0,<va>,4   （对 p01.02/p01.03/p01.04 各一次）
  Hc0 → c
  ```
- 计数：每次命中后 `z0` → `s` → `Z0` → `c`（不回退就会在同一条指令上反复停，215 的“800/s 假频率”就是这个坑）；
- 单步/改 PC：`s`、`G` 写 PC；中断：发 `0x03`。

**已验证**：`Z0` 与 `Z1` 在本 build 都能命中（idle 地址各 1 次快速验证）；`Z0` 的逐线程 + disarm/step/re-arm 计数稳定。`bpstep.py` 是本轮使用的成品（来源 `work/emuirq/bpstep.py`，副本在 `drafts/11f/bpstep.py`）。

### ⑤.3 PA/VA 换算（必背）

```
app 文件偏移 o   → PA = 0x4_1CA36000 + o   → VA = 0x1_1CA36000 + o
RTOS 文件偏移 o  → PA = 0x4_0F926000 + o
RTOS 系统内存    → PA 0x4_1464EE20 – 0x4_17D3A5F0（54.92 MiB，TCB/队列/栈/全局）
```

例：`0x388100` → PA `0x41CDBE100` / VA `0x11CDBE100`；`0x391E30` → PA `0x41CDC7E30` / VA `0x11CDC7E30`；`0x395020` → PA `0x41CDCB020` / VA `0x11CDCB020`。

### ⑤.4 实测：AF/AI 入口到底跑不跑

用 `bpstep.py` 在 2 s 窗口内计数（每地址单独 attach/detach；控制地址同法）：

| 地址 | 含义 | 首屏（time-zone） | 待机取景（P/BODY） |
|---|---|---|---|
| `0x11D5E659C` | RTOS idle 循环（**控制**） | **41.6 /s** | **39.5 /s** |
| `0x11CD75920` | `0x33F920` DFD 每帧服务 | **4.7 /s** | 0 |
| `0x11CDBE100` | `0x388100` PD 建区门 | **0** | **0** |
| `0x11CDC7E30` | `0x391E30` 主体估计 | **0** | **0** |
| `0x11CDCB020` | `0x395020` 格→点 | **0** | **0** |
| `0x11D135C50` | `0x6FFC50` AI 40 条发布 | **0** | **0** |
| `0x11DA79620` | `IAFPTSK` 入口 | **0** | **0** |

判读：
- **控制地址非 0** ⇒ 断点方法有效，0 不是“断点没装上”；
- `0x33F920` 在首屏 4.7/s、待机 0/s ⇒ 这个函数本身可以跑，但它的 AF 调用者没跑；
- 三个目标地址全 0 ⇒ **“没触发”**，不是“触发了但补丁没生效”。要区分“生效了被清掉”，必须在函数内部再下断点/读输出内存（直接调用 harness）。

**怎么到待机取景页（本轮实测的键序）**：首屏 “Please set the time zone” → `spc`（半按，弹出 “Below lens information is set. Change setting? 24.0mm”）→ `f`（全按，确认 No/关闭）→ 待机 P 模式、右上角 `BODY`。`ret` 在这两个对话框上不生效（◆ 8 张连续截图逐字节相同），不要用 camera-ui 的 V3.7 键序硬套 x27。

![x27 待机取景页（P / BODY）](<analysis/AI识别全景/drafts/11f/viewfinder-standby.png>)

**为什么 AF 不跑**（与 227/283 一致，◆/◇）：
```
无镜头（cam+0xBE1=0，Unknown Lens/BODY）
  → 相机不读镜头能力表，不产生 AF 启动事件
  → IAFPTSK 阻塞在邮箱 IAFMQMB（MBF ID 0x0100015D），等待队列只有它
  → 0x38DEF0 AF 执行器不跑
  → 0x388100/0x389390/0x391E30/0x395020 全 0
无 sensor/ISP 帧
  → CE 缩放/AI 推理没有输入
  → 0x6FFC50（40 条发布）/0xBD29C0（DetectObjects）全 0
```
所以“AF/AI 只到 UI”是**结构性**的，不是调度器卡住。

> **OSD 地址修正（◆）**：x27 的 OSD `msg/page` 结构在 **PA `0x4212D9F40`**（`+4`=msg，`+8`=page）。旧 `drive.py` 打印的 `0x4212D9F30` 在 x27 上读出 `(0,0)`；改用 `0x4212D9F40` 后回读到 `(0x23C,0x1001)`（首屏 time-zone 提示的合法值）。本轮的 `x27_baseline.py` 已改为 `0x4212D9F40`。

### ⑤.5 正向控制：直接调用能观测到“执行 + 返回值 + 副作用”（◆）

自然路径 0 hit 不等于“观测不到”。本轮在待机页上用 gdbstub 直接调用（harness 来自 `~/h1e2e/aperture.py`，QMP 停 VM → `Hgp01.02` 选 RTOS 线程 → `G` 写 PC/LR/SP/参数 → trap 回原 PC）：

| 调用 | 参数 | 返回 | 副作用 |
|---|---|---|---|
| `0x374450` 光圈门 | `eep+0x5C26=800` | `w0=0` | — |
| `0x374450` | `eep+0x5C26=0` | `w0=2` | — |
| `0x374450` | `eep+0x5C26=2200` / `5000` | `w0=0` | — |
| `0x388100` PD 门 | `eep=0`，`x0=0x115C89050, x1=0, x2=0x115C893D8` | `w0=1` | `status+0x9C=2` |
| `0x388100` | `eep=2200`，同参数 | `w0=0` | `status+0x9C=0` |
| `0x388310` 建区 wrapper | `bigctx=0` | `w0=0` | PD 表 `PA 0x10FD61E18` 有内容 |

⇒ **能观测“目标函数是否执行、返回什么、写了什么”**；自然路径的 0 是“没触发”，不是“观测不到”。完整输出见 `aperture-emdc1.log`。

### ⑤.6 观测能力的边界

| 能 | 不能 |
|---|---|
| 读全 4 GiB 物理内存、任意 PA 写（QMP/gdb） | 读 RTOS 的 **VA** 而不经过 MMU（要选对 CPU 线程；`Qqemu.PhyMemMode` 只解决 PA） |
| 4 核 PC/寄存器、单步、断点、改 PC | 时间旅行/指令级 trace 全量（TCG 无 record/replay 配置） |
| RTOS 上下文里执行任意函数（通过 gdb 改 PC/LR） | 让 AF 业务链“自然”跑起来（缺镜头/ISP 模型） |
| 逐像素截图、按键、QMP 状态 | 测真实 CPU 占用率/耗时（TCG 时序 ≠ 真机） |
| 读 TCB 池/栈/对象（54.92 MiB） | 靠 QMP 直接解析符号（无符号表，需按地址/模式） |

---

## ⑥ 可验证性结论：AF 不跑时怎么验证补丁

### ⑥.1 结论

- **自然路径（开机→首屏→待机）不可验证 AF**：三个目标函数 0 hit，半按也不会产生 AF 事件（无镜头模型）。
- **但函数级验证已打通（本轮复现）**：直接调用 `0x374450`/`0x388100` 能拿到返回值并读 `status+0x9C`（§⑤.5）；cave stub 还能把它做成每帧回归。
- 不要用“模拟器里半按对焦成功”作为真机放行依据——本模型不具备这个能力。

### ⑥.2 方案 A：直接调用 harness（最快，已验证可行）

原理：用 gdbstub 停住一个 RTOS vCPU，保存 34 个寄存器；把 `PC=目标函数`、`LR=原 PC`（返回即 trap）、`SP=原 SP-0x800`、按 ABI 填 `x0..x7`；`c` 直到 PC==原 PC；读 `w0` 和输出内存；`G` 恢复寄存器。

已有实证：
- **本轮 x27 复现**（§⑤.5，◆）：`0x374450` eep 800/0/2200/5000 → `w0=0/2/0/0`；`0x388100` eep 0/2200 → `w0=1/0`、`status+0x9C=2/0`；`0x388310` → `w0=0`；日志 `aperture-emdc1.log`；
- `work/h1e2e/directcall2.py` 用同一手法调 `0x8AE420`，读回 `width=6064, height=3408`（◆）；
- 283 §5.3/§7 直接调 `0x388100`：stock eep 返回 0、`status+0x9C=0`；eep 门限改 0 时返回 1、`status+0x9C=2`（◆）。

对 `0x391E30`/`0x395020` 的注意：
- `0x391E30` 栈帧 `0x23A0`，需要有效的 AI 类别图指针/8×u16 参数（480 §6.1）；
- `0x395020` 调 `0x391E30` → `0x3915B0(col,row)`，需要 AF 上下文与点历史（480 §6.3）；
- 建议先直接调 **`0x388100`**（参数少、副作用可读 `status+0x9C`），再逐级向上。

### ⑥.3 方案 B：cave stub（最适合做回归）

在 app 的空白 cave（如 `0x6EF114`）写一段 AArch64：
```
构造合成输入（AF 区表/41×19×16B 网格/类别图）
bl 目标函数
把 w0/输出字段写到已知 PA 的 canary
wfi / b .
```
再把某个每帧必跑的入口（如 `0x6FDD50`、`0x7647E8`）改成 `b cave`。启动后 QMP 读 canary：
- `canary==0`：没进桩；
- `canary==magic`：进了，且返回码/输出在后续字段。
本地已有 `build_g1.py`/`build_g1_srv.py` 的 G1 cave 模板（◆ 已能写 `0x5A5A1234` 到共享页 +0xC0）；把 cave 内容换成目标调用即可。**这是后续 AF 补丁验证的首选**：不依赖 gdb 时序、可重复、可批量。

### ⑥.4 方案 C：QEMU 插件 / TCG 观测

- 仓库 `plugins/tbwatch.c`、`plugins/hist.c`（209/172 用过）可在 TB 级记录 PC 历史/计数，**不暂停 VM**，适合“这个函数到底有没有执行”；
- 若要读参数/返回值，需要在 TB 翻译时插桩（读 guest 寄存器/内存），比 gdb 断点重、但无断点抖动；
- 机器模型的 `S5M2_WATCH_PA` / `S5M2_PCDUMP` 诊断代码在 172 完成后已撤除；要复用需重新加回并重编译（会改变被测二进制，必须单独 build，不能混进基线）。

### ⑥.5 方案 D：补机器模型，让自然路径跑起来（成本最高）

215 已实现“帧起始中断 INTID 187 @60 Hz”，能让 SEN/CE ISR 跑；222/227 已给出镜头 CSIO8 的最简模型方向。要真正让 `IAFPTSK` 醒来，至少需要：
1. 镜头握手（`0x1886`/`0x02A5`/`0x2AB` 的合法应答）→ 解除 BODY/Unknown；
2. sensor/ISP 帧 + PD 统计 → `0x33F920`/`0x388100` 有输入；
3. 半按事件 → AF 启动消息投进 `IAFMQMB`。
这是“数人日–数人周”的机器模型工作，**不建议**在 AF 补丁验证前做；函数级 harness 已足够回答“补丁逻辑对不对”。

### ⑥.6 推荐的补丁验证四步（每步都有判据）

| 步 | 做什么 | 判据 | 失败区分 |
|---|---|---|---|
| 1 | 注入后读回 app 字节 | 目标 offset 的 16 B == 本地 image | 不等 ⇒ 载荷没进去/算错 PA |
| 2 | 目标函数下断点计数 | hits > 0（对照原始 app 的基线） | 0 ⇒ 没触发（不是没生效） |
| 3 | 读输出内存 | `status+0x9C`、`0x115C8A053/54/49`、AF 区表等按预期变化 | 变了又被清 ⇒ 在写入后第二次采样 |
| 4 | 截图回归 | 与 `embase1.ppm` 只差电池图标 | 花屏/黑屏 ⇒ 载荷或 NAND 不配套 |

---

## ⑦ 一键脚本

### ⑦.1 `x27_baseline.py`（本轮交付，已在模拟器主机跑通）

```bash
cd ~/emus5m2x
python3 x27_baseline.py mybase --settle 3
# 或
./run_x27_baseline.sh mybase 100
```

行为：

1. 用 `run.sh --camera-ui --display none` 起 QEMU（x27 七件组件 + QMP + gdbstub）；
2. 轮询串口日志直到 `bootup done`（上限 `--boot-timeout 120`）；
3. `query-status`/`query-cpus-fast`/`info registers` ×4；
4. `pmemsave` 读 `PA 0x4178B1058` 与五个 app 入口的 16 B；
5. `screendump` 存 `shots/<tag>.ppm`；
6. 判 PASS/FAIL，写 `logs/<tag>-baseline.json`，退出并终止 QEMU。

PASS 条件（全部为真）：
`uart_machine_mc8223x`、`uart_bootup_done`、`lcd_960x640`、`lcd_nonblank`、`bootinfo_nonzero`。
输出：
- `logs/<tag>-uart.log`、`logs/<tag>-qemu.log`、`logs/<tag>-baseline.json`
- `shots/<tag>.ppm`（960×640 RGB8）

可选：
- `--raw-lz4`：走 `--rtos-lz4` + `S5M2_RTOS_UNPACKED=0x227C200`（需先有 `~/emus5m2x/app_x.lz4`）；
- `--ui` / `--bp`：实验性；UI 键序与断点计数请用 `qkeys.py` / `bpstep.py`（见 §⑤）。

### ⑦.2 辅助脚本

| 文件 | 用途 |
|---|---|
| `bpstep.py` | 逐线程 Z0 断点计数器（`python3 bpstep.py <port> <hex-va> <secs>`） |
| `qkeys.py` | 单键发送 + 截图（`python3 qkeys.py <tag> <key> [hold] [ppm]`） |
| `x27_live.py` | 起机并保持运行、释放 QMP，供 gdbstub/QMP 外部探测 |
| `start_live.sh` / `start_plain.sh` | 后台起 `x27_live.py`（前者带盲键序列，后者不带） |
| `mk_app_lz4.py` | 从容器解出 image 并压成 raw LZ4，打印 SHA |

---

## ⑧ 边界、未决与合规

### 8.1 本轮实测（◆）

- x27 4/4 完整基线启动到首屏（embase1/emprobe1/emlz4/emfinal2）；均 39.4 s 到 `bootup done`、960×640；embase1/emprobe1/emfinal2 为 26 色且 embase1 与 `x6.ppm` 逐字节相同；raw-LZ4 的 emlz4 为 25 色、只差电池图标 3,861 B；
- `--rtos-payload` 容器路径 PASS；`--rtos-lz4` raw 块路径 PASS（39.42 s）；
- app image SHA `75a4946f…` 与本地 `app_x.bin` 相同；五个入口的 RAM 字节与本地一致；
- `0x388100`/`0x391E30`/`0x395020`/`0x6FFC50`/`IAFPTSK` 在首屏与待机均为 0 hit；idle 控制 39.5–41.6/s；`0x33F920` 首屏 4.7/s；
- **直接调用正向控制**：`0x374450` 在 eep 800/0/2200/5000 下返回 0/2/0/0；`0x388100` 在 eep 0/2200 下返回 1/0 且 `status+0x9C=2/0`；`0x388310` 返回 0；PD 表 `0x10FD61E18` 有内容（`aperture-emdc1.log`）；
- 系统 QEMU 10.0.13 无 `s5m2` 机器，仓库 9.2.4 有。

### 8.2 推断/未决（◇/○）

- `PA 0x4178B1058` 在 x27 上的语义与 V3.7 不同（读到 `0x01000036_01000035`，不是 `0x0D152200`）；只当“非 0”弱判据，未继续追；
- `0x33F920` 首屏 4.7/s、待机 0/s 的原因未逐帧解释（可能 UI 帧率/待机停帧）；不影响“三个 AF 入口 0”；
- `--rtos-lz4` 的 `S5M2_RTOS_UNPACKED` 必须手动给；run-x27.sh 走容器路径，不需要；
- NAND 写入不落盘（172 已证），本轮未重复；
- 真机行为未验证，且**不应**用本模拟器结论直接放行真机。

### 8.3 合规

- 全程只在模拟器上操作：没写 NAND、没改固件包、没碰真机、没上传；
- 产物不含口令、公网 IP、SSH 账号名、密钥；路径已脱敏为 `/home/<user>/`；
- 唯一出现的 SHA-256 是**公开的镜像/载荷哈希**，不是密钥。

---

## 附录 A · 证据文件（`analysis\AI识别全景\drafts\11f\`）

| 文件 | 内容 | SHA-256 前 16 位 |
|---|---|---|
| `embase1-uart.log` | 基线串口（MC8223X + bootup done） | `ca50bf466e9abc7d` |
| `embase1-qemu.log` | 基线 QEMU（foreign container + staged） | `556721c6b55c9122` |
| `embase1-drive.log` | drive.py 输出（QEMU running, 4 CPUs, screen） | — |
| `embase1.ppm` | 首屏 960×640 PPM | `4e4fef111701f613` |
| `embase1.png` | 首屏 PNG | — |
| `emlz4-baseline.json` | raw-LZ4 运行 PASS + QMP 状态 + 五入口字节 | `dff5f1c4a7e2a378` |
| `emfinal2-baseline.json` | 最终一键脚本 `--settle 3` 的 PASS 结果（38.94 s，OSD 正确） | — |
| `emlz4-uart.log` / `emlz4-qemu.log` | raw-LZ4 串口/QEMU（custom block SHA） | `e30d353a9e4fb44d` / `3b711d02f8cac21f` |
| `emlz4.png` | raw-LZ4 首屏（只差电池图标） | — |
| `aperture-emdc1.log` | 直接调用正向控制：`0x374450`/`0x388100`/`0x388310` 返回值 + `status+0x9C` | — |
| `viewfinder-standby.png/.ppm` | 待机 P/BODY 截图 | `622eb823b9c2be0f` |
| `bp_counts.json` | 断点计数与结论 | — |
| `x27_baseline.py` | 一键基线脚本 | — |
| `bpstep.py` / `qkeys.py` / `x27_live.py` / `start_live.sh` / `start_plain.sh` / `mk_app_lz4.py` | 观测/注入辅助 | — |

## 附录 B · 关键地址速查

```
QEMU 机器模型        s5m2（9.2.4 自建）
RTOS 镜像            PA 0x4_0F926000（1,726,976 B）
app 镜像             PA 0x4_1CA36000（36,160,000 B）
app 文件偏移 o       PA 0x4_1CA36000+o / VA 0x1_1CA36000+o
RTOS 系统内存        PA 0x4_1464EE20–0x4_17D3A5F0（54.92 MiB）
载荷源/目的          PA 0x4_2D0E0000 → 0x4_1CA36000
载荷描述符           PA 0x4_00080100 = {unpacked, packed, 0}
0x33F920 DFD 服务    VA 0x1_1CD75920
0x388100 PD 建区门   VA 0x1_1CDBE100
0x391E30 主体估计    VA 0x1_1CDC7E30
0x395020 格→点       VA 0x1_1CDCB020
0x6FFC50 AI 发布     VA 0x1_1D135C50
IAFPTSK 入口         VA 0x1_1DA79620
idle 循环            VA 0x1_1D5E6598/9C
```

## 附录 C · 关键命令速查

```bash
# 基线
cd ~/emus5m2x && TAG=embase1 WAIT=100 ./x27/run-x27.sh
grep "bootup done" logs/embase1-uart.log

# 一键 PASS/FAIL
python3 x27_baseline.py mybase --settle 3

# raw LZ4
python3 mk_app_lz4.py
# 然后 x27_baseline.py mylz4 --raw-lz4

# 断点计数（QEMU 需带 -gdb tcp:127.0.0.1:PORT）
python3 bpstep.py 1252 11CDBE100 2.0

# QMP 读 PA
python3 - <<'PY'
# 见 x27_baseline.py 的 Q.mem()，或 drive.py --read 0x41CDBE100:64
PY

# 系统 QEMU 对照
qemu-system-aarch64 -M s5m2    # -> unsupported machine type
~/s5m2-emulator/work/qemu-s5m2/build/qemu-system-aarch64 -M help | grep s5m2
```
