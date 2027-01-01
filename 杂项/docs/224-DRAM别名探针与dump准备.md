# 224 · DRAM 别名探针与 dump 准备

> **日期**：2026-12-02
> **对象**：Panasonic DC-S5M2X（MC8223X），固件 V2.7（`0x0274`）
> **性质**：纯静态分析 + 离线工具 + dry-run；**没有连接相机、没有写任何 flash、没有改任何真机字节**。
> **证据等级**：◆ 直接证据（反汇编/逐字节/实机旁证）｜◇ 强推断（多源自洽，未单点实测）｜○ 未验证（要上机）
> **前置**：210（服务模式手册）、212（RTOS 观测）、223（刷自制固件方案）、141（UPD 重打包）、85（2370 实现）
> **产物**：`work\dumpprep\`（探针、read-proof、A/B 驱动、stub 生成器、操作手册）

---

## ① 一句话结论

**静态预判：CPU 侧 32 位→DRAM 别名大概率不存在（约 85%），但 SoC 的 32 位 DMA 端口确实有别名；是不是 CPU 也能用，只有 10 分钟的探针能回答。**

五句话拆开：

1. **硬件有 32 位别名，但写在 DMA 端口上。** S5M2X 的 DTB 里，32 位外设总线的 `dma-ranges = <0x0 0x4 0x0 0xfffffffe>`（32 位地址 `0x0` → DRAM PA `0x4_00000000`），SDHCI 是 `<0x80000000 0x4 0x0 0x80000000>`（`0x80000000` → `0x4_00000000`）。这是**设备 DMA** 的翻译，不是 CPU 的地址映射；`soc` 节点给 CPU 的 `ranges` 是 0–4 GiB 恒等，DRAM 在 `0x4_00000000` 只有 36 位 PA 才够得到。
2. **CPU 侧的低 4 GiB 已经被 SRAM/MMIO 占满。** EL3 boot monitor 在 `0x08200000`、loader SRAM 在 `0x08400000`、MMIO 在 `0x0C000000–0x4B3FFFFF`。实机 `0x9B @0x0 = 0x0040`、`@0x10 = 0x1007`，正好等于 loader SRAM `0x08400000` 的头两个半字——**`0x0` 是 loader SRAM 的 32 位别名，不是 DRAM**。这一条把"0x0 整体平移到 DRAM"的 H1 基本判死。
3. **EL3 和 RTOS 都只用 36 位 PA 访问 DRAM。** loader1 的 boot monitor `SCTLR_EL3.M=0`（MMU 关），用 `movz/movk #4, lsl #32` 拼出 `0x4_0008C08` 去读写 warm-boot 握手字；RTOS 的 `TCR_EL1=0xB0197519`（39 位 VA、64 KiB granule）、`TTBR0_EL1=0x4_0FBD0000`，启动 stub 用 `0x1_14660000 + 0x3_00000000 = 0x4_14660000`。两套代码都没有"32 位 DRAM 地址"的先例。
4. **如果探针命中**：`0x5C` 直接读 DRAM（3–4 ms/KiB，250–333 KB/s），配 EL3 mailbox stub 把 NAND 读进 4 MiB DRAM scratch，全片 **20–25 分钟**（63 块）。**A 方案唯一的风险是 scratch 选错**——stub 会写 4 MiB DRAM；没有"绝对空闲"的证据时，不如走 B。
5. **如果探针不中，不要按"4 KiB/张照片"算 2–6 小时。** 用 **burst 半常驻 stub**（16 块/张照片，每块 28 KiB，host 用 `0x9C` 写 ack）：外部实测 `0x9C` 181 个半字写含回读约 1 s（~5.5 ms/写，不是报告 212 说的 0.7 s），一块 28 KiB 的循环约 0.113 s，接近 `0x5C` 的 250 KB/s 上限。按这个口径，B 方案 **40–55 分钟**（N=16）或 **22–30 分钟**（N=64）；只有 `bigbuf`（1 块/张照片）才是 6–7 小时。

**给用户的一句话：**

> 先跑 10 分钟只读探针；命中走 A（20–25 分钟），不中走 B burst（40–55 分钟 N=16 / 22–30 分钟 N=64）。无论哪条，**先做 read-proof（2 张照片）**；read-proof 不过就停在 T1+T2。相机现在不在线，本轮没有上机，所有结论和工具都等第一次上机回填。

---

## ② 静态预判：地址映射分析

### 2.1 物理地址图（◆）

```
0x00000000  低地址 SRAM / 复位跳板；0x0 = loader SRAM 0x08400000 的别名
0x08200000  EL3 boot monitor（84,144 B，loader1[0x800:] 的加载地址）
0x0820C480  EL3 stub 槽（0x380 = 896 B）
0x08400000  loader SRAM 64 KiB（stub 的中转缓冲）
0x0C000000  MMIO 起点：GIC 0x0D000000、misc 0x0D150000、UART 0x0E700000、
            SD 0x19830000、USB3 0x19880000、XM6 0x1C200000/0x1D000000、
            boot-ctrl 0x14010000、PCIe 0x1A000000、reset 0x1BA00000
0x4B400000  MMIO 终点（之后到 0xFFFFFFFF 没有 CPU 侧映射）
── 以上 32 位可寻址（服务模式 0x9B/0x9C/0x5C 能到）────────────────
0x4_00000000  DRAM 基址（36 位 PA；0x400000000）
0x4_00180000  U-Boot 加载地址
0x4_00200000  gzip kernel
0x4_01290000  DTB
0x4_03700000  Linux RAM 窗口（160 MiB → 0x4_0D700000）
0x4_0F926000  RTOS 镜像（1,726,976 B）
0x4_0FBD0000  RTOS 页表
0x4_1464EE20  RTOS 内核 sysmem（54.92 MiB → 0x4_17D3A5F0）
0x4_1CA36000  compress_pr 应用（36,160,000 B → 0x4_1ECB2200）
0x4_AC000000  IPC 描述块 / buf / sync
0x4_ACF08000  audio 1.5 MiB
0x4_C27E0000  video 帧环 180 MiB
```

来源：DTB `memory@4,03700000`、`soc` 节点、报告 212 的 39 段地图、loader1/RTOS 反汇编。
**DRAM 用 36 位 PA 表示；32 位地址字段最高只能到 `0xFFFFFFFF`，够不到 `0x4_xxxxxxxx`。**

### 2.2 DTB 的 dma-ranges：32 位 DMA 别名确实存在（◆）

`devicetree.dts` 里三处关键条目（父节点 `soc` 是 `#address-cells=2`）：

| 节点 | 条目 | 解释 |
|---|---|---|
| `soc` | `dma-ranges = <0x4 0x0 0x4 0x0 0x4 0x0>` | 40 位 DMA 主设备：`0x4_00000000` → `0x4_00000000`，16 GiB 恒等 |
| `arm_32bus` | `dma-ranges = <0x0 0x4 0x0 0xfffffffe>` | 32 位 DMA 主设备：`0x0` → `0x4_00000000`，4 GiB 窗口 |
| SDHCI `mmc0` | `dma-ranges = <0x80000000 0x4 0x0 0x80000000>` | SDHCI 的 32 位 DMA：`0x80000000` → `0x4_00000000`，2 GiB 窗口 |

这三条证明：**SoC 的 32 位 DMA 端口上有一个"32 位地址 → DRAM"的硬件翻译**。
但 `dma-ranges` 是 Linux 用来给**设备**编程 DMA 地址的属性，翻译发生在设备端口/总线桥，
不是 CPU 的 load/store 路径。`soc` 给 CPU 的 `ranges = <0x0 0x0 0x0 0x0 0x0 0xffffffff>`
是 0–4 GiB 恒等；CPU 要访问 DRAM，必须用 36 位 PA。

> **这就是探针还有价值的理由**：硬件里确实存在 32→DRAM 的翻译器，只是不知道它挂不挂在 CPU 端口上。
> H2（`0x80000000`）就是照着 SDHCI 的窗口选的。

### 2.3 EL3 boot monitor 只用 36 位 PA（◆）

**loader1 文件与 SRAM 的映射**（逐字节验证）：

```
loader1.bin  = 131,072 B  sha256 f2fd6cd3d04f30e4...
loader1[0x000:0x800]  = 头部（不是代码）
loader1[0x800:...]    = 加载到 0x08200000 的 boot monitor
on-chip dump 08200000-082148b0.bin (84,144 B, sha256 67d0ca39...)
  == loader1[0x800:0x800+84144]   ← 逐字节相同
```

> 注意：`work\loader1_a64_full.dis` 的地址整体比真实地址 **+0x800**（它是从文件 0 开始按 0x08200000 起的）。
> 引用 boot monitor 地址时以 on-chip dump 为准；本报告所有 `0x0820xxxx` 都已按 dump 校正。

**MMU 关**：`0x082008A0` 读 `SCTLR_EL3`，`0x082008B0` 用 `and #~1` 清 M 位，之后不建页表。
所以 boot monitor 的每一条 load/store 都是**物理地址**，要到 DRAM 必须拼 36 位。

**36 位 PA 的直接证据**（`0x08200248`）：

```
08200248  mov  x2, #0xc08
0820024c  movk x2, #8,    lsl #16
08200250  movk x2, #4,    lsl #32      ; x2 = 0x4_0008C08
08200254  ldr  x0, [x2]                ; 读 warm-boot 握手字
08200258  mov  x1, #1
0820025c  movk x1, #0xbeef, lsl #16
08200260  movk x1, #0xcafe, lsl #32
08200264  movk x1, #0xdead, lsl #48    ; x1 = 0xdeadcafebeef0001
08200268  cmp  x0, x1
0820026c  b.ne ...
08200270  mov  x0, xzr
08200274  str  x0, [x2]                ; 清握手字
```

`analyze_loader1.py` 扫全镜像的结论：

| 项 | 结果 |
|---|---|
| 字面量池里的 DRAM 常量 | 70 处，绝大多数是 `0x4_00000000`（DRAM 基址）+ 偏移 |
| 用 36 位 PA 的 DRAM 访问 | `0x08200254/0x08200274` → `0x4_0008C08`（握手字）等 |
| 已知 DRAM 低 32 位（`0x0F926000`/`0x1CA36000`/`0x03700000`）作为地址出现 | **0 处** |
| 结论 | boot monitor 没有"32 位 DRAM 地址"的用法；它只会拼 36 位 |

### 2.4 RTOS MMU 也是 36 位 PA（◆）

`rtos.bin` 加载在 PA `0x4_0F926000`；启动 stub 的前 0x100 字节：

```
40F926050  ldr  x6, [pc, #0x178]   ; 0x1_14660000 (VA)
40F926054  ldr  x1, [pc, #0x17C]   ; 0x3_00000000
40F926058  add  x6, x6, x1         ; PA 0x4_14660000 -> SP
...
40F926078  ldr  x4, [pc, #0x160]   ; 0
40F92607c  ldr  x5, [pc, #0x164]   ; 0x1_1464EE20 (sysmem 起点 VA)
40F926080  ldr  x6, [pc, #0x168]   ; 0x1_17D3A5F0 (终点 VA)
40F926084..40F926094              ; 清零循环
```

MMU 初始化在 `0x40F9263D0`：

```
TCR_EL1  = 0xB0197519  (literal 0x40F9263F4/3F8)
  T0SZ=25 -> 39 位 VA；TG0=1 -> 64 KiB granule；IRGN0/ORGN0=WB；SH0=inner
TTBR0_EL1 = 0x4_0FBD0000  (literal 0x40F926448)
页表构建  = 0x40F926220..0x40F9263A8
  表基址 0x4_0FBD0000 (literal 0x40F9263B0)
  下一级 0x4_0FBE0000 (literal 0x40F9263B8)
  填充 8192 个 8 B 表项（0x10000 B），表项指向 0x4_0FBE0000 + i*0x10000
  后半段用 x1=0x4_00000000、x5=0x721/0x729 写块描述符
```

⇒ RTOS 的 VA 是 33 位（`0x1_xxxxxxxx`），PA 是 36 位（`0x4_xxxxxxxx`），
**VA = PA − 0x3_00000000**。它的页表里没有"32 位 VA → DRAM"的映射。

### 2.5 实机旁证：`0x0` 是 loader SRAM 的别名，不是 DRAM（◆）

外部同型号同 FW 的只读探针（`s5iix-own-usb-peek-20261124`）实测：

```
0x9B @ 0x00000000 = 0x0040
0x9B @ 0x00000010 = 0x1007
0x9B @ 0x08200000 = 0x03E0   ; MOV X0,XZR 的低半字
```

对照 on-chip dump `08400000-08410000.bin`：

```
0x08400000: 40 00 00 58 00 00 1f d6 ...  -> 半字 0x0040
0x08400010: 07 10 02 02 ...              -> 半字 0x1007
```

**`0x0` 和 `0x10` 与 loader SRAM `0x08400000`/`0x08400010` 逐字节相同**。
外部把这条写成"loader SRAM aliased at 0x0"。它证明两件事：

1. 服务模式 handler 把命令里的 32 位值当**物理地址**直接用（不是 Linux VA，也不是再加一个基址）；
2. 低 32 位空间的 `0x0` 已经被 loader SRAM 占了，**不可能再整体平移到 DRAM**（H1 基本判死）。

另一个旁证：外部 `s5iix-0x5c-test-20261125` 用 `0x5C` 读 `0x08402C00` 和 `0x08200000`
都成功，并明确写"Like 0x9B, it takes 32-bit addresses, so DRAM still needs the EL3 staging"。
他们在同型号上做 DRAM 读取时用的是 EL3 stub（stage 2a/2b/2c），没有找到直接的 32 位 DRAM 读。
这不能证明"一定没有"，但说明**至少他们没有发现**。

### 2.6 三个候选窗口与概率

| 假设 | 窗口 | 理由 | 主观概率 |
|---|---|---|---:|
| **H1** | `0x00000000` | 最朴素的"PA 低 32 位截断"；但 `0x0` 已是 loader SRAM 别名 | **5%** |
| **H2** | `0x80000000` | DTB 里 SDHCI 的 `dma-ranges` 正是 `0x80000000→0x4_00000000`；CPU 端口是否共用未知 | **10–12%** |
| **H3** | `0x40000000` | 任务书里的另一个候选；`0x40000000` 落在 MMIO 区间，最不自然 | **2%** |
| 合计 | | | **~15–18%** |

> 概率是主观的，但方向明确：**别名大概率没有**。探针 10 分钟就能把 15% 排除掉，值得做。

### 2.7 静态预判结论

```
CPU 侧 32 位 -> DRAM 别名？
├─ 硬件翻译器：DMA 端口有（DTB dma-ranges）◆
├─ CPU 端口：低 4 GiB 被 SRAM/MMIO 占满；0x0 是 loader SRAM 别名 ◆
├─ EL3/RTOS：都用 36 位 PA ◆
├─ 外部同型号：DRAM 读取走 EL3 staging，没有直接 32 位读 ◇
└─ 判定：大概率没有（~85%）；H2 是唯一值得先试的窗口
```

---

## ③ 别名探针工具（`probe_alias.py`）

### 3.1 它做什么

只读，用 `0x5C` 读 1 KiB，和已知镜像逐字节比。三个窗口 × 两个已知目标：

> **为什么不用 `svc.py` 直接读**：`svc.py` 的 `READ_WINDOWS` 只允许
> `0x0–0x10000`、`0x08200000–0x08214900`、`0x08400000–0x08410000`；
> `0x1CA36000`/`0x8F926000` 会在发帧之前被拒绝。探针复用了**同样的帧格式**
> （`common.py`），但只读、不带 allowlist；写路径没有暴露。

| 顺序 | case | 地址 | 期望 |
|---:|---|---|---|
| 1 | `H2-rtos` | `0x8F926000` | `rtos.bin[0:1024]`（`a00038d5...`） |
| 2 | `H1-rtos` | `0x0F926000` | 同上 |
| 3 | `H3-rtos` | `0x4F926000` | 同上 |
| 4 | `H2-app` | `0x9CA36000` | `compress_pr_app.bin[0:1024]`（`bf3b03d5...`） |
| 5 | `H1-app` | `0x1CA36000` | 同上 |
| 6 | `H3-app` | `0x5CA36000` | 同上 |
| 7 | `H2-base` | `0x80000000` | 未知（窗口基址，记录用） |

### 3.2 结果分类

| 状态 | 含义 | 动作 |
|---|---|---|
| `MATCH` | 1 KiB 与期望完全相同 | 别名成立；同窗口的 `*-app` 会自动再测一次 |
| `MISMATCH` | 可读但不是期望内容 | 被别的映射占用；记录，可继续下一个 |
| `ZERO` / `FF` | 全 0 / 全 FF | 可能是空洞或未初始化；记录 |
| `WEDGE` | 超时/掉 USB | 地址未映射，handler 死了；断电重进，`next` 继续 |

### 3.2.1 已知哈希（比对基准）

| 对象 | 大小 | SHA-256 |
|---|---:|---|
| `loader1.bin` | 131,072 | `f2fd6cd3d04f30e4aa55068a76197068e06d6487853df872a63fb0b65522a7ad` |
| `program.bin` | 46,923,776 | `965f7129233513fbc3f9086c0cb6c70c86826e98c8ff455000dc7682957d46da` |
| `compress_pr` 容器 | 16,777,216 | `cca4f437016c59720e6b950cebcafbc093f4613d41b6ffdca047e76d661fd5ce` |
| `compress_pr` 解压后 app | 36,160,000 | `75a4946f2b762f0bee32fcd501fcdac0ff7e00f4ba31ab46fa84e2b69eb3b333` |
| `rtos.bin` | 1,726,976 | `d5560d157761dd322b341dc41fae26e665b4c1d46fe3f81077273eb2f5d843d7` |
| `rtos.bin[0:1024]` | 1,024 | `aef60f71754e68ea65616b4f2fe4478e1f770d9a25aa9e7021e06b325d22bc74` |
| `app[0:1024]` | 1,024 | `43d6f643b595caace4baef0680ccf9f938fb1fd73bac409503f73b496a502dbd` |

`MISMATCH` 时会用 `bytes.find` 在期望文件里找这个 1 KiB 块；如果找到了但偏移不是 0，
会打印 `found_at_expected_file_offset`——这能识别"窗口带偏移"的别名。

### 3.3 一键命令

```powershell
cd work\dumpprep
.\probe.ps1 plan                 # 打印计划（不需要相机）
.\probe.ps1 status               # 只做健康检查
.\probe.ps1 run H2-rtos          # 一次只探一个（推荐）
.\probe.ps1 next                 # wedge 后告诉你下一个
.\probe.ps1 summarize            # 汇总
```

dry-run（无相机）：

```powershell
& $py work\dumpprep\tools\probe_alias.py run --only H2-rtos --dry-run
```

### 3.4 安全性

- 只发 `0x9B`/`0x5C` 读，**没有写路径**；
- 读未映射地址会 wedge，但断电重进即恢复；不会写 flash/eeprom；
- 脚本在 switch 不等于 `0xFC64` 时拒绝运行（防止在别人的 stub 上叠加）；
- 每个 case 的结果立刻写 `out\probe_results.json`，wedge 也不丢。

### 3.5 本轮 dry-run 结果

```
H2-rtos  expected rtos.bin[0:1024] sha256 aef60f71754e68ea...
H2-app   expected compress_pr_app.bin[0:1024] sha256 43d6f643b595caac...
H2-base  expected: unknown
```

（相机不在线，未做真机读。）

---

## ④ read-proof 工具（`readproof.py`）

### 4.1 目标

读 flash `0x0` 和 `0x80000` 各 4 KiB，和官方 V2.7 明文逐字节比。两段都中 ⇒ NAND 读栈可用。

| 段 | sector | count | 期望 | 4 KiB SHA-256 |
|---|---:|---:|---|---|
| flash `0x00000` | 0x000 | 8 | `loader1[0:0x1000]` | `7065f453ce2bad4b49f94dc03ac60de199eb2ec5eb82e8e7a37ce20825e15970` |
| flash `0x80000` | 0x400 | 8 | `program[0:0x1000]` | `2738ff412d6079f1f3ef9ae1b6b9182633b9eaa9f236a03dc1d7af7caa45a402` |

### 4.2 stub 二进制

| 版本 | 大小 | SHA-256 | 说明 |
|---|---:|---|---|
| 报告 223 的 one-shot | **116 B** | `250aeb8b66987678e5a01adb5e4f60cadde66f61a73caade4fb586ad520d5908` | 与 223 完全一致；**非 magic SMC 直接 ret** |
| 本工具 one-shot（带透传） | **156 B** | `a3701e25528e9282255c13378d40b9e313fa12e2dd86b4bf003ef08f6cec0d0f` | `sector=0,count=8`；非 magic SMC 调 `0x0820BDBC` 再 ret |
| 本工具 one-shot（0x80000） | 156 B | `ecd696f88b8abd614ba49bb1a142e9f5577a84d594535b3bd4668a642e8c327d` | `sector=0x400,count=8` |
| mailbox one-shot | 156 B | `50be5dd229bc1848b9bd14ec665c91e2baf684df592eda124be6fd54606871bc` | `sector/count/buf` 从 SRAM mailbox 读；A 方案用 |
| peek | 156 B | `9997f028f4d1cf8c7696c11d8c6aa8bc0aad428720069800836f18a9c4ef3be5` | 从 36 位 PA 拷 4 KiB 到 SRAM |
| burst 半常驻 | 272 B | `9420399497e72ae362b436fe616df9307e39db0d265c454b00cdd3ff25762c7c` | B 方案；16/64 块/张照片 |

槽位 `0x0820C480–0x0820C7FF` = **896 B**，全部放得下。

**任务要求的四件套对应**：

| 要求 | 产物 |
|---|---|
| ① EL3 stub 二进制（116 B） | `out\stub_readproof_116.bin`（SHA `250aeb8b...`）；本工具默认用 156 B 透传版 `stub_oneshot_flash0.bin` / `_flash80000.bin` |
| ② 投送脚本（0x9C 写 stub + 改 `0x0820CC2C`） | `readproof.py run` / `dump.py` 的 `install_stub()` |
| ③ 读回脚本（0x5C 读 `0x08405000`） | `readproof.py` 的 `readback()` / `common.read_block()` |
| ④ 比对脚本 | `readproof.py verify` / `compare()`（逐字节 + first_diff + SHA-256） |

### 4.3 一个必须说的修正：116 B stub 不透传

`0x0820CC2C` 原来是 `bl 0x0820BDBC`（EL3 SMC dispatcher，处理 `0x82000000`/`0x84000000`
两个 domain，含 PSCI 的 CPU_ON/SYSTEM_RESET）。116 B stub 把这条 `bl` 换成 `bl 0x0820C480` 后，
**非 magic 的 SMC 走 `b.ne not_ours; ret`，没有调回 `0x0820BDBC`**。

- 对"一次拍照、读 4 KiB、立刻还原"的 read-proof，实际风险低（外部同款 stub 跑过）；
- 但如果 dump 期间有任何 PSCI SMC（CPU 热插拔、复位），会被吞掉；
- 严格做法是 **非 magic 路径 `blr 0x0820BDBC` 再 ret**，代价 +40 B（156 B）。

本工具默认用 156 B 版本；116 B 版本保留在 `out\stub_readproof_116.bin` 供对照。

### 4.4 流程

```
health (switch=0xFC64)
  -> 清 magic/status
  -> 写 156 B stub 到 0x0820C480（每个半字写后回读）
  -> 0x0820CC2C = 0xFE15/0x97FF（bl 0x0820C480）
  -> magic 0x08404FF0 = 0xA5A55A5A
  -> 提示拍照；轮询 magic 变 0，再等 status 离开 0xFFFF
  -> 0x5C 读 0x08405000 的 4 KiB
  -> 和官方 [0:0x1000] 比
  -> switch 写回 0xFC64/0x97FF
```

注意：stub **先清 magic、后调读包装**，所以只看 magic 会在 NAND 读完之前就读 buffer。
工具改为 **等 status 离开 `0xFFFF` 哨兵**（stub 在包装返回后写 `w0`），再读回。

### 4.5 一键命令

```powershell
.\readproof.ps1                 # 两段
.\readproof.ps1 flash0          # 只第一段
.\readproof.ps1 restore         # 只还原 switch
.\readproof.ps1 -DryRun         # 无相机
```

离线比对：

```powershell
& $py work\dumpprep\tools\readproof.py verify `
  --bin out\readproof_flash0.bin --target flash0
```

### 4.6 判据与失败处理

| 现象 | 含义 | 动作 |
|---|---|---|
| 两段 `MATCH`、status=0 | 读栈可用 | 继续 A/B |
| `MISMATCH`，`ndiff` 很小 | 个别字节/版本差异 | 记录；检查固件版本 |
| `MISMATCH`，整段偏移 | sector 映射错 | 停；不要继续 |
| status 非 0 | 包装失败（边界/锁/几何） | 停；查 sector ≤ `0x7CC00` |
| `NO_TRIGGER` | 照片没产生 SMC | 再拍/换半按/录像 |
| wedge | 地址或 stub 问题 | 断电重进；`restore` |

> **诚实**：read-proof 也没上机。116 B stub 的外部同款行为、`0x0820A978` 的签名都是从
> on-chip dump 反汇编出来的（◆），但"这台机身 + 这次固件"要第一次跑过才算 ◆。

---

## ⑤ A 版本：别名可用时的全片 dump

### 5.1 前提

1. 探针 `MATCH`（H1/H2/H3 之一）；
2. read-proof 两段 `MATCH`；
3. 选一个**已知不冲突**的 DRAM scratch（见 5.3）。

### 5.2 架构

```
host                          EL3 (mailbox stub 0x0820C480)        NAND
 |-- 0x9C 写 MB {sector,count,buf=0x4_1F000000} --------->|
 |-- 0x9C arm magic 0xA5A55A5A --------------------------->|
 |-- 拍照（SMC）----------------------------------------->|-- 0x0820A978(sector,count,buf)
 |                                                          |      -> DRAM 0x4_1F000000
 |<-- 0x9B 读 MB+0x14 status（0=成功）---------------------|
 |-- 0x5C 读 alias+0（4 MiB）----------------------------->|  （CPU 侧 32 位别名读 DRAM）
 |-- 下一块：改 sector，重新 arm，拍照 ------------------->|
```

- 一块 4 MiB = 8192 个 512 B 扇区；mailbox stub 的 `count` 是 u32，够；
- 63 块覆盖 `0xF980000`；
- 每块：`0x5C` 4096 次 ≈ 14–16 s；拍照/读 NAND ≈ 3–5 s；合计 **19–21 s/块 ⇒ 20–22 分钟**。

### 5.3 scratch 的选择（A 方案唯一的真风险）

`0x0820A978` 会把 NAND 数据写进 `buf` 指向的 **DRAM**。选错 = 覆盖活数据 = 相机崩/丢数据。

默认候选：

```
0x4_1F000000   4 MiB，位于 app 结束 0x4_1ECB2200 与 IPC 0x4_AC000000 之间的空洞
```

`dump.py` 的 `USED` 表会拒绝：

| 范围 | 内容 |
|---|---|
| `0x4_00000000–0x4_00200000` | boot/U-Boot 低区 |
| `0x4_03700000–0x4_0D700000` | Linux RAM 160 MiB |
| `0x4_0F926000–0x4_0FACBA00` | RTOS 镜像 |
| `0x4_0FBD0000–0x4_0FC00000` | RTOS 页表 |
| `0x4_1464EE20–0x4_17D3A5F0` | RTOS sysmem 54.92 MiB |
| `0x4_1CA36000–0x4_1ECB2200` | compress_pr |
| `0x4_AC000000–0x4_AD000000` | IPC |
| `0x4_ACF00000–0x4_AD000000` | audio |
| `0x4_C27E0000–0x4_CE000000` | video 帧环 |

**peek 验证**：

```powershell
.\dump.ps1 peek 0x4_1F000000
```

输出 4 KiB 的 hex 和非零字节数。全 0/无结构 → 可能空闲；有指针/字符串/代码 → 换
`0x4_1F400000` / `0x4_1F800000` / `0x4_1FC00000`。

> **必须诚实**：peek 不能证明"绝对空闲"。如果这段被某个驱动当零初始化缓冲，peek 也是 0；
> 更糟的是，如果那个驱动之后回写 cache，stub 写进去的数据可能在 host 读之前被覆盖。
> 不想承担这个未知，就走 B（只写 SRAM，零 DRAM 风险）。A 的 20 分钟优势不值得用一次
> 相机崩溃去换。

### 5.4 命令

```powershell
.\dump.ps1 alias 0x4_1F000000
# 探针 verdict 的 window 是 H1/H3 时：
# .\dump.ps1 alias 0x4_1F000000 -Window H1
```

流程：装 mailbox stub → 每块写 MB/arm/提示拍照 → 等 status → `0x5C` 读 4 MiB →
追加到 `out\flash_alias.bin.partial` + `.json` → 结束还原 switch。
中断后重跑同一条命令自动续传。

### 5.5 A 的"白捡"：直接读 DRAM（不需 stub/照片）

别名一旦成立，`0x5C` 可以直接读任何落在窗口里的 DRAM：

```powershell
# app 36,160,000 B ≈ 2.5 分钟
.\dump.ps1 readdram 0x4_1CA36000 0x227C200
# RTOS 55 MiB sysmem ≈ 4 分钟
.\dump.ps1 readdram 0x4_1464EE20 0x36EB7D0
# H1/H3 时加 -Window H1 / -Window H3
```

先读 app 的前 4 KiB 和 `compress_pr_app.bin` 比；一致就同时证明了"别名 + 内容"。
（app 是 36,160,000 B，不是 1 KiB 的整数倍；工具会补齐到 36,160,512 B，比较时只取前
36,160,000 B。）这条路径**只读、不写任何 DRAM**，是 A 方案里风险最低、价值很高的一步
（信任锚 patch 前可以先把 app 全镜像 dump 下来做逐字节基线）。

### 5.6 A 的校验

```powershell
.\dump.ps1 verify out\flash_alias.bin
```

`dump.py verify` 读 `v27_plain\manifest.json`，对 58 条记录里所有 `size>0` 的组件逐段比
`logical`/`size`/SHA-256。注意：**UPD 只覆盖到 `0x0ABE0000`（约 171.9 MiB），
全片 `0xF980000` 里还有约 77 MiB 的 gap/日志/未分配区**；verify 只对组件负责，gap 要保留原样。

### 5.7 A 的风险

| 风险 | 说明 | 缓解 |
|---|---|---|
| scratch 被占用 | 写 4 MiB 到活内存 | peek + 换地址；或走 B |
| 别名只覆盖部分窗口 | 如 H2 只有 2 GiB | scratch 必须在窗口内；`dump.py` 检查 |
| NAND 读与 RTOS 争用 | 相机在拍照/回放 | 停在菜单、不拍不放不插卡 |
| 拍照触发失败 | 相机没产生 SMC | 重拍；看 status/magic |
| 自动关机 | ~4 分钟 | 每 ~90 s 点触屏 |

---

## ⑥ B 版本：别名不可用时的全片 dump（含常驻 stub）

### 6.1 为什么不能按 4 KiB/张照片

- 全片 249.5 MiB / 4 KiB = **63,900 张照片**；每张 2–3 s ⇒ **2–3 天**；
- 报告 223 的"6 万多次拍照"就是这个数；不可行。

### 6.2 四种粒度

| 模式 | 每触发 | 触发/照片数 | 纯传输 | 加拍照开销 | 评价 |
|---|---:|---:|---:|---:|---|
| `bigbuf` | 28 KiB | 9,125 | 17.2 min | **6–7 h** | 最简单；照片太多 |
| `burst N=8` | 224 KiB | 1,141 | 17.2 min | 60–75 min | 核占用 0.9 s/次 |
| `burst N=16` | 448 KiB | 571 | 17.2 min | **40–55 min** | **推荐**；核占用 1.8 s/次 |
| `burst N=64` | 1.75 MiB | 143 | 17.2 min | 22–30 min | 核占用 7.2 s/次，风险高 |

> "纯传输"按 `0x5C` 3.5 ms/KiB 算；"加拍照"按每张照片 2–3 s 算。
> 照片开销是大头：N=16 时 571 张 × 2.5 s ≈ 24 min。
> **28 KiB/块不是随便选的**：EL3 的每核栈从 `0x0840D190` 起，缓冲必须止于
> `0x0840C000`；`0x08405000 + 0x7000 = 0x0840C000`，所以 28 KiB（56 扇区）是上限。
> 报告 212 的"48 KiB 实用"**不准确**；44 KiB 会覆盖 EL3 栈，stub 返回时崩溃。

### 6.3 关键修正：`0x9C` 不是 0.7 s

报告 212 §5.1 写"一次 `0x9C` 写 = 0.7 s"，与外部同型号日志不符：

- stage 2b：**84 个 halfword 写，含回读，约 1 s**；
- stage 2c：**181 个写，00:09:09–00:09:10，约 1 s**；
- ⇒ **~5.5 ms/写（含 ack+readback）**，单写可能 3–4 ms。

这改变了 B 方案的算术：

```
每块 28 KiB:
  0x5C 读 28 次 × 3.5 ms        = 98 ms
  0x9C 写 ack（2 个半字）        = ~11 ms
  0x9B 轮询 seq                  = ~4 ms
  stub 的 NAND 读 28 KiB         = ~3 ms（可与 host 读重叠）
  ------------------------------------------
  约 0.113 s/块 -> 28 KiB / 0.113 s = 253 KB/s
  249.5 MiB / 253 KB/s = 16.8 min
```

再加上每 N 块一次拍照的开销，就是 22–75 分钟。**B 方案不再是"2–6 小时"**；
6–7 小时只适用于 `bigbuf`（一块一照片）。

### 6.4 burst 半常驻 stub 的设计（272 B）

状态块在 `0x08404F00`，缓冲在 `0x08405000`，**最大 28 KiB**（到 `0x0840C000`；
再往上就是 EL3 每核栈，见下）：

| 偏移 | 字段 | 谁写 | 含义 |
|---:|---|---|---|
| `+0x00` | arm | host | `0xA5A55A5A` = 启动 |
| `+0x04` | seq | stub | 每读一块 +1 |
| `+0x08` | ack | host | host 已消费到哪个 seq |
| `+0x0C` | sector | host/stub | 当前 NAND 扇区；stub 读后 +=count |
| `+0x10` | count | host | 每块扇区数（≤56 = 28 KiB） |
| `+0x14` | status | stub | `0x0820A978` 返回码 |
| `+0x18` | blocks | host/stub | 剩余块数；到 0 退出 |
| `+0x24` | done | stub | `0xFFFF` = 已退出 |
| `+0x28` | cancel | host | 1 = 让 stub 退出 |
| `+0x2C` | mpidr | stub | 触发 SMC 的核（诊断用） |

**为什么不是 44 KiB（这是一条新发现）**：boot monitor 在 `0x08200144–0x08200164` 按核
把 `SP_EL3` 设成 `0x0840D190` / `0x0840D590` / `0x0840D990` / `0x0840E190`
（literal `0x082002A0/2A8/2B0/2B8`）。
SMC 向量 `0x0820CC00` 先压 8 对寄存器，stub 自己再压；44 KiB 缓冲
（`0x08405000–0x08410000`）会正好盖住这 4 个栈，NAND 读完、stub 返回时栈已坏 → 挂死。
28 KiB 缓冲止于 `0x0840C000`，离最低的栈还有 0x1190（4.5 KiB）余量。
4 KiB 的 read-proof 缓冲（`0x08405000–0x08406000`）当然安全。

**为什么不做一个完全不等的自由跑 stub**：SRAM 只有一块 28 KiB；NAND 读比 USB 快一个数量级，
不等 ack 会覆盖 host 还没读完的缓冲。真正的双缓冲需要 2×28 KiB，但 SRAM 的
`0x0840C000` 以上是 EL3 栈，放不下。所以"半常驻 + 每块 ack"是 SRAM 方案的最优形态；
它已经把照片开销从 9,125 张降到 571 张（N=16）。

**stub 逻辑**：

```
入口：读 arm==0xA5A55A5A? 否 -> 透传 0x0820BDBC
      记录 MPIDR
      MPIDR&3 == 3? 是 -> 透传（Linux 核，不能让 USB handler 死）
      清 arm；循环：
        cancel? -> done
        x0=sector, x1=count, x2=0x08405000
        blr 0x0820A978
        status=w0; seq++; sector+=count; blocks--
        blocks==0 -> done
        等 ack==seq，带 0x40000000 次超时
      done: done=0xFFFF; ret
```

关键安全点：

1. **core 3 不驻留**：burst 会等 host ack，而 host 的 USB 就在 core 3 上；如果 stub 在
   core 3 上等，永远等不到 ⇒ 死锁。所以 core 3 直接透传。
2. **ack 超时**：`0x40000000` 次循环（~2–4 s）；host 死了 stub 会自己退出，不会永久冻机。
3. **透传**：非 magic / core 3 都调原 dispatcher，不吞 PSCI。
4. **可取消**：host 写 `cancel=1`，stub 下一轮退出。

### 6.5 如果照片的 SMC 来自 core 3

驱动 90 s 没块会读 `MB+0x2C` 并打印 `core`：

```
core 3  -> SMC 来自 Linux 核；换触发方式（半按/录像），或改用 bigbuf
core 0-2 -> 应该能跑；看 status/seq
```

外部同型号用**录像**得到 ~1 SMC/s；单拍/半按也可能产生 SMC。哪一种来自 RTOS 核，要上机试。
这是 B burst 方案唯一的"未知"。

### 6.6 命令

```powershell
# 推荐
.\dump.ps1 sram burst 16
# 更激进
.\dump.ps1 sram burst 64
# 保底
.\dump.ps1 sram bigbuf
```

中断后重跑同一条命令自动续传（按 `.json` 的 `next`）。

### 6.7 B 的风险

| 风险 | 说明 | 缓解 |
|---|---|---|
| stub 阻塞 RTOS 核 | N 块 × 0.113 s；N=16 约 1.8 s | 用 N=8/16；不在拍摄/录制时跑 |
| SMC 来自 core 3 | stub 不驻留，burst 不动 | 换触发；bigbuf |
| watchdog | 未知；EL3 长驻可能触发 | 先小 N 试；观察相机 |
| NAND 读与 RTOS 争用 | 相机在拍照/回放 | 停在菜单 |
| 自动关机 | ~4 分钟 | 每 ~90 s 点触屏 |
| 28 KiB 是上限 | `0x08405000+0x7000=0x0840C000`；再上是 EL3 栈 | 不要超过 56 扇区；44 KiB 会盖栈 |

### 6.8 A vs B

| 维度 | A（别名） | B（burst） |
|---|---|---|
| 前提 | 探针 MATCH | read-proof MATCH |
| 时间 | 20–25 min | 40–55 min（N=16）/22–30（N=64） |
| 写 DRAM | **是**（4 MiB scratch） | 否（只写 SRAM） |
| 照片数 | 63 | 571 / 143 / 9,125 |
| 主要风险 | scratch 选错 | RTOS 核被占 / core 3 |
| 适合 | 探针命中 + 有干净 scratch | 探针不中 / 不想赌 DRAM |

> **推荐顺序**：探针 → read-proof → 若 A 命中且 scratch 的 peek 干净，先跑 A 的
> `readdram` 读 app 4 KiB 验证；确认后再决定 A 全片还是 B burst。**B burst 已经是
> 22–55 分钟级，不值得为了省 10 分钟去赌一个 4 MiB 的 DRAM scratch。**

---

## ⑦ 操作手册（摘要）

完整版：`work\dumpprep\README.md`。这里只给顺序和判定。

### 7.1 顺序

```
0. 进服务模式，svc.py status：switch=0xFC64、stub EMPTY
1. probe.ps1 run H2-rtos        （只读，2–5 min）
   ├─ MATCH -> 自动测 H2-app -> A 方案
   └─ WEDGE -> 断电重进 -> probe.ps1 next -> H1/H3
2. readproof.ps1                （2 张照片）
   ├─ 两段 MATCH -> 继续
   └─ 否则 -> 停
3. A：dump.ps1 alias 0x4_1F000000（先 peek）
   B：dump.ps1 sram burst 16
4. dump.ps1 verify out\flash_*.bin
5. 做两遍，SHA 比对；归档
6. readproof.ps1 restore（或断电）
```

### 7.2 进服务模式（实机已验证）

1. 关机、拔 USB；插相机格式化过的 SD 卡（卡上无 `.upd`/`.bin`）。
2. 模式 **P**；驱动 **单拍**。
3. 按住 **PLAY + AF-ON**，拨电源 ON。
4. 屏幕进服务模式（设置菜单最后有 `ROM BACKUP`）。
5. 插 USB-C，枚举 `04DA:2370` / `DC-S5M2X`。
6. 自动关机约 4 分钟，每 ~90 s 点触屏。

### 7.3 判定树

```
探针 MATCH?
├─ 是 -> read-proof MATCH?
│        ├─ 是 -> scratch peek 干净?
│        │        ├─ 是 -> A 全片（20–25 min）
│        │        └─ 否 -> B burst（40–55 min）
│        └─ 否 -> 停（T1+T2）
└─ 否 -> read-proof MATCH?
         ├─ 是 -> B burst（40–55 min）
         └─ 否 -> 停（T1+T2）
```

### 7.4 时间表

| 步骤 | 时间 | 上机 |
|---|---:|---:|
| 进服务模式 + health | 5–10 min | 1 |
| 每个别名假设 | 2–5 min | 1（wedge 要重进） |
| read-proof（两段） | 10–20 min | 1 |
| A 全片 | 20–25 min | 1–2 |
| B burst N=16 | 40–55 min | 1–2 |
| B burst N=64 | 22–30 min | 1–2 |
| B bigbuf | 6–7 h | 3–5 |
| 校验/归档 | 10–30 min | 离线 |

### 7.5 故障排查

| 现象 | 原因 | 动作 |
|---|---|---|
| `04DA:2370 not found` | 不在服务模式/线坏 | 重进；换线/口 |
| 读/写超时、掉 USB | wedge | 断电重进；`next` 继续 |
| wrapper status 非 0 | 边界/锁/几何 | 停；sector ≤ `0x7CC00` |
| `NO_TRIGGER` | 照片没 SMC | 再拍/半按/录像 |
| burst 90 s 无块，core=3 | SMC 来自 Linux 核 | 换触发；bigbuf |
| switch 不是 `0xFC64` | 上次没还原 | `readproof.ps1 restore` |
| A 方案相机崩 | scratch 被占用 | 断电；换 scratch 或走 B |

---

## ⑧ 产物清单

```
work\dumpprep\
  README.md                 操作手册（完整版）
  probe.ps1                 别名探针一键
  readproof.ps1             read-proof 一键
  dump.ps1                  A/B dump 一键
  tools\
    common.py               0x9B/0x9C/0x5C 传输（无 allowlist）
    probe_alias.py          别名探针
    readproof.py            read-proof
    dump.py                 A/B 驱动 + peek + verify + finalize
    el3stub_gen.py          oneshot/mailbox/peek/burst 生成器
    selftest_mock.py        离线假相机自测（A/bigbuf/burst 三种驱动）
    analyze_loader1.py      loader1 地址用法静态证据
    analyze_rtos_mmu.py     RTOS MMU 静态证据
  out\
    stub_readproof_116.bin  报告 223 的 116 B stub（SHA 250aeb8b...）
    stub_oneshot_flash0.bin 156 B（SHA a3701e25...）
    stub_oneshot_flash80000.bin 156 B（SHA ecd696f8...）
    stub_mailbox.bin        156 B（SHA 50be5dd2...）
    stub_peek.bin           156 B（SHA 9997f028...）
    stub_burst_16.bin       272 B（SHA 94203994...）
    loader1_evidence.json   loader1 静态证据
    rtos_mmu.json           RTOS MMU 静态证据
    MANIFEST.md             stub/期望哈希清单（本目录）
    probe_results.json      探针结果（上机后回填）
    readproof_results.json  read-proof 结果（上机后回填）
  evidence\
    address_map.md          地址映射证据摘录
```

**本轮 dry-run 已通过**：

- `probe_alias.py plan/run --dry-run/summarize/next`（无相机）；
- `readproof.py run --dry-run/verify`（用官方 4 KiB 头和全零文件各测一次）；
- `dump.py plan/peek/readdram --dry-run`、`verify`（用合成的 loader1/program 偏移）；
- `selftest_mock.py`（假相机：A 3 MiB / bigbuf 3 MiB / burst 3 MiB，三种驱动逐字节 PASS）；
- `el3stub_gen.py build` 六种 stub（反汇编、大小、SHA、switch 半字）；
- `analyze_loader1.py`、`analyze_rtos_mmu.py`（JSON 输出）。

**没做**：连接相机、跑探针、跑 read-proof、跑全片 dump、写任何 flash/eeprom。

---

## ⑨ 引用

内部：35、41、43、63、68、75、77、85、103、114、126、129、136、141、156、169、177、183、185、190、202、204、207、210、211、212、223。

外部（只引用结论）：`s5iix-own-usb-peek-20261124`、`s5iix-0x5c-test-20261125`、
`s5iix-27-stage1-port-20261124`（stage 2a/2b/2c）、`boot-chain-trace-20261126`、
`gh6-flashwrite-primitive-20261128`。

---

*报告 224 完。所有工具在 `work\dumpprep\`；首次上机后把 `out\*.json` 回填到本报告。*
