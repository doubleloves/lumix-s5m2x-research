# 13 · 普通模式 USB/PTP 只读实测

> 相机：DC-S5M2X V2.7，普通模式（非服务模式），USB 连接 PC。
> 方法：Windows PnP + pyusb/libusb 读设备/配置/端点描述符；最小 PTP 会话发 OpenSession → GetDeviceInfo → CloseSession。
> 仅只读：除会话状态外未写相机、未下载/删除文件、未改设置；序列号已脱敏，不上传。

## 1. USB 描述符

| 项 | 值 |
|---|---|
| VID:PID | `04DA:2382`（普通模式；服务模式是 `04DA:2370`） |
| bcdUSB | `0x0210` |
| 设备类 | 0/0/0（类在接口层） |
| 接口 | class `0x06` / sub `0x01` / proto `0x01`（PTP/Still Image） |
| 配置 1 | bus-powered，`bmAttributes=0x80`，`bMaxPower=250`（500 mA） |
| 配置 2 | self-powered，`0xC0`，0 mA |
| 端点 OUT | `0x01`，bulk，512 B |
| 端点 IN | `0x81`，bulk，512 B |
| 端点 INT | `0x82`，interrupt，64 B，interval=8 |

**端点冲突裁决**：普通模式实测 `0x01/0x81/0x82`；静态 FFS 的 `0x02/0x81/0x83` 是另一模式/复合配置，不矛盾。此前“tether 实测 0x01/0x81/0x82 vs 静态 0x02/0x81/0x83”应记录为**模式差异**，不是描述符错误。

## 2. PTP DeviceInfo（247 B）

| 字段 | 值 |
|---|---|
| StandardVersion | 100（1.00） |
| VendorExtensionID | `0x1C` |
| VendorExtensionVersion | 100 |
| FunctionalMode | 0 |
| Manufacturer | `Panasonic` |
| Model | `DC-S5M2X` |
| DeviceVersion | `2.7` |
| SerialNumber | `<redacted>`（不写入包） |

### OperationsSupported（19）

`0x1001-0x100B`、`0x100F`、`0x1014`、`0x1015`、`0x1016`、`0x101B`、`0x9102`、`0x9103`、`0x9104`。

> 注意：普通模式**没有** 443 里部分 0x94xx 扩展——那些是服务模式/其他 PID 才有；0x91xx 是普通模式厂商操作。

### EventsSupported（20）

`0x4004/0x4005/0x4006/0x4008/0x400C`、`0xC101-C10A`、`0xC201-C205`、`0xC212`。

### DevicePropertiesSupported（1）

仅 `0x5001`（BatteryLevel）。

### ImageFormats（5）

`0x3001`、`0x3006`、`0x300D`、`0x3800`、`0x3801`；CaptureFormats 为空。

## 3. 会话

```
OpenSession(1)      -> 0x2001 OK
GetDeviceInfo       -> 247 B（0x1001）
CloseSession        -> 0x2001 OK
```

GetStorageIDs 首次超时（可能需先清事件端点），未影响 DeviceInfo 结论；下次可先读 `0x82` 事件再发。

### 3.1 文件通道（GetStorageIDs/GetObjectHandles）

```
OpenSession(1)        -> 0x2001
GetStorageIDs         -> 0x2001，2 个存储 0x10000 / 0x20000
GetObjectHandles      -> 0x2006（单存储）/ 0x2013（全存储）
```

⇒ 相机 PC/Tether 模式**不暴露对象句柄**；PTP 文件下载不可用。  
⇒ 要拿 JPEG/RW2，切 **Mass Storage** 模式用盘符，或直接读卡器。

## 4. 对 443 的回填

- USB 端点/配置：`09i-usb` 的静态描述符结论需区分“普通模式 PID 2382”与“服务模式 PID 2370/FFS 复合”；
- PTP 操作码：普通模式 19 条 owner 表，不应与 0x94xx 服务模式表混用；
- DeviceInfo 字段顺序/长度与 09i 的构造器解析一致（StandardVersion=100、VendorExt=0x1C）。

## 5. 复现

```powershell
cd <workdir>
python -m pip install libusb-package
python work\ptp_read.py
```

输出：`work/ptp/{usb_descriptors.txt,deviceinfo.bin,deviceinfo_public.json}`。

## 6. 合规

序列号只在本地 raw `deviceinfo.bin`，公开 JSON/报告已脱敏；无密钥/S9/公网 IP；未写相机、未下载文件。
