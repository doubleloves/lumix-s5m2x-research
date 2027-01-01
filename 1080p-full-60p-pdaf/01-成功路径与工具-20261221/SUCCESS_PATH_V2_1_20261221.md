# S5M2X「FULL 16:9 60p 真 PDAF」深度复盘与成功路径（v2.1 修复版）

> 更新时间：2026-12-21 09:40 ｜ 替代并纠偏 `HANDOVER_20261221_0007.md` 与 `v2_apply_20261221.py`
> 可执行脚本：`work/round11/v2_1_fixed_apply_20261221.py`（100% DRAM-only，0 NAND / 0 EEPROM 写入，内置离线全函数 Unicorn 自检与小端安全回滚）

---

## 一、核心发现：为什么之前 v1 / v2 全军覆没？

通过对 **S5M2X V2.7**（`work/compress_pr_app.bin` + `00_rtos.bin`）与 **S9 V2.1**（`work/s9unpack/compress_pr.app.bin` + `00_rtos.bin`）的逐指令与逐表比对，此前 `v2_apply_20261221.py` 上机出现 **「按 REC 整屏花 + OSD117」** 以及 **「去 hooks 切 60p 震动黑屏重启」**，并非「S9 `#19` 在 S5M2X 真机不成立」，而是本机移植实现中存在 **6 个致命硬缺陷**（此前十几份离线复盘均未发现前 4 项）：

| # | 致命缺陷 | 固件逐指令 / 逐字节铁证 | 直接后果 | `v2.1` 修复方案 |
|---:|---|---|---|---|
| **1** | **`SDM18 +0x08` (`desc_ptr`) 漏改，仍指 4-lane `h2v2` SLVS-EC PHY** | 外报 Part 1 明写“复用 `SLVS-EC[4]`（1,328 B 0 差异）”；实测 S9 `SDM24` 的 `bigcfg`（`0x10FA753C0`, `0x530=1328 B`）与 V2.7 `SLVS-EC[4]`（`desc4` `0x11EAFA550` → `0x10FA69570`）**1328/1328 字节完全一致**，而旧脚本保留了 `desc11`（`0x10FA6B9C0`：仅开 9 通道、`+0x208..210=0x0F`、`H_total=3052`，差 **32 B** 而非仅 8 B！） | IMX410 发出 8-lane `6064×1136` 高速流，SoC SLVS-EC 接收器却按 4-lane `3052` 解包 → **当场整屏花 + 链路报错 `0x37C / OSD117`** | `SDM18 +0x08` 直接改指原厂 **`0x11EAFA550` (`desc4`)**，一步获得与 S9 0 差异的完整 1,328 B 8-lane SLVS-EC 配置 |
| **2** | **`SDM18 +0x68 / +0x70` (`p68/p70`) 漏改，仍指 `÷2` 坐标回调** | S9 `SDM24` 的 `p68=0x11CCCB490`(`ret`)、`p70=0x11CCCB530`（44 条指令的 `÷3` 垂直映射），对应 V2.7 的 **`0x11D3B7EB0`** 与 **`0x11D3B7F50`**（44/44 条指令 100% 同构）；旧脚本保留了 `0x11D3B7ED0/ED0`（`h2v2` 除 2 回调） | `1×3` 模式下水平/垂直坐标全按 `÷2` 换算，ROI/OB/AF 坐标全错 | `SDM18 +0x68` → **`0x11D3B7EB0`**，`+0x70` → **`0x11D3B7F50`** |
| **3** | **`caveCr` 调错函数，`reg 0x0003=0x13` 从未发给传感器** | 原厂 `ims_set_roi`（`0x11D172490`）用 **`0x11D171FE0`** 入 V-sync 队列；旧 `caveCr` 误把 **`0x11D172A20`** 当成“同步直发”，实为追加到无人 flush 的 staged 暂存区 `0x116CF9180`，并在下次 `ims_set_mode` 被清零 | 传感器只收到原函数排入队列的 **`reg 0x0003=0x0001`**，从未收到 `0x0013` | 在 `ims_set_roi` 内部 **`0x11D1724CC`** 挂 32 B `cave_roi`，1:1 复刻 S9 随 5 对 ROI 原子进 `0x11D171FE0` 队列，且不污染 `0x10FA55A50` 缓存 |
| **4** | **`caveA` 同步退出清理被原函数 14 条指令后清零** | `ims_set_mode` 在 `0x11D172C10` 执行 `strh wzr, [0x116CFA180]` 清零 staged 计数；旧 `caveA` 在入口 `0x11D172BD0` 写入的 10 个清理寄存器当场被抹掉 | 同步路径离开 `SDM18` 时，10 个 S9 专有传感器寄存器无法恢复 | 补挂 **`0x11D172D0C`**（`bl ims_flush_staged`）→ `cave_flush`，在清零之后、flush 之前原子追加 10 对清理寄存器 |
| **5** | **`VdOut[18]` 漏改 + `SDM7` 预览误撞 `hw_mode=19`** | ① `VdOut[18]` 仍留 `3042×1716`；② V2.7 中 `SDM7`（`eSM 22..29, 46..49` 预览）也映射 `hw_mode=19`（`map[7]=0x1A`），静态改死 `0x1E7EFDC0` 会把 S9 186 表误灌进所有 `SDM7` 预览，且 `SDM18↔SDM7` 不触发清理 | ① `descB` 窗口半幅错位；② 预览/切档状态污染 | ① 补 **`VdOut[18]` 44 B** 对齐 S9 `VdOut[24]`；② `caveA` 读取调用者 `[x19,#0x14]`（唯一两处调用点均在 `tg_ims_set_mode`），**仅 `SDM==18` 挂 186 表，`SDM7` 自动恢复原厂 181 表并触发清理** |
| **6** | **HANDOVER 回滚表写成大端序 + 旧 `S6` 魔改污染** | HANDOVER 将 `#26/#27` 原值写成了大端 `a9bd53f3`（解码为 **非法指令 UDF**）与 `97f70208`（`stlxrb`），导致 00:50 去 hooks 一切 60p 立即异常死循环触发看门狗重启；同时默认混入了 `nop1/nop2/v6/A1` | 回滚即崩机重启；旧全局 AF 补丁干扰原生嵌入式相位 | 脚本直接从 `work/compress_pr_app.bin` 读取真实小端原值校验回滚；默认纯原厂底座（预览 PDAF 拆为 `--with-preview-pdaf` 可选开关） |

> 另注：S9 V2.1 的 FULL 1080p60 录制行（`eSM=45 → T0=24, T1=0x40000005`）的 `param` 块同样是 `byte1=1, byte7=0`（与 V2.7 `eSM=42` 的 `3B78` 完全一致），证明在传感器流、SLVS-EC PHY 与窗口全部对齐后，`param[7]=0` 在同源架构上本来就是合法组合。

---

## 二、上机验证标准操作（按优先级，省 boot、严归因）

### 准备控制台（相机冷启动开机，先不要开 CamTop）

```bash
cd <workdir>
python3 work/dbgacm/console/console.py push work/dbgacm/console/dbgacm_conloop_v3.sh /tmp/dbgacm_conloop_v3.sh --allow-write
python3 work/dbgacm/console/console.py run '/bin/bash /tmp/dbgacm_conloop_v3.sh /tmp/dev/ttyGS0 >/tmp/conloop_v3.out 2>&1 & sleep 1; ps | /mnt/rfs2/bin/busybox.nosuid grep bash' --timeout 15 --allow-write
# 杀掉旧的 /etc/dbgacm_conloop.sh 进程后推送工具：
for t in pdwrite pdstream pdmulti; do python3 work/dbgacm/console/console.py push work/dbgacm/pdwatch/$t /tmp/$t --allow-write; done
```

### ★ 第 1 枪（首选，最干净）：纯原厂底座 + S9 `#19` v2.1 修复全量

```bash
python3 work/round11/v2_1_fixed_apply_20261221.py apply
```

1. 相机切：**创意视频 → 图像区域 FULL → FHD 1080p 59.94p**（此时预览 `eSM=46 → SDM7` 自动走原厂 181 表，不花屏不污染）。
2. 按 **REC**（切入 `eSM=42 → SDM18`：8-lane `SLVS-EC[4]` + S9 186 表 + `ROI=0x177` + `reg3=0x13` + `VdOut18=6084` + 72 行嵌入式相位）。
3. 在录制中运行校验与采样：
   ```bash
   python3 work/round11/v2_1_fixed_apply_20261221.py verify
   ```
   - 核对：`mode=2`、`eSM=42`、`lastSDM=18`、`s9_active=1`、`planB_key=18`、`descB_Hwin=6084`。
   - 观察：**画面满幅不花屏？无 OSD117 报错？远近移动目标时 `D0` 随 `S30` 收敛且 `s98=5` 反复命中（真追焦）？**
4. 停录并切回 4K / 拍照模式，确认 `s9_active` 自动归 `0`、10 项传感器寄存器清理无缝恢复无花屏。

### ★ 第 2 枪（若第 1 枪录制追焦成功，想连按 REC 前的半按预览也拥有全幅 PDAF）

先安全回滚（或重启），再加 `--with-preview-pdaf`：

```bash
python3 work/round11/v2_1_fixed_apply_20261221.py rollback
python3 work/round11/v2_1_fixed_apply_20261221.py apply --with-preview-pdaf
```

### 安全回滚（任意时刻一键还原 100% 原厂 DRAM，或直接拔电）

```bash
python3 work/round11/v2_1_fixed_apply_20261221.py rollback
```

---

## 三、分支预案（若第 1 枪仍有残余问题，单变量精准定位）

1. **若画面已满幅正常、不再花屏，但 ~1 s 仍出 OSD117（`0x37C`）**：
   - 说明传感器 186 表 + 8-lane `SLVS-EC[4]` + `reg3=0x13` + `VdOut18` 已彻底修好图像链路，仅剩某处模式一致性报警：
   - 先只读抓 `sfwerr` 错误环（PA `0x4_10F825C0E` idx + `0x4_10F8C5C00` 0x400 B）与 IEFW 非零计数（`*0x4_10FAB2908`）；
   - 同 boot 测试 4 B `A7`（PA `0x4_1CBAD4EC`：`89020054` → `14000014`）看屏蔽通知后能否持续稳定录制并追焦。
2. **若仍花屏**（先看 `verify` 确认 `lastSDM=18, descB_Hwin=6084, s9_active=1`）：
   - 单变量把 `TG_IDX62_65_PAS` 4 个指针回原厂 `616/616/2600`（排 S9 `851/869/1882` TG 时序）。
3. **独立备选路线（仅当 S9 `#19` 硬件层被彻底证伪时启用）**：
   - 走已实测「合焦+满幅+追焦」的 **P2（`eSM30 → SDM10-A T-D`）FULL 化**：同会话固定 F4.0 光圈对比 `FULL eSM30` vs `APS-C eSM30`，测 `0x8B2738`（PA `0x4_1D2E8738`，LE 字节：`64000034` → `1f2003d5`）单字 NOP 让 FULL 菜单走 APS-C 的 AF 扫描步数预算。
