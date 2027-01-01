# round11 · offline：v2 caveA / caveC 的 ARM64 机器码 + Unicorn 先验（S5M2X V2.7）

> 2026-12-20 23:14–23:30｜子代理 `v2-stub-asm-unicorn`｜**只读离线**：未连相机、未跑 QEMU、未写镜像/NAND/EEPROM/DRAM；**只写本文件**。⏱ 25 分钟硬时限内交付。
> 基线：`work/compress_pr_app.bin` V2.7（36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）；VA↔file：`VA = 0x1_1CA36000 + file`（0x2D70 ↔ 0x1_1CA38D70，与 v2 表逐项吻合）。
> 工具：`/usr/bin/clang`（`-target aarch64-none-elf -c`，Apple clang 21）＋ capstone 5.0.7 逐条复核 ＋ Unicorn 2.1.4 实跑。脚本在 `/tmp/v2cave/`（`build.py` / `unicorn_test.py`，未入库）。

## 0. 一页纸（◆/◇/○）

**◆ 最终交付（全部 capstone 逐条复核 + Unicorn 实跑；可直接抄 §2–§3 字节串）**

| 项 | VA（file） | len | 字节串 sha256 | 槽位判定 |
|---|---|---:|---|---|
| **caveA** | `0x1_1CA38D70`（0x2D70，PA `0x4_1CA38D70`） | **116 B** (0x74) | `16958e54f93e3fe5` … `5b1fd266221231dd` | 结束 `0x1CA38DE4` < `0x1CA38DF0`；余 12 B |
| **caveC + reg3（全局 hw_mode 门；v2 §3.2 伪码）** | `0x1_1CA38DF0`（0x2DF0，PA `0x4_1CA38DF0`） | **120 B** (0x78) | `53c6e08402714db6` … `7c4e3c29140a3d79` | 结束 `0x1CA38E68` < `0x1CA38E70`；余 8 B |
| **caveCr（S9 1:1 门：`req[+8]==19`；推荐）** | 同上（0x2DF0，PA `0x4_1CA38DF0`） | **112 B** (0x70) | `1f42d9ccc8d1261f` … `8d809bfdba5ab625` | 结束 `0x1CA38E60` < `0x1CA38E70`；余 16 B |
| **caveC 无 reg3（备选 a）** | 同上（二选一） | **40 B** (0x28) | `b95b48d55ead630c` … `43c1a5961ddffdb7` | 只透传原 `ims_set_roi` |

- ◆ **detour 字（capstone 双向复核）**：`0x1_1D172BD0` `a9bd53f3`→**`6818e317`** = `b 0x1_1CA38D70`；`0x1_1D3B1480` `97f70208`→**`5c1eda97`** = `bl 0x1_1CA38DF0`；`0x1_1D3B154C` `b42d8052`→**`f42e8052`** = `mov w20,#0x177`（原 `mov w20,#0x16d`）。
- ◆ **唯一调用点**：全镜像 BL 解码扫描，`bl 0x1D171CA0` 只 1 处 = `0x1D3B1480`（与 v2 一致）；`shared helper`：sync `0x1D172A20` 18 个调用点、queue `0x1D171FE0` 26 个调用点。
- ◆ **capstone**：caveA 29 条 / caveC 30 条 / caveC0 10 条 / caveCr 28 条逐条解码吻合；adrp 页、分支目标全对；`.o` 的 `objdump -r` **0 重定位**；无越界、caveA↔caveC 不重叠（caveA 槽 0x2D70..0x2DF0，caveC 槽 0x2DF0..0x2E70 基线全 0）。
- ◆ **Unicorn 2.1.4：20/20 臂 PASS**（7 caveA + 6 caveC + 7 caveCr）。从真 detour 字原地起跑（`0x1D172BD0`→caveA→`0x1D172BD4`；`0x1D3B1480`→caveC→`0x1D3B1484`），助手桩 `ret` 并记 x0。每臂都验了 x0–x7/x30/x19/x20/sp 还原、只写本函数栈、desc {1,&pair} 字节（`03001300`/`03001200`）、请求副本 24 B 未改。
- ◆ **orig_en**（平行线 23:22 终稿 `offline_v2_orig_en_hwmode_20261220.md` §1 已从 S9 直读）：S9 `0x11CA9A8C4..8D0` = `cmp w4,#0; cset w4,ne; add w4,w4,#0x12; strh w4,[x1,#2]`；**门 = `req[+8]==0x1a`（S9 hw_mode26）**，v27 同构门 = **`req[+8]==19`**。⇒ `orig_en = req[+4] != 0`；val=`0x13`/`0x12`。`req[+4]` 在 v27 唯一调用路径恒 1（静态模板）⇒ 真机写 **0x13**。
- ◇ **门的选择**：v2 §3.2 伪码写的是全局 `*[0x1D173130]==19`（→ `caveC` 120 B）；S9 的 select 在 handler 内、门是**请求里的 hw_mode 字段** `req[+8]` ⇒ 1:1 应为 `req[+8]==19`（→ **`caveCr` 112 B**）。**推荐 caveCr**；caveC 与 caveCr 只差这一处门，其余（保存/原调用/orig_en/reg3/恢复/ret）相同。
- ○ **未做 / 边界**：未跑真机/QEMU/整函数；栈上 desc 的生命周期依赖 sync 助手同步消费（§7-2）；`caveA` 未做「关闭开关后重入原厂 19」的 force 位（v2 §3.2 已注 ○）。
- 结论：**v2 变更单 #24–#25 cave 字节 + #26–#28 detour 字可直接用**（#24 caveA 116 B、#25：`caveCr` 112 B（推荐）/`caveC` 120 B /`caveC0` 40 B，三版同址互斥）。

---

## 1. 输入复核（baseline 直读）

| 地址 | 原字节 | capstone | 备注 |
|---|---|---|---|
| `0x1_1D172BD0` | `f3 53 bd a9`（LE） | `stp x19,x20,[sp,#-0x30]!` | caveA 末尾重放同字（`f353bda9`），随后 `b 0x1D172BD4` |
| `0x1_1D172BD4` | `020000b0` | `adrp x2,#0x1D173000` | caveA 的 b 回点，是原函数第 2 条 |
| `0x1_1D3B1480` | `08 02 f7 97` | `bl 0x1D171CA0` | 原 ROI 分派器；返回点 `0x1D3B1484` |
| `0x1_1D3B154C` | `b4 2d 80 52` | `mov w20,#0x16d` | 在 `0x1D3B1540 cmp w0,#0x12` 分支内；改 `f42e8052` = `mov w20,#0x177` |
| `0x1_1D173130` 槽 | `64 5a a5 0f 01 00 00 00` | 数据 `0x10FA55A64` | hw_mode 指针槽（静态初值）；`0x1D173128` 槽 = `0x116CF9178` |
| cave 区 file 0x2D70..0x2E70 | 全 0 | — | 同区延至 0x2F00 仍全 0；caveA 116 B / caveC 120 B 均未越界 |

- `0x1D172BD0` 原码：`ldr w3,[x0]` @0x1D172C00 → 写 `[x2]`（x2=*[0x1D173130]）= new；`ldrb w0,[x0,#4]` @0x1D172C38 选择 `cbz w0 → queue 0x1D171FE0` / 非 0 → `sync 0x1D172A20`（0x1D172C74 `bl 0x1D172A20` ✓）。**caveA 用 `ldrb w11,[x0,#4]`（不是 ldr），与原文一致**。
- 两个助手都读 `ldr w6,[x0]`（count）与 `ldr x2,[x0,#8]`（pair 指针）：`0x1D172A3C/0x1D172A54`（sync）、`0x1D172018/0x1D172030`（queue）→ 16 B desc `{u64 count, u64 ptr}` 形正确。
- `caveA` 读 `*[0x1D173130]` 是在原函数 `*[0x1D173128]` gate 之前——该槽为静态初值 `0x10FA55A64`，解引用安全（风险 §7-3）。

---

## 2. caveA — `0x1_1CA38D70`，116 B (0x74)

语义：save x0–x7,x30；new=`[x0]`；old=`*(u32*)*[0x1D173130]`；若 `old==19 && new!=19` → `ldrb w11,[x0,#4]` 选助手（0=queue / 非0=sync），x0=`0x1CA38D60`（清理 desc，10 对）；恢复后**重放原第 1 条** `stp x19,x20,[sp,#-0x30]!`，`b 0x1D172BD4`。只写 caller-saved x9–x11，不动 x19–x28。

```
0x11ca38d70: ff4301d1  sub      sp, sp, #0x50
0x11ca38d74: e00700a9  stp      x0, x1, [sp]
0x11ca38d78: e20f01a9  stp      x2, x3, [sp, #0x10]
0x11ca38d7c: e41702a9  stp      x4, x5, [sp, #0x20]
0x11ca38d80: e61f03a9  stp      x6, x7, [sp, #0x30]
0x11ca38d84: fe2300f9  str      x30, [sp, #0x40]
0x11ca38d88: 090040b9  ldr      w9, [x0]                 ; new hw_mode
0x11ca38d8c: ca3900f0  adrp     x10, #0x11d173000
0x11ca38d90: 4a9940f9  ldr      x10, [x10, #0x130]       ; hw_mode 指针槽
0x11ca38d94: 4a0140b9  ldr      w10, [x10]               ; old
0x11ca38d98: 5f4d0071  cmp      w10, #0x13
0x11ca38d9c: 41010054  b.ne     #0x11ca38dc4             ; old!=19 -> resume
0x11ca38da0: 3f4d0071  cmp      w9, #0x13
0x11ca38da4: 00010054  b.eq     #0x11ca38dc4             ; new==19 -> resume
0x11ca38da8: 0b104039  ldrb     w11, [x0, #4]            ; 0=queue / 非0=sync（同原码 ldrb）
0x11ca38dac: 00000090  adrp     x0, #0x11ca38000
0x11ca38db0: 00803591  add      x0, x0, #0xd60           ; x0 = 0x11ca38d60 (清理 desc)
0x11ca38db4: 6b000035  cbnz     w11, #0x11ca38dc0
0x11ca38db8: 8ae41c94  bl       #0x11d171fe0             ; queue 助手
0x11ca38dbc: 02000014  b        #0x11ca38dc4
0x11ca38dc0: 18e71c94  bl       #0x11d172a20             ; sync 助手
0x11ca38dc4: fe2340f9  ldr      x30, [sp, #0x40]
0x11ca38dc8: e61f43a9  ldp      x6, x7, [sp, #0x30]
0x11ca38dcc: e41742a9  ldp      x4, x5, [sp, #0x20]
0x11ca38dd0: e20f41a9  ldp      x2, x3, [sp, #0x10]
0x11ca38dd4: e00740a9  ldp      x0, x1, [sp]
0x11ca38dd8: ff430191  add      sp, sp, #0x50
0x11ca38ddc: f353bda9  stp      x19, x20, [sp, #-0x30]!  ; 重放原第一条
0x11ca38de0: 7de71c14  b        #0x11d172bd4
```

**caveA bytes（116 B，一行；`sha256 16958e54…` 见 §0 / 下方全串）**

```
ff4301d1e00700a9e20f01a9e41702a9e61f03a9fe2300f9090040b9ca3900f04a9940f94a0140b95f4d0071410100543f4d0071000100540b10403900000090008035916b0000358ae41c940200001418e71c94fe2340f9e61f43a9e41742a9e20f41a9e00740a9ff430191f353bda97de71c14
```

sha256 `16958e54f93e3fe5dedf32c52ab717b16c391563b400ac935b1fd266221231dd`。

## 3. caveC — `0x1_1CA38DF0`（三版同址，互斥：caveC / caveC0 / caveCr）

### 3.1 caveC（含 reg3；全局 `*[0x1D173130]==19` 门；120 B = 0x78；备选）

`0x40` 栈帧布局：`+0x00 x0、+0x08 x1、+0x10 x2、+0x18 x3、+0x20 x30`（保存）；`+0x28` 4 B pair `{u16 3,u16 val}`；`+0x30` 16 B desc `{u64 1, u64 &pair}`。

```
0x11ca38df0: ff0301d1  sub      sp, sp, #0x40
0x11ca38df4: e00700a9  stp      x0, x1, [sp]
0x11ca38df8: e20f01a9  stp      x2, x3, [sp, #0x10]
0x11ca38dfc: fe1300f9  str      x30, [sp, #0x20]
0x11ca38e00: a8e31c94  bl       #0x11d171ca0             ; 原 ims_set_roi（thunk b 0x1D172490）
0x11ca38e04: c93900f0  adrp     x9, #0x11d173000
0x11ca38e08: 299940f9  ldr      x9, [x9, #0x130]
0x11ca38e0c: 290140b9  ldr      w9, [x9]                 ; hw_mode
0x11ca38e10: 3f4d0071  cmp      w9, #0x13
0x11ca38e14: 01020054  b.ne     #0x11ca38e54             ; !=19 -> out
0x11ca38e18: ea0340f9  ldr      x10, [sp]                ; 取回保存的 x0（ROI 请求副本）
0x11ca38e1c: 4b0540b9  ldr      w11, [x10, #4]           ; orig_en 候选：req[+4] != 0
0x11ca38e20: 4c028052  mov      w12, #0x12
0x11ca38e24: 6d028052  mov      w13, #0x13
0x11ca38e28: 7f010071  cmp      w11, #0
0x11ca38e2c: ac118c1a  csel     w12, w13, w12, ne        ; en? 0x13 : 0x12
0x11ca38e30: 6d008052  mov      w13, #3
0x11ca38e34: ed530079  strh     w13, [sp, #0x28]         ; pair.u16 reg = 3
0x11ca38e38: ec570079  strh     w12, [sp, #0x2a]         ; pair.u16 val
0x11ca38e3c: 2b0080d2  mov      x11, #1
0x11ca38e40: eb1b00f9  str      x11, [sp, #0x30]         ; desc.count = 1
0x11ca38e44: eba30091  add      x11, sp, #0x28
0x11ca38e48: eb1f00f9  str      x11, [sp, #0x38]         ; desc.ptr = &pair
0x11ca38e4c: e0c30091  add      x0, sp, #0x30            ; x0 = &desc
0x11ca38e50: f4e61c94  bl       #0x11d172a20             ; sync 助手（直发 reg3）
0x11ca38e54: fe1340f9  ldr      x30, [sp, #0x20]         ; out:
0x11ca38e58: e20f41a9  ldp      x2, x3, [sp, #0x10]
0x11ca38e5c: e00740a9  ldp      x0, x1, [sp]
0x11ca38e60: ff030191  add      sp, sp, #0x40
0x11ca38e64: c0035fd6  ret                              ; -> 0x11D3B1484
```

**caveC（含 reg3）bytes（120 B）**

```
ff0301d1e00700a9e20f01a9fe1300f9a8e31c94c93900f0299940f9290140b93f4d007101020054ea0340f94b0540b94c0280526d0280527f010071ac118c1a6d008052ed530079ec5700792b0080d2eb1b00f9eba30091eb1f00f9e0c30091f4e61c94fe1340f9e20f41a9e00740a9ff030191c0035fd6
```

sha256 `53c6e08402714db6e9bc1ebed47002458266379db95acd0d7c4e3c29140a3d79`。

### 3.2 caveC0（不含 reg3；40 B = 0x28；备选 a）

只保存 x0–x3/x30 → `bl 0x1D171CA0` → 恢复 → `ret`（回 `0x1D3B1484`）。**无 hw_mode 读、无 reg3**。

```
0x11ca38df0: ffc300d1  sub      sp, sp, #0x30
0x11ca38df4: e00700a9  stp      x0, x1, [sp]
0x11ca38df8: e20f01a9  stp      x2, x3, [sp, #0x10]
0x11ca38dfc: fe1300f9  str      x30, [sp, #0x20]
0x11ca38e00: a8e31c94  bl       #0x11d171ca0
0x11ca38e04: fe1340f9  ldr      x30, [sp, #0x20]
0x11ca38e08: e20f41a9  ldp      x2, x3, [sp, #0x10]
0x11ca38e0c: e00740a9  ldp      x0, x1, [sp]
0x11ca38e10: ffc30091  add      sp, sp, #0x30
0x11ca38e14: c0035fd6  ret
```

**caveC0 bytes（40 B）**

```
ffc300d1e00700a9e20f01a9fe1300f9a8e31c94fe1340f9e20f41a9e00740a9ffc30091c0035fd6
```

sha256 `b95b48d55ead630c31cdeafe09e2daa4be052f36b5da893343c1a5961ddffdb7`。

- 各版都不写 `[x1+0x610]` 原 ROI 缓存、也不写 `sp+0x5c` 请求副本（Unicorn 确认 24 B 未变）；没碰 x4–x7（调用者 0x1D3B1484 之后不读它们）。
- caveC 的 `bl` 会把 x30 改成 `0x11CA38E04`；入口 x30 已存 `[sp+0x20]`，`ret` 前取回 → **回 0x1D3B1484，不是 0x1D3B1484 的某中间点**。


### 3.3 caveCr（S9 1:1 门：`req[+8]==19`；112 B = 0x70；**推荐**）

与 caveC 同一栈帧与 reg3 造法；**只把「读全局 `*[0x1D173130]`」换成「读请求里的 hw_mode `req[+8]`」**（S9 的 select 就在 handler 内、门是 `[x0+8]==0x1a`；见 §6）。比 caveC 少 2 条（112 B）。`x10`=保存的请求指针，`w9`=req[+8]，`w11`=req[+4]（orig_en）。

```
0x11ca38df0: ff0301d1  sub      sp, sp, #0x40
0x11ca38df4: e00700a9  stp      x0, x1, [sp]
0x11ca38df8: e20f01a9  stp      x2, x3, [sp, #0x10]
0x11ca38dfc: fe1300f9  str      x30, [sp, #0x20]
0x11ca38e00: a8e31c94  bl       #0x11d171ca0             ; 原 ims_set_roi
0x11ca38e04: ea0340f9  ldr      x10, [sp]                ; 保存的 ROI 请求指针
0x11ca38e08: 490940b9  ldr      w9, [x10, #8]            ; req[+8] == hw_mode
0x11ca38e0c: 3f4d0071  cmp      w9, #0x13
0x11ca38e10: e1010054  b.ne     #0x11ca38e4c             ; !=19 -> out
0x11ca38e14: 4b0540b9  ldr      w11, [x10, #4]           ; orig_en = req[+4] != 0
0x11ca38e18: 4c028052  mov      w12, #0x12
0x11ca38e1c: 6d028052  mov      w13, #0x13
0x11ca38e20: 7f010071  cmp      w11, #0
0x11ca38e24: ac118c1a  csel     w12, w13, w12, ne
0x11ca38e28: 6d008052  mov      w13, #3
0x11ca38e2c: ed530079  strh     w13, [sp, #0x28]
0x11ca38e30: ec570079  strh     w12, [sp, #0x2a]
0x11ca38e34: 2b0080d2  mov      x11, #1
0x11ca38e38: eb1b00f9  str      x11, [sp, #0x30]
0x11ca38e3c: eba30091  add      x11, sp, #0x28
0x11ca38e40: eb1f00f9  str      x11, [sp, #0x38]
0x11ca38e44: e0c30091  add      x0, sp, #0x30
0x11ca38e48: f5e61c94  bl       #0x11d172a20
0x11ca38e4c: fe1340f9  ldr      x30, [sp, #0x20]         ; out:
0x11ca38e50: e20f41a9  ldp      x2, x3, [sp, #0x10]
0x11ca38e54: e00740a9  ldp      x0, x1, [sp]
0x11ca38e58: ff030191  add      sp, sp, #0x40
0x11ca38e5c: c0035fd6  ret
```

**caveCr bytes（112 B）**

```
ff0301d1e00700a9e20f01a9fe1300f9a8e31c94ea0340f9490940b93f4d0071e10100544b0540b94c0280526d0280527f010071ac118c1a6d008052ed530079ec5700792b0080d2eb1b00f9eba30091eb1f00f9e0c30091f6e61c94fe1340f9e20f41a9e00740a9ff030191c0035fd6
```

sha256 `1f42d9ccc8d1261f1b50c56fe387259ff82d2b414ab8f1188d809bfdba5ab625`。

## 4. capstone 复核（全量目标）

**分支 / 页目标（capstone `op_str` 导出）**

- caveA：`0x11CA38D9C b.ne→0x11CA38DC4`；`0x11CA38DA4 b.eq→0x11CA38DC4`；`0x11CA38DB4 cbnz→0x11CA38DC0`；`0x11CA38DB8 bl→0x11D171FE0`（queue）；`0x11CA38DBC b→0x11CA38DC4`；`0x11CA38DC0 bl→0x11D172A20`（sync）；`0x11CA38DE0 b→0x11D172BD4`；`0x11CA38D8C adrp x10→0x11D173000`；`0x11CA38DAC adrp x0→0x11CA38000`（+0xD60→`0x11CA38D60`）。
- caveC：`0x11CA38E00 bl→0x11D171CA0`；`0x11CA38E04 adrp x9→0x11D173000`；`0x11CA38E14 b.ne→0x11CA38E54`；`0x11CA38E50 bl→0x11D172A20`；`0x11CA38E64 ret`。
- caveC0：`0x11CA38E00 bl→0x11D171CA0`；`0x11CA38E14 ret`。
- caveCr：`0x11CA38E00 bl→0x11D171CA0`；`0x11CA38E10 b.ne→0x11CA38E4C`；`0x11CA38E48 bl→0x11D172A20`；`0x11CA38E5C ret`。
- 复核**无重定位**：三个 `.o` 的 `objdump -r` 0 条 R_AARCH64；绝对页用 `.inst` 按 `imm=(target_page−pc_page)>>12` 手算（`adrp x10/x9→0x11D173000`，`adrp x0→0x11CA38000`）；绝对跳转用 `. + (target−.)` 汇编成固定 pc-relative 偏移（0 重定位）。
- 边界：caveA `0x11CA38D70 + 0x74 = 0x11CA38DE4`（<0xDF0，余 12 B）；caveC `0x11CA38DF0 + 0x78 = 0x11CA38E68`（<0xE70，余 8 B）；caveC0 40 B。cave 区 file 0x2D70..0x2E70 基线**全 0**，两段不重叠；重放字 `f353bda9`（内存序）与原第 1 条字 `a9bd53f3` 是同一 32 位字。
- 大小端：所有 `bytes.hex()` 均按内存顺序（LE）。

## 5. Unicorn 2.1.4 先验

夹具（`/tmp/v2cave/unicorn_test.py`）：map `0x11CA00000..0x11DA00000`（16 MiB，MAPSZ=0x1000000）并铺 baseline 前 0x980000 B 于 `0x11CA36000`；stack `0x20000000+0x200000`（SP0=`0x20080000`）；hw_mode 单元 `0x20010000`（写 `[0x1D173130]=0x20010000`）；请求缓冲 `0x20020000`（A）/`0x20030000`（C）；写入 cave / 4B detour / desc（0x1CA38D60）；3 个助手地址覆 `d65f03c0`(ret) + `UC_HOOK_CODE` 记 x0/sp/lr；从**真 detour 字原地**起跑，`emu_start(0x1D172BD0, until=0x1D172BD4)` / `(0x11D3B1480, until=0x11D3B1484)`；`UC_HOOK_MEM_WRITE` 断言只写 `[SP0−0x200, SP0)`。每臂断言：pc 到 until；sp；x0–x7/x30/x19/x20 还原；caveA `[sp]=x19,[sp+8]=x20`；helper 调用表与 x0；caveC desc/pair。

**caveA（7 臂全 PASS）**：`old,new,[x0+4]低字节 → 助手(x0)`；公共：pc=0x11D172BD4、sp=SP0−0x30、x0..x7/x30 还原、[sp]/[sp+8]=x19/x20、栈外 0 写。

| old | new | [x0+4] | 实测助手（x0） | 判定 |
|---:|---:|---:|---|---|
| 19 | 18 | 0 | queue `0x1D171FE0`（x0=0x11CA38D60） | PASS |
| 19 | 18 | 1 | sync `0x1D172A20`（x0=0x11CA38D60） | PASS |
| 18 | 18 | 0 | 无 | PASS |
| 19 | 19 | 0 | 无 | PASS |
| 18 | 19 | 1 | 无 | PASS |
| 19 | 17 | 1 | sync | PASS |
| 19 | 18 | 0x100 | queue（**ldrb** 低字节=0，同原码） | PASS |

**caveC（6 臂全 PASS）**：`hw_mode, req[+4], 版本 → 原调用/ sync(pair)`；公共：pc=0x11D3B1484、sp=SP0、x0..x3/x30 还原、x19/x20 原样、req 24 B 未变、栈外 0 写。

| hw | en=req[+4] | 版本 | orig 调用 | sync 调用 | pair (x0=sp+0x30 的 desc) | 判定 |
|---:|---:|---|---|---|---|---|
| 19 | 1 | caveC 120 B | 1（x0=0x20030000） | 1（x0=sp+0x30） | count=1, ptr=sp+0x28, `03 00 13 00` | PASS |
| 19 | 0 | caveC 120 B | 1 | 1 | `03 00 12 00` | PASS |
| 18 | 1 | caveC 120 B | 1 | 0 | — | PASS |
| 18 | 0 | caveC 120 B | 1 | 0 | — | PASS |
| 19 | 1 | caveC0 40 B | 1 | 0 | — | PASS |
| 19 | 0 | caveC0 40 B | 1 | 0 | — | PASS |

（原 `ims_set_roi` 桩被调用时 x0 恒 = 请求指针 `0x20030000`；sync 调用时 sp=SP0−0x40 → desc 在 `0x2007fff0`，count=1，ptr=`0x2007ffe8`；pair 位于 `sp+0x28`。）

**caveCr（`req[+8]` 门）7 臂全 PASS**（同一夹具；把请求 `+8` 与 hw_mode 单元分开设，以区分两种门）：

| req[+8] | en=req[+4] | hw_cell | sync 调用 | pair | 判定 |
|---:|---:|---:|---|---|---|
| 19 | 1 | 19 | 1 | `03 00 13 00` | PASS |
| 19 | 0 | 19 | 1 | `03 00 12 00` | PASS |
| 18 | 1 | 19 | 0 | — | PASS（**不看全局**：hw_cell=19 也不写） |
| 19 | 1 | 18 | 1 | `03 00 13 00` | PASS（**只看 req[+8]**） |
| 18 | 1 | 18 | 0 | — | PASS |
| 19 | 1 | 0 | 1 | `03 00 13 00` | PASS |
| 18 | 0 | 18 | 0 | — | PASS |

（公共断言同 caveC：pc=0x11D3B1484、sp=SP0、x0–x3/x30 还原、req 24 B 未变、栈外 0 写、orig 调用恰好 1 次。caveCr 的 `0x11CA38E10 b.ne` 目标为 `0x11CA38E4C`。）

## 6. `orig_en` 取位（◆：`req[+4]`；门 `req[+8]==19`）

从唯一调用点（0x1D3B1418..0x1D3B147C）反推的 **20 B 请求**（`sp+0x5c` 的 24 B 缓冲，后 4 B 未写/未读）：

| req off | 宽度 | 值 / 来源 | 说明 |
|---:|---|---|---|
| +0x00 | u32 | `0`（模板 `0x1D3B1620` 第 1 字） | const |
| **+0x04** | u32 | **`1`**（模板第 2 字，`00000000 01000000`） | **唯一 0/1 布尔字段 → orig_en 候选** |
| +0x08 | u32 | `w21` = `0x1D3B0470([x19+0x14])` | mode code（可 0x19 等） |
| +0x0C | u32 | `0` | `stp w21,wzr,[x0,#8]` |
| +0x10 | u16 | `w20` | ROI start（0x16d→0x177） |
| +0x12 | u16 | `w19` = `ldrh [x0+0x40]>>1` | ROI end（0x238） |
| +0x14..0x17 | — | 24 B 缓冲尾，未写未读 | — |

- **平行线 23:22 终稿 `offline_v2_orig_en_hwmode_20261220.md` §1 从 S9 直读 select（◆）**：S9 `0x11CA9A8C4..8D0` = `cmp w4,#0; cset w4,ne; add w4,w4,#0x12; strh w4,[x1,#2]`，且 `ldr w4,[x0,#8]; cmp w4,#0x1a; ... b.eq 到 select` ⇒ **门是请求的 `[+8]==0x1a`（S9 的 hw_mode 26）**，v27 同构门 = **`req[+8]==19`**。本文件此前独立按结构推的 `[+4]` 与之吻合 ⇒ 由 ◇ 升 ◆。v27 的 `tg_ims_ctrl` 路径上 `+4` 恒 1（模板），故真机写 0x13；`orig_en=0` 需合成请求。
- 判定 `orig_en = (req[+4] != 0)`：模板 `d0 = [0x1D3B1620]` 静态 = `{u32 0, u32 1}`；"不处理"路径 0x1D3B15C8 用 `movi v0.2s,#0; str d0,[x0]` 把 **`[0]` 与 `[4]` 同时清 0** 后直接 `b 0x1D3B14A0` 返回（**不调 ims_set_roi**）⇒ `[4]` 有"有效/enable"语义、且**唯一调用路径上恒为 1** ⇒ S5M2X 实际写入 reg3 = **0x13**。此结论只基于 v27 结构（◇），不等于 S9 语义已证。
- **开关/替换（如平行线给出别的字段）**：只改 `0x11CA38E1C` 这 1 字（当前 `4b0540b9` = `ldr w11,[x10,#4]`）：
  - `ldr w11,[x10,#8]` = `4b0940b9`（改读 mode code `w21`）
  - `ldr w11,[x10,#0xc]` = `4b0d40b9`
  - 强制 en=1：`mov w11,#1` = `2b008052`（→ 恒 0x13）；强制 en=0：`mov w11,#0` = `0b008052`（→ 恒 0x12）
  - 若 en 是 bit 级（如 `(req[+8]>>k)&1`），需在 `csel` 前加 `ubfx/tst`（caveC 只剩 8 B 余量 → 需重排/重汇编，可再来找我）。
- 注：另一路 `offline_v2_orig_en_hwmode_20261220.md` 若最终给了明确字段，**以那路为准**；本文件只负责给可替换的骨架与候选。

## 7. 风险 / 未决（○）

1. **门的选择（caveC vs caveCr）**：`orig_en` 已由平行线 ◆（`req[+4] != 0`，S9 select 直读）。但 v2 伪码的「全局 `*[0x1D173130]==19`」在 S9 是**另一码事的越界守卫**；S9 select 的门是请求 `req[+8]==0x1a`。**建议用 caveCr（112 B，`req[+8]==19` 门）**；若坚持 v2 伪码则 caveC（120 B）。两者仅差门；不放心可先上 caveC0（40 B，无 reg3）隔离。
2. **栈上 desc 生命周期**：`pair`（sp+0x28）与 `desc`（sp+0x30）随 `ret` 失效。静态看 sync 助手 `0x1D172A20` 同步读 `ldr w6,[x0]`@0x1D172A3C、`ldr x2,[x0,#8]`@0x1D172A54、`strh w6,[x0]`@0x1D172AA4、`ret`@0x1D172AAC → 应在返回前消费；但**未**验证它是否把 `x2` 留到异步队列后再读。若它保留 desc 指针，需把 pair+desc 挪到专用 20 B scratch（cave 区还有 ≥0x90 B 零填充）。**这是 caveC 最大的未知**。
3. **caveA 先读 `*[0x1D173130]`**：原函数先检查 `*[0x1D173128]` 字节（0x1D172BE4 `ldrb w2,[x2]` @0x73D128），才在 0x1D172BF8 读 0x130。槽 0x130 静态指向 `0x10FA55A64`，故解引用安全；若担心极早期 NULL，可在 caveA 加 `cbz x10, resume`（+1 条 = 120 B，仍在 0x80 内；本轮未加，保持 v2 伪码原样）。
4. **caveA 的 x30 保存**：sp+0x40 存 x30、恢复；`bl` 改 x30 已由 Unicorn 证明不影响返回（用 b 回 0x1D172BD4，x30 已还原=DUT 的 caller LR）。
5. **`[x0+4]` 必须 ldrb**：已按原码 `ldrb w0,[x0,#4]`；若写成 ldr，高字节非 0 时选错助手（§5 第 7 臂显式验了 0x100→queue）。
6. **条件只有 old==19 && new!=19**：`new==19`（关闭开关后重入原厂 19）不会清 → v2 §3.2 的 force/off 标志位仍 ○。
7. **门=caveC 全局 `*[0x1D173130]==19`；caveCr 请求 `req[+8]==19`**（S9 1:1）。两者在 `tg_ims_ctrl` 的 SDM18 路径通常同值；若切换瞬间全局未更新，caveCr 更忠实（S9 select 在 handler 内按请求字段判）。`req[+8]==19` 也可能命中 SDM7→19（平行线 §2.1 提醒：SDM7 也映射到 19 但该 switch 不处理 SDM7）→ 实际仍只有 SDM18。
8. **异常/中断**：caveA/C 均不关中断、不改 DAIF；helper 调用延续原函数上下文。
9. 未跑整函数 / QEMU / 真机；写后 `icache` 同步、detour 写入顺序（先数据后 detour）按 v2 变更单照旧。
10. 未确认 helper 是否会被 `[x0+4]` 以外的符号（如 x16/x17 临时寄存器约定）约束——按常规 AAPCS64 调用（x0 参数），未发现特例。

## 8. 结论

- **caveA 116 B @ `0x1_1CA38D70`**（sha256 `16958e54…221231dd`）与 **caveCr 112 B @ `0x1_1CA38DF0`**（sha256 `1f42d9cc…ba5ab625`；或 v2 全局门 **caveC 120 B** `53c6e084…140a3d79`；或 **caveC0 40 B** `b95b48d5…1ddffdb7`）已可直接按 v2 变更单 #24/#25 写入；#26 `6818e317`、#27 `5c1eda97`、#28 `f42e8052` 均用原表原值（capstone 复核通过）。
- 写入顺序照 v2：先数据（21–25 之外先写 22/23）→ caveA/caveC → 4B detour（26→27→28）→ `icache` 同步 → 回读比对 sha。
- **推荐顺序**：先 `caveC0` 40 B 验证「bl→caveC→ret 回 0x1D3B1484」链路无副作用 → 换 `caveCr` 112 B（S9 1:1 门 `req[+8]==19`，orig_en=`req[+4]`）。在 v27 唯一调用点上 `req[+4]` 恒 1 ⇒ 实际写 0x13。若想严格照 v2 §3.2 伪码的全局门，用 `caveC` 120 B。三版同址，互斥。
- Unicorn 先验只证明「指令语义/栈/寄存器/helper 入参」正确，**不**证明 S9 的 reg3 语义与真机效果；这两项仍属 ○。
