# 166 · S5M2 相机固件模拟器 —— 远程部署报告

- 目标机：`<emulator-host>:1022`（用户 `<user>`，主机名 `<host>`）
- 仓库：<https://github.com/wynnmod/s5m2-emulator>
- 部署时间：2026-12-02 01:37–01:56 CST
- 部署目录：`/home/<user>/s5m2-emulator`
- 提交：`4e49cbd`（`main`）

---

## ① 一句话结论

**部署成功，且已做成常驻 systemd 服务在跑。** 它是一个基于 QEMU 9.2.4 的 Panasonic LUMIX DC-S5M2 固件模拟器（命令行程序，**不是 Web 服务、默认不监听任何端口**）；目前 QEMU 已用 4 个 vCPU 跑起 V3.7 原厂固件，LCD 首次开机画面 `Please set the time zone` 已实际渲染出来（见下图），可通过 **SSH 隧道 + VNC** 访问，VNC 握手 `RFB 003.008` 已验证。

![模拟器 LCD 首屏：原厂固件首次开机要求设置时区](../images/166-s5m2-emulator-lcd.png)

---

## ② 机器环境

| 项目 | 结果 |
| --- | --- |
| 系统 | Debian GNU/Linux 13 (trixie)，内核 `6.12.107+deb13-amd64`，x86_64 |
| CPU | Intel Xeon E5-2673 v3 @ 2.40GHz，**24 线程**（12 核 ×2） |
| 内存 | 62 GiB（已用约 6 GiB，可用 56 GiB），Swap 12 GiB |
| 磁盘 | `/dev/nvme0n1p2` 221 G，部署前可用 65 G，部署后可用 63 G |
| init | systemd `running`（可用 `systemctl`） |
| 权限 | `<user>` 可用密码 `[REDACTED]` 提权到 root（`sudo -S` 验证 `uid=0`） |
| 虚拟化 | `/dev/kvm` 存在并可用，但**客户机是 aarch64、宿主机是 x86_64，KVM 用不上**，只能 TCG 纯软件模拟 |
| 外网 | GitHub 直连可用（克隆 441 MB 约 90 秒），两个镜像同样可用 |
| 已装 | git / python3 3.13.5 / gcc / g++ / make / cmake / ninja / curl / wget / fdtput / qemu-system-x86_64 10.0.13 / node |
| 未装 | docker、pkg-config、meson（后两者已补装） |
| 原有端口 | 22、3306、33060、3456、49620、631、8080（未占用 5901） |
| 已有目录 | `/home/<user>/s5m2x`（另一套内核工程，**未改动**） |

---

## ③ 仓库是什么

一句话：**它是「在电脑上跑一台松下 LUMIX DC-S5M2 相机」的 QEMU 固件模拟器**，不是服务端程序。

- **语言/许可**：C，GPL-2.0；仓库 441 MB（`.git` 215 MB）
- **技术路线**：把官方 QEMU 9.2.4 源码打补丁，新增自定义机器 `s5m2`（`hw/arm/s5m2.c`，22 万字节 + `s5m2-jpeg.c`），模拟 Socionext Milbeaut M20V / sc2006 SoC
- **模拟内容**：1 个 Cortex-A53 跑 Linux 4.19.124（squashfs 根文件系统），另外 3 个核跑 T-Kernel RTOS；含 NAND/SD 卡、LCD、ISP、JPEG 编码、GC355 GPU、Micon、按键等板级外设
- **自带资料**：V3.7 原厂更新包（179 MB，切成 3 片）、QEMU 源码（40 MB）、kernel/DTB/两个 rootfs/RTOS 二进制
- **没有**：Dockerfile、docker-compose、requirements.txt、任何 Web 前端

`build.sh` 会自动解包 `vendor/qemu-9.2.4.tar.gz`、把板级模型拷进 `hw/arm/`、改 `meson.build` 链接 `libturbojpeg`，然后 configure（`--target-list=aarch64-softmmu --enable-tcg --enable-vnc --enable-plugins --disable-cocoa`）并 ninja 编译，产物在 `work/qemu-s5m2/build/qemu-system-aarch64`（100 MB）。

**监听端口**：本身不监听。启动脚本有 `--display` 参数，可在 Linux 上用 VNC 输出 LCD 画面（本次即用此方式）。

---

## ④ 部署步骤（可逐条复现）

```bash
# 0) 登录（注意端口 1022）
ssh -p 1022 <user>@<emulator-host>

# 1) 拉代码（GitHub 直连即可，镜像 ghfast.top / ghproxy.net 也验证可用）
cd ~
git clone --depth 1 https://github.com/wynnmod/s5m2-emulator.git
cd s5m2-emulator

# 2) 安装构建依赖（QEMU 9.2.4 + 板级模型所需；python3-distlib 见问题①）
sudo apt-get update
sudo apt-get install -y \
  pkg-config libglib2.0-dev libpixman-1-dev libfdt-dev device-tree-compiler \
  libturbojpeg0-dev libjpeg62-turbo-dev zlib1g-dev liblz4-dev \
  python3-venv ninja-build meson python3-distlib

# 3) 构建（24 并发，约 6 分钟；产物 s5m2 机器已被 QEMU 识别）
S5M2_BUILD_JOBS=24 ./emulator/build.sh
# 期望输出：QEMU emulator version 9.2.4
#          s5m2   Panasonic DC-S5M2 (Socionext Milbeaut M20V / sc2006)

# 4) 生成运行时镜像（拼装 179 MB 固件分片、解出 RTOS 组件、重建 NAND，约 3 分钟）
python3 emulator/tools/prepare-runtime.py
# 产物：work/nand/v37-rebuilt.raw（264 MB）、work/dec/all/06_compress_pr.bin（16 MB）
# 校验：artifacts/ram/SHA256SUMS 与 vendor/SHA256SUMS 全部通过

# 5) 自检
./emulator/run.sh --smoke        # stderr 输出 S5M2 MACHINE BOOT OK
./emulator/run.sh --uart-test    # 输出 UART MODEL OK
./emulator/run.sh --full --timeout 45   # 4.19.124 内核启动到 /sbin/init

# 6) 注册 systemd 服务（内容见下），开机自启 + 立即启动
sudo tee /etc/systemd/system/s5m2-emulator.service >/dev/null <<'EOF'
[Unit]
Description=S5M2 camera emulator (QEMU 9.2.4 + LUMIX V3.7 firmware)
Documentation=file:///home/<user>/s5m2-emulator/README.md
After=network-online.target
Wants=network-online.target
StartLimitIntervalSec=300
StartLimitBurst=5

[Service]
Type=simple
User=<user>
Group=<user>
WorkingDirectory=/home/<user>/s5m2-emulator
Environment=HOME=/home/<user>
Environment=S5M2_LOG=/home/<user>/s5m2-emulator/work/qemu-s5m2/run-service.log
Environment=S5M2_BUILD_JOBS=24
ExecStart=/home/<user>/s5m2-emulator/emulator/run.sh --camera-ui --display vnc=127.0.0.1:1 --qemu-args -monitor none -qmp unix:/tmp/s5m2-ui.sock,server=on,wait=off
Restart=always
RestartSec=15
Nice=10
IOSchedulingClass=best-effort
IOSchedulingPriority=6
TimeoutStopSec=15

[Install]
WantedBy=multi-user.target
EOF
sudo systemctl daemon-reload
sudo systemctl enable --now s5m2-emulator.service
```

---

## ⑤ 运行状态与验证

| 验证项 | 结果 |
| --- | --- |
| 服务状态 | `systemctl is-enabled` → **enabled**；`is-active` → **active (running)** |
| 主进程 | `qemu-system-aarch64 -M s5m2 -m 4041M -smp 4 -display vnc=127.0.0.1:1 ...` |
| 端口监听 | `127.0.0.1:5901`（仅回环），SSH 隧道已实测握手 `RFB 003.008` |
| 资源占用 | CPU 约 129%（4 个 vCPU TCG），RSS 约 907 MB，占内存 1.3% |
| 串口日志 | `work/qemu-s5m2/run-service.log`，含 `PSM: bootup done` |
| QMP 观测 | `QEMU running, 4 CPUs`；`Camera app state = 0x5ac`（文档中的正常状态）；`OSD page = 0x1001`（取景页） |
| LCD 画面 | 960×640，已渲染首屏 `Please set the time zone`（见开头截图），26 种颜色，非全黑 |
| 重启韧性 | `systemctl restart` 后 75 秒内重新回到 `bootup done`，VNC 重新监听 |

串口关键日志节选：

```
[    0.000000] Linux version 4.19.124 ... #1 SMP Thu Jan 22 11:25:10 JST 2026
[    1.337699] VFS: Mounted root (squashfs filesystem) readonly on device 31:0.
[    1.571146] Run /sbin/init as init process
[   33.814505] icc driver version 1.3.0 (major 123)
[   33.861585] icsm driver version 1.3.0 (major 124)
PSM:00038253 [psm_createClientSocket:439]
PSM:00038254 bootup done
Sat Dec 31 23:00:00 UTC 2022
qemu-system-aarch64: info: s5m2: CPU1 -> EL1h trampoline ...
qemu-system-aarch64: info: s5m2: CPU2 -> EL1h trampoline ...
qemu-system-aarch64: info: s5m2: CPU3 -> EL1h trampoline ...
```

---

## ⑥ 访问方式

**没有 Web 界面**。要看相机 LCD，用 SSH 隧道把远端 5901 转发到本地，再用任意 VNC 客户端连 `127.0.0.1:5901`：

```bash
ssh -p 1022 -L 5901:127.0.0.1:5901 <user>@<emulator-host>
# 保持该会话，然后 VNC 客户端连接 127.0.0.1:5901（无密码，仅靠隧道保护）
```

命令行观测（在仓库根目录执行）：

```bash
# 抓 LCD 截图（PPM）
python3 emulator/tools/observe-camera.py /tmp/s5m2-ui.sock --screen /tmp/lcd.ppm
# 读应用/OSD 状态与 CPU 寄存器
python3 emulator/tools/observe-camera.py /tmp/s5m2-ui.sock --osd --cpu 1
```

运维命令：

```bash
systemctl status s5m2-emulator          # 状态
journalctl -u s5m2-emulator -f          # QEMU stderr
tail -f ~/s5m2-emulator/work/qemu-s5m2/run-service.log   # 固件串口
sudo systemctl stop s5m2-emulator       # 停（省 1 个核的 CPU）
sudo systemctl disable --now s5m2-emulator   # 停并取消开机自启
```

---

## ⑦ 遇到的问题与解决

1. **QEMU 构建卡在 `mkvenv: found no usable distlib`**
   Debian 13 的 ensurepip/pip 不带 `distlib`，QEMU 9.2.4 的 `mkvenv` 建虚拟环境时找不到。
   解决：`apt install python3-distlib`，并删掉半成品 `work/qemu-s5m2/build/pyvenv` 后重跑 `build.sh`。

2. **VNC 默认绑到 `0.0.0.0:5901` 且无密码（安全隐患）**
   首次用 `--display vnc=:1` 启动，`ss` 显示公网可达、无认证。这是别人的机器，不能这么裸奔。
   解决：改为 `--display vnc=127.0.0.1:1`，只允许本机，外部走 SSH 隧道；systemd 服务里已固化。

3. **README 以 macOS 为中心**（`brew install`、`--enable-cocoa`、Cocoa 窗口）
   `build.sh` 已对 Linux 做了分支（自动 `--disable-cocoa`），但需要自己补 Linux 开发包；按上面第 2 步装齐即可，无需改代码。

4. **`./emulator/run.sh --full` 会在 ~3.7 秒出现 `NWA ... ASSERT!! nwa_terminate(0)`**
   该模式只给 kernel + 两个 rootfs + RTOS，没有 NAND 存储与相机路径所需的板级参数，固件应用层会断言退出。
   正确路径是 `--camera` / `--camera-ui`（加载 `work/nand/v37-rebuilt.raw`、RTOS 组件、4 核、1 GiB 影像窗口），这也是服务当前用的模式，工作正常。

5. **只能 TCG 软件模拟，速度约 1:1 实时**
   aarch64 客户机跑在 x86_64 宿主上，KVM 无用武之地。实测冷启动到首屏约 40–60 秒，CPU 占约 1.3 核，可接受；若追求速度需要 aarch64 宿主或真实相机。

6. **NAND 镜像是可写的**
   相机里的设置会写回 `work/nand/v37-rebuilt.raw`（所以它的 SHA-256 会变，`prepare-runtime.py` 的校验不再匹配，这是预期行为）。想回到原厂状态重新执行一次 `prepare-runtime.py` 前先删除该文件即可。

7. **GitHub 直连正常**，无需镜像；仍记录了镜像可用性：`ghfast.top`、`ghproxy.net` 均能 `git ls-remote` 成功。

---

## 附：占用的磁盘与产物

| 路径 | 大小 | 说明 |
| --- | --- | --- |
| `/home/<user>/s5m2-emulator` | 1.6 G | 含 `.git` 215 M |
| `work/qemu-s5m2/build` | 365 M | QEMU 构建树 + 100 M 二进制 |
| `work/nand` | 419 M | 重建的 NAND 镜像 |
| `/etc/systemd/system/s5m2-emulator.service` | 1 K | 服务单元 |

全程未改动机器上原有的 `/home/<user>/s5m2x` 工程、未改端口占用、未动防火墙；只新增了上面这些文件和一个 systemd 单元。
