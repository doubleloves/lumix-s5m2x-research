# GPU2D / NPU 静态定位 REPORT

> 任务树：全库一致性审计与纠错 → 24-gpu-npu
> 代理：gpu-npu（lead 委派）
> 日期：2026-12-07
> 对象：LUMIX DC-S5M2X（MC8223X）V2.7
> 口径：`file → VA = 0x1_1CA36000 + file`；`VA → PA = VA + 0x3_00000000`。
> 方法：只读静态。全字节搜索 + AArch64（capstone）反汇编 + GPL 内核源码对照 + 既有报告交叉复核。
> **未启动/连接 QEMU 或模拟器，未上机，未改固件/相机，未上传。**

---

## 0. 结论（先给答案）

| 问题 | 答案 | 置信 |
|---|---|---|
| GPU2D MMIO base | **0x16E00000**，窗口 **0x1000**，IRQ **151（0x97）** | ◆ |
| 是什么核 | **Vivante GC355 级 2D/VG 核**（galcore 6.2.4.180378 + OpenVG 1.1 + EGL，无 3D/GLES） | ◆ |
| 2D blit/fill/scale/rotate 寄存器 | **不是固定 MMIO 组**；由 command buffer 提交到 +0x654/+0x658，2D 前端解析器状态 `PAR_2DRECT/PAR_2DDATA` | ◆机制/◇字段 |
| 是否只服务 UI | **是（UI/合成）**；未发现参与图像采集管线 | ◆ / ◇ |
| 有没有 NPU | **无独立命名的 NPU 节点/串**；但有 **VeriSilicon VIP**（`cnn_drv`，IRQ 95）+ `cnn_peri`（0x1d000000）+ VIP Lite + 7×VPMN，Linux 全 disabled | ◆ |
| master 的 NPU 命中 | 7 行 `neural`（VPMN neural model）真实命中；`NPU` 0 行；**不是** INPUT 子串 | ◆ |

产物：
- `analysis/443-data/24-gpu-npu/gpu_npu.csv`（逐项行）
- `analysis/443-data/24-gpu-npu/section.md`（块图/结论）
- `work/gpu_npu/REPORT.md`（本文件：证据/复现）

---

## 1. DTB 节点（`work/unpacked/dtb/devicetree.dts`，1099 行）

### 1.1 GPU / display / 2D：无节点（负结果）

全文搜 `gpu|mali|powervr|adreno|display|lcd|graphic|2d|hanu`：

- **无** gpu / mali / powervr / adreno / display / fb / 2d 节点。
- `clocks = <0x5 0x2e 0x5 0x2d>`（emmc）等 `2d` 只是十六进制数 `0x2d` 的偶然子串（行 549 等），不是 2D 节点。
- `compatible = "socionext,pvc04v-MC8223X-2ND", "socionext,sc2006"`（行 4）；`model = "Socionext pvc04v MC8223X"`（行 8）。
- CCU：`clk@d152000` `compatible = "socionext,milbeaut-m20v-2-ccu"`，`reg = <0x0 0xd152000 0x0 0x3000>`（行 66–73，phandle 5）。GPU2D 时钟门控/选择器都在此窗口，但没有 GPU 设备节点。

⇒ **GPU2D 完全由 RTOS 侧 `compress_pr` 驱动，Linux DTB 不暴露**（与 209/219 一致）。

### 1.2 NPU 类节点（全部 `status = "disabled"`）

**`cnn_drv`（行 605–611）：**

```dts
cnn_drv {
    compatible = "verisilicon,vip-device";
    ranges = <>;
    interrupts = <0x0 0x5f 0x4>;      /* GIC IRQ 0x5F = 95 */
    dma-ranges = <0x0 0x4 0x0 0xfffffffe>;
    status = "disabled";
};
```

- 111 个节点里**唯一**的 NPU 节点；`verisilicon,vip-device` = VeriSilicon VIP（Vivante EVIS）。
- **无 `reg`**：VIP 寄存器窗口在 Linux DTB 中未给出（由 RTOS 直接驱动）。
- 未绑定 ⇒ Linux 无 `/dev/vip*`，运行期不 probe。

**`cnn_peri`（行 749–754，`dsp_32bus`）：**

```dts
cnn_peri {
    compatible = "socionext,dsp-peri-device";
    is-xm6 = "";                       /* 0 = CNN，不是 XM6 */
    reg = <0x1d000000 0xcc 0x1d04042c 0x4>;
    status = "disabled";
};
```

- 与 XM6 DSP 共用 `0x1d000000` 外设窗口；`is-xm6 = 0` 区分 CNN。
- 相关节点：`xm6_peri`（行 741–748）、`dsp_ipcu_0/1`（755–773）、`xm6_ipcu_2/3`（774–785）全部 disabled。

### 1.3 与 GPU/NPU 有关的其他 DTB 事实

| 节点 | reg/IRQ | 用途 | 状态 |
|---|---|---|---|
| `clk@d152000` | 0xD152000, 0x3000 | CCU（含 gpu2d/cnn 门控/选择器） | okay |
| `cnn_drv` | IRQ 95, 无 reg | VeriSilicon VIP | disabled |
| `cnn_peri` | 0x1d000000 0xcc + 0x1d04042c 0x4 | CNN 外设窗口 | disabled |
| `snrtos0/1/2` | 0xc851000/0xc852000/0xc853000 | Linux↔RTOS IPCU | disabled |
| `shared_commem` | 0x4_AC00_0000 区 | 共享内存描述 | disable（拼写） |

---

## 2. GPU2D MMIO 定位（★核心）

### 2.1 静态配置默认值（file 0xB1E8C0）

`compress_pr_app.bin` 中 galcore 构造/默认配置函数 `file 0xB1E8C0`：

```
0xB1E930  90000002  adrp x2, #0x11d554000      ; file page 0xB1E000
0xB1E934  3DC2F040  ldr  q0, [x2, #0xbc0]      ; q0 = bytes @0xB1EBC0
0xB1E938  3C83C000  stur q0, [x0, #0x3c]       ; cfg+0x3c..0x4b
0xB1E93C  528012E2  mov  w2, #0x97
0xB1E940  B9004C02  str  w2, [x0, #0x4c]       ; cfg+0x4c = irqLineVG = 0x97
0xB1E944  90000002  adrp x2, #0x11d554000
0xB1E948  3DC2F440  ldr  q0, [x2, #0xbd0]      ; q0 = bytes @0xB1EBD0
0xB1E94C  3D802C00  str  q0, [x0, #0xb0]       ; cfg+0xb0..0xbf
0xB1E950  52810002  mov  w2, #0x800
0xB1E970  B900C002  str  w2, [x0, #0xc0]       ; cfg+0xc0 = 0x800
0xB1E974  52820002  mov  w2, #0x1000
0xB1E978  B900C402  str  w2, [x0, #0xc4]       ; cfg+0xc4 = 0x1000
```

数据（file 0xB1EBC0–0xB1EBEF）：

```
0xB1EBC0  FFFFFFFF 00000000 FFFFFFFF FFFFFFFF   ; q0 @0xB1EBC0
0xB1EBD0  80000000 00000000 16E00000 00000800   ; q0 @0xB1EBD0
0xB1EBE0  00000001178B5D98                       ; 指针(64-bit)
0xB1EBE8  00000001178B5C98                       ; 指针(64-bit)
```

⇒ cfg+0xb0 = 0x80000000, +0xb4 = 0, **+0xb8 = 0x16E00000**, +0xbc = 0x800；+0xc0 = 0x800，+0xc4 = 0x1000。

### 2.2 字段语义（选项打印函数 0xB1D3D0 / 0xB1E300）

对照 `0xB1E340`–`0xB1E470` 的 8 个打印点（每个 `ldr w1,[cfg+off]` 后 `ldr x0,="sdk:  ..."`）：

| 打印串（file） | cfg 偏移 | 值 | 语义 |
|---|---|---|---|
| 0x217FD28 `sdk:  irqLine = %d` | +0x44 | -1 | 3D IRQ |
| 0x217FD48 `sdk:  registerMemBase = 0x%08X` | +0xb0 | 0x80000000 | 3D base |
| 0x217FD70 `sdk:  registerMemSize = 0x%08X` | +0xbc | 0x800 | 3D size |
| 0x217FD98 `sdk:  irqLine2D = %d` | +0x48 | -1 | 2D IRQ |
| 0x217FDB8 `sdk:  registerMemBase2D = 0x%08X` | +0xb4 | **0** | 2D base（不用） |
| 0x217FDE0 `sdk:  registerMemSize2D = 0x%08X` | +0xc0 | 0x800 | 2D size |
| 0x217FE08 `sdk:  irqLineVG = %d` | +0x4c | **0x97** | VG IRQ |
| 0x217FE28 `sdk:  registerMemBaseVG = 0x%08X` | +0xb8 | **0x16E00000** | VG base |
| 0x217FE50 `sdk:  registerMemSizeVG = 0x%08X` | +0xc4 | **0x1000** | VG size |

关键指令（打印器）：

```
0xB1DEF8  F943C680  ldr  x0, [x20, #0x788]     ; x0 = cfg (0x1178B5CA0)
0xB1DEFC  B940B801  ldr  w1, [x0, #0xb8]       ; registerMemBaseVG
0xB1DF00  ...       ldr  x0, [x0, #0x7d0]       ; "sdk:  registerMemBaseVG = 0x%08X"
0xB1DF30  B940C401  ldr  w1, [x0, #0xc4]       ; registerMemSizeVG
0xB1DF34  ...       ldr  x0, [x0, #0x7d8]       ; "sdk:  registerMemSizeVG = 0x%08X"
0xB1DED0  B9404EA1  ldr  w1, [x21, #0x4c]      ; irqLineVG
0xB1DECC  ...       ldr  x0, [x0, #0x7c8]       ; "sdk:  irqLineVG = %d"
```

### 2.3 配置 → 每 GPU 寄存器基址 → MMIO（◆ 完整链）

**a) 设备构造（file 0xB1C360）拷贝寄存器基址：**

```
0xB1C388  D2805700  mov  x0, #0x2b8
0xB1C38C  B9404CD4  ldr  w20, [x6, #0x4c]       ; w20 = cfg->irqLineVG (0x97)
...
0xB1C4FC  B9407660  ldr  w0, [x19, #0x74]
0xB1C50C  B9018420  str  w0, [x1, #0x184]        ; 第 10 个 base 槽
0xB1C518  3100069F  cmn  w20, #1                ; if (irqLineVG != -1)
0xB1C520  B940BA60  ldr  w0, [x19, #0xb8]       ; cfg->registerMemBaseVG = 0x16E00000
0xB1C524  B9018420  str  w0, [x1, #0x184]       ; 覆盖为 VG base
```

**b) 槽 → 指针（file 0xB1C5D0）：**

```
0xB1C5D0  B9416020  ldr  w0, [x1, #0x160]
0xB1C5D4  34000060  cbz  w0, ...
0xB1C5D8  2A0003E0  mov  w0, w0
0xB1C5DC  F9008820  str  x0, [x1, #0x110]       ; [dev+0x110] = zero-ext(base)
```

**c) 读写 helper（file 0xB32540 / 0xB32600）：**

```
0xB3255C  AA0003F4  mov  x20, x0
0xB32560  91016017  add  x23, x0, #0x58
0xB32570  F9400681  ldr  x1, [x20, #8]          ; device 数组
0xB32574  8B334C21  add  x1, x1, w19, uxtw #3   ; + idx*8
0xB32578  F9408820  ldr  x0, [x1, #0x110]       ; register base = 0x16E00000
0xB3257C  B8754800  ldr  w0, [x0, w21, uxtw]    ; MMIO read: base + offset
0xB32580  B90002C0  str  w0, [x22]              ; out
```

写 helper（0xB32600）同构：`ldr x0,[x1,#0x110]; str w23,[x0,w22]`（0xB32630–0xB32638）。

⇒ **0x16E00000 不是“只出现在总线表里的地址”，而是 galcore 实际 `ldr/str` 的寄存器基址**。◆

**d) 旁证（非直证）：**

- 总线/NoC 地址表 `0x11554C8`、`0x1155508`、`0x1155544`、`0x1155548`、`0x1155584`、`0x11555C0`、`0x1155638`、`0x11556AC`、`0x11556E8` 等出现 `0x16E00000`，同片区有 `0x16D00000`/`0x18E00000`/`0x1AF00000`。
- 内核 `drivers/bus/milbeaut_noc.c`：`{E_NOC_BANK_ISP_GPU_2D_GPU2D, E_NOC_AREA_12, 8}`（GPU2D 挂在 NoC ISP 区）。
- 模拟器 `work/emus5m2x/s5m2.c`：`S5M2_GPU_BASE 0x16E00000`、`S5M2_GPU_VG_INTID 0x97`（模拟器作者设定，仅旁证，**不是实测**）。

### 2.4 CCU 时钟门控/选择器（源码级，◆）

`work/oss/panasonic/linux-4.19.124/drivers/clk/clk-milbeaut.c`：

```c
#define M20V_CLKSTOP1   0xa0
#define M20V_CLKSTOP(n) ((n - 1) * 4 + M20V_CLKSTOP1)
#define M20V_CLKSEL1    0x0
#define M20V_CLKSEL(n)  ((n - 1) * 4 + M20V_CLKSEL1)

{"aclk_gpu2d", M20V_AXI400MCLK, CLK_IGNORE_UNUSED, M20V_CLKSTOP(8), M20V_ACLK_GPU2D_ID, 6},
{"hclk_gpu2d", M20V_AHB200MCLK, CLK_IGNORE_UNUSED, M20V_CLKSTOP(8), M20V_HCLK_GPU2D_ID, 4},
{"gpu2dclk",   M20V_GPU2D_HANU, CLK_IGNORE_UNUSED, M20V_CLKSTOP(8), M20V_GPU2DCLK_ID, 0},
```

- `M20V_CLKSTOP(8) = 0xa0 + 7*4 = 0xBC`，CCU base 0xD152000 ⇒ **`gpu2dclk` gate = 0xD1520BC bit0**（bit1 写使能）；aclk bit6，hclk bit4。
- 选择器：`M20V_MUX_GPU2D` = CLKSEL(9)=0xD152020 `[27:21]`；`M20V_GPU2D_HANU` = 0xD152020 `[14:0]`；父时钟 `pre0..pre7_gpu2d`。
- gate 极性：`CLK_GATE_SET_TO_DISABLE` + `mlb_clk_gate_endisable()` ⇒ **bit=1 停**, bit=0 运行；`bit+1` 是写使能 strobe（`reg |= BIT(bit_idx + 1)`）。
- CNN/DSP 对应：`cnnclk` 0xD1520C8 bit24（parent `M20V_CNNCLK_HANU`, mux 0xD15200C [18:4]）；`aclk_cnn` bit26；`hclk_dsp` bit6；`dspclk1` bit2；`dspclk0` bit0。

---

## 3. GPU 驱动/任务/寄存器访问点

### 3.1 驱动身份（◆）

| 证据 | 位置 | 内容 |
|---|---|---|
| galcore 版本调用点 | file 0xB0F238 | `mov w4,#0xc09a; movk w4,#2,lsl#16` → **180378**；w1..w3=6/2/4 ⇒ 6.2.4.180378 |
| 配置打印 | file 0x217F630/0x217FD10 | `*** GPU DRV CONFIG ***` / `sdk:Galcore options:` |
| 特性库 | file 0xB23908 | 199 条 × 0xEC 查表（chipModel/rev/productID/ecoID/customerID） |
| 2D 解析器状态 | file 0x2181860–0x2181890 | `PAR_2DRECT0_ST/PAR_2DRECT1_ST/PAR_2DDATA0_ST/PAR_2DDATA1_ST` |
| DE/VG 活动位 | file 0x2180EA0/0x2180F48 | `DE not idle` / `VG not idle` |
| OpenVG API | file 0x2183530 起 | 46 个 `vg*`（含 `vgRotate` 0x2183A50、`vgScale` 0x2183A60） |
| EGL | file 0x217D080 起 | `eglCreateContext/eglBindAPI/eglChooseConfig…` |
| Vivante 商标 | file 0xB57210/0x21834D8 | `Vivante ` / `Vivante Corporation` |
| 3D/GLES | 全文件 | `glCreateProgram/glDrawArrays/glLinkProgram/GLES2/OpenGL ES` 0 命中（219 已核） |

### 3.2 命令提交 / 寄存器访问点（◆）

**提交函数 file 0xB23D30：**

```
0xB23D44  12800003  mov  w3, #-1
0xB23D48  52800282  mov  w2, #0x14
0xB23D54  94003A2B  bl   0xB32600          ; 写 +0x14 (INTR_ENBL) = -1
0xB23D5C  2A1503E3  mov  w3, w21          ; w21 = cmd buffer addr
0xB23D60  5280CA82  mov  w2, #0x654
0xB23D6C  94003A25  bl   0xB32600          ; 写 +0x654 = FE_COMMAND_ADDRESS
0xB23D74  91001E94  add  x20, x20, #7
0xB23D78  53034A94  ubfx w20, w20, #3, #0x10   ; size/8
0xB23D7C  32100280  orr  w0, w20, #0x10000    ; ENABLE
0xB23D80  52A00422  mov  w2, #0x210000
0xB23D84  2A020294  orr  w20, w20, w2
0xB23D88  B9409A61  ldr  w1, [x19, #0x98]
0xB23D90  1A801294  csel w20, w20, w0, ne
0xB23D9C  94003BD9  bl   0xB32D00          ; 事件/中断登记
0xB23DAC  7100041F  cmp  w0, #1
0xB23DB8  52807482  mov  w2, #0x3a4        ; 安全模式: MMUv2_SEC_COMMAND_CONTROL
0xB23DF0  5280CB02  mov  w2, #0x658        ; 普通: FE_COMMAND_CONTROL
```

同形提交点：`0xB248F0/0xB24964`、`0xB2B4F0/0xB2B608`、`0xB2D92C`。

**寄存器偏移使用普查**（对所有 `bl 0xB32540/0xB32600` 调用点回溯 `mov w2,#imm`，file 0xB00000–0xB52000，共 524 次调用；去重后偏移 0x0,0x4,0x8,0x10,0x14,0x18,0x1C,0x20,0x24,0x28,0x2C,0x30,0x34,0x3C,0x40,0x44,0x50,0x5C,0x74,0x78,0x7C,0x84,0x90,0xA4,0xA8,0xD4,0xD8,0xE8,0xEC,0x104,0x10C,0x14,0x18C,0x388,0x390–0x3A8,0x400–0x42C,0x438,0x448–0x480,0x500,0x504,0x558,0x55C,0x564–0x574,0x654,0x658,0x660,0x664,0x668,0x66C,0x7DC,0x7E4）。

> 注意：该普查的“偏移”是 helper 的第 3 个参数；个别调用点回溯可能取到相邻 `mov w2`（误差），但 0x654/0x658/0x400–0x42C/0x18C/0x3A4 等均由独立上下文复核（见下表）。

**独立复核的写点：**

| 偏移 | 调用点（file） | 值/上下文 |
|---|---|---|
| 0x42C | 0xB1CADC | MC timing |
| 0x654 | 0xB23D6C / 0xB248F0 / 0xB2B4F0 / 0xB2D92C | 命令缓冲地址 |
| 0x658 | 0xB23DFC / 0xB24964 / 0xB2B608 | 命令控制字 |
| 0x3A4 | 0xB23DC4 | 安全命令控制 |
| 0x400/410/404/408/40C | 0xB29F0C/0xB29F24/0xB29F3C/0xB29F54/0xB29F6C；第二处 0xB2DA38–0xB2DA98 | MC MMU 页表（同值） |
| 0x41C/418/428/420/424 | 0xB2A62C–0xB2A694 | MC 内存基址（同值） |
| 0x14 | 0xB23D54 | INTR_ENBL = -1 |

### 3.3 GPU 任务（◆）

| 任务 | TID | pri | entry file | entry VA | 名串 file |
|---|---|---|---|---|---|
| GPUS000 | 505 | 93 | 0xB31F80 | 0x1_1D567F80 | 0x114BD28 |
| GPUU000 | 506 | 94 | 0xB2E510 | 0x1_1D564510 | 0x114BD38 |
| GPUU001 | 507 | 94 | 0xB1BAE0 | 0x1_1D551AE0 | — |
| GPUS001 | 508 | 93 | 0xB4D800 | 0x1_1D583800 | — |
| GPUU002 | 509 | 94 | 0xB0DAD0 | 0x1_1D543AD0 | — |

- 5 个 entry 全部落在 **0xB0D000–0xB4D800（galcore/VG 代码区）**，不是图像管线区。
- 8 KiB 栈、`+0x20 = 0x00001041`（全池仅 5 个 GPU 任务）、等待对象在 `0x1_245Bxxxx`（GPU）——见 236-b/248。
- `GPUS000` 入口 0xB31F80 是“等待事件 → 调 [desc+0x10]”的服务循环；`GPUU001` 0xB1BAE0 是按索引分派 worker。语义未逐行定名 ◇。

### 3.4 2D 操作如何下发（结论）

- **blit/fill/scale/rotate 不是 MMIO 功能寄存器组**。它们是 command buffer 中的 2D 命令（`FE_OPCODE_DRAW_2D = 0x04`，`cmdstream.xml.h:45`；`LOAD_STATE` 写 DE 状态），由 galcore 提交（0x654/0x658）。
- 2D 前端解析器状态名 `PAR_2DRECT0/1_ST`、`PAR_2DDATA0/1_ST` 是“命令流里 2D 操作存在”的直证（file 0x2181860–0x2181890）。
- 具体 DE 字段（源/目标地址、stride、尺寸、旋转/缩放矩阵）需解 `state_2d`/`DRAW_2D` 命令流；本轮时间盒内未展开 ⇒ ◇。

---

## 4. 字符串证据（file offset）

### 4.1 GPU

```
0x217F630  *** GPU DRV CONFIG ***
0x217F650  Galcore version %d.%d.%d.%d
0x217F730  [galcore]: GPU[%d] hang, automatic recovery.
0x217F760  [galcore]: Stop driver to keep scene.
0x217FD10  sdk:Galcore options:
0x217FD28  sdk:  irqLine           = %d
0x217FD48  sdk:  registerMemBase   = 0x%08X
0x217FD70  sdk:  registerMemSize   = 0x%08X
0x217FD98  sdk:  irqLine2D         = %d
0x217FDB8  sdk:  registerMemBase2D = 0x%08X
0x217FDE0  sdk:  registerMemSize2D = 0x%08X
0x217FE08  sdk:  irqLineVG         = %d
0x217FE28  sdk:  registerMemBaseVG = 0x%08X
0x217FE50  sdk:  registerMemSizeVG = 0x%08X
0x2180DB8  [galcore]: Feature database is not found,chipModel=...
0x2180E38  ***   GPU STATE DUMP   ***
0x2180EA0  DE not idle
0x2180F48  VG not idle
0x2181388  GPU[%d](ChipModel=0x%x ChipRevision=0x%x):
0x21815E0  [galcore]: GPU is not present.
0x2181860  PAR_2DRECT0_ST
0x2181870  PAR_2DRECT1_ST
0x2181880  PAR_2DDATA0_ST
0x2181890  PAR_2DDATA1_ST
0x21834D8  Vivante Corporation
0x2183A50  vgRotate
0x2183A60  vgScale
0x114BD28  GPUS000
0x114BD38  GPUU000
```

### 4.2 NPU / AI

```
0x2184708  vipcore error, cant delete Interrupt Event
0x2184738  vipcore, video memory is NULL
0x2184798  vipcore error, cant create Interrupt Event
0x21847C8  vipcore, no this state=%d in set power clk
0x21847F8  ### VIP Lite Version %d.%d.%d Patched 2022/10/11 ###
0x2184830  nbg request buffer dims:
0x2184858  , vip buffer dims:
0x1D622C8  human_detect_get_ian_ipu_out
0x1D622E8  human_detect_mid_vip_line
0x1D62308  human_detect_middle.c
0x1D623D8  human_detect_middle_api.c
0x1D623F8  human_detect_middle_isp.c
0x1D62418  human_detect_middle_nand.c
```

独立 `npu|neural|tensor` 词：**0 命中**（词边界扫描）。`input` 含 `npu` 子串 —— 这就是大小写不敏感裸扫 `npu` 的误命来源。

---

## 5. NPU 负结果（规范写法）

> **未发现独立命名的 NPU**（扫描范围/方法见 §5.1）。但存在 AI 加速硬件路径：**VeriSilicon VIP**（DTB `cnn_drv`，IRQ 95；`cnn_peri` 0x1d000000 窗口）+ **VIP Lite** 运行时 + **7 × VPMN** 模型 + **CEVA-XM6 CDNN**；Linux DTB 中全部 `status="disabled"`，由 RTOS 侧 `human_detect_middle` 闭环使用。**不能写“没有 NPU”。**

### 5.1 扫描范围/方法

| # | 范围 | 关键词/方法 | 结果 |
|---|---|---|---|
| 1 | `devicetree.dts` 1099 行 | `npu|neural|tensor|cnn|vip|ai` | cnn_drv/cnn_peri 命中；无 npu/neural/tensor 节点 |
| 2 | `compress_pr_app.bin` 36,160,000 B | ASCII 串 + `\b(npu|neural|tensor)\b` | 0 命中 |
| 3 | app 串 | `VIP/vipcore/nbg/vip lite` | 7 命中（§4.2） |
| 4 | app 串 | `human_detect` | 6 命中 |
| 5 | CCU 表 | `cnnclk/aclk_cnn/hclk_dsp/dspclk0/1` | 5 gate + 3 mux 命中 |
| 6 | `rtos_descriptor_tables.csv` 999 行 | `gpu|hanu|npu|cnn` icase | 0 命中（注：该表不含 TCB 全表） |
| 7 | `master_rows.csv` 7992 行 | `\bnpu\b|neural|tensor` | neural 7 行（BASE-0077..0083）；NPU 0 行 |
| 8 | 模型清单 | `hm_d_nw_1st..7th` | 7×1,441,792 B = 10,092,544 B VPMN |

### 5.2 master_rows 复核（对任务卡口径的纠正）

- 任务卡称“master 的 NPU 命中是 INPUT 子串”。**本版 master 不成立**：
  - `master_rows.csv` 行 112–118 = `BASE-0077..0083`，备注为 `UPD 组件 #50..#56 hm_d_nw_1st..7th：... VPMN neural model ...` —— 这是**真实的 neural 语义**，共 7 行。
  - 独立 `NPU` 词：0 行。
  - “INPUT 子串误命”只在**大小写不敏感裸扫 `npu`**时发生（`input` = i-**npu**-t），属 app 串扫描的假阳性；master 的 7 行不是假阳性。

### 5.3 为什么仍写“无独立命名 NPU”

- 没有 `npu`/`neural`/`tensor` 的设备节点、任务名、设备文件、驱动名；
- AI 硬件以 **VeriSilicon VIP**（厂商名）+ **CNN**（`cnn_drv/cnn_peri/cnnclk`）命名，不以“NPU”命名；
- 因此“独立命名的 NPU”是负结果，“AI 加速器”是正结果 —— 两者分开写，避免绝对化。

---

## 6. 复现命令

Python 用项目 venv（`.venv\Scripts\python.exe`）。以下命令均在 `<workdir>` 下执行；不写文件、不连网/模拟器。

### 6.1 反汇编（现有工具）

```powershell
# 配置默认值/选项打印
.venv\Scripts\python.exe work\chain\disf.py 0xB1E8C0 0xB1EBB8
.venv\Scripts\python.exe work\chain\disf.py 0xB1E300 0xB1E470

# 设备构造 → 寄存器基址槽 → MMIO helper
.venv\Scripts\python.exe work\chain\disf.py 0xB1C360 0xB1C640
.venv\Scripts\python.exe work\chain\disf.py 0xB32540 0xB32640

# 命令提交
.venv\Scripts\python.exe work\chain\disf.py 0xB23D30 0xB23E20

# GPU state dump（0x660/0x664 循环、0x18/0x1C/0x20/0x24 身份读取）
.venv\Scripts\python.exe work\chain\disf.py 0xB29340 0xB29680
```

### 6.2 字符串/词边界扫描（内联 Python，无落盘）

```powershell
.venv\Scripts\python.exe -c "
import re
d=open(r'work/compress_pr_app.bin','rb').read()
for m in re.finditer(rb'[ -~]{4,}',d):
    s=m.group().decode('latin1')
    if re.search(r'(?i)\b(npu|neural|tensor)\b',s) or re.search(r'(?i)vip lite|vipcore|nbg request|human_detect',s):
        print(hex(m.start()),repr(s[:100]))
"
```

### 6.3 DTB 节点

```powershell
Select-String -Path work\unpacked\dtb\devicetree.dts -Pattern 'cnn_drv|cnn_peri|verisilicon|vip-device' -Context 2,12
```

### 6.4 CCU 时钟（GPL 源码）

```powershell
Select-String -Path work\oss\panasonic\linux-4.19.124\drivers\clk\clk-milbeaut.c -Pattern 'gpu2dclk|cnnclk|aclk_gpu2d|M20V_CLKSTOP\(8\)|M20V_CLKSTOP\(11\)'
Select-String -Path work\oss\panasonic\linux-4.19.124\drivers\bus\milbeaut_noc.c -Pattern 'GPU_2D'
```

### 6.5 master_rows 复核

```powershell
.venv\Scripts\python.exe -c "
import re,csv
rows=list(csv.reader(open(r'analysis/443-data/00-base/master_rows.csv',encoding='utf-8',errors='replace')))
for i,r in enumerate(rows,1):
    if re.search(r'(?i)\bnpu\b|neural|tensor', ','.join(r)):
        print(i,r[0],r[11][:120] if len(r)>11 else '')
"
```

---

## 7. 与历史报告的一致性

| 报告 | 结论 | 本报告核对 |
|---|---|---|
| 209 | 有 NPU（VIP+XM6）和 2D GPU；Linux 都不能用；GPU=GC355 级 | 成立；本报告补 **VG base 0x16E00000/size 0x1000/IRQ 0x97** 与命令提交点 |
| 219 | vendor=Vivante GC355/GC555；0x16E00000 是合理推断（◇）；型号只能运行期读 0x20；无 GPU 实验证明 UI 依赖 | 本项目把 0x16E00000 从 ◇ 提升到 ◆（配置默认值+字段映射+device 构造+MMIO helper 四段直证）；型号仍 ◇ |
| 236-b/248 | GPUS000/001、GPUU000–002，pri 93/94，8 KiB 栈，entry 在 0x1_1D5xxxxx | 成立；本报告给出 file 偏移并确认全部落在 galcore 区 |
| 443-data/02-hw | GPU2D/CNN/DSP 时钟交接态为停，Linux/RTOS 静态开写未扫到 | 一致；本报告给出 gate/mux 精确偏移与极性 |
| 451 | “没有发现独立 NPU，现有 NPU 命中是 INPUT 子串误命” | **部分需纠正**：独立 NPU 仍 0 命中，但 master 的 7 条 neural 是真实 VPMN 描述；INPUT 误命只在裸扫 `npu` 子串时出现 |
| 167 | VPMN=NBG v1.14 hw_target 0x84，消费者 VIP Lite | 引用作旁证 |

---

## 8. 边界与未决

1. **无真机/模拟器动态验证**：IRQ 0x97、base 0x16E00000、ChipModel 都是静态配置；真机值需运行期读（只读方案：UART7 root + devmem，报告 177/185）。
2. **GC355 vs GC555**：静态不可分；读 `0x16E00000+0x20/0x24/0x1C/0x34/0x74` 可确诊（219 §7.3）。
3. **2D 命令字段**：blit/fill/scale/rotate 的具体 DE 字段在 command buffer 里，本轮未解；下一步是解 `LOAD_STATE`/`DRAW_2D`（`state_2d`），不是继续扫 MMIO。
4. **寄存器偏移普查的误差**：helper 调用点回溯 `mov w2` 可能有 ±1 条误差；0x654/0x658/0x400–0x42C/0x18C/0x3A4 已独立复核，其余按 ◇ 处理。
5. **NPU 负结果的边界**：只覆盖 DTB/app/CCU/RTOS 描述符表/master；未扫全部 UPD 组件二进制与全部 RTOS 任务表（TCB 表在 236-b/248），不能外推为“全库绝对没有”。
6. **“GPU 不参与图像管线”是负结果**：静态未见调用点/字符串 ≠ 运行期绝对不碰；需动态 trace 才能升级为 ◆。

---

## 9. 产物清单

```
analysis/443-data/24-gpu-npu/gpu_npu.csv     逐项：base/or value/evidence/confidence/notes
analysis/443-data/24-gpu-npu/section.md      GPU2D 块图/驱动路径/UI-only；NPU 扫描/负结果
work/gpu_npu/REPORT.md                       本文件：DTB/字符串/反汇编引用/复现
```

未改动 `master_rows.csv` 或任何其它既有文件；未写密钥/序列号/公网 IP/凭据。
