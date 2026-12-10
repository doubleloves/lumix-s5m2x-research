# 450 · MakerNote 197 条 vs CameraIFD 89 字段

> 任务：把真机 JPEG 的 MakerNote 197 条映射到 09n 的 89 字段。
> 结论先说：**两者不是同一个 IFD，没有 tag-ID 一一对应；197 条不能直接“映射成”89 字段。**
> 已产出：`makernote_197.csv`（197 行）、`cameraifd_89.csv`（89 行）、`crosswalk_candidates.csv`（17 条语义候选）。

## 1. 为什么不能直接映射

| 项 | JPEG MakerNote | 09n CameraIFD |
|---|---|---|
| 位置 | ExifIFD tag `0x927C` | RW2 IFD0 tag `0x0120`（子 IFD） |
| 条数 | **197** | **89** |
| tag 范围 | `0x0001`–`0x00AF`（低 tag） | `0x1000`–`0x4003`（高 tag） |
| 作用 | 拍摄设置/AF 数组/厂商私有 | PanasonicRaw CameraIFD，RAW 专用 |
| tag-ID 交集 | **0 个**（脚本实测） | **0 个** |

所以“197 → 89”只能是**语义候选**，不能按 tag 号硬套。

## 2. MakerNote 197 的真实结构

- 29268 B，头 `Panasonic\0\0\0`，IFD@+12；
- 类型分布：type 3=116、7=30、1=14、4=14、2=9、5=6、10=8；
- 最大数组：
  - `0x0021` type=7 count=**24584**，AF 私有数组候选；
  - `0x00F1`/`0x00F4` type=2 count=256，疑似字符串/缓冲；
  - `0x0061` 148 B、`0x006F/0x0071/0x0085` 128 B。

完整表：`makernote_197.csv`（tag/type/count/size/value_offset/hex_prefix/ascii）。

## 3. 09n CameraIFD 89

- 89 个 tag，type 0x003(41)/0x101(15)/0x001(12)/0x008(11)/0x004(5)/0x102(5)；
- 19 个与 ExifTool `PanasonicRaw` CameraIFD 表对上：
  `0x1001 MultishotOn`、`0x1100 FocusStepNear`、`0x1101 FocusStepCount`、`0x1102 FlashFired`、`0x1105 ZoomPosition`、`0x1200 LensAttached`、`0x1201 LensTypeMake`、`0x1202 LensTypeModel`、`0x1203 FocalLengthIn35mmFormat`、`0x1301 ApertureValue`、`0x1302 ShutterSpeedValue`、`0x1303 SensitivityValue`、`0x1305 HighISOMode`、`0x1412 FacesDetected`、`0x3300 WhiteBalanceSet`、`0x3420 WB_RedLevelAuto`、`0x3421 WB_BlueLevelAuto`、`0x3501 Orientation`、`0x3600 WhiteBalanceDetected`；
- 其余 70 个仍无外部名字（09n 已标）。

完整表：`cameraifd_89.csv`（tag/type/count/name/value_source）。

## 4. 语义候选（不是硬映射）

| CameraIFD | 名称 | 候选 | 依据 | 置信 |
|---|---|---|---|---|
| `0x1100` | FocusStepNear | MakerNote `0x0021` | 24584 B AF 数组，形态像，未证 | ◇ |
| `0x1101` | FocusStepCount | MakerNote `0x0021` | 同上 | ◇ |
| `0x1412` | FacesDetected | MakerNote `0x0021` | AF 数组内可能含人脸数，未证 | ◇ |
| `0x1203` | FocalLengthIn35mm | Exif `0xA405` | 标准 Exif | ◆ |
| `0x1301` | ApertureValue | Exif `0x829D` | 标准 Exif | ◆ |
| `0x1302` | ShutterSpeedValue | Exif `0x829A` | 标准 Exif | ◆ |
| `0x1303` | SensitivityValue | Exif `0x8827` | 标准 Exif | ◆ |
| `0x3501` | Orientation | IFD0 `0x0112` | 标准 IFD0 | ◆ |
| `0x3300` | WhiteBalanceSet | `0x0025/0x0026` | 0x0025 全 0、0x0026=0423，弱 | ○ |
| `0x3420/21` | WB_Red/BlueLevelAuto | `0x0025` | 16 B 全 0，弱 | ○ |
| `0x3600` | WhiteBalanceDetected | `0x0026` | 候选弱 | ○ |
| `0x1201/02` | LensType* | 无 | MakerNote type=2 无镜头字符串 | ○ |

完整：`crosswalk_candidates.csv`。

## 5. 关键阻塞：本机 RW2 没有 `0x0120`

- 真机 `P1074777.RW2` IFD0 59 条，直挂列表里**没有** 0x0120；
- 但 IFD0 `0x0064` → sub-IFD @0x684，其中第 2 条就是 `0x0120`（type=7, count=0x800, value=0x6D2）；
- `0x0120` → CameraIFD @0x6D2：count=89，tag/type/count 序列与 app `0x99AD90` 的 89 字段表 **89/89 完全一致**；
- ⇒ **89 字段真实值已经可以读**（见 `31-dng-cif`），原“无法读到真实值”作废。

> 09n 的 89 字段是 **写出器**（0x99AD90）的结构；它的值来自运行期 `x21+0x20…`，不是静态 eep。

## 6. 下一步（真正能补 89 字段值）

1. **找一张带 0x0120 的 RW2**：不同 RAW 模式（高分辨率/手持高分辨率/特定画幅）可能才写 CameraIFD；
2. **从运行期 `x21` 结构读值**：09n 已给每个字段的 `value_source`（`x21+0x1d4` 等）；定位 x21 基址后，用服务模式 `snap` 读 89 个值，再与写出器结构对齐；
3. **解析 `0x0021` 数组**：若确认是 AF 数据，可把 `0x1100/0x1101/0x1412` 从 ◇ 升到 ◆；
4. 不要按 tag 号硬套：197 与 89 的 tag 空间完全不同。

## 7. 复现

```powershell
python work\photos\build_mn_map.py
```

输出：
- `work/photos/makernote_197.csv`
- `work/photos/cameraifd_89.csv`
- `work/photos/crosswalk_candidates.csv`
- `work/photos/mn_summary.json`

## 8. 合规

无密钥/S9/序列号；MakerNote 未提取完整 raw（只留 tag 元数据和 32 B 前缀）；未上传。
