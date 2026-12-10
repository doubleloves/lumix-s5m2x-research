# lensmodel — 真实镜头固件 + 最小镜头模型（报告 222 产物）

## 这里有什么

```
fw/                     官方镜头固件（10 个型号，ZIP 原包 + 解包后的 .plf）
s5m2_lensmodel.c        改造后的 QEMU 机器模型（CSIO FIFO / 回显 / trace）
patch_echo.py           生成 s5m2_lensmodel.c 的补丁脚本（CSIO FIFO + 回显）
patch_gpio.py           追加镜头 GPIO 读写 trace
run_trace.sh            启动 + 等 bootup done + 抓 trace（服务器用）
start_run.sh            只启动，不等 UI
full_test.sh            启动 + setup_ui + 截图 + OSD
collect9.py             gdb Z1 断点抓 8 字节发送帧（x0 描述符）
rxwatch3.py             RX 缓冲读观察点 → 定位解析函数
gread.py / gwrite.py    读/写 guest 内存（状态结构、代码补丁）
gpatch.py               强制 attached 的代码补丁（本轮未成功）
halprobe.py             在镜头 HAL 入口 dump 描述符
echoshot-01-timezone.*  回显模式下的“The lens is not attached properly”对话框
frames.txt              相机发出的前 18 个 8 字节帧（trace 重组）
```

## 结论（详见 `analysis\222-镜头模型与AF跑通.md`）

- 真实镜头固件下载成功，`.plf` 为明文 Cortex-M Thumb，但它是**部分更新镜像**：
  运行时命令任务（`CMD_TSK`）在 `0x10xxxxxx`，不在镜像内 ⇒ 抄不到串口协议。
- 相机侧确认镜头走 **CSIO8 @0x0DE00000**，8 字节帧 `00 00 CMD16 DATA32`；
  “镜头已装”由命令 `0x1886` / `0x02A5` 的应答决定（`0x11D17F230`）。
- 最小模型（CSIO 收/发队列 + 请求回显）仍被相机判“镜头未装”，AF 未跑起来。

## 复现（服务器 192.168.5.209）

```bash
# 1) 增量编译（把 s5m2_lensmodel.c 放到 QEMU 源码树）
cp s5m2_lensmodel.c ~/s5m2-emulator/work/qemu-s5m2/qemu-9.2.4/hw/arm/s5m2.c
cd ~/s5m2-emulator/work/qemu-s5m2/build && ninja qemu-system-aarch64

# 2) 启动（回显模式）
S5M2_LENS_LOCKED=1 S5M2_LENS_ECHO=1 S5M2_CSIO_TRACE=1 ./launch2.sh echo1

# 3) 过首屏（会在时区页被镜头对话框挡住）
python3 ~/emufirst/setup_ui.py /tmp/qmp-lens-echo1.sock --screen-dir /tmp/shots
```

## 合规

固件来自松下官方公开下载；不含任何密钥/凭据；只动模拟器，不碰真机。
