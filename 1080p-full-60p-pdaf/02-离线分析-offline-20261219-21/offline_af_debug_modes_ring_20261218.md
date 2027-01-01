# round11 · offline：`rec_mode_ctrl` 的 af* 状态表 + `ctx+0x798` 的 18 槽 PD 调试环

> 2026-12-18 18:31–18:50｜子代理 `af-debug-modes-ring`｜**全程只读离线**：未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM；只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）与 `work/round11/*`、`analysis/{143,144,828–834}`；**只写本文件**；临时脚本只在 `/tmp/afmr/`（capstone 5.0.7 直读）。
> 地址口径：**file** = `work/compress_pr_app.bin` 偏移；**VA** = file + `0x11CA36000`；**PA** = VA + `0x3_00000000`。对象：`ctx=0x1_15C0C1E0`、`S=0x1_15C893D8`、`D=0x1_15C89050`、`R=[S+0xC0]`（16 槽 × `0x96B8` 的环槽）、`cam=0x1_172BC3E0`。
> `◆` 逐指令/表直读；`◇` 静态 + 多源旁证；`○` 未证/边界。
> **两处勘误（对 `offline_af_debug_hooks_20261218` §3.1）**：环是 **18 槽**不是 12 槽；**0xD8 是 u16 个数（=0x1B0 字节/槽）**，且槽记录从缓冲偏移 **0x77 u16（0xEE B）** 起、前面还有 0x77 u16 的头。见 §3。

---

## 0. 一页纸（先看这 23 条）

1. ◆ **22 名字表（`0x1_1EAD29C0`）不是 RecMode 表，是 EVM 的「live 使用状态（usage）」名表**：`rec_mode_ctrl` 的 `rec_mode_id` 就是 `psCurrentMode` 的状态号（0..21），`0x838FA0` 把请求记进 `eRequestQue[22]`；`eRecModeState`（`0x1_16E60254`）是另一个 0..8 的**切换事务状态机**。**af60…afpd2 = 一组「AF 用途的 live 读出状态」名**（不是 AF 算法参数、不是 AF 帧率设置项）。
2. ◆ **af\* → 传感器读出是表证**：live 小表（container 0 的 14 行；10–17 各 10 行）的 `key` 就是 usage 号，`key→eSM→T0[eSM]→SDM` 逐项可查（§1.2）：**af60→SDM4、af120→SDM5、af240→SDM6、afpd→SDM1、afpd2→SDM23**。`af480`（key 9）在 18 张容器里**一行都没有**（○ 上游猜 SDM9）。
3. ◆ 几何定生死：**af60/af120/af240 全是 h=3 水平合并（SDM4/5/6；2028 宽）→ 片内就把 PDAF 相位加没了，对 60p PDAF 没用**。afpd=SDM1（6084×4070 h1v1、12-bit、29.97，和 `sh` 同一读出）；**afpd2=SDM23（6084×1352 h1v3、59.94、h=1）＝143 一直说的那个 60p 全宽候选**。af60 不是“60fps AF 的 RecMode 变体”。
4. ◆ **afpd2 不是新读出，只是一条新入口**：`rec_mode_ctrl 1 11 1` 是让 EVM 的 usage 状态机把 `psCurrentMode` 切到 `afpd2`（若被接受，live 表那一行 → SDM23）。它**不改**录制路径的 `RecMode→eSM→T0→SDM` 链（那是另一套表），能否在录制中保持/是否与录制驱动兼容：**○**。要试只在模拟器；真机禁跑。
5. ◆ **af\* 被当成一个特殊组用**：`0x837A10`＝「`psCurrentMode∈6..11`」、`0x837A40`＝「∈{10,11}」、`0x837A70`＝「==6」、`0x837AA0`＝「∈{7,8,9}」。caller 有 `0x3C905C`、`0x3C9274`（把 0x78/0xF0/0x1E0=120/240/480 与 {7,8,9} 对上→清 `cam+0xD64`）、`0x9368B4`、`0x94658C`、`0x946B30` 等 → 是 AF/EVM 逻辑真的在用的状态，不只是名字。**但不等于「AF 算法跑 60/120/240/480 Hz」**（没证据）。
6. ◆ **`rec_mode_ctrl` 链**（file `0x4FE220`）：`argc>=4`；`d=1` → `0x838FA0(rec_mode_id, in_or_out==1, w2=argc==8, format, movrate|ex<<15, speed)`；`d=0` → `0x839270` 打印（**可直接读 `eRecModeState`/`psCurrentMode`/`eRequestQue[22]`，现成的只读观测量**）；`d=2/3` → `0x838F30(1/0)` 写 `[0x1_16E60249]`。
7. ◆ `in_or_out` 不是“进/出方向”，就是**请求 true/false**：`in_or_out==1` → `0x837680(id)`：`eRequestQue[id]` 0→1、1→2（id∈3..12 或 19/20 时停在 1），其余保持；`in_or_out≠1` → `eRequestQue[id]=0`。打印的 `is Accepted` 里的 `true/false` 就是它。
8. ◆ `0x838FA0` 另调 `0x83C450` 填 7 个「rec 请求参数」全局（flag/format/movrate/speed/…）：**只有 8 参路径（argc==8）才填，4 参路径全部清零**；`ex` 非 −1/0 时置 `movrate` bit15。**只传 4 参时 format/movrate/speed 是 0**。
9. ◆ 消费端 `0x836F70`：`state=[0x1_16E60254]` 的 0..8 状态机；其中 `0x836E70` 是「选下一个 usage」：按**优先表 `0x209CA70`**（`20,19,3,4,5,10,11,6,7,8,9,13,14,15,12,21,2,18,17,16,1,0`＝suspend>movieShot>sh…>**afpd>afpd2>af60>af120>af240>af480**>zm…>live）扫 `eRequestQue[id]!=0`，再用每 usage 的描述符（`0x839890` → 表 `0x209CCE0` → 22 个运行期 desc，`+0x10` 是兼容性回调）判 `current` 可切换 → 返回 id。0x838FA0 的**唯一** BL caller 是 `rec_mode_ctrl`；`0x837680` 另有 4 个正常 caller。
10. ◆ **`ctx+0x798` 环（修正后）**：**18 槽 × 0xD8 u16（0x1B0 B/槽）**，缓冲 **0x2000 B**，起头 **0x77 u16（0xEE B）的头**，记录从 `buf+0xEE+s*0x1B0` 起。`buf = [ctx+0x790] = [cam+0x2F70] = 0x1_15D1E1A8`（**静态**，不是堆）；`count=[ctx+0x798]`（u16，`slot=count%18`，只增；`0x38E38E39>>34` 是 ÷18）。**0x1_15D1E1A8（PA `0x4_15D1E1A8`）就是可直接 dd 的起始地址。**
11. ◆ **它是每拍（per Y1/eval）的「PD 输入快照」**，由 `0x37E340` 在 eval 尾（唯一 caller `0x389AEC`）**无开关**写（只有 `[ctx+0xC0]==0` / `*R==0` 两个空指针 guard）：读 `R` 的 **block0/block1 s16 整格**（各最多 91 格）＋块 `u32` 状态的 2-bit 掩码，另加 anchor、zone 几何、pass/zone、idx、`recval0`、seq。
12. ◆ **record 逐字段**（§3.3）：`+0x00` anchor=u16(ctx+0x38)；`+0x02..` **block0 s16**（≤91 格，zone row-major）；`+0xB8..` **block1 s16**（同格）；`+0x16E` recval0 对（block1[0]|block0[0]<<8）；`+0x170` zone|pass<<8；`+0x172` 中心 word(rowc|colc<<8)；`+0x174` 尺寸(h'|w'<<8)；`+0x176/178` 重复；`+0x17A` idx；`+0x17C` 11×u16 block0 u32 低2位打包；`+0x194` 11×u16 block1 u32 低2位打包；`+0x1AC`=0；`+0x1AE` **seq=count&0x3FF**（自增前）。
13. ◆ **头**（`0x37E120` 写，caller `0x389C10`/`0x36CF10`）：`+0` min(count,18)、`+2` idx、`+4` S+4 低16、`+6` 上限 42081、`+8` 下限 9822、`+0x34`=91、`+0x36`=7、`+0x38..` 91×u16 = **候选 record `+4`(base s32) 的低16**（`R+8+16*(0x30B*pass+idx)+4`）。**头不是每拍必写**（`0x389C10` 只在 `S+B8==6` 且 `w20==0` 的分支调），别把它当 per-eval 数据；以 record 为准。
14. ◇ **能不能当「每拍 s16/候选」观测？能，而且比 pdmulti 50ms 细**：18 拍 ≈ 60fps 下 ~0.3 s；`seq` 可判重/对齐，`count` 可判丢拍。拿到的是**当拍被评分那个 zone（≤13×7=91 格）的 block0/block1 s16 全量**（不是只 1 个选中格），还有它的几何/中心/pass 与 u32 状态 2-bit 码。
15. ◆ **它没有 score/候选排序/选中结果**（不含候选 record 的 `+0xC` score、不含 out record）；「评分/选中/丢在哪一步」仍要靠 pdmulti 的 score/accept/pick 计数。但**s16 这一层现在可以逐拍看**，且 **block0 与 block1 都在同一条记录里**（H1/H2、R/P 可同拍对比）。
16. ◇ 用它的最佳姿势：①`dw 0x4_15C0C978` 得 count（秒级轮询未丢拍即可判 eval 率）；②取 `s=(count-1)%18` → `dd 0x4_15D1E1A8+0xEE+s*0x1B0` 读 0x1B0 B；③`s16=rec+0x02+2k` / `rec+0xB8+2k`，`idx=(row0+j)*41+(col0+i)`（`w'=min(w,13), h'=min(h,7)`，`k=j*w'+i`）；④同拍 `0x1_15C88990` 是 block0 的 **779 格整表 s16**（每拍覆写，可同拍抓全表）；⑤配 pdmulti 的 S+70/S+74/S+78。
17. ◇ **「s16 为什么大」怎么用它**：同拍能看到 (a) 整区 s16 是否一片大（vs 只有一格）；(b) block0 与 block1 谁大；(c) 大格是否正好是 `S+14` 的 idx 附近；(d) u32 状态掩码（2-bit）是否 valid/已被打标（区分“s16 大”还是“s16 好但被 u32 门丢”）；(e) anchor（`ctx+0x38`）与 zone 中心是否对得上（`T==anchor` 问题）。**它给的是上游 s16 的逐拍真值**，不是“哪一步丢”的最终判据。
18. ○ 边界：①18 槽是很短的窗（60fps→~0.3s；30fps→~0.6s），轮询慢于窗会丢；②只存当拍 zone（13×7），不是 779 全表（全表看快照）；③`count` 被 `0x36D150`（`[ctx+0x798]=0,[ctx+0x790]=[cam+0x2F70]`）与 `0x376DC0`（同）**重置**；④3 处早退不写环（`ctx+0xC0==0` / `*R==0`）；⑤环里没有 score / pick / out；⑥两块的 T1/T2 只拷 11 u16（88 格），第 12 组（k=88..90）没拷。
19. ◆ `sync_cam_lens_test`（file `0x4FE090`）**与 AF 环无关**：`argv1=0` → `0x945660(N)` 置/清 **MF debug bit `[0x1_172C3F60]`（cam+0x7B80）**；`argv1=1` → EVM 镜头命令 STOP/FAR/NEAR（`0x9456E0`）；`argv1=2` → LensCommand（`0x945740`）。**没有 AF 闭环/没有 s16 观测量**；唯一潜在用途是当「已知方向镜头驱动」来试 s16 响应（`1 1` FAR / `1 2` NEAR）——但那是发镜头命令，不是读量。真机禁跑。
20. ○ **af\* 能不能帮 60p AF**：af60/120/240 都是 h=3 → 不能。`afpd2` 值得在**模拟器**里试一把：`rec_mode_ctrl 0 0 0` 先看当前 `psCurrentMode`；`rec_mode_ctrl 1 11 1` → 看 `eRecModeState`/`psCurrentMode` 是否变 `afpd2`、`eRequestQue[11]` 是否 2、`cam+0x17E4`(eSM) 是否变 14、SDM 是否变 23（→ h=1 60p）。**是否被接受 / 是否只在 live 生效 / 录制中能否保持：全 ○**。afpd（SDM1）是 30p h=1，对 60p 无直接帮助。
21. ○ `rec_mode_ctrl 0 …` 的打印是现成的 usage 读取面（`psCurrentMode=%s`、`eRequestQue[]`），平常也可不跑命令直接读：`eRecModeState=u32[0x4_16E60254]`；`psCurrentMode=u64[0x4_16E60260]` → `u32[ptr+8]` = usage 号 → 查 22 名字表；`eRequestQue=22×u32 @0x4_0FA5DF80`。
22. 红线不变：`rec_mode_ctrl` 会切 EVM usage 状态（RAM，非 EEPROM），`sync_cam_lens_test` 会置 MF bit/发镜头命令——**都只在模拟器试，真机不跑**。本报告只读、只写此文件。

---

## 1. `af60 af120 af240 af480 afpd afpd2` 到底是什么

### 1.1 名字表 = 「live 使用状态（usage）」，不是 RecMode

- 22 个指针：`0x209C9C0`（VA `0x1_1EAD29C0`），字符串块 `0x209CAC8` 起：
  `0 live, 1 live2, 2 hdmiLive, 3 sh, 4 sh2, 5 sh3, 6 af60, 7 af120, 8 af240, 9 af480, 10 afpd, 11 afpd2, 12 movie, 13 zmCenter, 14 zmCenter2, 15 zmPinp, 16 lowLive, 17 highLive, 18 movieLive, 19 movieShot, 20 suspend, 21 3d`。
- **谁用**：`psCurrentMode`（`u64[0x1_16E60260]` → 结构，`+8` = usage 号）→ `0x839270` 打印 `psCurrentMode = %s`；`0x838FA0` 用 `rec_mode_id` 当索引打 `Request [%s]=%s is Accepted.`；`eRequestQue` 22×u32。**它不是 RecMode（`RecMode→eSM→T0→SDM` 那是另一套表，见 144）。**
- 它是「live 使用状态」：22 个值里 `live/live2/hdmiLive/sh…/movie/zmCenter…/suspend/3d` 是相机使用场景，**af\* 是其中 6 个 AF 专用场景**。

### 1.2 af\* → live 表 → eSM → T0 → SDM（◆ 表直读，本镜像）

live 小表 = container **0**（14 行）与 **10–17**（各 10 行）；行格式 `{u32 key, u32 f4, u32 eSM, u32 fps, u64}`，`key`＝usage 号。下表取 container 0（NTSC；10–17 只换 fps 档，SDM 不变）：

| idx | 名 | list0 行 | eSM | T0[eSM] = **SDM** | 读出几何（144） | fps | h×v | 有 PDAF? | 对 60p AF 有用? |
|---:|---|---:|---:|---:|---|---:|---|---|---|
| 6 | **af60** | [6] | 6 | **SDM4** | 2028×1352（6K 3:2 强合并） | 59.94 | 3×3 | ❌（h=3 加没） | ❌ |
| 7 | **af120** | [7] | 7 | **SDM5** | 2028×1352 | 119.88 | 3×3 | ❌ | ❌ |
| 8 | **af240** | [8] | 8 | **SDM6** | 2028×676 | 239.77 | 3×6 | ❌ | ❌ |
| 9 | **af480** | —（18 张表无 key 9） | — | **○**（上游猜 SDM9：2028×336 @479.52） | ○ | ○ | 3×12 | ○ | ○ |
| 10 | **afpd** | [4] | 10 | **SDM1** | 6084×4070 1:1 12-bit（= `sh` 的读出） | 29.97 | 1×1 | ✅ | 仅 30p |
| 11 | **afpd2** | [5] | 14 | **SDM23** | 6084×1352（全宽 1×3 合并） | 59.94 | 1×3 | ✅（h=1） | **★ 唯一 60p h=1** |

> 佐证：`{6,7,8,10,11}` 的 fps（60/120/240/30/60）都与名字后缀吻合；`afpd2`/`afpd` 的 SDM 也正好是 h=1 的两个（SDM23 / SDM1）。**af480 是唯一没进任何 live 表的 af\***（○）。
> `key == usage 号` 是表直读（container 0 的 14 个 key 全在 0..20）；有没有代码显式拿 usage 号去查 live 表：**◊**（`0x83BCC0(key, container)` 是通用「key 是否在容器」查表，`0x9367BC` 用它查 container 14；未见直接用 usage 号查 list0 的指令 → 映射按「key 域一致 + fps 自洽」判 ◊强/◆表）。

### 1.3 af\* 是「AF 专用 live 状态」的代码证据（◆ 谓词）

`0x837A10`=「`psCurrentMode∈6..11`」；`0x837A40`=「∈{10,11}」（afpd/afpd2）；`0x837A70`=「==6」（af60）；`0x837AA0`=「∈{7,8,9}」（af120/240/480）；`0x837B10`/`0x837B20`/`0x837B30` 同族（无 psCurrent 的纯参数版）。caller 散布 AF/EVM 控制：`0x3C905C`、`0x3C9274`、`0x840E20`、`0x9368B4`、`0x937BE4`、`0x94658C`、`0x946854`、`0x946B30`…。

- 例 `0x3C91E0`（caller `0x3C6678`）：`if is_af120/240/480 usage`（`0x837AA0`）：把描述符读出的值按 120/240/480/60（0x78/0xF0/0x1E0/0x3C）匹配 → 命中时 **`cam+0xD64=0`**（`0x3C92B0`）。⇒ af120/240/480 这类 usage 真的参与「按读出帧率切换 AF 驱动/状态」。
- 但 **没有任何证据表明「AF 算法会因此跑 60/120/240/480 Hz」**；它们只改 **sensor live 读出档**。别把它叫「AF 帧率设置」。

---

## 2. `rec_mode_ctrl`（file `0x4FE220`）→ `0x838FA0` 这条链

### 2.1 命令分发（`0x4FE220`，同前报；只列本轮补的）

`rec_mode_ctrl <debug_mode_id> <rec_mode_id> <in_or_out> [format movrate speed ex]`；`argc>=4`；4 参路径把 `format/movrate/speed/ex` 全置 0；`argc==8` 才解析第 4–7 参（`ex` 不在 {−1,0} 时把 `movrate` 的 **bit15** 置 1）。

| `debug_mode_id` | 动作 |
|---:|---|
| 0 | `0x839270` 打印 `eRecModeState=%d`、`psCurrentMode=%s`、`eRequestQue[]=` → `0x93AED0` |
| 1 | `0x838FA0(w0=rec_mode_id, w1=(in_or_out==1), w2=(argc==8), w3=format, w4=movrate|ex<<15, w5=speed)` |
| 2 / 3 | `0x838F30(1/0)` → `[0x1_16E60249]=1/0` |

### 2.2 `0x838FA0` 做什么（◆ 逐指令）

```
w19 = w0(rec_mode_id); w22 = w1&0xff(in_or_out==1); w21 = w4(movrate)
0x83C450(w0=w2&0xff(=argc==8), w1=format, w2=movrate, w3=(speed!=0), w4=0,w5=0,w6=0)
   └─ w0==0: 清 7 个参数全局；w0!=0: 写 flag 0x1_16E6028B=1 + format@…2B4/movrate@…2B8/speed@…2B0/3 字节@…28C/98/9C
if w22==0:  eRequestQue[w19]=0            ; 打 "Request [name]=false is Accepted."
else:       0x837680(w19);                 ; 打 "Request [name]=true  is Accepted."
```
`0x837680(id)`：`q = eRequestQue[id]`；`q==0 → 1`；`q==1 → 若 id∈{3..12}∪{19,20} 停在 1，否则置 2`；其它不变。
⇒ **`in_or_out=1` = 置请求（每次调用推进 0→1→2）；≠1 = 清请求**；打印里的 `true/false` 就是它。不是「进/出方向」。

### 2.3 谁消费：`eRecModeState` 状态机 + 22 优先表

- `eRecModeState = u32[0x1_16E60254]`（`0x839270` 打印；`0x836F70` 以它做 0..8 的 switch）。**它是“切换事务”状态，不是 usage 号**。
- `0x836E70`（caller `0x83843C/0x838648/0x838988/0x8389FC`）：`current = [[psCurrentMode]+8]`；按 **优先表 `0x209CA70`** 扫 22 个 id（`20,19,3,4,5,10,11,6,7,8,9,13,14,15,12,21,2,18,17,16,1,0`）：`eRequestQue[id]!=0` 且 (`current==id` 或 `desc(id).cb(current)!=0`) → 返回该 id。`desc(id)=[[0x209CCE0]+8*id]`（22 个运行期描述符，`+0x10`=兼容回调；内存 0x10FA5E0xx，**不在镜像内**）。
- `0x838FA0` 的 **唯一 BL caller** 是 `rec_mode_ctrl`（`0x4FE42C`）；`0x837680` 另有 4 个正常 caller（`0x837968/0x8379AC/0x83849C/0x8386C0`；第 5 个 `0x839038` 在 `0x838FA0` 内）→ 这条请求机制本身是相机正常切换 usage 用的，`rec_mode_ctrl` 只是把它**手动打进去**。
- 所以 `rec_mode_ctrl 1 11 1` 做的事 = 向「usage 切换」请求 `afpd2`；不是改 AF 算法，也不是写 RecMode 表。

### 2.4 要验证什么（○，仅模拟器）

1. `rec_mode_ctrl 0 0 0` 读现状（`psCurrentMode` 名字、`eRecModeState`、`eRequestQue[]`）。
2. `rec_mode_ctrl 1 11 1`（afpd2）→ 立刻再 `rec_mode_ctrl 0 0 0`；并读 `eRequestQue[11]`（`u32[0x4_0FA5DF80+44]`）、`eRecModeState`、`psCurrentMode` 指向的 `+8`（应为 11）、`cam+0x17E4`（eSM，应为 14）→ *若* 成立，SDM = T0[14] = 23（h=1 60p）。
3. 对比 `1 10 1`（afpd→SDM1 30p）、`1 6 1`（af60→SDM4 h3v3）、`1 9 1`（af480→无表行，○）。
4. 风险：进入 afpd2 后录制链/显示链是否能正常跑（EVM 状态机切换可能被拒或需先出录制）；全部 ○，模拟器里只读回读，不改真机。

---

## 3. `ctx+0x798` 的 AF-PD 调试环（**18 槽，不是 12 槽**）

### 3.1 修正 + 地址（◆）

| 量 | VA | PA | 说明 |
|---|---:|---:|---|
| `ctx` | `0x1_15C0C1E0` | `0x4_15C0C1E0` | AF 上下文 |
| `ctx+0x790` → 环指针 | `0x1_15C0C970` | `0x4_15C0C970` | u64，**= `0x1_15D1E1A8`** |
| `ctx+0x798` → 计数 | `0x1_15C0C978` | `0x4_15C0C978` | u16，**只增**；`slot=count%18` |
| 环缓冲（静态） | `0x1_15D1E1A8` | `0x4_15D1E1A8` | **0x2000 B**；`cam+0x2F70` 也指它（`cam+0x2F70` PA `0x4_172BF350`） |
| `ctx+0xC0` → C/R | `0x1_15C0C2A0` | `0x4_15C0C2A0` | `0x37E340` 用 `[ctx+0xC0]` 当 R（读 block0/1 与快照）；round11 的 `R=[S+0xC0]`；应同指环槽（○ 未直接比过） |
| `ctx+0x38` anchor | `0x1_15C0C218` | `0x4_15C0C218` | 录进 rec[0] |
| block0 s16 / block1 s16 | `R+0x6290` / `R+0x7AFC` | — | 和 round11 的 block0/block1 s16 一致 |
| block0 u32 / block1 u32 | `R+0x68A8` / `R+0x8114` | — | 状态字（低 2 位进 rec） |
| 快照（779 s16 整表） | `0x1_15C88990` | `0x4_15C88990` | 每 eval 由同一函数写：头 `0x1329`，`+2`=block0[7]、`+3`=block0[8]、`+0x61A`=block0[0]，`+4..`=779×s16 |

- 缓冲布局：`[0x00..0xED]` 头（0x77 u16）｜**18 × 0x1B0 B**：`rec(s) = 0x1_15D1E1A8 + 0xEE + 0x1B0*s`（`s=0..17`）｜尾部 0x1F4E..0x1FFF 未用。`18*0x1B0+0xEE=0x1F4E ≤ 0x2000`，正好。
- 地址来源：`0x4A0150` 初始化 `cam+0x2F70 = 0x1_15D1D434+0xD74 = 0x1_15D1E1A8`；`0x36D150`/`0x376DC0` 把 `ctx+0x790` 设成 `[cam+0x2F70]`、`ctx+0x798=0`；`0x4A6A0C` `memcpy(…, [cam+0x2F70], 0x2000)` 再次证明 0x2000 大小。
- 写者：`0x37E340`（**唯一 caller `0x389AEC`**，eval 尾；每次调用 `count++`）；头由 `0x37E120`（callers `0x389C10`[仅 `S+B8==6` 支]、`0x36CF10`）写。
- **早退**：`[ctx+0xC0]==0` 或 `*[ctx+0xC0]==0` → 不写、不 ++（`0x37E35C/0x37E364` → 断言桩）。

### 3.2 头（0x77 u16＝238 B；`0x37E120` 写，`uf` 索引；`+N`=字节）

| off | 内容 |
|---:|---|
| `+0x00` | `min(count,18)`（已填槽数） |
| `+0x02` | `S+0x14` = 上一次主结果 idx（0..778） |
| `+0x04` | `S+4` 低16（未钳目标） |
| `+0x06` | `S+0xAC`=42081（镜程上限） |
| `+0x08` | `S+0xA8`=9822（镜程下限） |
| `+0x34` | 91（0x5B） |
| `+0x36` | 7 |
| `+0x38..+0xED` | **91×u16：候选 record `+4`（base s32）的低16**。`k` ↔ `idx=(row0+j)*41+(col0+i)`（`j<min(h,7), i<min(w,13)`）；源 `R+8+16*(0x30B*pass+idx)+4`（pass=`S+0x80`）。 |

> `0x37E120` 的 zone 几何：`D + (S[0x7c]+0x10)*4` 的 `+5/+6/+7/+8` → col0,row0,w,h（即 round11 的 `D+0x45..48+4z`）；与 `0x37E340` 同。

### 3.3 记录（每槽 0xD8 u16＝0x1B0 B＝432 B；`off`=相对 `rec(s)` 的字节）

| off | 宽 | 内容 | 来源/写法（`0x37E340`） |
|---:|---|---|---|
| `+0x000` | u16 | **anchor** = `u16(ctx+0x38)` | `0x37E3BC` |
| `+0x002` | ≤91×s16 | **block0 s16**（zone 格，row-major） | 循环1：`idx=(row0+j)*41+(col0+i)`，`ldrh [R+0x6290+2*idx]` → 顺序写；共 `w'*h'` 个（`w'=min(w,13)`, `h'=min(h,7)`，≤91） |
| `+0x0B8` | ≤91×s16 | **block1 s16**（同格） | 循环2：`ldrh [R+0x7AFC+2*idx]` |
| `+0x16E` | u16 | **recval0 对** = `block1[0] | block0[0]<<8`（各 u32 低8位） | `0x37E6E4–0x37E6EC` |
| `+0x170` | u16 | **zone | pass<<8**（`ctx+0x7C | ctx+0x80<<8`） | — |
| `+0x172` | u16 | **中心 word** = `rowc | colc<<8`（`row0+h'/2`, `col0+w'/2`；**低字节 row、高字节 col**） | `v1` |
| `+0x174` | u16 | **尺寸** = `h' | w'<<8`（**低字节 h、高字节 w**） | `v2` |
| `+0x176` | u16 | 中心 word（重复 `v1`） | — |
| `+0x178` | u16 | 尺寸（重复 `v2`） | — |
| `+0x17A` | u16 | `ctx+0x14` = **idx**（同 S+0x14） | — |
| `+0x17C` | 11×u16 | **block0 u32 低2位打包**（每格 2 bit）：`val=(u32[R+0x68A8+4*idx])&3`；cell k → u16 `k>>3`，bit 位置 `2*(7-(k&7))`；只拷 11 u16（k=0..87） | T1（栈 0xB0）→`0x37E7C8` |
| `+0x192` | u16 | 未写（gap） | — |
| `+0x194` | 11×u16 | **block1 u32 低2位打包**（同法，`R+0x8114`），k=0..87 | T2（栈 0xC8）→`0x37E800` |
| `+0x1AA` | u16 | 未写（gap） | — |
| `+0x1AC` | u16 | 0 | `0x37E82C` |
| `+0x1AE` | u16 | **seq = count & 0x3FF**（自增前） | `0x37E83C–0x37E848` |

- **文件尾**：`[ctx+0x798] += 1`（`0x37E84C`）。⇒ 要查第 `c` 次 eval：`s=(c-1)%18`，`seq` 应 = `c & 0x3FF`。
- 顺序：写满 record → 快照（头 `0x1329` + 779 s16）→ 回写其他标志。**同一次调用里 record 与快照同拍**。
- `T1/T2` 的 `&3` 源＝round11 的 block u32 状态（stage-B u32，0/1/2/3）；不是 s16、不是 score。

### 3.4 读法（只读；服务台 2380 语句）

```
dq 0x4_15C0C970          # 环指针；应 == 0x1_15D1E1A8（否则用它）
dw 0x4_15C0C978          # count
# count==0 → 还没写过；否则最新 s=(count-1)%18：
dd 0x4_15D1E1A8+0xEE+0x1B0*s   → 读 0x1B0 B（或一把 dd 0x4_15D1E1A8 0x4_15D200F8）
# 全 0x2000 也可以：dd 0x4_15D1E1A8 0x4_15D201A8（按 4B 读约 2048 个）
```
- 判读顺序：`+0x1AE`(seq)、`+0x170`(zone|pass)、`+0x172/174`(中心/尺寸)、`+0x17A`(idx)、`+0x000`(anchor)、`+0x002..`(block0 s16)、`+0xB8..`(block1 s16)、`+0x17C..`(u32 掩码)、`+0x16E`(recval0)。
- 想同拍全表：`dd 0x4_15C88990` 读 `0x61A` B（`+4..+0x61D`=779×s16 block0）。
- **读的时候 AF 必须在跑**（环只在 Y1/eval 尾写；空闲时 count 不动）。
- 建议先做一次「`dw count` 两次（隔 1 s）→ 差 = eval 率」；diff 应 ≈ 帧率（60p≈60/s）。

### 3.5 它是不是「每帧的 PD debug 记录」？能拿它回答什么

- **是**：`af_pd_debug.c` 的 per-eval 记录器（`0x37E340` + 头 `0x37E120`），不是“统计表”，也不是“候选 score 表”。
- **有**：zone 内**逐格 s16（block0+block1）**、anchor、idx、center/size、pass/zone、recval0、block u32 状态掩码、seq。
- **没有**：候选 score（record+0xC/u16）、out record 的 code/target/S+70/S+74/S+78、pick/accept 计数。
- ⇒ **s16 的逐拍真值**有了：可以看「某拍 s16 整区大 / 只有某格大 / block0 大还是 block1 大 / 大格与 idx、anchor 的关系 / u32 状态是否 valid」；「哪一步丢」仍要配 pdmulti 的 score/accept/pick（那些是别的结构，不在环里）。
- 局限：18 拍窗（60fps≈0.3 s，30fps≈0.6 s）；只存当拍 zone（≤13×7），不是 779 全表；count 会被 `0x36D150`/`0x376DC0` 清零；`ctx+0xC0==0` 时整拍不写。

---

## 4. `sync_cam_lens_test`（file `0x4FE090`，idx 42）——只作收尾

- `0x977A70(0..3,arg)` 四个私有分派（仅本函数调）：
  - `argv1=0` → `0x945660(N)`：**置/清 MF debug bit `[0x1_172C3F60]`**（cam+0x7B80）；仅打印 `--MF_CONTROL CHANGE_DBG_MODE--` / `--...NORMAL_MODE--`。
  - `argv1=1` → `0x9456E0(0/1/2)`：EVM `STOP/FAR/NEAR`（镜头驱动命令）。
  - `argv1=2` → `0x945740(arg)`：LensCommand。
  - `argv1=3` → `0x945790`。
- **AF 用途**：无 AF 闭环、无 s16/PD 读量；唯一可想的用处是当 **「已知方向的镜头驱动」**（`1 1` FAR / `1 2` NEAR）去观察 s16 响应/方向（发镜头命令，不是读量）——优先级低。MF bit 的读侧前报已扫 0（○）。
- 真机禁跑（会置 MF flag、发镜头命令）。

---

## 5. 结论 / 可用性分级

| 线索 | 等级 | 能不能用 · 怎么用 |
|---|---|---|
| af\* = live usage 名（6..11），live 表 `key→eSM→T0→SDM` | ◆ 表直读 | 已钉死：af60/120/240→SDM4/5/6（h=3，**无 PDAF，不能用**）；afpd→SDM1（h1，30p）；**afpd2→SDM23（h1，60p＝旧候选）** |
| `rec_mode_ctrl 1 <6..11> 1` = 请求切 usage | ◆ 链；○ 效果 | 仅模拟器试：`1 11 1` 看 `psCurrentMode`/`eSM` 是否变 `afpd2`/14→SDM23。**不是 RecMode 变体、不改录制表**。 |
| `rec_mode_ctrl 0 …` / `psCurrentMode` 直读 | ◆ | 现成的 usage 观测量：`u32[0x4_16E60254]`、`u64[0x4_16E60260]`→`+8`、`eRequestQue 22×u32@0x4_0FA5DF80`。 |
| **`ctx+0x798` 环（18×0x1B0）** | ◆ 结构/写者；○ live | **新 s16 逐拍观测面**：`dd 0x4_15D1E1A8 …`；每拍 zone≤91 格 block0+block1 s16、anchor、idx、掩码、seq；≈0.3 s 历史。**可用（只读）**。 |
| 快照 `0x1_15C88990` | ◆ | 同拍 block0 的 779 格整表 s16（每拍覆写）；配环用。 |
| `sync_cam_lens_test` | ◆ 语义；○ 效果 | MF debug bit / EVM FAR-NEAR / LensCommand；**非 AF 观测量**，低优先；真机禁。 |
| af480 的 SDM | ○ | 无表行；不要用（上游猜 SDM9）。 |
| 上一报「12 槽 × 0xD8」 | ✗→已改 | **18 槽 × 0xD8 u16（0x1B0 B）**，带 0xEE B 头。 |

**下一枪（只读 / 模拟器）**：① 2380 只读 `dw 0x4_15C0C978` + `dd 0x4_15D1E1A8`，确认 count 随 eval 增、record 的 seq/idx/s16 与 pdmulti 同拍对得上；② 读 `dq 0x4_15C0C970` 与 `dq 0x4_172BF350`（cam+0x2F70）是否同为 `0x1_15D1E1A8`；③ 模拟器 `rec_mode_ctrl 0 0 0` → `1 11 1` → 再 0，看 `psCurrentMode`/eSM/SDM 是否真变 23（这是把 afpd2 当 60p h=1 入口的唯一判据）。

---

## 附：本轮新增/修正地址速查

| 量 | file | VA | PA |
|---|---:|---:|---:|
| `rec_mode_ctrl` | `0x4FE220` | `0x1_1CF34220` | `0x4_1CF34220` |
| `sync_cam_lens_test` | `0x4FE090` | `0x1_1CF34090` | `0x4_1CF34090` |
| `0x838FA0`（usage 请求） | `0x838FA0` | `0x1_1D26BFA0` | `0x4_1D26BFA0` |
| `0x837680`（eRequestQue 推进） | `0x837680` | `0x1_1D26D680` | `0x4_1D26D680` |
| `0x83C450`（请求参数） | `0x83C450` | `0x1_1D272450` | `0x4_1D272450` |
| `0x836F70`（eRecModeState 状态机） | `0x836F70` | `0x1_1D26CF70` | `0x4_1D26CF70` |
| 22 usage 名表 / 优先表 / desc 指针表 | `0x209C9C0` / `0x209CA70` / `0x209CCE0` | `0x1_1EAD29C0` / `0x1_1EAD2A70` / `0x1_1EAD2CE0` | `0x4_1EAD29C0` / `0x4_1EAD2A70` / `0x4_1EAD2CE0` |
| `eRecModeState` / `psCurrentMode` / `eRequestQue` | — | `0x1_16E60254` / `0x1_16E60260` / `0x1_0FA5DF80` | `0x4_16E60254` / `0x4_16E60260` / `0x4_0FA5DF80` |
| `0x37E340`（环记录写入）/ `0x37E120`（头） | `0x37E340` / `0x37E120` | `0x1_1CDB4340` / `0x1_1CDB4120` | `0x4_1CDB4340` / `0x4_1CDB4120` |
| 环缓冲基 / `ctx+0x790` / `ctx+0x798` | — | `0x1_15D1E1A8` / `0x1_15C0C970` / `0x1_15C0C978` | `0x4_15D1E1A8` / `0x4_15C0C970` / `0x4_15C0C978` |
| `cam+0x2F70`（→环） | — | `0x1_172BF350` | `0x4_172BF350` |
| 快照 779 s16 | — | `0x1_15C88990` | `0x4_15C88990` |
| 环记录第 k 槽（k=0..17） | — | `0x1_15D1E1A8+0xEE+0x1B0*k` | `0x4_15D1E1A8+0xEE+0x1B0*k` |

> 复现：`.venv-mac/bin/python` + capstone 5.0.7 直读 `work/compress_pr_app.bin`；脚本 `/tmp/afmr/{dz2.py,xref2.py}`（临时、不入库）。引用以 **file** 地址为准（VA=file+`0x11CA36000`）。本轮未改其它文件、未连相机、未跑 QEMU。
