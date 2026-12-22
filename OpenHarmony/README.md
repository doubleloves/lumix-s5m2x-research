# LUMIX DC-S5M2X · Linux 6.6 LTS + OpenHarmony 轻量软总线与无线改造

> 面向 **Panasonic LUMIX DC-S5M2X（Socionext SC2006B / Milbeaut M20V，4× Cortex-A53）** 的开源 Linux 6.6.166 LTS 移植、闭源 RTOS 桥接驱动开源重写、QCA9377 无线解锁、轻量 OpenHarmony 软总线控制面（类 LUMIX Lab API）与 SD 卡直传 WebDAV NAS（含飞牛 fnOS / FN Connect HTTPS）工程仓库。

---

## 1. 核心架构与改造亮点

![原厂 Linux 4.19 与本项目 Linux 6.6.166 + OpenHarmony 轻量软总线对比](images/linux-6.6-vs-4.19-advantages.png)

> 对比图：保留 Core 0–2 原厂 RTOS 影像管线，仅升级 Core 3 Linux。数据口径见 [`drivers-and-kernel/README.md`](drivers-and-kernel/README.md) 与项目记录；均为本地 QEMU / 离线验证，尚未上真机。图源：[SVG](images/linux-6.6-vs-4.19-advantages.svg)。


---

## 2. 目录结构

```text
OpenHarmony/
├── README.md                                # 本说明文档
├── LICENSE                                  # GPL-2.0
├── 01-架构与协议调研/                         # OpenHarmony 适配可行性、架构边界与协议调研报告
├── 02-OH-L2主系统与去界面路线/                # OH L2 去界面与双核共存实验记录
├── 03-代码原型与模拟器脚本/                   # 早期 ICC/ICSM/DFS 协议原型与测试脚本
├── 04-外部鸿蒙生态联动/                       # HarmonyOS NEXT 客户端对接与 flow_ptp 方案
├── 05-内核升级与无线驱动重写工程清单.md         # 内核升级与 QCA9377 无线改造工程总表
├── 05-App控制协议与OpenAPI文档.md             # 手机/电脑端类 LUMIX Lab App 控制协议与 OpenAPI 3.0 规范
├── 07-443交付包RTOS与SMU能力深挖总表.md        # 443 的 RTOS/SMU/Micon 可接入能力总表（2026-12-22 晚）
├── drivers-and-kernel/
│   ├── README.md                            # 阶段 1 & 阶段 2 实测验收总表
│   ├── phase1-4.19-wireless/                # 4.19 SDIO 200MHz 解锁补丁与调优配置
│   ├── phase1-rtos-bridge-oss/              # 3 个开源 RTOS 桥接驱动源码（兼容 4.19 / 5.10 / 6.6）
│   ├── phase1-prebuilt-arm64/               # 4.19 预编译验证产物
│   ├── phase2-kernel-5.10/                  # SC2006B / M20V 平台驱动与参考 DTB
│   ├── phase2-oh-services/                  # DSoftBus/HTTP/WebDAV + hdcd-lite、HiChain/KV/HiLog、443 hwmap 等源码
│   └── phase2-prebuilt-k66-arm64/           # Linux 6.6.166 内核、纯净 DTB、约 2.9MB initramfs 与预编译组件
├── tools/
    ├── run-k66-emu-nas.sh                   # 本地 QEMU 一键启动脚本（含 SLIRP 联网与 SD1 挂载）
    ├── lumix-oh-ctl.py                      # macOS / Linux / Windows 配套控制端（发现/参数/下片/LUT/NAS同步）
    └── lumix-dbg.py                         # 统一调试工具（QEMU QMP / SSH / HDC）
└── images/                                  # 对比图与说明图（SVG + PNG）
```

---

## 3. 快速体验（本地 QEMU 模拟器，零硬件风险）

### 前置条件
- 已编译带 `libslirp`（`-netdev user`）的定制 `s5m2` QEMU（默认路径 `~/emu-s5m2x`，可通过环境变量 `EMU_DIR` 覆盖）。

### 启动模拟器
```bash
./tools/run-k66-emu-nas.sh
```
启动后（约 1 秒内核启动 + 10 秒密钥就绪）自动开放以下本地端口：
- `UDP 127.0.0.1:5684`：OpenHarmony DSoftBus 局域网发现
- `TCP 127.0.0.1:37025`：控制面协议（`lumix-oh-ctl.py`）
- `HTTP http://127.0.0.1:8080`：内嵌 REST & 媒体流（浏览器可直接打开 `/api/sd/list`、`/api/params`）

### 使用配套控制端联调
```bash
# 1. 自动发现相机 & 查询拍摄参数
python3 tools/lumix-oh-ctl.py --host 127.0.0.1 discover
python3 tools/lumix-oh-ctl.py --host 127.0.0.1 params

# 2. 浏览 SD 卡照片 & 下载原片
python3 tools/lumix-oh-ctl.py --host 127.0.0.1 sd-list
python3 tools/lumix-oh-ctl.py --host 127.0.0.1 sd-get DCIM/100_PANA/P1000001.JPG /tmp/p1.jpg

# 3. 远程改参数、按快门（经 /dev/icc0 + SGI 15）、推送 .cube LUT
python3 tools/lumix-oh-ctl.py --host 127.0.0.1 set-param iso 800
python3 tools/lumix-oh-ctl.py --host 127.0.0.1 shutter press
python3 tools/lumix-oh-ctl.py --host 127.0.0.1 lut-push /path/to/my.cube

# 4. 直传飞牛 NAS（支持局域网 HTTP :5005 与外网 HTTPS FN Connect :443）
python3 tools/lumix-oh-ctl.py --host 127.0.0.1 nas-sync \
  https://dav.<你的FN-ID>.5ddd.com:443/<可见目录>/LUMIX --user <账号>:<密码>
```

---

## 4. 2026-12-22 晚新增内容

- **443 能力深挖总表**：[`07-443交付包RTOS与SMU能力深挖总表.md`](07-443交付包RTOS与SMU能力深挖总表.md) — 汇总 CCU / PMU / VIF / DISP / HDMI / AVIO / AF/AWB 等 12 组只读硬件遥测入口及 `/dev/mem` 访问边界。
- **`oh_dsoftbus_lite` 扩展**：新增默认全部 OFF 的 9 项 Feature Menu（`GET /api/menu`、`POST /api/menu/toggle`、TCP `MENU_LIST/MENU_SET`）；新增 `GET /api/hwmap`、`/api/telemetry`、`/api/samgr`、`/api/kv`、`/api/hilog`、`/api/security`、`/api/liveview.mjpeg`、`/api/liveview.jpg`、`/api/gyro/latest` 与 `/dav/` 只读 WebDAV；新增 TCP 命令 `AF_POINT`、`FOCUS_STACK`、`TIMELAPSE`、`REC`、`OSD_SET`、`TELEMETRY`、`FN_BIND`、`WIFI_POWER`、`SD_ARB`、`GYRO_CAPTURE`、`PAIR_REQ`、`AUTH`、`KV_GET/KV_PUT`、`HILOG`、`SD_THUMB`。
- **新增头文件 / 服务**：`oh_feature_menu.h`（默认关闭的 feature 开关）、`oh_hdcd_lite.c`（TCP `8710`：`TARGETS` / `SHELL` / `FILE_RECV` / `FILE_SEND`，由 `hdcd_debug` 开关启停）、`oh_hichain_coap.h`（CoAP + HiChain 配对）、`oh_samgr_kv.h`（Samgr/KV）、`oh_hilog.h`（HiLog 环形缓冲）、`rtos_cap_engine.h`、`rtos_443_hwmap.h`（12 块 `/dev/mem` 只读采集）。
- **工具/文档同步**：`tools/run-k66-emu-nas.sh` 增加 `TCP:8710` 转发与 `/dav/` 提示；`tools/lumix-oh-ctl.py` 增加 `af-point` / `focus-stack` / `timelapse` / `rec` / `osd-set` / `telemetry` / `fn-bind` / `wifi-power` / `sd-arb` / `gyro-capture` 子命令；[`05-App控制协议与OpenAPI文档.md`](05-App控制协议与OpenAPI文档.md) 同步新增命令与端点。
- 已同步更新 `oh_dsoftbus_lite`、`oh_hdcd_lite` 与 `initramfs-s5m2x-k66-clean.cpio.gz` 等预编译产物。**所有 feature 默认 OFF；`/dev/mem` 采集为只读，任何写入仍须按安全边界单独评审与验证。**


### 4.1 真机只读硬件探针与快照（2026-12-22 19:22–19:28）

- 新增 `drivers-and-kernel/phase2-oh-services/s5m2x-hwprobe.c` 与预编译 `s5m2x-hwprobe`（约 1.7 KB 的 freestanding aarch64 探针；`/dev/mem` 以 `O_RDONLY|O_SYNC` 打开、`PROT_READ` mmap，最多读 64 个 u32）；`tools/real-cam-hwprobe.py` 经 USB-C 调试控制台（`04da:2380`）将其送到相机 `/tmp` 执行，按 443 硬件块采集 20 项只读数据并清理 `/tmp`。
- 新增 `real-cam-snapshots/`：[`real_cam_443_20261222_192250.json`](real-cam-snapshots/real_cam_443_20261222_192250.json)、[`real_cam_443_20261222_192406.json`](real-cam-snapshots/real_cam_443_20261222_192406.json)、[`real_cam_confirm_20261222_192829.txt`](real-cam-snapshots/real_cam_confirm_20261222_192829.txt)。原厂 Linux 4.19.124 真机只读结果显示 CCU 50 个 active gate，PMU / AF / AWB / LTM / R2Y / ICC / ICSM 等可读；`0x16484200` 读取触发 Bus error。
- 相应修正 `rtos_443_hwmap.h`：DISP 改读安全地址 `0x1648531C` / `0x16485328`（避开真机 SIGBUS）；`run-k66-emu-nas.sh` 开启 `S5M2_HW_FIDELITY=1` 并使用 3 GiB RAM。
- 同期增强 `oh_dsoftbus_lite`（JSON 清理、`fork/exec` 调用 NAS、零拷贝发送等）、`s5m2x-nas-sync`（MKCOL 缓存、路径边界）、`iefwcpuiccdrv_oss.c`（16 槽与释放清理）；`oh_hdcd_lite` 的 `FILE_RECV` 明确禁止写 `/dev/nvmd*`、`/dev/mtd*`、`/dev/mem`。真机采样全程只读，无 NAND/EEPROM/固件写入。

---

## 5. 安全与合规声明

- **严禁破坏性真机写入**：本项目全部内核与 rootfs 变更均在 QEMU 模拟器内验证；在无 NAND 编程器整片备份或备机前，**严禁直接向真机 `/dev/nvmd0` 写入或覆盖 `loader1` / `program #0 (RTOS)` / `compress_pr`**。
- **不含私有密钥与厂商固件**：本仓库不包含任何机型 AES 密钥、厂商闭源固件二进制镜像或个人账号/服务器凭证。
- **开源协议**：内核驱动与用户态 C 服务采用 **GPL-2.0** 协议发布，详见 [LICENSE](./LICENSE)。

> 公开副本的删减、脱敏与预编译产物说明见 [PUBLISH-NOTES.md](PUBLISH-NOTES.md)。
