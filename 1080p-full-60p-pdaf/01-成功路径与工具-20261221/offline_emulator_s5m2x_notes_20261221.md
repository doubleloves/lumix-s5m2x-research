# 本地 S5M2X 模拟器（~/emu-s5m2x）驱动笔记 · 2026-12-21 08:40

## 结论：本地模拟器可用，已能「自动按键+截屏+内存读写」

- 目录：`<user>/emu-s5m2x`（= 服务器 emu-unified 的 macOS 对等部署；S5M2X V2.7 全套）。
- `./run_first_screen.sh`：13 s 到首屏，`lcd.ppm md5 57ffd173…` == baseline ✓。
- 自编 driver：**`work/round11/emu_s5m2x_drive.py`**
  - `--tag T --actions '<JSON>'`（或 `--actions "$(cat file)"`）
  - 动作：`["wait",s] ["shot",name] ["key",menu|right|left|up|down|shutter|menu|display|back|quick|play|half-shutter]`
    `["read",hexaddr,hexlen]`（QMP pmemsave） `["gread",hexaddr,hexlen]` `["gwrite",hexaddr,hexhex]`（gdbstub）
    `["seek","<md5prefix>","<key>",n]`（连按 key 直到截屏 md5 命中）
  - 截图 → `work/round11/emu_runs/<tag>-<HHMMSS>/*.ppm`（用 `.venv-mac` 的 PIL 转 png：`<workdir>/.venv-mac/bin/python`）
  - **坑 1**：`--qemu`/`--nand`/`--loader1` 必须绝对路径（runner 会 chdir 到 /tmp）。
  - **坑 2**：必须设 `S5M2_LOADER1_MICON`（micon profile）；driver 已抄 `loader1_micon_profile()`。
  - **坑 3**：**连 gdbstub 会把 VM 停住** → driver 做成**惰性连接**（第一次 gread/gwrite 才连）。UI 动作不能与 gdb 交错。
  - **坑 4**：QMP 是单客户端；不能与 power_run_local.py 同时连（自带 runner 会占着）→ 用 driver。
  - QEMU cmd: `-M s5m2 -m 4041M -smp 4 -display none -serial stdio -S -no-reboot -snapshot -qmp unix:… -gdb unix:…`
    env: `S5M2_BOOTROM=1 / S5M2_BOOTROM_STUB=aux/m1/rom_stub.bin / S5M2_BOOT_AREA=aux/boot/loader1.plain`
    + `S5M2_LOADER1_BOARD/NAND_CMD/NAND_RAW/NAND_TRACE/NAND_TRACE_MAX/LOADER1_CONTROL/LOADER1_DDR/MICON/LOADER1_MICON/LOADER1_MICON_STATUS/DISP/GPU_VG/I2C/KEYS/BIS_SPI/SENSOR_SYNC`.
  - gdbstub 必须先发 `$Qqemu.PhyMemMode:1#…`（物理地址模式）；`m<addr>,<len>` 读 / `M<addr>,<len>:<hex>` 写。
  - 物理地址 = PA（同真机）：`0x41EAD48B8` 读回 0x12（T0[42]=18）✓；gdb 读前 `qmp cont`。

## 首次开机引导（每次 fresh boot 都要重来；snapshot 不存）

`/tmp/setup_ops.json`（25 个动作，已验可用）：
```
wait2 → menu → menu → menu → up → right → up → up → menu → menu → left → menu → menu
（每步 0.5–0.8s 间隔；中间有 shot）
```
走完：time zone 选 → 时钟（把小时 0→3）→ "clock setting completed" → 镜头信息(24.0mm, 选 No) → **到取景画面**（hash 8258e9b0）。
- 屏 hash：57ffd173=timezone 提示；dba16895=timezone 列表；8325a45a=please set the clock；19c2f423=Clock Set 编辑；
  8258e9b0=取景（`MP4 4K 420/8L 29.97p FULL`，eSM=46，f4=14，T0[42]=18，mode=0）。
- 这一句要小心：**setup 时序很敏感**（wait 不够或 gdb 停住会失败，回到 57ffd173）。失败就重跑。

## 菜单结构（已看到）

- 从取景按 `menu` → **Image Quality 1**（视频组，左侧 video camera 图标蓝）：
  Exposure Mode / Photo Style / Metering Mode / Dual Native ISO Setting / ISO Sensitivity (video) /
  Synchro Scan / Shutter Speed Limiter / Flicker Decrease (Video) ...
- **Image Format 页**（找到过，hash 123c6fe3，用 `menu→right→down` 一次偶然到达）：
  - `Rec. File Format`  MP4
  - `Image Area of Video`  **FULL**
  - **`Rec Quality`  4K 8bit 100M 30p**  ← 要改成 1080p 59.94p
  - `Rec Quality (My List)` (disabled) / Proxy Recording Settings / Slow & Quick Setting (disabled) / Time Code / Luminance Level
- 其它页：Focus（AF Detection Setting…）、Audio 1/2、Others (Video) 1（Silent Mode/Hybrid Zoom/Crop Zoom/Image Stabilizer/…）、
  Card/File（wrench 组）、Playback Mode 1、Image Quality（gear 组 1/2）、My Menu 等。
- **导航不稳**（时序敏感）：同一个 `menu→right→down` 有时到 Image Format、有时到 "Image Quality 1 标题栏高亮" 态。
  试过 `seek`（按 md5 命中）但同一页在高亮项不同时 hash 不同 → 不可靠。
- **下一步**：找到稳定到达 `Rec Quality` 的键序 → 选择 1080p 59.94p → 回 live 验证（顶部应显示 1080/59.94p
  且 eSM=42 才说明生效——当前 4K29.97 的 eSM 还没测（预估 ≠42））。

## 模拟器实验的打算（拿到 1080p59.94 后）

1. gdb 写 v2 patch（SDM18←a959、TG62..65、SPI、ROI、hook 等，同 `v2_apply_20261221.py` 的地址/字节）。
2. 按 `shutter`(REC) → 截屏/读状态 → 看模拟器是否复现「花屏 / OSD117 fatal」。
3. 若复现 → **给 0x37C 的写者下 gdb 断点/watch**（或读 0x2A1E40/0x177700 链）→ 抓 fatal 检测点（静态 5 轮未找到）。
4. 也能验「T0[42]=10 + param 3B78 → fatal」「param 对齐 → 不 fatal」在模拟器里成不成立。

## 文件

- driver：`work/round11/emu_s5m2x_drive.py`
- 截图/日志：`work/round11/emu_runs/<tag>-<HHMMSS>/`（el1–el21）
- 备忘：本文件

## 追加（09:00–09:10）—— SD 卡、gdb 续跑、绕 REC 的尝试

- **SD 卡**：挂 64MiB `emusd.pristine.raw` 或 exFAT 的 a12w 4G → 屏显 `Insert memory card again.`（hash 1ef19a43）。
  ✅ 用 `runtime/emulator/tools/make-sd-card.py <path>` 生成 **4 GiB SDHC / MBR / FAT32 / LUMIX** → 认卡（右下角出现卡1+剩余 4m43s，hash b50194d4）。
  加卡方式：`--card <path>` → QEMU `-drive if=sd,index=0,file=…,format=raw`；加 `--mode-dial v` 对应 `S5M2_MODE_DIAL=v`。
- **gdbstub 来回**：连接会停 VM；加了 `gcont`（发 `$c#63`，之后 QMP query-status=running）与 `gstop`（发 0x03 → 收 `T02thread:01;`）。**要交替「写内存→继续跑→再停」就得这么干**。
- **REC 仍未触发**：`key shutter`（hold 40/200）、先 `half-shutter` 再 `shutter`、挂对 SD 卡后 —— 屏不变、eSM 仍 46、mode 0。
  ⚠ 音频线那个「F 全按 → REC」是 **S5M2 V3.7 线**的证据，S5M2X 模拟器未必同。
- **绕开 REC 的尝试**：把 **预览行 row109/110 的 eSM 字段 46→42**（PA 0x41EAD64B0 / 0x41EAD64C8 写 2a000000；读回 ✓）
  → gcont → eSM 仍 0x2e=46（选择结果是缓存的，改行表不自动重算）。
  → 用 `qkey p` 切 dial 到 P 再 `qkey v` 回 V：**屏幕变成 19c2f423（Clock Set 编辑屏）** → 又回到要设时钟的态（奇怪）。
- **菜单认页**：`seekimg <ref.ppm> <key> n`（整屏 32×20 二值指纹，阈值≤15）能可靠找到 Image Format 页（ref=`emu_runs/ref_imgfmt.ppm`）。
  key 还偶发丢/连跳（hold=40 稳但不响；hold=200 会连跳）→ 用 `step <key> n`（按到屏幕 md5 变了才停）。
  从 Image Format 页（hit 123c6fe3）: right 进列表 → down 到 Image Area of Video / Rec Quality（在 d3 附近）→ right 开选项列表。

## 追加（09:10–09:15）—— 直接写 eSM / 改 eSM 写者 / T0[46]=18

- 直接 `gwrite 0x4172BDBC4 = 42` → gcont 1.5s 后又变回 46 → **sDriveInfo 周期覆盖**（0x939A10 等拷回来）。
- 改 row109/110 的 eSM → 无效（sDriveInfo 由别处构建，不是每次从 list1 行现读）。
- **`T0[46]` 10→18**：gcont 后 `lastSDM` 变成 0x12=18 ✓（eSM46→SDM18 生效）；**屏正常、无 fatal** → 「fatal 不是随便换 SDM 就触发」。
- 找到写 sDriveInfo eSM 的 store：**file 0x939644 `str w0,[x20,#0x1c]`**，其源 = `0x939640 ldr w0,[x0,#0x2ee0]`（x0=[x19+0x6c8]，x19→某 ctx）。
  把 0x939640 改成 `mov w0,#42`（0x52800540 → LE `40058052`；PA 0x41D36F640），读回 ✓；
  gcont 1.5s 后 eSM 仍 46。
  → 在 0x939640 下 gdb 断点 `Z0,939640,4`（回 OK）；gcont 后 5s **没停**（grunwait timeout）→ **这条 0x9395d0-族代码在预览里不跑**（eSM 46 来自别的路径，可能 0x939C10/[cam+0xC98] 一支）。
- 需要：找「预览时真正写 eSM 的路径」；要么断 0x939A10 入口看谁在写、要么断 [cam+0xC98] 支。
