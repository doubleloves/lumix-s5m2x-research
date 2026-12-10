# USB / HDMI / Wi-Fi 功能深挖清单

> 日期：2026-11-30  
> 问题：这三个接口的功能是否已经穷尽？还有哪些能挖？  
> 结论先行：**没有穷尽，但剩余价值集中在“AF 控制/反馈”，不在“相位数据”。**  
> 最值得挖的顺序：**Wi-Fi touch + 原生 Tracking > Tether 私有 AF API > AFInfo 解析 > HDMI 高分辨率输入 > 未知 PTP 属性/流；固件破解作为长期观察。**

---

## 1. USB：没有穷尽，但分三层

### 已用/已知

- PTP 会话、liveview 1280×720；
- AF 点 Start/End/Move；
- AF OneShot / Lock / Clear；
- AFInfo（AFStatus/AF 框/PDAF 标签）；
- 隐藏 liveview 格式 640×480、960×720、1280×960；
- 录制/属性读取、部分设置写入。

### 未充分挖

| 方向 | 内容 | 预期价值 | 风险 |
|---|---|---|---|
| **Tether 私有 AF API** | `AF_Config_Set_AF_Area_Custom_Param`、`Get_Tracking_Frame`、`Set_OnePoint_Face_Size`、`CMulti_AF_Frame` | 高：可能直接设置 AF 区域/读相机跟踪框 | 中：结构体/初始化未知 |
| **AFInfo 深解析** | `AFFrameDisplay` 1264B、`PDAFFrame` 3120B、`AFTracking` 16B、`ObjectSelectionMode` | 中高：判断相位/跟踪状态、AF 框 | 低：只读 |
| **未知 AF 属性** | `0x020001D0`（459B）、`D1–D8`、`0x02000073/74` | 中：AF 框大小/自定义区域 | 中：写错可能异常 |
| **PTP 未知流** | `0x9707 LuxGetStreamFrameData`、`0x9414/9415` 参数表 | 未知：可能是更高分辨率/不同帧流 | 中高：可能卡死 |
| **USB LAN Tether** | USB 以太网适配器，多机/网络 Tether | 低：AF 能力不变 | 低 |
| **UVC/Webcam** | S5IIX 不支持标准 UVC；S5M2X 需实测 | 低：不如 HDMI | 低 |
| **USB 事件通道** | PTP 事件、AF 状态通知 | 中：低延迟状态 | 低 |

### 不建议

- 随机 opcode/强制 1080p liveview；
- 读相位差（没有对外出口）；
- 期望 USB 侧改 1080p60 FF PDAF（读出模式限制）。

---

## 2. HDMI：主要不是 AF，是高分辨率视觉

### 已确认

- HDMI 输出可在 PC(Tether) 时使用；
- HDMI 与 Wi-Fi 可并存（仅 Info Display 限制）；
- 4K/1080p 输出；
- HDMI Info Display 可关，得到干净画面。

### 还可以挖

| 方向 | 内容 | 对 AF 的价值 |
|---|---|---|
| **HDMI 采集 + USB PTP** | 高分辨率识别 + PTP AF 点 | 中：识别更准，AF 仍外环 |
| **HDMI + Wi-Fi touch** | 高分辨率 + 相机原生 Tracking | **高：最接近索尼** |
| **HDMI 输出设置** | 1080p60/4K30、Info Display、LUT/时间码 | 低：主要是画面 |
| **HDMI 延迟测量** | 采集卡/相机输出延迟 | 中：决定 tap 预测 |
| **HDMI 与录制模式** | 4K30/1080p30/1080p60 APS-C | 高：决定有没有 PDAF |

### 基本没有 AF 可挖

- HDMI 是视频输出，不承载 AF 控制/反馈；
- 不要期望 HDMI 读相位。

---

## 3. Wi-Fi：AF 控制还有不少没挖

### 已确认（协议/模拟器）

- `setsetting afmode=aftracking/fullarea/1area/...`；
- `camctrl type=touch value=x/y value2=on/off`；
- `touchaf_chg_pos` / `touch_trace`（模拟器部分 err_reject，真机待验证）；
- `camcmd oneshot_af`、`touchafrelease`、`af_area_reset`；
- `focusmode=afs/afc/mf`；
- `af_auto` / `af_auto_target`（人/动物/车等）。

### 未充分挖

| 方向 | 内容 | 预期价值 |
|---|---|---|
| **真机 touch AF** | tap 是否触发 Tracking | **高** |
| **touch_trace/chg_pos** | 连续移动 AF 点 | 高（若可用） |
| **touchaf_chg_area / pinch** | 改 AF 区域大小 | 中高 |
| **focusmode/afmode 联动** | AFC + Tracking | 高 |
| **af_auto_target** | 人/动物主体模式 | 高（支持类别） |
| **Wi-Fi 事件** | 状态/AF 变化通知 | 中 |
| **Wi-Fi + HDMI** | 相机原生 Tracking + 高分辨率 | **最高** |

### 限制

- USB PC(Tether) 下 Wi-Fi 不可用；
- Wi-Fi liveview 延迟 300–600ms，不适合 AI；
- 没有 PTP AFInfo/相位数据；
- 只适合低频 tap/设置。

---

## 4. 剩余功能的“价值排序”

### 第一梯队（值得做）

1. **HDMI + Wi-Fi touch + 相机原生 Tracking**
   - 最接近索尼体验；
   - 需要采集卡 + Wi-Fi；
   - 需真机验证 tap 是否触发 Tracking。

2. **Tether 私有 AF API**
   - `AF_Config_Set_AF_Area_Custom_Param`；
   - `Get_Tracking_Frame`；
   - `Set_OnePoint_Face_Size`；
   - 可能直接设置 AF 区域/读跟踪框。

3. **AFInfo 深解析**
   - AFFrameDisplay/PDAFFrame/AFTracking/ObjectSelectionMode；
   - 判断相位是否激活、跟踪框、AF 点阵。

### 第二梯队（可试）

4. AF 区域大小/自定义属性；
5. HDMI 高分辨率 + USB PTP；
6. Wi-Fi touchaf_chg_pos/pinch；
7. 主体检测/af_auto_target。

### 第三梯队（低价值/高风险）

8. PTP 未知流/未知 opcode；
9. USB UVC/LAN；
10. 固件破解（Magic Lumix/S1M2 研究，暂无公开 S5M2X build）。

---

## 5. 结论

**没有穷尽，但“能大幅提升 AF”的剩余空间不大，主要集中在：**

```text
Wi-Fi touch + 相机原生 Tracking
Tether 私有 AF API
AFInfo 跟踪/相位状态解析
HDMI 高分辨率输入
```

**不能挖到的：**

- 相位差/离焦量；
- 直接驱动镜头闭环；
- 让 1080p60 全画幅突然有 PDAF（读出模式限制）；
- 跨品牌移植 AF 算法。

**建议：**

1. 先做 HDMI + Wi-Fi 真机验证；
2. 再做 Tether AF API（PC Tether 模式）；
3. 解析 AFInfo；
4. 未知属性/流放最后，且要能恢复 USB。
