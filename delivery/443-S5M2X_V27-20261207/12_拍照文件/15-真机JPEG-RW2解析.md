# 15 · 真机 JPEG/RW2 只读解析

> 来源：S5M2X V2.7 卡内实拍文件，读卡器拷出；只读，未改文件。
> 文件：`P1074903.JPG`（9,776,640 B）、`P1074777.RW2`（33,309,184 B）。
> 工具：`work/photos/parse_exif.py`（最小 JPEG APP1 / RW2 TIFF IFD 解析）。

## 1. JPEG IFD0

| tag | 值 |
|---|---|
| 0x010F Make | `Panasonic` |
| 0x0110 Model | `DC-S5M2X` |
| 0x0131 Software | `Ver.2.7  ` |
| 0x0132 DateTime | `2026:12:06 13:27:35` |
| 0x8769 ExifIFD | `708`（0x2C4），45 条 |
| IFD1 | `30776`（0x7838） |

## 2. ExifIFD（关键）

| tag | 值 |
|---|---|
| 0x829A ExposureTime | 10/600 = **1/60 s** |
| 0x829D FNumber | 36/10 = **F3.6** |
| 0x8827 ISO | **400**（SensitivityType=1） |
| 0x9003 DateTimeOriginal | `2026:12:06 13:27:35` |
| 0x920A FocalLength | 210/10 = **21 mm** |
| 0xA002/0xA003 | **6000 × 4000** |
| 0xA405 FocalLengthIn35mm | 21 |
| 0xA434 LensModel | `LUMIX S 20-60/F3.5-5.6` |
| 0x927C MakerNote | **29268 B**，头部 `Panasonic\0` |

## 3. IFD1 缩略图

- `0x0201 JPEGInterchangeFormat = 32244`
- `0x0202 Length = 5421`
- 提取 `thumb_P1074903.jpg`：`FFD8…FFD9`，5421 B 有效。

## 4. RW2

- 头：`IIU\0`，IFD0@`0x18`；
- `ImageWidth=6008`、`ImageLength=4008`；
- tag `0x002E` 是内嵌预览 JPEG（`FFD8FFE1…`）；
- 文件 33,309,184 B。

### 4.1 MakerNote（真实私有 IFD）

- 29268 B，头 `Panasonic\0\0\0`；
- IFD 起始 +12，**197 条** 12 B 条目；
- `0x0021`：type=7，count=**24584**，数据起始 `00 00 76 08 00 00 20 08…`，候选 AF/镜头私有数据；
- `0x0025`：16 B 全 0；`0x0026`：4 B ASCII `0423`；
- ⚠ 197 条的 tag 空间是 `0x0001–0x00AF`，与 09n 的 89 CameraIFD（`0x1000–0x4003`）**零交集**，不能逐条映射；只能做语义候选（见 `450`）。

## 5. 对 C08 的意义

- 真实 still JPEG 的 IFD0/ExifIFD/IFD1 全部可解析，字段与 09n 的构造器结论一致；
- MakerNote 29268 B 是 JPEG 私有 IFD 的真实入口；但它**不是** 09n 的 CameraIFD 89 字段（后者在 RW2 IFD0 tag 0x0120，本机这张 RW2 没有该 tag）。
- RW2 0x18 IFD0 与 09n 的 0x400 头模型需区分：**0x400 是 raw header，IFD0 在 0x18**；
- C08 从“静态构造器”推进到“真实文件样本”，但仍未覆盖 DNG/动态 IFD0 写入路径。

## 6. 复现

```powershell
python work\photos\parse_exif.py work\photos\P1074903.JPG
python work\photos\parse_exif.py work\photos\P1074777.RW2
```

## 7. 合规

文件来自用户相机，本地解析；序列号未提取/未写入；无密钥/S9；未上传。
