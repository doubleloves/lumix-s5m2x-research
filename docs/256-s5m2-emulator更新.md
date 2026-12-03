# 256 — s5m2-emulator 更新：209 同步到 eeb9469 与新增能力实测

> 对象：`wynnmod/s5m2-emulator`（QEMU 9.2.4 + 自制 `s5m2` 机器模型）
> 主机：192.168.5.209（`cola`，Debian 13，24 线程，62 GiB，TCG 跑 aarch64）
> 时间：2026-12-03 13:53–13:58 CST（更新/编译/测试）
> 产物：`work/emuupdate/`
> 口径：◆ 实测 / ◇ 推断 / ○ 未验证 / ✗ 不支持

---

## ① 一句话结论

**仓库确实更新了，209 也更新成功了：`4e49cbdf` → `eeb94698`，53 个 commit、49 个文件、+8320/−393；重建 QEMU 9.2.4 通过，`--smoke`、`--uart-test`、`camera` 冷启动到 `bootup done`、以及新增的「原厂 Loader1 四核启动到相机菜单」全部 PASS，15 个 QTest（新增/扩充）也全部 PASS。**

但两件事要说清楚：

1. **这次更新没有 8 GiB 支持**：物理 DRAM 上限仍是 4 GiB（`max 4041 MiB`），新加的 DDR PHY/DRAMC 只是协议/时序模型，不是容量模型。
2. **DDR 训练记录能 dump、格式也完全对得上，但内容不是真机校准结果**。模型只识别 3 份原厂训练 blob 并向 guest 回 `0x7`（成功）；PHY 寄存器窗口只回显 guest 写入值，不执行 PHY 微码、不做模拟校准。详见 ⑦.5。

| 问题 | 结论 |
|---|---|
| 仓库有没有更新 | 有，209 基线 `4e49cbdf`（12-02 00:27），`origin/main` 已到 `eeb94698`（12-03 11:38），**53 个新 commit** |
| 209 更新了吗 | 已 fast-forward；tracked 文件干净（未跟踪文件保留，旧 215 补丁已 stash 保存） |
| 编译过了吗 | 过。QEMU 9.2.4，147 个 target，二进制约 104 MB |
| 能正常启动吗 | 能。smoke / UART / camera 冷启动 / 原厂 Loader1 到菜单 全部 PASS |
| 新能力验证了吗 | 15/15 QTest PASS；Loader1 的 RTOS/U-Boot/Linux/菜单链路实测通过 |
| 8 GiB 支持了吗 | ✗ 没有。上限仍 4 GiB（4041 MiB） |
| DDR 训练记录能看到吗 | 能 dump 到 0x65F8 的完整记录并解析，但**不是真机校准数据**（见 ⑦.5） |

---

## ② 仓库的 commit 历史

- 仓库总 commit：55
- 209 更新前：`4e49cbdf`（2026-12-02 00:27 CST，报告 166 部署的那一版）
- 209 更新后：`eeb94698`（2026-12-03 11:38 CST）
- 差距：**53 个 commit**，时间跨度 2026-12-02 09:29 → 12-03 11:38 CST

### 2.1 基线对比

```text
$ git rev-list --count 4e49cbdf..HEAD
53
$ git diff --stat 4e49cbdf..HEAD
49 files changed, 8320 insertions(+), 393 deletions(-)
```

### 2.2 53 个新 commit（按时间，最新在上）

| # | commit | 时间（CST） | 主题 |
|---:|---|---|---|
| 1 | `eeb9469` | 12-03 11:38 | 让原厂完成 DCE 后读到正确的空闲状态 |
| 2 | `93bedea` | 12-03 11:31 | 模拟静照 DCE 恒等写回及 IPU 完成中断 |
| 3 | `6bcef9c` | 12-03 11:21 | 记录原厂 DCE 的中断和静照图像描述符 |
| 4 | `bff2277` | 12-03 11:00 | 让原厂静照初始化 IPU 和 DCE 并发起处理 |
| 5 | `0e5e842` | 12-03 10:45 | 让原厂静照接收 LDCHA 网格写回与完成中断 |
| 6 | `4bea805` | 12-03 09:26 | 核对原厂静照 LDCHA 网格尺寸和传输长度 |
| 7 | `5c401fb` | 12-03 09:22 | 保留 STU 与 LDCHA 配置并定位静照校正超时 |
| 8 | `97c860b` | 12-03 08:49 | 完成静照 R2Y 和离线 CNR 的逐行搬运 |
| 9 | `74ac8cf` | 12-03 08:31 | 让原厂静照流程启动 R2Y 读写通道 |
| 10 | `8b5202d` | 12-03 08:27 | 保留 R2Y 配置并跟踪 JPEG 编码准备 |
| 11 | `8d4f631` | 12-03 08:14 | 记录静照成功后的原厂上报路径 |
| 12 | `21e7121` | 12-03 08:10 | 按原厂重复启动命令处理第二个 LTM 窗口 |
| 13 | `461f421` | 12-03 08:04 | 在 SRO 直接读取模式下结束静照扫描 |
| 14 | `c58599a` | 12-03 07:58 | 交付静照 LTM 的双平面输出和完成中断 |
| 15 | `6523a66` | 12-03 07:54 | 保留 LTM 寄存器并定位静照输出缓冲 |
| 16 | `f88646b` | 12-03 07:41 | 定位静照后处理缺少的 B2R 完成位 |
| 17 | `4a39325` | 12-03 07:34 | 让 SRO 从上一轮实际写入的 DDR 读取静照帧 |
| 18 | `b424de0` | 12-03 07:30 | 按原厂指定窗口完成第二轮 SRO RAW 写回 |
| 19 | `0c3149e` | 12-03 07:26 | 交付 SRO TOP 帧结束中断并通过静照管线更新 |
| 20 | `e772571` | 12-03 07:23 | 为 SRO 配对 RAW 帧报告 AKICK 完成 |
| 21 | `3496fad` | 12-03 07:18 | 保留 SRO 的 PG 配置和 AKICK 启停状态 |
| 22 | `3b4705c` | 12-03 07:10 | 模拟 SRO 静照的 RAW 写回和完成中断 |
| 23 | `ad2a74e` | 12-03 06:58 | 模拟静照 SRO 的 RAW 读完成中断 |
| 24 | `b78efb9` | 12-03 06:50 | 确认原厂静照的 SRO RAW 输入已到达 DDR |
| 25 | `edcd25b` | 12-03 06:48 | 保留 SRO 的 RAW 读取描述符并核对中断线路 |
| 26 | `918e917` | 12-03 06:38 | 保留静照 SRO 控制和写通道配置 |
| 27 | `d00f2f7` | 12-03 06:29 | 验证 Loader1 静照后处理启动和 SD 回放 |
| 28 | `49b11dd` | 12-03 06:24 | 模拟静照 SRO 的类别 2 地址转换器 |
| 29 | `270827e` | 12-03 06:15 | 确认静照 ISP 配置在 SRO 节点失败 |
| 30 | `6d820a9` | 12-03 06:09 | 定位静照 ISP SET_CONFIG 返回 NG |
| 31 | `7f285e5` | 12-03 06:04 | 定位 Loader1 静照在后处理请求处失败 |
| 32 | `52f659e` | 12-03 05:54 | 记录原厂静照应用收到 RAW 和 YC 完成 |
| 33 | `58c7863` | 12-03 05:50 | 记录 Loader1 静照的 TDNR 搬运和四路 RAW 完成 |
| 34 | `590c8ce` | 12-03 05:47 | 将 SSG 通用计数到期接到原厂 SG 回调 |
| 35 | `f71aac5` | 12-03 05:41 | 模拟 SSG 通用计数器到期中断 |
| 36 | `582fe84` | 12-03 04:15 | 记录 FINE 小尺寸静照的接收器未启动路径 |
| 37 | `ed3a42c` | 12-03 04:11 | 区分静照提交前后的原厂强停请求 |
| 38 | `89d5b81` | 12-03 04:08 | 记录原厂静照监控强停 SLVS-EC 的路径 |
| 39 | `38b7e76` | 12-03 03:59 | 模拟静照 TDNR 的两平面高地址 DMA |
| 40 | `468b4ae` | 12-03 03:55 | 记录原厂静照 TDNR 的平面地址和步长 |
| 41 | `29f455a` | 12-03 03:48 | 按四路写通道重新装填静照 RAW 帧 |
| 42 | `c714d53` | 12-03 03:44 | 分别模拟 S5M2 传感器同步通道的帧时钟 |
| 43 | `b441ca1` | 12-03 03:11 | 修复 Loader1 读卡回放，补全静照传感器时序与 RAW 写通道 |
| 44 | `962db79` | 12-03 01:03 | 默认在相机卡槽一插入可复用的 FAT32 SD 卡 |
| 45 | `8c6c8e2` | 12-03 00:58 | 添加 S5M2 机背与两段快门输入面板 |
| 46 | `6c5167b` | 12-03 00:38 | 随模拟器提供原厂 Loader1 启动所需的 S5M2 SRAM 快照 |
| 47 | `0b21fe3` | 12-03 00:32 | 在模拟器仓库独立验证原厂 Loader1 启动到相机菜单 |
| 48 | `16fd120` | 12-03 00:25 | 模拟原厂 Loader1 启动所需的 DDR、NAND 和多核硬件 |
| 49 | `b4b610c` | 12-02 20:25 | 支持从虚拟 SD 卡装载完整 S5M2 RTOS 固件 |
| 50 | `ff6f8f5` | 12-02 11:59 | 修复 S5M2 原厂升级的 SD DMA 和充电控制器并持久化 NAND |
| 51 | `f30cfdb` | 12-02 10:12 | 支持从原版 V3.6 更新包启动相机和显示固件界面 |
| 52 | `77ec634` | 12-02 09:50 | 归并板级地址对照和 QEMU 插件观测经验 |
| 53 | `f5c6248` | 12-02 09:29 | 同步机身电池的 SoC 与副控制器采样并验证原厂电量分级 |

### 2.3 三个阶段

| 阶段 | commit | 内容 |
|---|---|---|
| A. Loader1 启动链 | `16fd120`…`b441ca1`（12-03 00:25–03:11） | DDR PHY/DRAMC、NAND、SRAM 快照、四核 Loader1、U-Boot、Linux、原厂菜单、SD 卡回放 |
| B. 传感器/静照管线 | `c714d53`…`eeb9469`（12-03 03:44–11:38） | SEN RAW、TDNR、SRO、LTM、STU/LDCHA、DCE、R2Y、CNR、统计、快门、SSG/SG 时序 |
| C. 相机模式基础 | `f5c6248`…`b4b610c`（12-02 09:29–20:25） | 电池、V3.6 启动、SD DMA、完整 RTOS 固件从虚拟 SD 装载 |

> 完整 commit 列表见 `work/emuupdate/commits.txt`（55 条，含 209 之前的两条）。

---

## ③ 关键改动（特别是 `s5m2.c`）

### 3.1 `emulator/qemu/s5m2.c`

| 指标 | 更新前 | 更新后 |
|---|---:|---:|
| 字节数 | 222,023 | **322,867** |
| 行数 | 5,674 | **8,493** |
| 相对基线 diff | — | **+3,082 / −327** |

新增内容（按 diff 里的新增符号统计）：

- **约 96 个新函数**，约 97 个新 `#define`；
- Loader1 控制：`s5m2_loader1_control_*`、`s5m2_clksel9_*`、`s5m2_clock_update_*`；
- SD DMA/SMC：`s5m2_sd_dma_smc`、`s5m2_sd_dma_reset`；
- Micon/BIS 队列：`s5m2_bis_*`、`S5M2_BIS_*`；
- 传感器/同步：`s5m2_sensor_link_changed`、`s5m2_sg_edge`、`s5m2_sg_pulse`、`s5m2_ssg_counter_*`、`s5m2_tick_*`；
- 静照管线：`s5m2_sro_*`（寄存器/IRQ/PRCH/PWCH/P2M/AKICK/VDF）、`s5m2_ltm_complete`、`s5m2_r2y_*`、`s5m2_cnr_*`、`s5m2_tdnr_frame`；
- NAND 写回：`s5m2_open_nand` / `s5m2_close_nand` / `s5m2_nand_reset_window`。

### 3.2 新增的机器模型头文件（8 个）

| 文件 | 行数 | 作用 |
|---|---:|---|
| `s5m2-loader1-cpu.h` | 120 | Loader1 的 CPU 启动/复位地址与 SRAM 向量 |
| `s5m2-loader1-ddr.h` | 220 | **两个 DDR PHY 通道**、APB 窗口、训练邮箱、3 种原厂训练配置识别 |
| `s5m2-loader1-dramc.h` | 183 | **四个 DRAMC 通道**、init/access/command/update/reset |
| `s5m2-sensor-rx.h` | 171 | SLVS-EC 接收器、8 lane、流控制 |
| `s5m2-sen-raw.h` | 160 | SEN.P2M/PWCH 四路 RAW 写通道、地址转换 |
| `s5m2-shutter.h` | 264 | 机械快门、GPIO、EXIU 边沿、去抖 |
| `s5m2-statistics.h` | 154 | 48×36 BM / 64×64 BM+AEBM 统计 DMA、INTID 199 |
| `s5m2-image-spi.h` | 215 | 影像 SPI（SPI0 TX DMA） |

### 3.3 新增的 QEMU 上游补丁（2 个）

| 补丁 | 作用 |
|---|---|
| `arm-board-smc.patch` | 给 ARM CPU 加板级 SMC handler 钩子（Loader1 用 SMC 提供板级服务） |
| `arm-gic-sgi1r.patch` | 允许 Non-secure `ICC_SGI1R` 在 `GICR_NSACR` 授权下发 Secure Group 1 SGI（原厂 U-Boot/RTOS 用 SGI 15 通知，旧 QEMU 会丢） |

`emulator/build.sh` 相应改成：

- 先 `patch -p1` 打这两个补丁（可重复执行，已反向检测）；
- 拷贝 11 个模型文件（`s5m2.c`、`s5m2-jpeg.c` + 9 个头文件）；
- meson 依赖从 `libturbojpeg` 扩到 `libturbojpeg + libjpeg`。

### 3.4 `run.sh` 新增选项

| 选项 | 作用 |
|---|---|
| `--nand-writeback` | 让 guest 的 NAND 写入真正落盘（必须显式给可写 NAND 镜像） |
| `--boot-from-nand` | 从 NAND 里的已安装组件启动（V3.6→V3.7 升级后重启用） |
| `--rtos-from-sd` | RTOS/U-Boot 由 SD 上的验证器提供 |
| `--rtos-bundle` | 整包 RTOS 从 SD 卡装载（NAND 镜像随卡走） |
| `--no-card` | 两个卡槽都空 |
| 默认 SD 卡 | `--camera-ui`/`--camera` 默认自动建/复用 `work/sd/slot1.raw`（4 GiB FAT32 SDHC，含一张回放样图） |

### 3.5 新工具 / 新测试 / 新文档

| 类别 | 新增 |
|---|---|
| 工具 | `prepare-v36.py`（从原版 V3.6 更新包准备运行目录）、`prepare-nand-boot.py`（从 NAND 提取启动组件）、`runtime_boot.py`；`make-sd-card.py`、`observe-camera.py`、`v37-nand.py` 有改动（后者新增 `--loader1-boot`） |
| 测试 | `stock-boot.py`（458 行）、`loader1-ddr-phy.py`、`loader1-dramc.py`、`loader1-camera-clock.py`、`loader1-nand-window.py`、`sd-dma-window.py`、`nand-writeback.py`、`sen-raw-frames.py`、`statistics-frames.py`、`shutter-position.py`、`imaging-timers.py`、`image-spi.py`、`bis-queues.py`、`body-battery.py`；`isp-registers.py` +876、`tdnr-frames.py` +234 |
| 文档 | `docs/stock-loader1-boot.md`（54 行）、`docs/development-notes.md` +135、`docs/firmware-testing.md` +17、两个 README 更新 |
| 数据 | `artifacts/ram/s5m2_sram_08400000.bin`（4 KiB，真机 SRAM 快照，Loader1 的 Micon 应答缓存） |

### 3.6 新环境变量（13 个）

```text
S5M2_BATTERY_ADC              S5M2_LOADER1_BOARD
S5M2_DCE_IDENTITY             S5M2_LOADER1_CONTROL
S5M2_LDCHA_GRIDS              S5M2_LOADER1_DDR
S5M2_LTM_YC_FRAME             S5M2_LOADER1_MICON
S5M2_NAND_WRITEBACK           S5M2_LOADER1_MICON_STATUS
S5M2_RTOS_SD_BOOT             S5M2_RTOS_SD_BUNDLE
S5M2_TEST_SG_INVERT
```

### 3.7 8 GiB 有没有加？

**没有。** 代码里仍然是：

```c
/* sc2006a maps 4 GiB of physical DRAM. The first 55 MiB house slram
 * and boot data. Linux's 160 MiB DT node covers just its own carveout. */
if (machine->ram_size > 4 * GiB - S5M2_LOWRAM_SIZE) {
    error_report("s5m2: main RAM extends beyond physical DRAM (max 4041 MiB)");
    exit(1);
}
```

`emulator/README.md` 和 `docs/stock-loader1-boot.md` 也都写着「4 GiB 物理 DRAM」。仓库没有 8 GiB 内存支持代码（`s5m2.c` 上限仍是 `4 * GiB - S5M2_LOWRAM_SIZE`）。

> 结论：报告 236-i/251 里的「物理 8 GiB、地址解码 6 GiB」问题，这版模拟器仍然回答不了；`-m` 上限仍是 4041M。新的 DRAMC/PHY 模型只做到寄存器和训练握手层，不含 rank/size/容量解码。

---

## ④ 209 上的更新步骤（本次实际执行）

### 4.1 更新前状态

```text
HEAD = 4e49cbdf（12-02 00:27，报告 166 部署版本）
工作树： M emulator/qemu/s5m2.c      ← 报告 215 的帧中断补丁
         M emulator/run.sh            ← 报告 215 的启动脚本补丁
         若干 untracked（.pre-emuirq 备份、clean-now.ppm、run-nogpu.sh、
         s5m2x-nand.py、firmware/S5m2X_V27.bin）
s5m2.c sha256 = e3d3b67d…（打补丁后的版本）
QEMU 二进制 = 103,889,360 B，sha256 a0759bcf…
```

> 关键点：209 上的 `s5m2.c`/`run.sh` 不是干净的 4e49cbdf，必须先备份再 stash，不能直接 `git pull`。

### 4.2 实际命令

```bash
cd ~/s5m2-emulator

# 1) 备份（源文件 + QEMU 二进制 + 本地 diff）
TS=$(date +%Y%m%d-%H%M%S)
BK=~/emuupdate-backup-$TS
mkdir -p "$BK"
cp -a emulator/qemu/s5m2.c "$BK/s5m2.c"
cp -a emulator/run.sh      "$BK/run.sh"
cp -a emulator/build.sh    "$BK/build.sh"
cp -a work/qemu-s5m2/build/qemu-system-aarch64 "$BK/qemu-system-aarch64"
git diff > "$BK/local-changes.patch"

# 2) 看更新
git fetch origin
git log --oneline HEAD..origin/main     # 53 条
git diff --stat HEAD..origin/main       # 49 files, +8320/−393

# 3) 保存 209 本地补丁，fast-forward
git stash push -m "pre-update-$TS"
git merge --ff-only origin/main          # 4e49cbdf..eeb94698

# 4) 重建（增量，24 并发）
S5M2_BUILD_JOBS=24 ./emulator/build.sh

# 5) 测试
./emulator/run.sh --smoke
./emulator/run.sh --uart-test
S5M2_LOG=$BK/camera-uart.log ./emulator/run.sh --camera-ui --display none --timeout 160

# 6) 新能力：原厂 Loader1
python3 emulator/tools/prepare-runtime.py
S5M2_PLAIN_CACHE=work/nand/plain python3 emulator/tools/v37-nand.py --loader1-boot \
  firmware/S5m2_V37.bin work/dec/all work/stock-fidelity/v37-loader1.raw
python3 emulator/tests/stock-boot.py --loader1-only --loader1-control --loader1-ddr \
  --require-handoff --loader1-seconds 20 --menu \
  --nand work/stock-fidelity/v37-loader1.raw \
  --loader1 work/nand/plain/loader1.bin \
  --micon-sram artifacts/ram/s5m2_sram_08400000.bin --micon-status 000000
```

### 4.3 备份与回滚点

| 项 | 值 |
|---|---|
| 备份目录 | `~/emuupdate-backup-20261203-135347/` |
| 旧 HEAD | `4e49cbdf7115e14cd5e5e20b3d95c03368f3972e` |
| 新 HEAD | `eeb94698388f577222ee1d5172fad6fa57ca5bf7` |
| 旧 QEMU 二进制 | `~/emuupdate-backup-20261203-135347/qemu-system-aarch64`（103,889,360 B） |
| 旧 `s5m2.c` | `~/emuupdate-backup-20261203-135347/s5m2.c`（242,812 B，215 补丁版） |
| 本地 diff | `~/emuupdate-backup-20261203-135347/local-changes.patch`（477,409 B） |
| git stash | `stash@{0}: On main: pre-update-20261203-135347` |

### 4.4 注意点

- **origin 是 `ghfast.top` 镜像**（209 上之前配的），fetch 正常。
- **`patch` 和 `libjpeg` 都已存在**：`GNU patch 2.8`、`pkg-config --exists libjpeg` OK，所以 build.sh 的新依赖不需要额外 apt。
- **旧 215 补丁没有重新应用**：它已 stash。新版 `s5m2.c` 自带传感器同步/SG 时序模型，旧帧中断补丁大概率不需要；但报告 221 的自定义脚本如果依赖它，需要另测（见 ⑧）。
- **服务单元没有动**：`systemctl is-enabled s5m2-emulator` 现在是 `disabled`，`is-active` 是 `inactive`。之前 166 部署时是 enabled/active；本次只更新 QEMU，没有改服务状态。要开 VNC 需手动 `sudo systemctl start s5m2-emulator`。
- **209 的 QEMU 源码树里有一份本地 `hw/arm/uboot.c`**（12-02 22:45，之前 U-Boot 验证留下的），`hw/arm/meson.build` 里还留着一行 `arm_ss.add(files('uboot.c'))`。所以 `-machine help` 会多一个 `uboot-s5m2`；这**不是本次仓库更新的内容**，也不影响 `s5m2` 机器。

---

## ⑤ 编译结果

### 5.1 结果

| 项 | 值 |
|---|---|
| 构建命令 | `S5M2_BUILD_JOBS=24 ./emulator/build.sh` |
| 编译 target | 147 个（增量） |
| 结果 | **成功**，无 error |
| QEMU 版本 | `QEMU emulator version 9.2.4` |
| 机器列表 | `s5m2`（Panasonic DC-S5M2 / Milbeaut M20V / sc2006）；另有本地残留的 `uboot-s5m2` |
| 新二进制 | `work/qemu-s5m2/build/qemu-system-aarch64`，104,178,808 B |
| 新二进制 sha256 | `ecb4c4717d9e2d6d6e2c3a772321f5f1ebcb9313c07dec7ec824b59f982e4ad0` |
| 旧二进制 | 103,889,360 B，sha256 `a0759bcf2b8a11425b8b9e3e7acee171267485293bd38d20c94f071d073f0709` |
| 用时 | 约 1 分钟（13:53:47 备份 → 13:54 编译完成） |
| 完整日志 | `work/emuupdate/209/backup/build.log` |

### 5.2 编译过程中没有遇到的问题（记录备查）

- `patch` 缺失：无，GNU patch 2.8 在。
- `libjpeg` pkg-config 缺失：无，`LIBJPEG_OK`。
- 新头文件找不到：无，build.sh 的 11 文件列表已包含全部新头。
- meson 重新配置：ninja 自动触发，未报错。

### 5.3 唯一需要说明的“多出来的机器”

`-machine help` 里的 `uboot-s5m2` 来自 209 本地 `work/qemu-s5m2/qemu-9.2.4/hw/arm/uboot.c`，不是 `emulator/qemu/` 仓库文件；仓库的 `build.sh` 只管 `s5m2.c`/`s5m2-jpeg.c` 那条 meson 行。因此：

- 它不影响 `s5m2` 机器的编译和测试；
- 它也不会随 `git pull` 更新；
- 若想得到“干净的新 QEMU”，要么删掉本地 `hw/arm/uboot.c` 和 meson 那行再 `build.sh --configure`，要么用 `vendor/qemu-9.2.4.tar.gz` 重新解一棵源码树。

---

## ⑥ 测试结果

### 6.1 冒烟与 UART

| 测试 | 命令 | 输出 | 结果 |
|---|---|---|---|
| 裸机冒烟 | `./emulator/run.sh --smoke` | `S5M2 MACHINE BOOT OK` | **PASS** |
| UART 模型 | `./emulator/run.sh --uart-test` | `UART MODEL OK` | **PASS** |

两条都顺带打印了新的机身电池采样：`body battery sample = 840 (SoC ADC2 and Micon ADC3)`。

### 6.2 camera 模式冷启动

```bash
S5M2_LOG=~/emuupdate-backup-20261203-135347/camera-uart.log \
  ./emulator/run.sh --camera-ui --display none --timeout 160
```

- QEMU 参数：`-M s5m2 -m 4041M -smp 4`，V3.7 kernel + `work/nand/v37-rebuilt.raw` + 默认 SD 卡。
- 160 秒窗口内 UART 出现 **`PSM: … bootup done`**（1 次），没有 `ASSERT`，**PASS**。
- 说明：这次只验证“冷启动到应用 bootup”，没有重做 221 的完整首屏像素比对；首屏/菜单的更强证据见 6.3 的 Loader1 截图。

### 6.3 新能力：原厂 Loader1 启动到相机菜单（重点）

命令见 4.2 第 6 步。结果：

```text
loader1: stock code installed the vector at 0x8400000; RTOS handoff and
decompressed application startup verified; stock LCD menu verified;
last sampled PC 0x10f942b98
```

`handoff.txt` 的逐项证据：

| 检查 | 结果 |
|---|---|
| Loader1 释放点 | `0x08201e38`（原厂释放从核指令） |
| RTOS 入口 | `0x40f926000` 命中 |
| 应用启动任务 | `0x11d161060` 命中 |
| guest 解压应用 | `0x225c580` 字节，SHA-256 `ab9e862d6f1010f7d9b77c94a2aee02a0f0445816ac7a7afb9f9eb57ef203ceb` |
| 多核握手 | `0xbeefcafe` @ `0x0840fff0` |
| 原厂菜单 | 已截图（960×640），`stock-menu.ppm` |
| 最后采样 PC | `0x10f942b98`（已在原厂菜单代码里） |

菜单截图（原厂 `Image Quality 1` 页，Exposure Mode = P）：

![原厂 Loader1 启动后进入相机菜单](../images/256-stock-loader1-menu.png)

> 这是本次更新最有说服力的能力：**从 NAND 里的原厂 Loader1 开始，四核、DDR 训练、Micon 应答、U-Boot、Linux、RTOS、原厂菜单全链路跑通**。旧版（4e49cbdf）只能从宿主直接装 kernel/RTOS，没有这条“像真机一样冷启动”的路径。

### 6.4 QTest 矩阵（新增/扩充）：15/15 PASS

在 `~/s5m2-emulator` 下逐个执行，结果如下（完整日志 `work/emuupdate/209/qtests.log`）：

| # | 测试 | 覆盖 | 结果 |
|---:|---|---|---|
| 1 | `loader1-dramc.py` | 4 个 DRAMC 通道 init/access/command/reset | PASS |
| 2 | `loader1-camera-clock.py` | 相机时钟读回、字段保持、PMU 完成、复位 | PASS |
| 3 | `loader1-nand-window.py` | NAND 读/写在 2 GiB bank 间隔离、SRAM、复位 | PASS |
| 4 | `sd-dma-window.py` | 两张 SD 卡的 DDR 窗口、低段恢复、PSCI | PASS |
| 5 | `nand-writeback.py` | NAND 进程内写、写回、线程 IRQ | PASS |
| 6 | `sen-raw-frames.py` | 四路 SEN 写通道、每行编码 DDR、原子拒绝、INTID 180 | PASS |
| 7 | `tdnr-frames.py` | SG 时钟、SSG 计数器、VMI、4 种 TDNR 布局、精确 DMA、中断、边界 | PASS |
| 8 | `statistics-frames.py` | 48×36 BM、64×64 BM+AEBM、INTID 199、W1C、负例 | PASS |
| 9 | `shutter-position.py` | 快门归位、电机、行程、GPIO、EXIU 边沿 | PASS |
| 10 | `imaging-timers.py` | 相机 timer 分频、单次/周期中断、冷复位 | PASS |
| 11 | `image-spi.py` | SPI0 TX DMA、寄存器宽度、IRQ、边界、复位 | PASS |
| 12 | `bis-queues.py` | 防抖 APU 命令/应答队列、回绕、背压、复位 | PASS |
| 13 | `body-battery.py` | SoC ADC2/Micon ADC3/手柄三路电池采样 | PASS |
| 14 | `isp-registers.py` | B2R/TDNR、SRO/LTM/R2Y/CNR DMA、STU/LDCHA、IPU/DCE、SEN.P2M、SLVS-EC、W1C | PASS |
| 15 | `loader1-ddr-phy.py` | **3 种原厂训练配置、双 PHY 独立通道、ACK、坏 IMEM** | PASS |

> 第 15 个测试第一次跑失败，原因是 `--program` 传错：我传了 `work/stock-fidelity/v37-loader1.raw`（Loader1 启动用 NAND），它解析出的 training phase 不是 3。正确参数是 **`--program work/nand/plain/program.bin`**：
>
> ```bash
> python3 emulator/tests/loader1-ddr-phy.py --program work/nand/plain/program.bin
> # Three stock training configurations, independent channels,
> # incomplete ACK and corrupt IMEM checked.
> ```
>
> 这不是代码问题，是测试输入选择问题；换对输入后 15/15 全过。成功输出单独存档：`work/emuupdate/209/loader1-ddr-phy-ok.log`。

### 6.5 没有验证/不能验证的

| 项 | 状态 | 原因 |
|---|---|---|
| 快门生成新 JPEG | ✗ 仍未通过 | 仓库 HEAD 的 `docs/development-notes.md` 仍写「空卡仍无新 JPEG」；本次只到 DCE 空闲状态，JPEG 编码入口未到达 |
| 原厂菜单安装 V3.7（V3.6→V3.7） | ○ 未测 | 需要 V3.6 原版包 + 卡镜像 + 写回 NAND；本次时间盒内未跑 |
| 8 GiB / 6 GiB 映射 | ✗ 不支持 | 代码上限 4041 MiB |
| `camera-ui.py` 完整按键/像素回归 | ○ 未测 | 已在 Loader1 `--menu` 做了更强路径；没有重跑 221 的全部按键序列 |
| 服务（VNC）恢复 | ○ 未做 | 单元当前 disabled/inactive，未擅自改服务状态 |

---

## ⑦ 新增的能力（怎么用）

### 7.1 原厂 Loader1 冷启动（最重要的新能力）

**能做什么**：不经过宿主直接装 kernel/RTOS，而是从 `work/nand/plain/loader1.bin`（原厂 Loader1 分区，去掉 2 KiB 容器头）从 SRAM `0x08200000` 开始执行；由 guest 自己完成 DDR 训练、从 NAND 取 RTOS 组件、释放从核、启动 U-Boot/Linux，最后进入原厂菜单。

**完整命令**：

```bash
cd ~/s5m2-emulator

# 1) 准备 V3.7 运行材料（首次或 NAND 缺失时）
python3 emulator/tools/prepare-runtime.py

# 2) 生成 Loader1 启动用 NAND（需要原版 V3.7 更新包）
mkdir -p work/stock-fidelity
S5M2_PLAIN_CACHE=work/nand/plain python3 emulator/tools/v37-nand.py --loader1-boot \
  firmware/S5m2_V37.bin work/dec/all work/stock-fidelity/v37-loader1.raw

# 3) 启动并自动走完首次设置，进原厂菜单
python3 emulator/tests/stock-boot.py --loader1-only --loader1-control --loader1-ddr \
  --require-handoff --loader1-seconds 20 --menu \
  --nand work/stock-fidelity/v37-loader1.raw \
  --loader1 work/nand/plain/loader1.bin \
  --micon-sram artifacts/ram/s5m2_sram_08400000.bin --micon-status 000000
```

- 想自己按键操作：去掉 `--menu`，加 `--observe`（需要图形窗口；无窗口环境用 `--menu`）。
- 想验证卡回放：加 `--playback`（默认卡槽 1 有 `DCIM/100_PANA/P1000001.JPG`）。
- 证据目录：`work/stock-fidelity/run-*/loader1/`（`result.txt`、`handoff.txt`、`stock-menu.ppm`、`uart.log`、`instructions.trace`）。
- 注意 `stock-boot.py` 用 `-snapshot`，**NAND/SD 写入不落盘**；要保留写入需另起可写实例/写回模式。

### 7.2 传感器/静照管线模型（SEN/TDNR/SRO/LTM/DCE/R2Y/CNR）

**能做什么**：在寄存器/DMA/中断层验证原厂静照管线的每一段，不再只是“黑盒看屏幕”。

| 模块 | 模型能力 | 相关测试 |
|---|---|---|
| SEN RAW | 四路 P2M/PWCH、2012 行、每行 `0x3e00`、地址转换、INTID 180 | `sen-raw-frames.py` |
| TDNR | 两平面高地址 DMA、4 种尺寸/布局、精确字节、完成中断 | `tdnr-frames.py` |
| SRO | 类别 2 地址转换、PRCH/PWCH/P2M、AKICK、TOP VDF、两轮窗口 | `isp-registers.py` |
| LTM | 两路/两窗口、双平面写回、INTID 173/174 | `isp-registers.py` |
| STU/LDCHA | 网格传输、`0x3f000` 全尺寸、INTID 380 | `isp-registers.py` |
| DCE | 四核版本/复位/空闲状态、恒等校正 DMA、INTID 149 | `isp-registers.py` |
| R2Y | 两路读写通道、12 位→10 位打包、完成位 | `isp-registers.py` |
| CNR | 四路离线搬运、按模式裁行、完成位 | `isp-registers.py` |
| 统计 | BM/AEBM DMA、INTID 199 | `statistics-frames.py` |

**实测示例**（QTest 打印）：

```text
PASS four SEN writers, every encoded DDR row, atomic rejection and INTID 180
PASS: SG clocks, SSG counter, VMI scan positions, four TDNR layouts, exact DMA,
      interrupts, reset and bounds
PASS: F_B2R/TDNR, SRO/LTM/R2Y/CNR DMA, STU/LDCHA DMA, IPU/DCE, SEN.P2M,
      frame configuration, zoom ports, reset, IEFW SRAM, buffer readers,
      sensor PHY, SLVS-EC and sensor W1C.
```

> 边界：这些测试用的是构造的测试帧/网格/统计值，证明“DMA 搬对了、寄存器/中断对了”，**不等于原厂从空卡拍出了一张 JPEG**。仓库 HEAD 自己也还写着「空卡仍无新 JPEG」。

### 7.3 V3.6 启动与 V3.6→V3.7 原厂升级流程

```bash
python3 emulator/tools/prepare-v36.py /path/to/S5m2_V36.bin work/v36

# 直接启动 V3.6
./emulator/run.sh --kernel work/v36/kernel.bin --camera-ui --dtb work/v36/camera.dtb \
  --rootfs1 work/v36/rfs1.image --rootfs2 work/v36/rfs2.image \
  --rtos work/v36/rtos.bin --rtos-payload work/v36/06_compress_pr.bin \
  --nand-raw work/v36/nand.raw

# 用原厂菜单升级到 V3.7，再写回 NAND
cp work/v36/nand.raw work/update-nand.raw
./emulator/run.sh --kernel work/v36/kernel.bin --camera-ui --dtb work/v36/camera.dtb \
  --rootfs1 work/v36/rfs1.image --rootfs2 work/v36/rfs2.image \
  --rtos work/v36/rtos.bin --rtos-payload work/v36/06_compress_pr.bin \
  --nand-raw work/update-nand.raw --nand-writeback --sd-image /path/to/v37-card.raw

# 升级后从 NAND 启动
./emulator/run.sh --camera-ui --nand-raw work/update-nand.raw --boot-from-nand
```

> 这条路径本次没有跑；命令来自新版 `emulator/README.md`，依赖新工具 `prepare-v36.py`/`prepare-nand-boot.py` 和 `--boot-from-nand`。

### 7.4 默认 SD 卡与机背输入面板

- `--camera-ui`/`--camera` 默认在卡槽 1 插一张 4 GiB FAT32 SDHC（`work/sd/slot1.raw`），首次创建时放一张回放样图；`--no-card` 空卡槽，`--sd-image`/`--sd-image2` 指定自己的卡。
- 机背输入面板是 macOS 的 Swift app（`emulator/rear-controls/`）：半按/全按快门、回放、Q、MENU/SET、DISP.、取消/删除、四向按压；通过 QMP 连接 Loader1 观察窗口。Linux 上不适用，但 `rear_input.py` 的逻辑可参考。
- 新的 `observe-camera.py --isp-wait` 可读第一组工作结构的 PWCH/TDNR 掩码和 TDNR 两通道的尺寸/格式/地址/步长。

### 7.5 DDR PHY 与训练记录：**能看记录，但不是真机校准结果**（重点回答）

#### 7.5.1 模型到底做了什么

`emulator/qemu/s5m2-loader1-ddr.h` 的注释和实现：

- 两个 PHY 通道：`0x10000000` / `0x10800000`，各 `0x800000`；`0x11000000` 是广播窗口。
- 窗口内偏移：IMEM `0x140000`（16,384 words）、DMEM `0x150000`（`0x344`/`0x2b6` words）。
- 模型用 SHA-256 比对 guest 写入的 IMEM+DMEM，识别 **3 种原厂训练配置**：
  ```
  IMEM 03c4e494…  DMEM 640f250b…  (0x344 words)
  IMEM 03c4e494…  DMEM 1e65b990…  (0x344 words)
  IMEM d2d5ea78…  DMEM ba0f2715…  (0x2b6 words)
  ```
- 识别成功 → 邮箱返回 `0x7`；失败 → `0xff`。就这些。
- **不模拟 PMU 指令、不模拟模拟校准**；`CSRs returned from the trained PHY retain their guest-written values`。
- 四个 DRAMC 通道（`0x11800000` 起，`0x800000` stride）也只做 init/access/command/update/reset 的寄存器序列，没有 rank/size/容量解码。

#### 7.5.2 实测：3 个训练阶段 × 2 个 PHY

Loader1 那次跑的 UART 日志里有 6 条：

```text
s5m2: functional DDR PHY0 training mailbox 0x7 (IMEM 16384, DMEM 836 words)
s5m2: functional DDR PHY1 training mailbox 0x7 (IMEM 16384, DMEM 836 words)
...（第 2 阶段，同样 0x7）
...
s5m2: functional DDR PHY0 training mailbox 0x7 (IMEM 16384, DMEM 694 words)
s5m2: functional DDR PHY1 training mailbox 0x7 (IMEM 16384, DMEM 694 words)
```

即 **3 个阶段 × 2 个 PHY = 6 次训练完成，全部 `0x7`**。这是“训练流程被走通”的证据，不是“训练结果”的证据。

#### 7.5.3 训练记录可以 dump，而且格式完全对得上

Loader1 会在 `0x4_80000000` 组装 0x65F8 字节的记录。我们在一次 Loader1 运行中（暂停后）用 QMP dump 了它：

```python
# 在 stock-boot.py 的 QMP action 里，等价于：
qmp("pmemsave", val=0x480000000, size=0x65F8, filename="dr_record.bin")
```

记录结构（与报告 251 完全一致）：

| 偏移 | 长度 | 内容 | 本次 dump |
|---|---:|---|---|
| `0x0000` | 9 B | `MILBEAUT\0` | ✅ |
| `0x0008` | `0x6C` | 27 个 PHY 寄存器的低/高 16 位 | 60 B 非零 |
| `0x0074` | `0x1204` | 0x902 镜像低半 | 低+高两段合计 2,152 B 非零 |
| `0x1278` | `0x1204` | 0x902 镜像高半 | 同上 |
| `0x247C` | … | 0xFF 填充 | ✅ 0xFF |
| `0x4000` | `0x25F8` | 0x4BF 条自描述表（`u32 index + u16 low + u16 high`） | ✅ 1,215 条 |
| `0x65F8` | 结束 | — | ✅ |

用真机记录解析器 `work/ddrtrain/ddrtrain_parse.py` 解析：

```text
签名: OK   记录完整(>=0x65F8): True   自描述表: True
① 0x6C 时序结构体：27 项，值如 0x54003=0x0E88, 0x54019=0x3666, 0x54033=0xF036…
② 0x902 PHY 镜像：2306 个，非零 722，不同值 165
③ 分块：没有发现连续的 0/FF 空块 → 各实例难以用空块区分
④ 0x4BF 表：1215 条，index 0x43…0x190208，value=0 的 612 条，value=FF 的 0 条
   基址投票：base=0x08FFE0 rate=0.98（表与镜像自洽）
```

两次独立冷启动的 `dr_record.bin` **逐字节相同**（sha256 `0db80b75…`），符合“模型/库存数据确定性”的预期。

#### 7.5.4 为什么说“不是真机校准结果”

三条证据：

1. **模型源码直接说明**：不做 PMU/模拟校准，训练结果只有 `0x7`/`0xff`；PHY CSR 读回的是 guest 写入值。
2. **QTest 的边界**：`loader1-ddr-phy.py` 只验证“3 种配置能识别、双通道独立、ACK 不完整、坏 IMEM 返回 0xff”，没有任何“训练后读校准值”的断言。
3. **实测对照**：按解析器假设的 0x902 镜像基址（寄存器 index `0x54800` → 字节 `0x10152000`）dump 模拟 PHY 的 CSR 窗口，**全零**；而记录里的 0x902 镜像有 2,152 个非零字节。也就是说，记录里的值不是从这块模拟 PHY 的实时寄存器读出的，更像是 Loader1 从 NAND/SRAM 的库存训练表写出的模板（◇，具体来源还可再比对 `hm_c_ddr.bin`/`hm_d_ddr.bin`）。

所以：

| 问题 | 模拟器能不能回答 |
|---|---|
| 训练记录长什么样、格式对不对 | ✅ 能。dump + 解析都通过，1,215 项、0x4BF 表、MILBEAUT 全对 |
| Loader1 训练流程走没走通 | ✅ 能。3 阶段 × 2 PHY，全 `0x7` |
| 真机训练出了几个 rank / 每 rank 容量 | ❌ 不能。模型不计算、不校准，记录值是库存/回显 |
| 8 GiB 最后 2 GiB 为什么不可见 | ❌ 不能。DRAMC 模型没有 rank/size/decode |
| 训练时序/握手/异常路径 | ✅ 能。QTest 覆盖 3 配置、ACK、坏 IMEM、双通道 |

**要拿真机训练结果，仍然只有两条路**：

1. 真机侧按报告 251 的 `d48train.py` 读 `0x4_80000000`（NAND partition 1 sector 0 的 0x65F8 记录）；
2. 把 PHY 微码/模拟校准也建模（工作量大，本次仓库没做）。

#### 7.5.5 想自己 dump 记录怎么做

在 `stock-boot.py` 的 Loader1 QMP action 里，暂停后：

```python
qmp("stop")
qmp("pmemsave", val=0x480000000, size=0x65F8, filename="dr_record.bin")
```

或者用 `emulator/tests/s5m2_qtest.py` 的 `machine()` + `pmemsave` 自己写 10 行脚本。注意：

- `stock-boot.py` 默认 `-snapshot`，NAND/SD 写入不落盘；记录只在 DRAM 里，**必须在 QEMU 退出前 dump**。
- `loader1-ddr-phy.py --capture <128 KiB SRAM>` 是另一件事：它拿真机 `0x08200000` 的 128 KiB SRAM dump 来核对 1,215 个 retention CSR **地址**是否与库存脚本一致，不读值，也不产生训练结果。本次没有这份 128 KiB 真机 capture，所以 `--capture` 没跑。

---

## ⑧ 如果失败：回滚步骤

本次没有失败，但回滚点完整保留。需要回到更新前时：

```bash
cd ~/s5m2-emulator

# 1) 停掉可能在跑的 QEMU（按需）
pkill -f 'qemu-system-aarch64.*-M s5m2' || true

# 2) 回到旧 commit
git reset --hard 4e49cbdf7115e14cd5e5e20b3d95c03368f3972e

# 3) 可选：恢复 215 的本地补丁（会和新版文件冲突，谨慎）
git stash list                       # stash@{0}: pre-update-20261203-135347
# git stash pop                      # 有冲突就手动处理，或直接用备份文件覆盖
cp ~/emuupdate-backup-20261203-135347/s5m2.c emulator/qemu/s5m2.c
cp ~/emuupdate-backup-20261203-135347/run.sh  emulator/run.sh

# 4) 重建旧版
S5M2_BUILD_JOBS=24 ./emulator/build.sh

# 5) 若重建也失败，直接恢复旧二进制
cp ~/emuupdate-backup-20261203-135347/qemu-system-aarch64 \
   work/qemu-s5m2/build/qemu-system-aarch64
```

注意：

- 新补丁（`arm-board-smc.patch`、`arm-gic-sgi1r.patch`）已经打进 `work/qemu-s5m2/qemu-9.2.4` 源码树；`git reset` 不会自动撤销它们。它们是**增量**补丁，旧 `s5m2.c` 不用新字段，保留不影响编译；想彻底干净就删掉 `work/qemu-s5m2/qemu-9.2.4` 重新解包。
- 新版头文件（`s5m2-loader1-*.h` 等）也会留在 QEMU 源码树里；旧 `s5m2.c` 不引用它们，不影响。
- 旧的 215 帧中断补丁在 `stash@{0}` 和备份 `s5m2.c` 里都有；如果 221 的自定义脚本必须用它，先确认新版原生传感器同步是否已覆盖需求，再决定是否 pop。

---

## 附录：本次产物

| 路径 | 内容 |
|---|---|
| `work/emuupdate/update209.sh` | 209 一键更新脚本（备份→fetch→diff→stash→ff→build→test→回滚） |
| `work/emuupdate/209/update.log` | 本次 209 更新完整日志（14,647 B） |
| `work/emuupdate/209/backup/diffstat.txt` | 49 文件 diffstat |
| `work/emuupdate/209/backup/new-commits.txt` | 53 条新 commit |
| `work/emuupdate/209/backup/build.log` | 编译日志（14,564 B） |
| `work/emuupdate/209/backup/camera-uart.log` | camera 冷启动 UART（含 `bootup done`） |
| `work/emuupdate/209/backup/test-loader1.log` | Loader1 测试摘要 |
| `work/emuupdate/209/qtests.log` | 14 个 QTest 通过 + 第 15 个用错 `--program` 的失败记录 |
| `work/emuupdate/209/loader1-ddr-phy-ok.log` | 用正确 `--program work/nand/plain/program.bin` 后的 PASS 输出 |
| `work/emuupdate/209/loader1/result.txt` / `handoff.txt` | Loader1 结果与交接哈希 |
| `work/emuupdate/209/loader1/stock-menu.ppm` | 原厂菜单 960×640 原始截图 |
| `images/256-stock-loader1-menu.png` | 菜单截图（报告用） |
| `work/emuupdate/209/probe2/dr_record.bin` | 模拟器里 dump 的 0x65F8 DDR 训练记录 |
| `work/emuupdate/209/probe/dr_record.parse.txt` | 用真机解析器解析该记录的完整输出 |
| `work/emuupdate/commits.txt` | 55 条 commit（含基线前两条） |

---

**结论：209 已更新到 `eeb94698` 并验证可用；新增的原厂 Loader1/DDR PHY/静照管线能力可以开始用；8 GiB 仍不支持，DDR 训练记录能 dump 但不是真机校准结果。**
