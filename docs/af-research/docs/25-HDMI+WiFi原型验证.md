# HDMI + Wi-Fi 原型验证（无相机采集卡环境）

> 日期：2026-11-30  
> 目标：先把「HDMI 帧源 + NanoTrack + Wi-Fi touch AF」这条链路在 Mac 上跑通，再等相机/采集卡接上做真机验证。

## 1. 架构

```
HDMI 采集卡 / 视频文件
  → Mac 帧源
  → NanoTrack 单目标跟踪
  → Wi-Fi cam.cgi：
       afmode=aftracking
       touch(x,y)（首次/偏差大/间隔足够）
  → 相机原生 Tracking/DFD/相位
```

不经过 USB PTP，不占用 USB Tether。

## 2. 新增代码

### hdmi_wifi_demo.py

- 支持 `--video`（视频文件）或 `--capture-index`（UVC 采集卡）；
- 用户给定初始 ROI；
- NanoTrack 跟踪；
- 目标中心 → 0..1000 坐标；
- 首次/偏差 ≥70/1000/间隔 ≥1s 时 Wi-Fi tap；
- 退出 release；
- 支持 `--headless`、输出 mp4。

### hdmi_capture_probe.py

- 扫描/测试 UVC 采集卡；
- 打印分辨率/FPS；
- 保存首帧；
- 用于确认 macOS 是否识别采集卡。

## 3. 模拟器联调结果

用 LUMIX 开源模拟器代替相机，用舞蹈视频代替 HDMI：

```text
source 856 480 roi (500,140,170,280)
wifi connect: ok
set_tracking: ok
tap 0 632.0 603.1
release: touchafrelease / touchafaerelease / touch_af_cancel 全部 ok
frames 120 mean_ms 3.12 taps 1
```

说明：

- HDMI 帧源 → NanoTrack → 坐标 → Wi-Fi tap → release 全链路逻辑可用；
- NanoTrack 约 3ms/帧；
- 这次目标移动较小，只触发 1 次 tap（阈值70/1000）。

## 4. 当前环境问题

刚扫描本机：

```text
OpenCV: not authorized to capture video (status 0)
```

macOS 还没有给 Terminal/Python 摄像头权限，所以采集卡即使插上也不会被 OpenCV 打开。

需要：

1. 系统设置 → 隐私与安全性 → 相机；
2. 给 Terminal / Python / 运行脚本的 App 打开权限；
3. 重新运行 `hdmi_capture_probe.py --scan 0-5`。

当前也还没有检测到相机 HDMI 或采集卡设备。

## 5. 真机验证步骤

1. 采集卡插 Mac；
2. 相机 HDMI → 采集卡；
3. 相机：
   - HDMI Info Display = OFF；
   - 4K30 全画幅 / 1080p30 全画幅（PDAF 模式）；
   - 不插 USB Tether；
4. 相机 Wi-Fi 遥控打开，Mac 连相机 Wi-Fi；
5. 运行：

```bash
python hdmi_capture_probe.py --scan 0-5
python hdmi_wifi_demo.py --capture-index <N> \
  --roi x,y,w,h \
  --wifi-ip <相机IP> \
  --frames 300
```

## 6. 需要实测的指标

- 采集卡实际分辨率/FPS；
- 采集端到端延迟；
- Wi-Fi HTTP tap 延迟；
- 相机 touch 是否触发 Tracking；
- 目标移动时 tap 频率是否足够；
- 相机原生 Tracking 的抽动/丢失；
- 与 USB PTP 路线对比。

## 7. 结论

- HDMI+WiFi 原型链路已跑通（模拟器 + 视频源）；
- 缺的是：真实采集卡、相机 HDMI、Wi-Fi 配对；
- 下一步只差硬件连接和权限设置。

> 这条路线不依赖 USB PTP，是当前最接近“相机原生 Tracking + AI 只种点”的方案。
