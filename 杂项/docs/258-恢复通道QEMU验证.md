# 258 — 原厂 `.upd` 恢复通道 QEMU 实测（S5M2X V2.7）

> 日期：2026-12-03
> 对象：S5M2X V2.7 `compress_pr`（36,160,000 B 明文）+ 官方 `S5m2XV27.bin`
> 环境：209 `~/s5m2-emulator/`（QEMU 9.2.4，机器模型 `s5m2`）+ `~/emus5m2x/x27/`（S5M2X V2.7 六组件）
> 结论强度：◆ = 本轮 QEMU 直接观测；◇ = 由观测推断；○ = 未验证
> **本次没有得出“自制包可刷”的结论。** 下面的实验说明为什么还没有。

> **🔴 2026-12-03 更正（报告 264 / 266）：本文的全部 QEMU 结论不成立。**
> 本文使用的 `06_compress_pr.v27x.lz4` 解压后只有 36,158,627 B（比真正的 app 少 1,373 B），
> 且机器模型把 descriptor 的 `unpacked` 大小写死成 S5M2 V3.7 的 `0x225C580`；S5M2X V2.7 需要
> `0x227C200`。RTOS 解压后大小比较失败并 `b .` 挂死，**app 区 0 个基本块被执行**。
> 因此“正常启动不调用 handler”“入口改 `b .` 仍正常启动”“跳 PC 得 `0xC201`”这三条
> 测的是一个**根本没有运行的 app**，应全部撤回。详见 264 §① 与 266 §⑧。
> 本文其余静态分析/环境描述不受影响，但凡带“QEMU 实测”的结论不要再引用。

---

## ① 一句话结论

**通道的 handler 在模拟器里可以用 gdb 强行把 PC 设到 `0x11D3BE710` 并执行，但正常启动路径
不会走到它；强行进入后，它在第一个 T-Kernel 服务调用处返回 `0xC201`（不是 `0xA002` /
`0xA601`），随后走 SKIP 分支，NAND 一页都没写。**

因此本轮**没有**验证到“自制 `.upd` 能过执行器”这一层。已经确证的是：

- 自制包在**容器层**完全合法（CRC32 / AES-5 / 逐组件 SHA-256 全过，58/58）；
- handler 的代码路径可达，入口的等待循环依赖一个在本模拟器里返回 `-1` 的计时服务；
- 正常启动不调用该 handler（入口打 `b .` 陷阱后 Linux 仍正常启动）；
- 强行跳 PC 会绕过调用者的任务/服务上下文，服务调用返回 `0xC201`，不能拿来判定 ECDSA。

---

## ② 209 与模拟器环境（本轮实测）

| 项 | 值 |
|---|---|
| 主机 | `192.168.5.209`（`cola`，Debian 13，内核 6.12） |
| QEMU | 9.2.4 自制，`-M s5m2`，4×Cortex-A53 |
| 启动器 | `~/emus5m2x/x27/run-x27.sh` → `drive.py` → `~/s5m2-emulator/emulator/run.sh` |
| RTOS | `x27/rtos_x27.bin`（1,726,976 B） |
| app | 官方 V2.7 `06_compress_pr`；本轮用 patch 后的 raw LZ4 block 注入 |
| NAND | `~/emus5m2x/nand/s5m2x-pristine.raw`，276,824,064 B（0x20000 页 × 2112 B） |
| SD | 4 GiB FAT32（`mkfs.vfat -F 32`），根目录 `MC8223X.upd` |
| 观察 | `nand_diff.py` 逐页 diff；QMP `query-blockstats` 看 SD 读字节 |

> 本轮 209 一度 ping 不通；13:56 后恢复。所有 QEMU 实验都在恢复后完成，不是“连不上所以没做”。

---

## ③ 自制包（离线已完成）

### 3.1 构造

1. `upd_tool.py unpack S5m2XV27.bin plain/ --key-file <本地 key>`
   → 58 条记录全部解出（aes5=43，empty=4，plain=11）。
2. 只改 `23_history.bin` 的 `+0x1000`，写入 16 B 标记 `BATCH6-QEMU-MARK`。
3. `upd_tool.py repack … MC8223X-selfmade-good.upd`：
   - 57 条记录密文原样搬运，1 条（history）重新加密；
   - 重算该记录 SHA-256、重算头部 CRC32；
   - **保留原 64 B ECDSA 签名**（无源码私钥，就是要让它“签名无效”）；
   - 版本保持 `0x0274`，机型保持 `MC8223X`，大小 179,207,168 B 不变。

### 3.2 校验（本地）

```
MC8223X-selfmade-good.upd: crc32=OK  aes5=43  empty=4  plain=11  total=58
  [OK] panasonic marker @0x200
  [OK] 四处版本一致
  [OK] 头部副本 @0x2A0 == header[0:0x40]
  [OK] CRC32@0x40 正确
  [OK] 数据块对齐
  [OK] 逐组件 SHA-256 正确
```

- 解密后 `history` 明文 `+0x1000` = `BATCH6-QEMU-MARK`；
- 与官方包相比 257,113 B 不同（history 密文整段 + TOC SHA + CRC）；
- SHA-256：官方 `58603257…`，自制 `6561baa4…`。

### 3.3 对照组包（全部已生成并校验）

| 文件 | 构造 | 期望 |
|---|---|---|
| `MC8223X-official.upd` | 官方原包改名 | 通过 |
| `MC8223X-selfmade-good.upd` | 改 history + 重算 SHA/CRC/AES | 通过 = 不验 ECDSA |
| `MC8223X-bad-sha.upd` | 改坏 TOC 里 history 的 SHA，CRC 修正 | 被 SHA 层拒绝 |
| `MC8223X-bad-crc.upd` | 只改头部存储的 CRC32，载荷不动 | 被 CRC 层拒绝 |
| `MC8223X-version0.upd` | 四处版本改 0 | 门槛清零时应通过 |
| `MC8223X-wrong-model.upd` | 头部 model 改 `MC8223`，CRC 修正 | 被机型检查拒绝 |
| `MC8223Xe.upd` | 官方包 e 后缀名 | 用户模式被拒 |

---

## ④ QEMU 实测记录

### 4.1 基线：不插 SD

- 启动 100 s，QEMU 正常跑到 Linux，屏摄成功；
- NAND diff：**0 / 131,072 页**。
- 结论：正常启动本身不写 NAND，后续差异可归因于更新通道。

### 4.2 官方包 + 自然启动（forcegate 只 NOP 两个门控分支）

- SD：4 GiB FAT32，根目录 `MC8223X.upd`（官方包改名）；
- 启动 100 s，Linux 正常；
- NAND diff：**0 页**；
- SD blockstats：`rd_bytes = 0`。
- 结论：**自然启动没有读 SD，也没有进 handler**。

### 4.3 陷阱：把 handler 入口改成 `b .`

- 在 `0x988710`（VA `0x11D3BE710`）写 `b .`，其余同 4.2；
- 如果 handler 被调用，RTOS 会原地死循环，Linux 不可能启动；
- 结果：UART 里 `Linux version 4.19.124` 出现 **2 次**，Linux 正常启动。
- 结论（◆）：**正常启动路径没有调用 `0x11D3BE710`**。这不是门控 A/B 的问题——两个
  `b.eq` 已经 NOP 掉了，说明在更早的分支就绕开了这段调用。

### 4.4 强行设 PC：handler 确实能执行

用 QEMU gdbstub，在启动 18 s 后把 CPU1（gdb thread 2）的 PC 设到 `0x11D3BE710`：

```
pc  0x10f9580cc -> 0x11d3be710
sp  0x117e0ffb0
```

2 s 后再次 attach：

```
pc  0x11d1fd5c8   (由 0x11d3be72c 调用)
x30 0x11d3be72c
=> 0x11d1fd5c8: mov w0, #0xffffffff
   0x11d1fd5cc: ret
```

即 handler 已经进入，并卡在入口的双调用等待循环：

```
11d3be720  bl  0x11d1fd5b0
11d3be724  mov w19,w0
11d3be728  bl  0x11d1fd5b0
11d3be72c  sub w0,w19,w0
11d3be730  cmp w0,#0x697
11d3be734  b.ls 0x11d3be728      ; 两次都返回 -1，差值 0，死循环
11d3be738  subs w20,w20,#1
11d3be73c  b.ne 0x11d3be720
```

`0x11d1fd5b0` 在本模拟器里返回 `0xFFFFFFFF`（计时服务未就绪/未建模），所以内层循环
永远不退出。

### 4.5 绕过等待循环后：走 SKIP

把 `0x988720` 改成 `b 0x988740`（跳过两个等待循环），再强行设 PC。gdb 断点结果：

```
post-wait sp=0x117e0fec0
after init call w0=0xc201
after file probes w0=0xc201
SKIP path (no file / e-file rejected)
```

- `0x11d3be768` 处 `w0 = 0xC201`，不等于代码期望的 `0xA002` / `0xA601`；
- 在 `0x11d3be77c` 处走 `b.ne 0x11d3be87c`（SKIP）；
- NAND diff 仍为 **0 页**；
- SD blockstats 仍为 `rd_bytes = 0`。

`0x11d3be764` 调用的是 `0x11cf392d0` → `0x11cf39050`，是一个 T-Kernel 服务分发器
（内部按 opcode `0x29` / `0x5e` 分发，返回 `0xA002` / `0xA601` / `0xC201` 这类 16 位状态）。
强行从空闲任务跳进来，**任务/对象上下文不对**，服务返回 `0xC201`，handler 直接放弃。

### 4.6 三种 SD 布局都不读卡

先用 256 MiB FAT32（superfloppy），怀疑是 SDSC/SDHC 容量问题；改成 4 GiB FAT32 后结果完全相同
（`0xC201`，`rd_bytes=0`）。再按模拟器自带 `slot1.raw` 的布局做 **4 GiB + MBR（分区起始
LBA 8192、类型 0x0b）+ FAT32 分区**，结果仍然相同。

所以不是容量、不是 MBR/分区表、也不是文件名大小写的问题，而是**这个启动配置下 RTOS
根本没有向 QEMU 的 SD 卡发读请求**（三种布局的 `rd_bytes` 都是 0）。

---

## ⑤ 解释（分清已证与未证）

### 5.1 已证（◆）

1. `0x11D3BE710` 是有效函数入口，能把 PC 设进去并执行到 `0x11d1fd5c8`；
2. 正常启动（含官方 `.upd` 在卡上）**不调用**它，也不读 SD；
3. handler 入口的等待循环依赖的计时函数在本模拟器返回 `-1`，原样进入会死循环；
4. 绕过等待后，handler 在第一个服务调用处返回 `0xC201` 并走 SKIP；
5. 自制包在容器层 58/58 合法，CRC/SHA/AES 全部正确。

### 5.2 未证（○）

- 执行器是否验 ECDSA；
- 自制包能否被写入 NAND；
- version=0 / 同版本 / 错机型 / e 文件 / 槽 1 的真实行为；
- 自然触发（拨盘 0xCC2 + Playback + Half-Shutter + GPIO 0x89=1；❌ 249 勘误：原写 AF-ON + Playback，0x78/0x7C 非门控判据，详见 293）能否在真机/模拟器复现。

### 5.3 为什么不能把 5.1 当成“通道验证”

`0xC201` 是**服务上下文错误**，不是“包被拒”。如果据此说“自制包不行”，会把
“跳 PC 的方法不对”误判成“执行器验签”。同理，也不能因为 handler 能执行就说“能刷”。
必须让 handler 在**它原本的任务上下文**里被调用，或至少让 `0x11cf392d0` 返回
`0xA002`，才轮到 ECDSA 这一层。

---

## ⑥ 给 lead 的下一步（按优先级）

### A. 先让自然路径到达 0x73F078

- 在机器模型里模拟启动期状态：拨盘 ADC 第 6 档 `0xCC2`、Playback/Half-Shutter 为 1（❌ 249 勘误/293）、
  GPIO `0x89` 为 1；或者
- 静态找出 `0x73F078` 所在函数的**更早分支**（本轮已证明门控 A/B 不是唯一门槛），
  把该分支也强制通过；
- 判据：在 `0x11D3BE710` 放 `b .` 陷阱，Linux 不再启动 = 自然路径已到达。

### B. 或者修好“等待 + 服务上下文”

- 找到 `0x11d1fd5b0` 对应的计时服务在模拟器里的实现（为什么返回 -1），让它返回递增 tick；
- 不要用“空闲任务跳 PC”的办法调用 handler；应在原调用者的任务里下断点，
  或让原调用者自然执行。

### C. 一旦 handler 能正常走到 `0x11D3BE7C4`

用本目录的 7 个包跑对照组，判据见 `work/updtest6/qemu/README.md`：

| case | 期望 |
|---|---|
| official | NAND 大量页变化 |
| selfmade | 同量级 + `BATCH6-QEMU-MARK` 命中 |
| bad-sha / bad-crc | 不出现 marker |
| version0 | 出现 marker |
| wrong-model | 不出现 marker |
| e-file | 不出现 marker |
| slot1 | 出现 marker（`b:`） |

### D. 现成脚本

```bash
# 209 上，已验证可跑（只到“跳 PC + 观察”这一层）
cd ~/updtest6
./gdb_trace.sh official 2       # 断点跟踪：post-wait / after-init / SKIP
./gdb_jump.sh  official 2       # 设 PC 到 handler，30 s 后 diff
./run_case_209.sh baseline 100  # 自然启动基线
./run_case_209.sh official 100  # 自然启动 + 官方包（本轮 0 页）
```

产物在 `~/updtest6/runs/<case>/`：`nand.raw`、`diff.json`、`gdb.txt`、`uart.log`、
`qemu.log`、`sd.img`。

---

## ⑦ 风险与边界（不变）

- 这个通道自己住在 `compress_pr` 里；刷坏 `compress_pr` 后它不会再运行；
- 官方包记录含 `loader1`；写 loader1 时断电 = 不可自救；
- 在“自制包可刷”被真正验证之前，**不要把任何自制包写进真机 SD 卡**；
- 本轮所有包都是固件衍生物，只放在模拟器目录，未上传公开仓库。

---

## ⑧ 一句话给决策

**通道 handler 在 QEMU 里能被强行执行，但正常启动不调用它；强行调用又因任务/服务上下文
不对而返回 `0xC201`。所以“自制固件能不能刷”仍未验证——下一步不是改包，而是让 handler
在正确的上下文里被调用。**
