# H1 交接 · OpenHarmony 线

> **一句话目标**：让 OpenHarmony 做相机顶层（**显示/UI + 作业调度**），RTOS 只保留成像核心。
> **当前状态**：模拟器上「OH 渲染 → 显示到屏」已端到端证成；`417` / `419` 已回
> （真机 DISP 对 NS DRAM 仍未定；Linux 窗口上限 192 MiB）。
> **2026-12-05 新增硬结论（422）**：出厂 4.19 内核**没有** binder/ashmem（`CONFIG_ANDROID` 未开，也没模块），
> OH 用户态起不来 ⇒ **T0「只换 rootfs」不成立，最小 demo 也要重编一次内核**。

---

## 一、这条线已经确定了什么（◆ 有实测/代码依据）

### 1. 架构判定

| 维度 | 结论 |
|---|---|
| UI / 生态 / 开发效率 | ✅ **有优势**（ArkUI、HDF、统一 API） |
| 成像质量 / 性能 | ❌ **完全无影响**（传感器/ISP/CE/DISP/编码/音频全在 RTOS 三核） |
| 运行时效率 | ❌ 大概率更差（OH 标准系统建议 ≥128 MiB，而 Linux 只有 131.5 MiB） |
| **调度 CPU 核心** | ❌ **做不到**——4×A53 的划分（核 0–2 RTOS / 核 3 Linux）是 boot 期写死的，T-Kernel SMP 无源码 |
| **作业级调度** | ✅ 可行——OH 做编排者，通过 ICC/ICSM/exmem 把任务下发给 RTOS |

### 2. 资源现状（`209` 实测 + `419` DRAM 账）

```
Linux 窗口       160 MiB（DTB memory 节点决定）→ MemTotal 131.5 MiB
Linux 实际       用 66 MiB / 空闲 65.7 / 可用 87.6
Linux CPU        单核，空闲 ~0.5%
NS DRAM 2 GiB    ★ 已全部分完：Linux 160 + loader1 55 + RTOS ~110 + 洞 395.85 + SMU 池 1274.61
```

**★ 重要更正（`419`，别再重复我的错误）**：

> "Linux 是被人为饿着的、改 DTB 就能扩到 1–2 GiB" —— **这是错的**。
>
> - **NS 2 GiB 已经分完**；唯一安全的扩张只有**洞 A 33.4 MiB**（`0x4_0D700000–0x4_0F870000`）
>   ⇒ **Linux 最多从 160 MiB 扩到 192 MiB**
> - **1 GiB 会覆盖 RTOS 镜像 `0x4_0F926000`（+194.1 MiB）、BSS/TCB/栈、app、SMU 池** ⇒ 静默踩内存
> - secure 2 GiB 约 1.6 GiB 理论空闲，但在 `0x4_80000000` 墙后，且 TZASC/TZC **未找到**（不可控）

**`419` 的三个硬事实**：

1. **真机 bootargs 里没有 `mem=160M`**（那是模拟器 `run.sh` 加的）；
   160 MiB 完全由 **DTB memory 节点**决定：`reg = <0x4 0x3700000 0x0 0xa000000>`
2. **不是一个字段，是两处**：U-Boot 内嵌 FDT 也声明 160 MiB（`bi_dram[0]`），
   `booti` 还会**追加**一个 `/memory` 节点。
   **只改 U-Boot FDT 是已证路径**（`225`：215 MiB → Linux 215 MiB）；只改内核 DTB 是 ◇
3. **真机上任何 DTB 改动都必须写 NAND**（DTB 在 program #4，fdt 地址固定 `0x401290000`，
   `bootdelay=-2` 没有 U-Boot 窗口）⇒ **"不写 flash 扩内存"不成立**
   （program #2/#4 属"可盲刷救"范围，写坏能救，但**仍是 NAND 写**）

**⇒ 对 OH 的直接结论**：内存只能 +33 MiB（到 192 MiB），
**OH 标准系统（≥128 MiB）在这里极其勉强，ArkUI 大概率跑不动**。
可行形态只剩两种：**OH 无头服务层**（不带 ArkUI）或 **轻量 UI 框架**（LVGL/Qt，几 MiB）。

### 3. 接管层（代码已跑通，`407`）

`openharmony/port/` —— 8 个 `.py` + `devices.json`：

```
transport_icc.py     ICC 8 B 头（u16 type + u32 len，大端）、ioctl 0x5c01/0x5c02
transport_icsm.py    ICSM 32 B 描述符 + 三条命令
transport_exmem.py   /dev/exmem、RingBufInfo 16 B、172 B 记录（12 B 头 + 160 B 载荷）
camera_client.py     高层 API（不得出现 /dev/ 或 ioctl 号）
device_config.py     配置驱动设备注册表（★ 新增设备只改配置）
demo_loop.py         本地假相机闭环
run_tests.py         T0/T1 + E5/E6/E7/E8
```

**验收实测**：E5 新增设备只改配置（8/8 个 `.py` 哈希不变、设备 4→5）、E6 编解码 round-trip、E7 172 B 记录三种错法全报错、E8 端到端 + 原型 48 项回归 ⇒ **合计 57 项断言 0 失败**。

### 4. 显示路径（关键突破，`410` + `412` + `417`）

```
DISP ch1 基址 0x16480000 + 0x4000
  输入地址 = +0x210（低 32 位）/ +0x214（高 32 位）   ★ 417 更正：+0x230/+0x234 是 C 平面
  交帧函数 = IM_DISP_Set_Addr（app file 0x105D250）
  调用链唯一：0x102D350 → 0x102C6E0 → 0x102CA10 → 0x105D250
  LIDT（+0x200/+0x204）是输入格式，不是描述符（更正 398）
```

**★ 417 给的写入规则（H1 必须照做）**：

```
写 +0x210 = Y 平面 PA 的低 32 位
写 +0x214 = Y 平面 PA 的高 32 位      ← 必须一起写！只写低 32 位会破坏地址
写 +0x230/+0x234 = C 平面（同理）
保持 +0x200/+0x204 LIDT、+0x208 LISIZE、+0x250/+0x254 pitch
bank = 0
```

**模拟器端到端证成**（`412`）：
- 写播放缓冲左半 → 左半 301,215 px 变化、右半 0 px
- 改 `+0x210/+0x230` 指向私有缓冲 → **整屏 8 色彩条**
- 直播模式强制写全套寄存器 → 也显示，OSD 原样叠加，5 s 内不被改写
- 黄金寄存器：`LISIZE/THSIZE = 0x028003C0`（960×640）、Y=`0x4_57C52080`、C=`0x4_57D42080`、pitch=`0x600`

**真机现状（`416`+`417`）**：扫描地址是 `0x0C_9F2F6D00` / `0x0D_A7636E00` ——
按字面是 36 位 PA = 54 GB，**超出 CPU 解码范围**（物理 8 GiB、NS 只到 `0x4_7FFFFFFF`）
⇒ 只能是**别的地址空间或带窗口编码**。
**首选假设**：高 4 bit = 窗口号（模拟器是 4，真机是 C/D），低 32 位是窗口内偏移。
**⇒ `+0x010` 写的不是 CPU 视角的 PA。**

**⇒ "真机 DISP 能不能指向 NS DRAM 的 `0x4_` 窗口"目前未定**，一次实验可判（见 `417` §E3）。

### 5. 运行环境（`408`，服务器上现成）

```powershell
ssh -i <workdir> -p 1022 yp@<server> "<cmd>"
```

- OH：`~/oh-emu/run-oh.sh`，`-M virt,gic-version=3,highmem=on -accel tcg,thread=multi -cpu max -smp 4 -m 4096M`，
  TCG 下约 **290 s** 到 `m.ohos.launcher`；镜像是第三方预编译 r8（6.1-Release，**非官方签名，仅协议试验用**）
- s5m2 相机模拟器：`~/s5m2-emulator/emulator/run.sh`；root shell 加 `init=/bin/sh`；
  `/dev/icc1..3`、`/dev/icsm`、`/dev/exmem` 都在；**psm/dfs/usbd/link/lvdp 不启动**；无 9p/virtio-blk
- 磁盘：**98 GB 可用**（清理过 ~85 GB）

---

## 二、重要更正（别再踩）

| 旧说法 | 更正 | 出处 |
|---|---|---|
| `LIDT` 是描述符 | **LIDT 是输入格式**；地址在 `+0x210/+0x230` | 410 |
| `0x100DFF0` 是 LIDT 构造点 | 它是 CE type-3 通用描述符 builder | 410 |
| `0x102D330` 是独立提交 API | 是 `0x102D120` 簇内调用点 | 410 |
| OH 能"调度 CPU 核" | ❌ 核心划分写死在 boot，无 RTOS 源码 | 387/210 |
| T0「只换用户态」= 只动 rootfs0/1 | **必须同时换内核**：4.19 无 binder/ashmem（`CONFIG_ANDROID` 未开、无模块） | 422 |
| RTOS 三核"冗余很大" | 只在**模拟器**里 idle；真机取景/录像负载**未实测** | 209 |
| 服务模式 UART 是 `0xE700070` | **`ttyUSI0 @ 0xE700010`**（`0xE700070` probe 失败） | 408 |

---

## 三、还没解决（○）

| # | 未知 | 谁在查 |
|---|---|---|
| 1 | ~~真机 DISP 认不认 NS DRAM 地址~~ | ✅ **417 已回**：`Set_Addr` 原样写 64 位地址，寄存器层不拦；真机扫描值是 `0x0C_/0x0D_` 窗口编码（非 CPU PA），**NoC 是否放行 `0x4_` 仍未定** ⇒ 一次 E3 写 `0x4_14000000` + 截屏可判 |
| 2 | ~~Linux 窗口能否从 160 MiB 扩到 1–2 GiB~~ | ✅ **419 已回：不行**。NS 2 GiB 已分完；唯一安全扩张是洞 A +33.4 MiB ⇒ **上限 192 MiB** |
| 3 | ~~4.19 内核有没有 OH 需要的 binder/ashmem~~ | ✅ **已查（422）：没有**。72 个唯一 `.ko` 0 命中；出厂 `.config` = `# CONFIG_ANDROID is not set`；OH r8 必须要 `/dev/binder*` + `/dev/ashmem` ⇒ 只能重编内核 |
| 4 | OH 在 **1 核 / 192 MiB（419 后的上限）** 下能否跑起来 | 未测 |
| 5 | 两 QEMU 桥接 + ICC 一帧往返 | `418` `emu-bridge-icc`：⏳ 只收到**第一里程碑**（一帧 `0x8001` 往返 + shim 代码），**不扩 ICSM/exmem**；**不是 H1 判据，H2 优先** |

---

## 四、下一步（按顺序）

> **优先级（2026-12-05）**：H2 先上机 verify（`work/patch5c/` 已就绪）；**H1 不等 418**，
> 桥接只收第一里程碑；H1 先做形态决策（无头 OH / 轻量 UI / 完整 OH）。

### 立刻能做的
1. ✅ **查 #3 完成**（`422`）：rootfs0/1 + alldiff 6 个版本共 **72 个唯一 `.ko`，0 个** binder/ashmem/ion；
   `modules.builtin`、`modules.dep`、`kallsyms`、内核 strings 全 0 命中；根因是 `# CONFIG_ANDROID is not set`。
   OH r8（6.6.101 内核）的 `system.img` 明确要 `/dev/binder`、`/dev/hwbinder`、`/dev/vndbinder`、`/dev/ashmem`。
   ⇒ **T0 不成立**；必须重编 4.19 内核（松下 GPL 树里源码齐全）。
2. ✅ **E1′ 内核重编完成**（`423`）：出厂 `.config` 重编可启动（0 error）；
   加 `CONFIG_ANDROID + ANDROID_BINDER_IPC + ASHMEM` 后，模拟器里 `ashmem: initialized`，
   `/proc/misc` = vndbinder 59 / hwbinder 60 / binder 61 / ashmem 62，`/dev/binder`、`/dev/ashmem` 都在；
   `sdd.ko`/`pvc_dfs_lock.ko` 在新内核下照常 `insmod`（MODVERSIONS CRC 兼容）。
   - 关键坑（下次别再踩）：松下根 `GNUmakefile` 要 `PVCPF_*` 环境变量，所有 make 必须 `-f Makefile`；
     上次失败是用了通用 defconfig（`ARCH_MILBEAUT` 没开），不是源码问题。
   - 下一步：**OH 用户态 on 4.19**（r8 `ramdisk.img` + `rdinit=/init`）；s5m2 无 virtio-blk，先看 init 走多远。
     已跑：**OH init 第一段在 4.19 上起来**（挂 devtmpfs、读 fstab），卡在缺 `system/vendor` 分区 +
     `fstab.required` + SELinux，**不是 4.19 ABI 不兼容**（详见 `423` §七）。
   - ★ **全栈替换可行性普查（`424`，离线）**：app↔RTOS 全部走 **414 槽 PLT**（0 条直连 `bl`），
     **396 个目标 / 57,078 个调用点**，前 20 覆盖 88.9%；153 个是 T-Kernel 包装（`tkernel_wrap.c`）、
     ~33 个 libc、189 个待分类；编号分发器 93 槽/60 非空/**17 个 handler**，是 **IEFW 地址转换**不是相机命令。
     **判决：控制面兼容层可做（月–年）；成像数据面（驱动任务/ISR）不在 app 接口里，仍是 T2。**
   - ★ **二阶段（`425`）**：189 个无线索目标拆为 96 叶/67 other/22 临界区/3 包装/1 libc；
     **重要更正：rtos.bin 有 146 条 SVC（不是 1 条）、91 个 32 位服务码，app 实际用 52 个**；
     硬件/对象注册表 **998 项**（~500 个硬件对象 / ~25 类：ISP 49、HDMA 45、RSZ 43、IPCU 36…）。
     ⇒ 控制面 = **342 直接函数 + 52 个 SVC 码 + 1 页共享数据**；成像数据面仍是 T2。
   - ★ **SVC 命名（`426`）**：用 T-Kernel 2.0 `tkfncd.h` 确认 **52 个 SVC 码全是标准 T-Kernel API**
     （`tk_loc_mtx`/`tk_sig_sem`/`tk_del_sem`/…，函数码 `0x80|函数号|参数数|00`），127 项函数表已导出；
     控制面剩 **189 个中间件 API** 未命名——707 个名字在 app 格式串里，但静态 xref 绑定噪声大，
     **静态到此为止，再往下必须上动态跟踪**（模拟器对 414 个 PLT 桩插桩）。
    - ★ **命名结案（`434`，离线）**：**"189 个中间件 API"这个悬案结案**——
      ① app 格式串走 **8 字节指针槽**（不是 `adrp+add`），426 的 0 命中是方法错；
      ② app 与 RTOS **共用日志函数** `0x10F94EDC0`（getter `0x10F94ED80`，app 桩 `0x11CA368DC` 占 56.7% 调用）；
      ③ **707 个名字绝大多数是 app 侧函数名**（例 `CE_Audio_Play_SetPath` 调 app 内 `0x11D3DC370`），
      所以"名字→桩"方向本身不成立；
      ④ RTOS 的 `IM_*`/`CE_*` 错误串命名的是**内部函数**（`IM_NoC_Open` 实现 `0x10F94DFE0` 不是 PLT 目标）；
      ⑤ **396 目标画像**：52 个 T-Kernel 桩（**全部精确命名**，见 `tk_wrapper_names.csv`）+ 4 变参日志 +
      15 libc 签名 + 96 叶 + 100 分发器 + 81 其他，总 158 KB，**0 个直接访问外设寄存器**；
      ⑥ RTOS 源码树由 9 个 `__FILE__` 暴露：`driver/ddim` + `camera_element` + `middleware/media` + `tkernel_wrap`。
      **判决修正：导出面是"服务层"不是"驱动层"；影像逻辑主要在 app（36 MB / 635 个函数名）。
      ⇒ 全栈替换 RTOS 仍是 T2；H1 路线（保留 RTOS，换 app+Linux）是唯一现实路径。**
    - ★ **OH 用户态上 4.19（`435`）**：打通"OH 用户态跑在相机 4.19 内核上"的通道。
      4.19 内核在模拟器里成功枚举 SD 卡并挂上 OH `system.img`，**OH 第二级 init 跑起来了**
      （param 服务 / module manager / SELinux 适配层 / 153 个 cfg 全部解析完）。
      需要模拟器 3 处补丁（SDHCI 基址、SPI 号、CCU RAM 区）+ 内核 1 处改动（`MMC_SDHCI_MILBEAUT=y`）。
      **真机映射：OH 的 system/vendor 放 SD 卡、相机内核从 SD 挂载——不需要 virtio、不需要改 DTB。**
    - ★ **可达边界（`436`，本轮）**：**三分区 SD（p1 system / p2 vendor / p3 userdata）在 4.19 上全部挂载成功，
      `/data` 首次可写**（关键是 QEMU `sdhci_set_readonly()` 极性反了，修好后卡不再 `(ro)`；
      `fs_mgr` 不接受 tmpfs，`/data` 必须真实 ext4 分区）。
      但 **`/data` 可写没救活 samgr**（仍 exit 21 → init 判 critical → panic），
      伪造 `/dev/access_token_id` 也没用。**排除 binder / ashmem / `/data` / 设备节点四个假设**。
      同一镜像在参考环境（virt + OH 5.10 + 4 GiB）能起到 `com.ohos.launcher`，
      **唯一剩下的差异是内核补丁面，而且是三条互不替代的**：
      ① **binder ioctl 面**——手工直跑 samgr，进 main 后唯一报错是
      `binder: ioctl c008621e returned -22`（`_IOWR('b',30,8B)`，4.19 没这个号，落 default `-EINVAL`），
      随后 25 s 无输出；② OH 5.10 有 `access_tokenid` 驱动；③ SELinux（`CONFIG_SECURITY_SELINUX`/`SECURITYFS` 全无）。
      ⇒ **H1 真机跑 OH 的必要条件：给 4.19 补 binder ioctl 扩展 + `access_tokenid` + SELinux 后重编**
      （内核已可重编，见 423；**binder ioctl 那条最小、最确定，建议先做**）。
      另：`CONFIG_ANDROID_BINDER_IPC_SELFTEST` 是调试选项（会在新进程首次分配时跑分配器自检），
      已关掉重编但 samgr 仍 exit 21，**不是根因**；`hilogd` 手工 chroot 直跑完全正常
      （`Server started to listen !`），所以 127 是 init 子进程准备步骤问题、不是缺库。
    - ★★ **binder 缺口已查明并已补上一条（`436` §三之三）**：那个报 `-EINVAL` 的
      `ioctl 0xc008621e` = **OH 私有的 `BINDER_FEATURE_SET`**（`_IOWR('b',30,{__u64})`），
      与 OH 5.10 uapi 里的 `BINDER_FEATURE_SET(30)` / `BINDER_GET_ACCESS_TOKEN(31)` /
      `BINDER_GET_SENDER_INFO(32)` 三个私有口对上（**不是** upstream 的
      `BINDER_GET_EXTENDED_ERROR`，那个是 nr 17）。在 4.19 的 `binder_ioctl()` 补上
      `FEATURE_SET`（回写基础特性集 0）后：samgr 从"340 ms 就死"变成
      `SAMGR: InitProfile spend 1778ms → System Ability Manager enter init`
      并一直活着（timeout 杀掉，rc=124）。**紧接着暴露下一个缺口**
      `0x4018620d = BINDER_SET_CONTEXT_MGR_EXT`（nr 13，24 B），松下 4.19 树只有老 nr 7 ——
      upstream 4.19 本身有该提交，直接搬 `binder_ioctl_set_ctx_mgr_ext()`。
      ⚠️ 但**真 init 流程里 samgr 仍 exit 21，且日志里没有任何 `SAMGR:` printk**
      ⇒ 那一次是**死在 `main` 之前**（某库的 `.init_array` 构造器），与 binder 无关；
      手工直跑是 uid 0、init 启动是 uid 5555，下一步要用 `setuid(5555)` 小壳对齐条件。
      - **补充（同日）："uid 差异"已被证伪** —— 用交叉编译器做了一个静态 `setuid/setgid` 壳
        （`/tmp/asuid`），分别以 **uid 5555 与 uid 0** 直跑同一个 samgr，**两者都不退出**
        （rc=124 = 被 timeout 杀掉）。⇒ 只要不是 init 派生，samgr 就活；
        **失败点在 init 的子进程启动路径上**。
      - **★★ 关键翻转（sd27–sd29）**：把 `system/etc/init/*.cfg` 里的 `critical` 全部改成 `[0,`
        之后，**内核 panic 0 次、到 148.9 s 仍在主循环**，成功 start 了约 30 个服务
        （`foundation`、`softbus_server`、`appspawn`、`render_service`、`audio_host`、
        `hdcd`、`memmgrservice`、`accountmgr`、`cadaemon`…）。
        ⇒ **"OH 在 4.19 上跑不了"这个可能性已被排除**；OH 的 init 监督/重启/事件循环完全正常。
        但**每个服务自己都在启动早期退出**：`netmanager` 21×159、`netsysnative` 127×130、
        `softbus_server` 21×10、`foundation` 21×6、`appspawn` 127×7 …
        ⇒ 剩下的是**一个共同的、落在 init 派生子进程路径上的失败点**，不是 30 个独立 bug。
        （注意：那几次 `sed` 是直接改 SD 卡 p1 上的 system.img，critical 位是持久修改的，
        复现"真机行为"时要改回 `[1,` 或用干净镜像重建卡。）
3. **`418` 只收到第一里程碑**：一帧 `type=0x8001` 的 ICC 往返 + `s5m2-icc-shim` 代码留档（408 §④ 方案），
   **不要扩到 ICSM/exmem 全量**；OH 要挂 system.img 的 virtio-blk/initramfs 另算。
   - **为什么缓**：H2（0x5C 魔数读）是三条线的钥匙，先上机 verify；QEMU TCG **不建模 cache**（420 §六.1），
     桥接验不了真机 cache/时序，也跑不到 postboot5（415 §八）。
   - **什么时候必须收**：形态决策选"OH 编排"（无头服务层或轻量 UI + ICC 下发）时；
     选"不换 OS / 轻量 UI"则可弃。**不要用桥接完成度替代形态决策。**

### 417/419 已回（待做的实验）
4. **417 没给「能/不能」的结论**：它把 DISP 地址语义钉死了（64 位、原样写、真机 `0x0C_9F2F6D00` 不是 CPU PA），
   但 NS DRAM 可达性取决于 DISP 主设备的 NoC 窗口——**按 `417` §4.2 做 E3 判别实验**
   （`0x48` 记原值 → 把 `+0x210/+0x214` 改成 `0x4_14000000` → 截屏；画面变=放行，不动=NoC 挡）。
5. **内存扩张按 `419` 的 Step 1–3 做模拟器验证**：**只做 160→192 MiB**（洞 A 33.4 MiB），
   **不要上 1–2 GiB**（419 已证 NS 2 GiB 分完，1 GiB 会覆盖 RTOS/RTOS BSS/app/SMU 池）。
6. 若两者都过 ⇒ 开始排 `33/38` 个守护进程的移植顺序

### 长期（需要你决策，`419` 让这个决策更重要了）
7. **形态选择**（因为内存只有 192 MiB 上限）：
   - **OH 无头服务层**（不带 ArkUI）：能做网络/存储/应用编排，**UI 仍归 RTOS**
   - **轻量 UI 框架**（LVGL/Qt）：几 MiB，界面能现代化，**不需要换 OS**
   - **完整 OH + ArkUI**：需要打开 secure 2 GiB（EL3/TZASC + NAND 写，不可恢复风险）——不建议

---

## 五、关键路径速查

```
openharmony/README.md          总索引（先看这个）
openharmony/docs/              387/388/394/396/399
openharmony/port/              接管层代码（407 的产物）
openharmony/prototype/         busd 原型（48 项验收）
analysis\407                  接管层 + 组件映射表（38+2 行）
analysis\408                  模拟器环境（含 OH 启动命令）
analysis\410                  OH 上屏路径
analysis\412                  模拟器 DISP 实验（P1 证成）
analysis\416                  预览缓冲地址空间不可达（真机风险）
analysis\417                  IM_DISP_Set_Addr 语义（64 位地址；NS DRAM 可达性未定）
analysis\422                  4.19 内核 binder/ashmem/ion 核查（T0 不成立的硬证据）
analysis\423                  E1′ 内核重编 + 模拟器 binder/ashmem 验证（含配方与两个构建坑）
analysis\424                  T-Kernel 服务面普查（414 槽 PLT / 396 目标 / 57,078 调用点；全栈替换判决）
analysis\425                  普查二阶段（189 无线索分类 / SVC 146 条·91 码 / 998 项硬件对象）
analysis\426                  SVC 52 码命名（标准 T-Kernel API）+ 中间件静态墙
服务器 ~/oh-emu/                        OH 镜像 + run-oh.sh + s5m2-shell.sh + disp/ 证据
```

---

## 六、红线与风险

1. **那个 OH 镜像是第三方预编译、非官方签名**——只能用于协议/界面试验，**不能作为量产依据**
2. **不碰真机 NAND**；所有真机改动只允许 DRAM/SRAM（掉电即恢复）
3. **s5m2 模拟器 ≠ 真机**：它没有 sensor/镜头，RTOS 负载不代表真机
4. 服务器上的 `~/emus5m2x`、`~/updtest7`、`~/1s` 等是项目数据，**不要删**
5. 本项目的合规红线：不写密钥本体/序列号/公网 IP/S9 内容

---

## 七、与你另外两条线的关系

```
H1（本线）大部分工作【不依赖调试通道】
   ↓ 但"真机上屏验证"和"内存扩容验证"最终需要能观测真机
H2（调试通道）一旦打通 ⇒ H1 的真机验证会容易得多
```

**建议**：本线继续在**模拟器**上推进，不要等 H2；**也不要等 418**（只收第一里程碑，见 §四）。

---

## 八、内存天花板：为什么 8 GiB 只能用 248 MiB（2026-12-06 定稿）

> **⚠️ 本节结论已于 2026-12-07 被突破**：下面算的"248 MiB 天花板"成立于
> **"应用仍然分配 SMU 池"** 这个前提。`440` 证明那 1274 MiB 是 **compress_pr 分配的**
> （不是 rtos.bin），把它改成不分配之后，Linux 拿到 **1561 MiB（9.8 倍）**，
> 5 分钟浸泡 0 异常。
>
> ⇒ 本节保留作**"保留成像时"的账本**；两套路线的选择见 `OH-L2/README.md`。
>
> **本节及 §8.6 引用的 `439` / `440` / `441` 已迁到 `OH-L2/reports/`。**
> （`analysis/` 下同号的 439/440/441 是**另一条线**的报告，内容不同，别混淆。）

> 这一段是为了终结"明明 8 GiB，为什么只给 Linux 160 MiB"这个反复出现的疑问。
> 结论来自 `251` §7（硬件定论）+ `255`（SMU 台账，已带勘误头）+ `265`（低区 308 点扫描）
> + `437` §⑧/§⑩（本轮逐页实测）。

### 8.1 8 GiB 的四层墙

| 地址段 | 大小 | 状态 | 能不能给 Linux |
|---|---:|---|---|
| `0x4_0–0x4_7` | 2 GiB | **NS 可读**（唯一能用的） | ✅ 就这 2 GiB |
| `0x4_8–0x4_F` | 2 GiB | 安全半区，NS 读即 ERR | ❌ 要 EL3/安全世界 |
| `0x5_0–0x5_7` | 2 GiB | 读出**假值**（`0/FFFFFFFF` 规律） | ❌ 不是真 DRAM |
| `0x5_8–0x5_F` | 2 GiB | **无地址解码**，一读总线异常 | ❌ |

**墙是 DRAM 控制器的 rank/decode 配置 + TZ 防火墙，写在 loader1/bootmon 阶段——
正是 335 认定的"不可恢复三级"之内。** 改不了，改了就是砖。

### 8.2 那 2 GiB 的账（一分不剩）

| 项 | MiB |
|---|---:|
| 低区系统保留 `0x4_0–0x4_2D0E0000` | 720.875 |
| SMU 池非安全段 `0x4_2D0E0000–0x4_80000000` | 1274.61 |
| **合计已占** | **1995.49** |
| **窗口内剩余** | **52.51** |

低区 720.875 里能点名的是 270.02（Linux 160 + RTOS 75.54 + compress_pr 34.48），
余 450.855 未逐项归因；`265` 已用 308 点扫过其中 228 MiB 的洞 F
（底部 88 MiB 有数据、40 MiB 全 F、其余零），**不是整块真空**。

### 8.3 RTOS 到底吃多少——已经测了，不是猜的

| 项 | MiB | 实测被写页（轻载→重载） |
|---|---:|---|
| RTOS 镜像 | 1.65 | 406 → 406 |
| BSS | 54.92 | 85 → 521 |
| TCB 池 | 0.16 | 240 → 241 |
| 任务栈 | 18.81 | 669 → 792 |
| **静态钉住合计** | **75.54** | — |

**RTOS 只钉住 75.5 MiB，它不是吃掉内存的那一方。** 吃内存的是 SMU 池（1274.61 MiB），
而池里 **87.5% 是取景/主图像缓冲**（MONYC 581.94 + IMGMAIN 425.00 + LIMITED1G_YC 108.00），
属相机本职——削它就是减功能，不是回收闲置。

### 8.4 本轮新增：池内逐页实测（`437` §⑩）

`0x4_2D0E0000–0x4_80000000`（1327.125 MiB）整区 dump：**只有 1.09% 的页被写**，
其中 97.2% 集中在池头 14.09 MiB 的控制结构；`0x4_30000000–0x4_4BFFFFFF` 约 448 MiB 整段零命中。

⚠️ **但这个"空"不能拿去主张回收**：模拟器没有真实传感器帧流，成像缓冲是"注册了没喂数据"。
**池只能按 255 台账判，不能按页触碰判**——这是 `437` §⑧ 那套方法的适用边界。

### 8.5 所以天花板在哪

| 方案 | 增量 | 状态 |
|---|---:|---|
| 洞 A（`0x4_0D700000–0x4_0F870000`） | +32 MiB | ✅ 方案已在 `419` §4.2 |
| 洞 E（`0x4_19133810–0x4_1CA36000`） | +57 MiB | ✅ 轻/重载均 0 页，最佳候选 |
| 洞 B | 0 | ❌ 随负载膨胀、碎成 4 窗，放弃 |
| SMU 池 | 0 | ❌ 87.5% 是成像缓冲 |
| 安全半区 3416.75 MiB 空闲 | 理论 3.3 GiB | ❌ 需 EL3/RTOS 视角，loader1 不可改 |

**⇒ 160 → 248 MiB 是这台机器在不改不可恢复镜像前提下的上限。**
真要 GiB 级，只有两条路：① 改 loader1/bootmon 的 DRAM+TZ 配置（砖风险）；
② 走"全栈替换"让我们的内核以安全世界身份接管（T2/T3 难度，见 `434`）。

### 8.6 安全半区到底有没有人在用（`439`，2026-12-06）

**先纠正一个概念**：这里的"安全世界"**不是独立 TEE**，就是跑在 **S-EL1 上的那三个 RTOS 核**。
证据：EL3 `0x08200408` 把 mpidr 1/2 投进安全 EL1（`SCR_EL3=0x400`，NS=0）；
全镜像扫 `TEE`/`optee`/`TA_`/`DRM`/`TZASC` 全部 **0 命中**（`236-k`/`254`）。
而且 RTOS 的代码/BSS/TCB/栈**全在墙下**、`0x48` 读得到 ⇒ 这道墙保护的是**媒体数据缓冲**，
不是"把 RTOS 关进保险箱"。

**安全半区登记的东西（≈382 MiB）**：RAW_RCM 2×100、video 帧环 180（`0x4_C27E0000`）、
IPC 0.75、audio 1.5。剩下 **≈1.63 GiB 未登记**。

**本轮实测**：模型主 RAM 上限是 `4 GiB − 55 MiB = 4041 MiB`，`--ram 4041M` 刚好把
`0x4_8–0x4_F` 全部 backing 起来，再用 QMP `pmemsave` 整区 dump：

| 指标 | 数值 |
|---|---:|
| dump | 2048 MiB |
| 非零字节 | **5** |
| 被写页 | **2 / 524288** |
| 字符串 | **0** |
| 命中点 | `0x4_84000000`(2B)、`0x4_8C000000`(3B)，都在 RAW_RCM 块内 |

同一次运行的日志确认 RTOS 与应用都活着（`FS_VarSize OK` / `PSM bootup done` / `sdd attach finish`），
所以"空"不是"没起来"。

**但"空"≠"可回收"**：视频帧环要录像才写、RAW_RCM 要拍 RAW 才写，模拟器没有帧流。
**更重要的是——即便它完全没人用，Linux 也一样拿不到**：墙是 TrustZone 的地址属性，
不是使用率；TZASC 入口找不到，loader1/bootmon 不可恢复。

⇒ **安全半区不是 H1 的内存来源，这条路封死。248 MiB 的天花板不变。**

> 顺带澄清：`255` 勘误头的"安全世界空闲 3416.75 MiB"把 `0x4_8–0x4_F`（2 GiB 真 DRAM）
> 和 `0x5_0–0x5_7`（2 GiB 假值区）合并记账了，**至少一半不是可用 DRAM**，不要再引用这个数。
