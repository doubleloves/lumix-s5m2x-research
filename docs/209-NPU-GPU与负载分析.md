# 209 · S5M2X 有没有 NPU/GPU，平时的 CPU/内存占用是多少

> 报告 209 / 2026-12-02 / 静态分析 + 模拟器 guest 实测
> 对象：LUMIX DC-S5M2X（MC8223X）V2.7 全组件
> 产物：`work\hwload\`（实测日志、PC 采样、解析脚本）
> 结论口径：**◆ 实测 / ◆ 静态确证 / ◇ 估算**（每处单独标注）

---

## ① 一句话结论

**有 NPU，也有 GPU，但都不是给普通 Linux 程序用的。**

| 问题 | 答案 | 证据强度 |
|---|---|---|
| 有没有 NPU？ | **有，而且有两个 AI 加速器**：① VeriSilicon **VIP**（Vivante EVIS）CNN/NPU；② CEVA-**XM6** DSP（跑 CEVA CDNN 做人体检测 + EIS/LDC） | ◆ 静态（DTB + 内核 Kconfig + 固件字符串） |
| NPU 谁在用？ | 只给相机自己的**主体检测/AF**用：`human_detect_middle → IAN_ObjectDetector_DetectObjects(ioctl 0xBD29C0) → VIP`；模型是 7 个 VPMN（NBG v1.14，320×256 nanodet） | ◆ 静态（报告 133/167 + 字符串） |
| 有没有 GPU？ | **有 1 个 2D 矢量 GPU（Vivante GC355 级，OpenVG 1.1）**，只给 RTOS 侧的相机 UI/OSD 画图；**没有 3D GPU** | ◆ 静态（时钟树 + NoC + galcore/OpenVG 字符串 + 模拟器） |
| Linux 能用 GPU/NPU 吗？ | **不能**。Linux 无 DRM/KMS、无 `/dev/dri`、无 `/dev/fb0`、rootfs 无 libEGL/GLES/GBM；NPU 的 DTB 节点 `status="disabled"` | ◆ 实测 + 静态 |
| CPU 平时多少？ | Linux 单核**空闲时约 0.5%**（loadavg 0.00–0.07）；RTOS 三核在模拟器稳态下基本 idle。真机实时取景/录制时 RTOS 会升高，**未实测** | ◆ 实测（模拟器）/ ◇ 真机 |
| 内存平时多少？ | Linux 只拿到 160 MiB（`MemTotal` 131.5 MiB），**平时用约 66 MiB，空闲 65.7 MiB**；整机 4 GiB 里可确认的静态占用约 **450 MiB** | ◆ 实测 + ◆ 静态地图 |

> 给用户的直白说法：**“这机器有 NPU 也有 GPU，但都焊死在相机自己的影像/UI 管线里；插上 Linux 侧看，它们等于不存在（没有驱动、没有设备节点、没有用户态库）。平时负载很轻：Linux 那一核基本闲着，内存也只用了 160 MiB 里的 66 MiB。”**

---

## ② NPU 的确认

### 2.1 硬件：两个 AI 加速器

**(1) VeriSilicon VIP（Vivante EVIS）—— 真正的 NPU**

DTB 里有一个被 Linux 关掉的节点：

```dts
cnn_drv {
    compatible = "verisilicon,vip-device";
    interrupts = <0x0 0x5f 0x4>;     /* GIC IRQ 95 */
    dma-ranges = <0x0 0x4 0x0 0xfffffffe>;
    status = "disabled";             /* ← Linux 不绑定 */
};
```

- 证据：`work\unpacked\dtb\devicetree.dts` 第 605–611 行（111 个节点里**唯一**的 NPU 节点）。
- `compatible = "verisilicon,vip-device"`：VeriSilicon 的 **VIP**（Vivante Intelligence Processor，Vivante 的 NPU 产品线）；固件里的扩展命名空间就是 `com.vivantecorp.extension.evis.*`（见 §2.2）。
- 同目录还有 `cnn_peri`：
  ```dts
  cnn_peri { compatible = "socionext,dsp-peri-device"; is-xm6 = <0>; reg = <0x1d000000 0xcc 0x1d04042c 0x4>; status = "disabled"; };
  ```
  它和 XM6 DSP 共用 `0x1d000000` 外设窗口（`is-xm6=0` 表示“这是 CNN 而不是 XM6”），说明 CNN 与 DSP 是同一子系统里的两个单元。

**(2) CEVA-XM6 DSP —— 视觉 DSP，也在跑神经网络**

- XM6 的固件在 UPD 组件 43–48：`dsp_kizu_c/d`、`dsp_eisldc`、`raw_kizu_c/d`；`dsp_eisldc` = EIS/LDC（电子防抖/镜头畸变校正）。
- `hm_d_ddr` 里带 `CDNNManager / CDNNNetwork / DetectionOutputLayer` 字符串 —— 这是 **CEVA CDNN** 的神经网络运行时（报告 167 已确认）。
- 所以严格说：**VIP 是“NPU”，XM6 是“能跑 CNN 的视觉 DSP”**；两者都在相机内部，都不暴露给 Linux。

**(3) 内核侧确实有驱动框架，但全部被关**

- `kernel.config.embedded` 第 3732 行：`CONFIG_SNI_DSP=y`。
- 驱动源码 `linux-4.19.124/drivers/snidsp/`，Kconfig 注释直接写：**“XM6/CNN Peripheral driver”**。
- 但 DTB 里 `xm6_peri / cnn_peri / cnn_drv / dsp_ipcu_*` **全部 `status = "disabled"`**（`pvc04v-MC8223X.dts` 第 697–742 行）。
- ⇒ Linux 侧既不 probe、也不会有 `/dev/vip*`；**NPU 由 RTOS 侧的应用 `compress_pr` 直接驱动**。

### 2.2 软件栈：VIP Lite + VPMN 模型

`compress_pr_app.bin`（36,160,000 B，RTOS 应用层）里的字符串直接给出运行时身份：

```
### VIP Lite Version %d.%d.%d Patched 2022/10/11 ###
nbg request buffer dims:
vip buffer dims:
vipcore error, cant create Interrupt Event
vipcore, video memory is NULL
```

- **VIP Lite** = VeriSilicon 的轻量 NPU 运行时；`nbg` = Network Binary Graph，就是 VPMN 模型容器。
- 模型格式已被报告 167 解出：**`VPMN` = VeriSilicon NBG v1.14，hw_target 0x84**，消费者是 `compress_pr` 里的 VIP Lite。
- 模型清单（UPD 组件，全部在 `others/`）：

| 组件 | 文件 | 大小 | 归属 |
|---|---|---:|---|
| 50–56 | `50_hm_d_nw_1st` … `56_hm_d_nw_7th` | 7 × 1,441,792 B = **10,092,544 B (9.63 MiB)** | **VPMN / VIP（NPU）** |
| 34 | `34_hm_c_ddr` | 3,145,728 B (3.0 MiB) | CEVA CDNN（XM6） |
| 35 | `35_hm_d_ddr` | 1,048,576 B (1.0 MiB) | CEVA CDNN（XM6） |
| 36 | `36_hr_c_prog` | 65,536 B | 人体识别（XM6 侧） |
| 37 | `37_hr_d_prog` | 524,288 B | 人体识别（XM6 侧） |
| 38 | `38_hr_c_ddr` | 524,288 B | 人体识别（XM6 侧） |
| — | **AI 数据合计** | **≈ 15.4 MB (14.7 MiB)** | 12 个组件 |

> 任务里说的“11 个模型”按组件算是 12 个 AI 数据件（7 个 VPMN + 5 个 CDNN/识别件）；其中真正走 **NPU** 的是 7 个 VPMN。

模型 I/O（报告 167 实测头部 + 报告 136）：

```
输入：320×256 (Y) + 320×128 (UV)     —— NV12 预处理，共 2 个输入
输出：3×N×1680 uint8 / NCHW          —— nanodet 的 3 个 stride 头，1 个输出
预处理：com.vivantecorp.extension.evis.pre_process_nv12_copy_U8toU8
层型：ConvolutionReluPoolingLayer2 / Max Pooling
（输入/输出形状来自报告 167 的 NBG 头部解析）
```

> 注意：**只有 320×256**。这是“小网络 + 高帧率”的设计，不是把 24 MP 原图塞进 NPU；原图缩放/裁切由 ISP/RSZ 在 NPU 之外完成。

### 2.3 谁在调用、调用频率

**调用链（报告 133 §3.1，静态确证）：**

```
AF 子系统（compress_pr 0x320000–0x396000）
  └─ human_detect_middle（0x6FF000–0x706000）
       ├─ 结果拉取/坐标变换/打包（0x700470 / 0x6FFC50，40×12 B 结果表）
       ├─ 模型选择 IAN_ObjectDetector_NetworkSel（0x7004E8–0x700520）
       └─ IAN_ObjectDetector_DetectObjects  → ioctl [0xBD29C0]
              ↓
       VIP Lite（NPU）加载/执行 VPMN 模型
              ↓
       CEVA CDNN（XM6，hm_d_ddr）做 DetectionOutputLayer（阈值/NMS）
```

- `IAN_ObjectDetector_*` 的函数名/日志格式都在 `compress_pr` 里：
  - `%s %05u IAN_ObjectDetector_NetworkSel %u`（0x1D62350）
  - `IAN_ObjectDetector_DetectObjects : param == NULL`（0x2184B10）
  - `human_detect_mid_vip_line`（0x1D622E8）——函数名直接把 “human detect middle” 和 “VIP” 绑在一起。
- **调用频率**：按 **AF 帧/检测请求** 触发，不是常开。只有开启“主体检测/人·动物识别 AF”时才工作；关掉即 0。
- **单次耗时**：320×256 nanodet，模型 1.4 MB，VIP 上是**毫秒级**（◇ 估算，无真机 perf 计数）；即使按 30 fps 每帧都跑，NPU 占空比也远低于 100%。
- **Linux 侧的旁证**：实测 `/proc/interrupts` 里只有 5 个中断源（见 §4.1），**没有 IRQ 95**。说明 Linux 运行期完全没碰 NPU。

---

## ③ GPU 的排查结果

### 3.1 结论先说

| 项 | 结论 |
|---|---|
| 有没有 GPU 硬件？ | **有：2D 矢量 GPU（Vivante GC355 级，OpenVG 1.1）** |
| 有没有 3D GPU？ | **没有证据**：没有 Mali/Adreno/PowerVR 节点，没有 OpenGL ES/Vulkan 库，没有 3D 驱动 |
| Linux 能用吗？ | **不能**：`CONFIG_DRM is not set`、无 `/dev/dri`、无 `/dev/fb0`、无 libEGL/GLES/GBM |
| 谁在画？ | RTOS 侧的 `compress_pr`（galcore + OpenVG）画 UI 图层；LCD 扫描输出/OSD 叠加由 DISP/OSD 硬件做 |

### 3.2 硬件证据（三条独立链）

**(a) 时钟树里有 GPU2D 域** —— `linux-4.19.124/drivers/clk/clk-milbeaut.c`：

```c
#define M20V_MUX_GPU2D      "mux-gpu2d"       /* 第 118 行 */
#define M20V_GPU2D_HANU     "hanu-gpu2d"      /* 第 121 行 */
static u32 m20v_gpu2d_mux_table[] = {0, 1};
static const char * const m20v_gpu2d_mux_names[] = { ... };
"pre0_gpu2d" … "pre7_gpu2d"                  /* 8 路父时钟 */
```

内核镜像里同时出现 `aclk_gpu2d / hclk_gpu2d / gpu2dclk / hanu-gpu2d` 的时钟名（`kernel.strings.txt` 0x99dba6 附近）——**SoC 里客观存在一个 GPU2D 硬件块，带独立时钟门控**。

**(b) NoC 银行表里有它** —— `drivers/bus/milbeaut_noc.c` 第 60 行：

```c
{ E_NOC_BANK_ISP_GPU_2D_GPU2D, E_NOC_AREA_12, 8 },
```

名字写得很直白：**ISP_GPU_2D_GPU2D**——GPU2D 挂在 NoC 的 ISP 区域，和 ISP 共用带宽通路。

**(c) 模拟器机器模型 + 固件行为**

- 模拟器 `emulator/qemu/s5m2.c` 为相机模式实现了 GPU 窗口：
  ```c
  #define S5M2_GPU_BASE        0x16E00000ULL
  #define S5M2_GPU_VG_INTID    0x97
  #define S5M2_GPU_CHIP_MODEL  0x20     /* 返回 0x355 */
  ```
- `run.sh --camera-ui` 必设 `S5M2_GPU_VG=gc355`；README 写明：**“图像路径中，原本应由应用提交图像命令，并由 GC355 执行真实的 OpenVG 路径”**。
- 固件（`compress_pr`）里确实有完整的 **Vivante galcore** 驱动和 **OpenVG** 用户态：
  - `Galcore version %d.%d.%d.%d`、`*** GPU DRV CONFIG ***`、`*** GPU STATE DUMP ***`、`[galcore]: GPU[%d] hang, automatic recovery.`、`sdk: gcdGPU_2D_TIMEOUT`
  - **46 个 OpenVG API**：`vgCreatePath / vgAppendPath / vgDrawPath / vgCreateImage / vgDrawImage / vgSetPaint / vgTranslate / vgRotate / vgScale / vgFinish …`
  - `GCNanoVIP`、`VIV_MGPU_AFFINITY` —— Vivante 驱动特征串。

> 判定：**GC355 级 2D 矢量 GPU**（GC355 是 Vivante 的 OpenVG 1.1 2D 核；`0x355` 就是它的 ChipModel）。模拟器按 `0x355` 建模时，原厂 UI 能正常出 960×640 画面，说明固件认这个型号。

### 3.3 谁在画：RTOS 图形栈，不是 Linux

```
compress_pr（RTOS 应用层）
 ├─ galcore（Vivante GPU 驱动）
 ├─ OpenVG 1.1 渲染（菜单/图标/文字/图形 OSD）
 └─ IM_DISP_*（DISP/OSD 硬件）
        ├─ OSD 图层：IM_DISP_Set_OSD_Area_Addr / Set_OSD_Alpha / Set_OSD_Resize …
        └─ LCD 扫描输出 960×640（+ HDMI）
```

- 固件里同时存在两套“画图”接口：
  - **GPU/OpenVG**：`vgDrawPath` 等 46 个 API —— 画矢量 UI；
  - **DISP/OSD 硬件**：`IM_DISP_Set_OSD_*`（Area/Alpha/Resize/Y2R）—— 把图层叠到视频上。
- 报告 177 的实测也吻合：LCD 960×640、菜单可操作；**Linux 侧没有任何显示节点**。
- 报告 136 §3.4.3 的原话：“不碰 HDMI/显示：没有 DRM/KMS 驱动；`CONFIG_FB=y` 但没有显示控制器节点。显示在 RTOS 的 `DISP_*`/`HDMI` 块。”

### 3.4 Linux 侧：GPU 等于不存在（实测 + 静态）

| 检查项 | 结果 | 证据 |
|---|---|---|
| DTB 有没有 gpu 节点 | **没有**（111 个节点里无 gpu/mali/vivante-gpu/display） | `devicetree.dts` / `nodes.csv` |
| `CONFIG_DRM` | **`# CONFIG_DRM is not set`** | `kernel.config.embedded:2402` |
| `CONFIG_FB` | `=y`，但 **没有任何 FB 硬件驱动**（`FB_SIMPLE`/`FB_ARMCLCD` 等全 not set） | 同上 2418–2466 |
| `/dev/dri`、`/dev/fb0`、`/dev/mali`、`/dev/gpu` | **全部不存在**（guest 实测） | `209_meas.log` M9 |
| libEGL / libGLES / libgbm / Mesa | **rootfs 里没有**（两个 rootfs 的 lib 只有 glibc 基础库） | 静态扫描 |
| 内核模块 | 无 GPU/DRM 模块；只有 sdd/nvmd/uhadev/iefw* 等 | `kernel/modules/` |

⇒ **第三方 Linux 程序既不能调 GPU，也不能调 NPU**；没有 OpenGL ES、没有 Vulkan、没有 OpenCL、没有 CUDA。相机 UI 的流畅度靠 GC355，与 Linux 无关。

---

## ④ CPU 负载

### 4.1 实测（模拟器 guest，S5M2X V2.7 全套）

**测量环境**（可复现，见附录 A）：

```
QEMU 9.2.4 自制 s5m2 机器模型
kernel_x27.img / rfs1_x27.image / rfs2_x27.image / dtb_uart1.dtb
rtos_x27.bin + 06_compress_pr.v27x.bin + s5m2x-pristine.raw NAND
Linux: 1× Cortex-A53，160 MiB，内核 4.19.124
相机状态：PSM bootup done，LCD 960×640，**16 个常驻用户进程**全部在跑
        （任务清单里的 14 个 + `net` 父进程 + `bt` 蓝牙；实测 `/proc` 共 48 个任务/60 个线程）
测量点：uptime 400–460 s 的稳定空闲态
```

**① 负载均值（guest `/proc/loadavg`，实测）**

| 时刻 | loadavg | 说明 |
|---|---|---|
| 相机刚 bootup（17:22:39） | **0.07 0.07 0.03** | 启动完成后 |
| 空闲 6 分钟后（17:26:55） | **0.00 0.04 0.01** | 无任何操作 |
| 执行测量命令时（17:28:16） | 0.12 0.07 0.02 | 我自己的 shell 命令抬高 |

⇒ **Linux 平时负载 ≈ 0.00–0.07（单核的 0–7%，典型 <1%）**。

**② CPU 时间（guest `/proc/stat`，实测）**

| 采样 | user | system | idle | 说明 |
|---|---:|---:|---:|---|
| N4（uptime 404.7 s） | 410 | 1,580 | 38,458 | — |
| N5（+25 s） | 412 | 1,590 | 40,945 | 纯空闲窗口 |
| **差值** | **+2** | **+10** | **+2,487** | **busy = 12/2,499 = 0.48%** |
| N8（uptime ~485 s） | 597 | 2,230 | 45,616 | 开机至今 |

- **空闲窗口 CPU 占用 = 0.48%**（单核）。
- 开机至今平均 = (597+2,230)/48,443 = **5.8%**（含 30 s rootdelay、boot、模块加载和我这轮 shell 命令）。
- 上下文切换：`ctxt` 48 s 内 +2,842 ≈ **59 次/秒**（极低，说明进程都在 poll/select 上阻塞）。

**③ 中断（guest `/proc/interrupts`，实测）**

Linux 侧**一共只有 5 个中断源**：

| IRQ | 源 | 计数 | 空闲速率 |
|---|---|---:|---|
| 4 | iccdrv（Linux↔RTOS IPC） | 3（开机至今） | ≈0 |
| 7 | arch_timer | 7,504 → 7,531 | **≈1.0 次/秒**（NO_HZ 无滴答） |
| 10/11 | ttyUSI0（console） | 0 / 4 | 0 |
| 12/13 | ttyUSI1（finit shell） | 797 → 837 | 只有我敲命令时才涨 |
| IPI0–IPI8 | — | 全 0（含 “Receive SGI from RTOS”） | 0 |

⇒ 空闲时 Linux **每秒只有约 1 个定时器中断**，没有存储/网络/RTOS 门铃中断。相机待机时 Linux 几乎不参与。

**④ 每进程 CPU（实测，utime+stime，单位秒；uptime≈470 s）**

| 进程 | 累计 CPU | 占比（单核） |
|---|---:|---:|
| psm | 0.37 | 0.08% |
| frameio | 0.31 | 0.07% |
| bt | 0.15 | 0.03% |
| link | 0.13 | 0.03% |
| nwa | 0.12 | 0.03% |
| picm / lvdp / rtmp | 0.10–0.11 | ~0.02% |
| 其余（net/rtp/rtsp/dfs/usbd/uha/nws/linuxutil） | ≤0.07 | <0.02% |

- **没有任何一个用户进程是 CPU 大户**；14 个常驻进程加起来 <0.5% 单核。
- 对照：我自己起的 `sh` 一个进程就吃了 3.9 s —— 交互 shell 比相机全部守护进程还重。

### 4.2 RTOS 侧：静态结构 + 模拟器 PC 采样

**结构（静态确证，报告 136 §3.3 / RTOS 描述符表）：**

| 对象 | 数量 | 含义 |
|---|---:|---|
| TSK（任务） | **60** | 不是一个大循环，是 60 个并发任务 |
| SEM（信号量） | 103 | 绝大多数任务阻塞在信号量上 |
| DTQ（消息队列） | 62 | 任务间消息驱动 |
| FLG（事件标志） | 38 | — |
| MTX（互斥量） | 31 | — |
| MBX（邮箱） | 12 | — |
| ALM（闹钟/定时器） | **9** | 周期性唤醒的主要来源 |
| TM（定时器对象） | 24 | 同上 |
| 外设/中断描述符 | 998（含 332 个 ISP/AV 块） | 中断驱动为主 |

- 3 个 A53 核跑 T-Kernel 1.00.01 SMP（core0–2），Linux 独占 1 核（core3）。
- **任务名/优先级无法恢复**：任务名在编译时被裁成 `TSK2212` 这类 ID（报告 205 §3.3 的结论）。因此“哪个任务忙”无法按名字静态回答。

**模拟器 PC 采样（实测，40 轮 × 4 核 ≈ 14 s）：**

| 核 | 采样到的 PC | 判定 |
|---|---|---|
| CPU0（Linux） | `0xffffff8008117090` 恒定 | Linux 内核 idle/等待 |
| CPU1（RTOS） | `0x10f937fd0` = `b .`（自旋） | 启动后未进入调度（停在自旋里，不是在跑任务） |
| CPU2（RTOS） | `0x10f959fc0 / e0 / e4`（调度器空闲循环） | **idle** |
| CPU3（RTOS） | 同上 | **idle** |

- 地址换算：RTOS 链接基址 `0x10F926000`（报告 136/rtos README）；`0x10f937fd0` 落在启动 stub 的 `b .`，`0x10f959fc0` 是调度器“无任务可跑”循环。
- ⇒ **模拟器稳态下 RTOS 三核没有可观测的业务任务在跑**（两个核空闲、一个核自旋）；但必须强调：模拟器没有真实 sensor 出帧、没有镜头、没有按键交互，**不能代表真机实时取景时的 RTOS 中断/任务负载**。

### 4.3 真机负载估算（◇，不可当实测用）

| 场景 | Linux（1 核） | RTOS（3 核） | 依据 |
|---|---|---|---|
| 菜单/待机（LCD 亮，无取景） | <1% | 低（估计个位数 %） | 模拟器实测 + 硬件显示路径 |
| 实时取景 30/60 fps | 1–3%（LVDP 拷贝/分发时更高） | 估计 5–20%/核 | ISP/编码在硬件；CPU 只搬元数据/中断（◇） |
| 4K60 录制 | 3–10% | 估计 15–40%/核 | 编码器硬件，CPU 做封装/文件/流（◇） |
| Wi-Fi/USB 传输 | 5–20% | 基本不变 | 网络协议栈在 Linux（◇） |

> **CPU 不是这台相机的瓶颈**：4 个 A53 里 3 个跑 RTOS，主要的像素工作（ISP、3DNR、CNR、编码）都在专用硬件块；CPU 只做控制/协议/搬运。报告 205 也给了同样的判断（“停流媒体省的是唤醒和功耗，不是 CPU”）。

---

## ⑤ 内存占用

### ⑤.1 整机 4 GiB 物理地图（静态确证）

DRAM 基址 `0x4_0000_0000`，4 GiB。下表来自报告 136 §1.3（DTB `memory`/`slram` + loader1 共享内存描述块 + `program` 子镜像表）：

| 物理地址 | 大小 | 内容 | 谁在用 |
|---|---:|---|---|
| `0x4_0000_0000` | 4 GiB | LPDDR4 总容量 | 全体 |
| `0x4_0018_0000` | 309 KiB | U-Boot | 引导核 |
| `0x4_0020_0000` | 5.4 MiB | gzip 内核（U-Boot 解压源） | U-Boot |
| `0x4_0129_0000` | 26 KiB | DTB | Linux |
| `0x4_012A_0000` | 4.0 MiB | rootfs0（squashfs，实际 3.4 MB） | Linux `/` |
| `0x4_016A_0000` | 32.375 MiB | rootfs1（squashfs，实际 19 MB） | Linux `/mnt/rfs2` |
| `0x4_0370_0000` | **160 MiB** | **Linux RAM 窗口**（含内核 12 MiB） | Linux |
| `0x4_0F926000` | 1.65 MiB | **RTOS T-Kernel** | CPU0–2 |
| `0x4_1CA36000` | ≈34.5 MiB | **compress_pr 应用镜像**（36,160,000 B） | RTOS |
| `0x4_AC00_0000` | 0x48 | 共享内存描述块 | loader1 → ipcufs |
| `0x4_AC10_0000` | 768 KiB | IPC `buf` 区 | Linux↔RTOS |
| `0x4_AC1C_0000` | 96 B | IPC `sync` 区（序号/门铃） | Linux↔RTOS |
| `0x4_ACF0_8000` | 1.5 MiB | `audio` 共享区 | Linux↔RTOS |
| `0x4_C27E_0000` | **180 MiB** | **`video` 帧环（liveview/编码）** | Linux↔RTOS |

> 注意：`0x4_C27E_0000 + 180 MiB = 0x4_CD3E_0000`，即已知占用最高到 **3.21 GiB 偏移**；再往上约 790 MiB 没有已知分配（未用/保留，◇）。

### ⑤.2 Linux 实测（guest，S5M2X 空闲取景态）

**内核启动时打的账（实测，`uart0.log`）：**

```
Memory limited to 160MB
cma: Reserved 16 MiB at 0x40c800000
Memory: 116200K/163840K available
        (7102K kernel code, 902K rwdata, 3332K rodata,
         2112K init, 626K bss, 31256K reserved, 16384K cma-reserved)
```

**运行时 `/proc/meminfo`（实测，17:24:28，相机已 bootup）：**

| 项 | kB | MiB | 说明 |
|---|---:|---:|---|
| MemTotal | 134,696 | **131.5** | 160 MB 扣掉内核保留/CMA 后的可用总量 |
| MemFree | 67,280 | **65.7** | 真正空闲（含未分配的 CMA 15.75 MiB） |
| MemAvailable | 89,712 | 87.6 | 可回收后可用 |
| Buffers | 6,740 | 6.6 | 块设备缓冲（squashfs） |
| Cached | 13,900 | 13.6 | page cache |
| Slab | 16,756 | **16.4** | 内核 slab（SReclaimable 7,168 / SUnreclaim 9,556） |
| AnonPages | 4,708 | **4.6** | **所有用户进程的匿名内存总和** |
| KernelStack | 960 | 0.94 | 48 个任务的内核栈 |
| PageTables | 456 | 0.45 | 页表 |
| CmaTotal / CmaFree | 16,384 / 16,128 | 16.0 / 15.75 | CMA 只用了 256 KB |
| Committed_AS | 106,988 | 104.5 | 虚拟承诺（远大于实际） |

**怎么读：**

- **Linux 平时实际占用 ≈ 66 MiB / 131.5 MiB（50%），空闲 65.7 MiB。**
- 其中**用户进程真正碰过的内存只有 4.6 MiB**（AnonPages）。
- 大头是**内核 slab 16.4 MiB + page cache 13.6 MiB + buffers 6.6 MiB**（≈36.6 MiB，可部分回收）。
- **CMA 16 MiB 几乎没动**（只剩 256 KB）——说明 Linux 侧没有视频/相机 DMA 大缓冲，图像缓冲都在 RTOS 的 180 MiB video 区。
- `MemTotal 131.5 MiB` 而不是 160 MiB：内核代码/数据/reserved 吃掉了约 28 MiB（160 − 131.5）。

### ⑤.3 常驻进程 RSS（实测，`/proc/<pid>/status`）

| 进程 | RSS (kB) | 备注 |
|---|---:|---|
| **frameio** | **3,656** | 全机最大；6.65 MB BSS 已触碰约 55% |
| bt | 2,676 | 蓝牙协议栈 |
| rtmp | 1,840 | 推流 |
| psm | 1,796 | 相机控制后端 |
| picm | 1,572 | 图片管理 |
| lvdp | 1,416 | liveview 分发 |
| nwa | 1,380 | 事件总线 |
| linuxutil | 1,152 | 杂项 |
| link | 688 | 网络链路 |
| rtp / dfs / rtsp / usbd / uha / nws / net | 156–380 | — |
| init | 180 | sysvinit |
| **用户进程合计** | **≈ 18.0 MiB** | 不含我起的 sh（2.3 MiB） |

> 与报告 205 的静态估算（代码 2.03 MB + 私有 data/bss 7.06 MB）对比：**实际 RSS 18.0 MiB 更大**，因为 RSS 还包含共享的 glibc、page cache 映射和已触碰的 BSS；但**仍然只占 Linux RAM 的 14%**。
>
> **frameio 的 6.65 MB BSS 不是“账面数字”**：实测 RSS 3.6 MB，说明它开机后就触碰了一大半（报告 205 的“可能未触碰”假设被推翻）。

### ⑤.4 RTOS / AI / 共享内存（静态 + 估算）

| 项 | 大小 | 依据 | 强度 |
|---|---:|---|---|
| RTOS T-Kernel 镜像 | 1.65 MiB | `rtos.bin` 1,726,976 B @0x40F926000 | ◆ |
| compress_pr 应用 | 34.5 MiB | 解压后 36,160,000 B | ◆ |
| postboot1/3/5 运行期镜像 | 6.25 + 7.875 + 1.75 = **15.9 MiB** | UPD 组件 07/09/11（LOAD 容器） | ◆ |
| AI 模型（7 VPMN + 5 CDNN） | **14.7 MiB** | 组件 34–38、50–56 | ◆ |
| IPC buf + sync + audio | 0.75 + 0.0001 + 1.5 = **2.25 MiB** | 共享内存描述块 | ◆ |
| video 帧环 | **180 MiB** | `0x4_C27E_0000` | ◆ |
| RTOS 堆 / 各任务栈 / ISP-AV 工作缓冲 | **未知（可能数百 MiB）** | 无符号/无配置表 | ◇ |

### ⑤.5 总账：4 GiB 里到底用了多少

| 分项 | MiB |
|---|---:|
| 引导区（U-Boot + gzip 内核 + DTB） | ~6 |
| rootfs0 + rootfs1 窗口 | 36.4 |
| **Linux RAM 窗口** | **160.0** |
| RTOS 内核 | 1.65 |
| compress_pr 应用 | 34.5 |
| postboot 镜像 | 15.9 |
| AI 模型 | 14.7 |
| IPC/audio 共享 | 2.25 |
| **video 帧环** | **180.0** |
| **可确认小计** | **≈ 451 MiB（占 4 GiB 的 11%）** |
| 其余（RTOS 堆、ISP/AV/编码工作缓冲、未用 DRAM） | ~3.55 GiB（◇ 未知） |

> **一句话**：**能算清的约 451 MiB，剩下的 3.5 GiB 没有证据说被用满**——其中至少还有一大块是 4K/60p 的 ISP/编码工作缓冲和 RTOS 堆，但固件里没有可直接读的分配表，静态只能到此为止。

---

## ⑥ 谁在吃 CPU / 内存

### 6.1 CPU

| 排名 | 对象 | 占用 | 性质 |
|---|---|---|---|
| 1 | Linux 内核（定时器/中断/内存回收） | 空闲时 ~1 IRQ/s，<0.5% | 系统开销 |
| 2 | psm / frameio / bt | 各 0.03–0.08% 单核 | 事件驱动，平时阻塞 |
| 3 | 其余 11 个守护进程 | 各 <0.03% | 同上 |
| 4 | RTOS 60 个任务 | 模拟器稳态不可见（idle） | 真机取景/录制时未知（◇） |

- **没有忙循环**：Linux 侧 59 次/秒的上下文切换、每秒 1 个定时器中断，说明全部进程都睡在 `poll/select/futex` 上。
- **RTOS 侧**：60 个任务 + 103 个信号量 + 62 个消息队列 = 典型的事件驱动实时系统；9 个闹钟 + 24 个定时器是周期性的来源，但周期值在固件里没有可读表（◇）。

### 6.2 内存

| 排名 | 对象 | 占用 | 性质 |
|---|---|---|---|
| 1 | **video 帧环** | **180 MiB** | RTOS 侧图像/视频缓冲，固定预留 |
| 2 | Linux RAM 窗口 | 160 MiB（实际用 66） | 其中 slab 16.4 + cache 13.6 + buffers 6.6 + anon 4.6 |
| 3 | rootfs 窗口 | 36.4 MiB | 其中 14.7 MiB 是窗口冗余（报告 205 建议回收 13.4 MiB） |
| 4 | compress_pr | 34.5 MiB | 代码/数据/资源，常驻 |
| 5 | postboot + AI 模型 | 30.6 MiB | 按需加载，AI 模型未必同时全在 |
| 6 | 用户进程 RSS | 18.0 MiB | 其中 frameio 3.6 MiB 最大 |

---

## ⑦ 边界（哪些是实测、哪些是估算、哪些测不到）

### 7.1 实测（◆）

| 结论 | 来源 |
|---|---|
| Linux 空闲 CPU ≈ 0.48% 单核；loadavg 0.00–0.07 | 模拟器 guest `/proc/stat`、`/proc/loadavg`（uptime 400–485 s） |
| Linux 只有 5 个中断源，空闲 1 IRQ/s | guest `/proc/interrupts` 两次采样 |
| Linux 内存：MemTotal 131.5 MiB，用 66 MiB，空闲 65.7 MiB，anon 4.6 MiB，slab 16.4 MiB | guest `/proc/meminfo` / `/proc/vmstat` |
| 18 个用户进程的 RSS（frameio 3.6 MiB 最大） | guest `/proc/<pid>/status` |
| `/dev/dri`、`/dev/fb0`、`/dev/mali` 不存在 | guest `ls`（M9） |
| 相机完整 bootup（PSM bootup done）且 16 个常驻进程在跑 | `uart0.log` + `/proc` |
| RTOS 三核在稳态采样中空闲/自旋，无业务任务 | QMP `info registers`，40 轮 × 4 核 |

### 7.2 静态确证（◆）

| 结论 | 证据 |
|---|---|
| NPU = VeriSilicon VIP（`verisilicon,vip-device`, IRQ 95, disabled） | DTB 605–611 |
| XM6 DSP + CNN 驱动框架被 Linux 关闭 | DTB 735–792、Kconfig “XM6/CNN Peripheral driver” |
| VIP Lite 运行时 + VPMN(NBG v1.14) 模型 | `compress_pr` 字符串、报告 167 |
| GPU = GC355 级 2D GPU（galcore + OpenVG，46 个 API） | `compress_pr` 字符串、clk/NoC 表、模拟器模型 |
| Linux 完全没有 GPU/显示驱动 | `CONFIG_DRM is not set`、无 FB 硬件驱动、rootfs 无 GL 库 |
| 4 GiB 物理地图 / 180 MiB video 区 | 报告 136 §1.3（DTB + loader1 描述块） |

### 7.3 估算（◇，不能当结论用）

| 项 | 为什么是估算 |
|---|---|
| 真机实时取景/录制时 RTOS 的 CPU% | 模拟器无 sensor 出帧、无镜头、无按键；TCG 的指令吞吐与真机不同 |
| NPU/GPU 的占空比 | 没有 perf 计数器；只能从“按需触发 + 320×256 小模型”推断为低 |
| RTOS 堆/ISP 工作缓冲的大小 | 固件里没有可读的分配表；只知道总 DRAM 4 GiB |
| 4K60/连拍/回放等峰值 | 需要真机 root shell + `/proc`/perf |

### 7.4 测不到 / 需要真机

1. **真机 CPU 占用**：需要拆机接 UART7（`0xE700070`，finit root shell，报告 177/185 已验证），在真机上跑 `top`/`/proc/stat`。
2. **RTOS 任务级 CPU**：T-Kernel 没有 `/proc`；需要 QEMU/gdbstub 或 RTOS trace（真机不可得）。
3. **NPU/GPU 利用率**：VIP/GC355 没有 Linux 侧计数器；只能从 RTOS 侧读寄存器或 perf。
4. **内存峰值**：需要真机在 4K60/连拍/回放时抓 `/proc/meminfo` 和 RTOS 侧 buffer 状态。

---

## 附录 A · 复现命令（模拟器实测）

```bash
# 1) 起 S5M2X V2.7 全套（UART7 = 交互 root shell）
cd ~/s5m2-emulator
export S5M2_UART_EXTRA=7 S5M2_RTOS_ANY=1 S5M2_TIMEOUT=0
setsid ./emulator/run.sh --kernel ~/emus5m2x/x27/kernel_x27.img --camera-ui --display none \
  --args "rdinit=/sbin/finit root=/dev/mtdblock0 \
          slram=slram0,0x4012A0000,+0x00400000,slram1,0x4016A0000,+0x02060000 \
          rootwait nr_cpu=1 nokaslr loglevel=7 console=ttyUSI0,115200n8 mem=160M rootdelay=30" \
  --dtb ~/emus5m2x/fin/dtb_uart1.dtb \
  --rootfs1 ~/emus5m2x/x27/rfs1_x27.image \
  --rootfs2 ~/emus5m2x/x27/rfs2_x27.image \
  --rtos ~/emus5m2x/x27/rtos_x27.bin \
  --nand-raw ~/emus5m2x/nand/s5m2x-pristine.raw \
  --rtos-payload ~/emus5m2x/06_compress_pr.v27x.bin \
  --qemu-args -serial tcp:127.0.0.1:7021,server=on,wait=off

# 2) 等 "PSM:… bootup done" 后，用 sht.py 在 ttyUSI1 上跑：
cat /proc/meminfo; cat /proc/stat; cat /proc/interrupts; cat /proc/loadavg
for p in /proc/[0-9]*; do n=$(cat $p/comm); r=$(grep VmRSS $p/status); \
  set -- $(cat $p/stat); echo "$p $n ${14} ${15} $r"; done

# 3) RTOS 核 PC 采样：QMP human-monitor-command "info registers" × 4 核 × 40 轮
```

产物：

```
work\hwload\
  209_meas.log        第一轮 shell 全量输出（meminfo/stat/interrupts/vmstat/mount）
  209_meas2.log       第二轮（loadavg 双采样、每进程 RSS/CPU、中断双采样）
  209_uart0.log       相机完整启动日志（含 Linux 内存账）
  209_qemu.log        QEMU 机器模型日志（RTOS 装载/CPU 启动）
  209_pcsamples.json  4 核 × 40 次 PC 采样
  209_derived.json    解析后的进程/RSS/中断数据
  tools/              本次使用的解析/驱动脚本
```

---

## 附录 B · 给“能不能用 NPU/GPU 做点别的”这个问题的直接回答

| 想法 | 可行性 | 原因 |
|---|---|---|
| 在 Linux 上跑 OpenGL ES / Vulkan | ❌ | 无 DRM/KMS、无 `/dev/dri`、无 Mesa/EGL/GLES |
| 在 Linux 上跑 OpenCL/CUDA 类计算 | ❌ | 没有 GPGPU；GC355 是 2D 矢量核，不支持通用计算 |
| 在 Linux 上跑自己的神经网络 | ❌ | VIP 的 DTB 节点 disabled；没有 `/dev/vip*`；VIP Lite 运行时只存在于 RTOS 应用里 |
| 用相机自身的 AI 主体检测 | ✅（只能通过相机 UI/API） | 检测在 RTOS 侧闭环，结果通过 AF/PTP 暴露，不开放原始 NPU |
| 让 RTOS 侧跑自定义模型 | ⚠️ 理论可行、工程极难 | 需要 NBG v1.14 / target 0x84 的编译器（公开 Acuity 只产 v2），且要过 `compress_pr` 的版本闸门（报告 167） |
| 把 GPU 当通用 2D 加速器 | ⚠️ 只能改 RTOS 应用 | 驱动/OpenVG 都在 `compress_pr` 里；改它 = 写 16.8 MB `compress_pr`（无恢复通道，报告 204/205 的风险结论） |

---

*报告 209 完。所有实测数据来自 2026-12-02 17:20–17:28 的模拟器会话；静态结论可脱离模拟器复现。*
