# S5M2X 单拍快门 → 机内自动连拍合成 → 成片落盘 流程图

> 与 `851-机内双档位Google-HDR架构与硬件ISP挂载点-20261221.md` 第十节、[852](../../杂项/docs/852-S5M2X全栈影像与超级防抖整合实施总手册-20261222.md) 第十一节配套。
> 纯 Mermaid 源码见同目录 `shutter_flow.mmd`。

![S5M2X 单拍快门→机内自动连拍合成→成片落盘 流程图](shutter_flow.png)

```mermaid
flowchart TD
    A["📸 按下快门（单拍模式 S）"] --> B["静照请求构造<br/>capture_mode(+0x124)=0<br/>PhotoStyle 原始 code 位于 +0xE27"]
    B --> C["【待接钩子】s5m2x_single_shot_patch_request(req, style_code)<br/>挂于进入 +0x84EE88 分发循环前"]
    C --> D{"style_code == 12 (GHDR Fast)<br/>或 10 (GHDR Full)？"}
    D -- "否（STD/V-Log/MY…）" --> E["原样放行：capture_mode 保持 0"]
    E --> F["+0x84EE88: ldr w0,[x19,#0x124]"]
    F --> G["mode=0 → +0x84C3A70 → sfw_FrontStill_Main (+0x8C4240)<br/>普通单拍 1 帧 → 原厂 ISP 流程（100% 不变）"]
    D -- "是，GHDR Fast(12)" --> H1["capture_mode ← 7 (HRS_AUTO)<br/>target_frames(+0x10) ← 4"]
    D -- "是，GHDR Full(10)" --> H2["capture_mode ← 7 (HRS_AUTO)<br/>target_frames(+0x10) ← 6"]
    H1 --> I["写回请求结构体：+0x124=7，+0x10=4/6"]
    H2 --> I
    I --> J["+0x84EE88 分发 mode=7 → +0x84EF34 → launcher +0x8C2840 → HRS 自动多帧前端 +0x8C2080"]
    J --> K["原厂模式判据 +0x84EC70: bl +0x8A54D0<br/>读全局运行模式对象 [0x11CF20350][0]：∈{0x501,0x502} 即 HRS"]
    K --> L["HRS 前端循环 +0x8C2080：<br/>当前帧 [x19,#0xB8]，总帧数 [x19,#0x10]，末帧 +0x10-1"]
    L --> M["自动高速连拍 N 帧 RAW → DRAM<br/>（与普通单拍共用底层 +0x8CA2C0 / +0x8A0D40 / +0x8C3F70）"]
    M --> N{"GHDR 档位 / 场景选路"}
    N -- "GHDR Fast（日常/逆光，AUTO 亦优先 H2）" --> O["s5m2x_hw_hdr_stream_begin()：<br/>tdnr_pipe=0, rawdev_pipe=1, rawdev_async=1<br/>skip_redundant_curve_load=1, LTM_AUTO"]
    O --> P["每落 1 帧立刻 stream_push_frame()：<br/>• 第0帧：锁参考 + 1 次 16x 下采样 + 亮度分类 L1/L2/L3 + 缓存参考图<br/>• 后续帧：显式 ext_shift_opt → gyro_shift_fn（零 RAW 读）→ 否则 16x SAD<br/>   → 位移或 SAD 超限则剔除坏帧<br/>   → 异步提交 IM_3DNR（Pipe0，不阻塞等待）<br/>   → dst/scratch 乒乓地址交替"]
    P --> Q["若上一轮 TDNR 未空闲：push/finish 前 tdnr_wait_idle_pub()<br/>（IM_3DNR_Get_Tdnrtrg → TDNRTRG==2 IDLE）"]
    Q --> R["stream_finish()：确认末轮 TDNR idle → 得最终 24MP RAW 地址"]
    R --> S["曲线装载（命中缓存则跳过）：<br/>LTM_SET_DEKNEE(pipe,0) +0x107AF00 → 0x16A48000<br/>LTM_SET_KNEE(pipe,0)  +0x107B170 → 0x16A49000<br/>R2Y_LOAD_CURVE(pipe,ch 0..2) +0x10AD4A0 → 0x16B6A000"]
    S --> T["rawdev 提交（rawdev_async=1 立返）：<br/>rawdev_submit_get_yc +0x849C10<br/>input_mode=2, raw_buf_addr=最终RAW, stride=0x3200, 6000×4000 + 回调对"]
    T --> U["硬件离线 ISP（~0.1s）：<br/>B2R → LTM(0x16240000) → R2Y(0x16300000) → CNR → 编码<br/>输出 24MP JPEG 写 SD 卡 + EXIF"]
    U --> V["OSD：『已拍完，可放下相机』→ 完成清除<br/>s5m2x_hw_hdr_wait_rawdev() 结清异步显影"]
    V --> W["恢复取景器，可立刻拍下一张<br/>切回原厂风格：s5m2x_hw_hdr_restore_original_curves(pipe) 还原原厂 LTM/R2Y"]
    N -- "GHDR Full（暗夜/大光比，AUTO 判 L3→H1）" --> X["s5m2x_hw_hdr_h1_preheat()（切模式/半按时预热）：<br/>DD_PMU_PD_On(PD26=0x1A) + 加载 hr_c/hr_d/hr_c_ddr"]
    X --> Y["自动连拍 N 帧全部落 DRAM → sfw_FrontHrs_ProcessRaw +0x8C0DC0<br/>→ 0x8A5760/0x8A4300 构造 ipu_in"]
    Y --> Z["XM6 24MP 轻量合成（跳过 96MP）：<br/>ulInputRawAdr[0..N-1] = N 帧地址<br/>ulOutputRawAdr = 0；ulOutputSmallRawAdr = 24MP 输出<br/>ucHandHeldModeSW=1, ucMoveCorrectionSW=1<br/>ucLightweightModeSW=1, ucCompositeFrame=4/6<br/>→ hireso_shot_mid +0x6EEE30 → XM6 CH1（PD26）"]
    Z --> AA["等待完成（h1_timeout_ms 默认 3000ms，wait_fn 信号量/事件）<br/>AUTO 超时 → 自动降级 H2 → 再失败 → 单帧硬件显影"]
    AA --> S
```
