# round11 · 第 0 步 0 变量基线（真机只读）— 2026-12-15 10:47–10:50

- 相机：`04DA:2370` 服务模式；af_read v1.5 只读 0x48（--plan/--apply/--e3--ring--ctx--trig）+ 手读 30 项。
- 产物：step0_plan.json、step0_default.json、step0_ctx.json、step0_extra.json（step0_extra.log）。
- 会话结束：相机回到 `04DA:2380`（会话 <4 min）。

## 关键读数（当前状态 = **stock、干净、idle**）

| 项 | 值 | 判读 |
|---|---|---|
| T0[42]/T0[46] | 18 / **7** | **stock（非 361+T0）** → 需按 819 G7 重建 |
| SDM10 f0c/o13/f28/o23 | 0/0/0/0；+0x8C=0、+0x8E=0、+0x90=13 | stock SDM10（361 area = 4/1/4/1 未装） |
| probe magic | 无（v92/v93/v94 cave/洞全 0） | 干净冷启 |
| ctx+0x6F0 / 0x706 / CD8 / DE4.bit0 | **1** / 0 / 0 / 0 | idle：6F0=1（非 2）；706=0 |
| ctx+0x6FB | **0x00**（u64@0x6F8=0x00081002 → 6F8=02,6F9=10,6FA=08,6FB=00） | **bit1=0（有利 pathA）** |
| F8E8 / class F8E4 | **1** / 2 | F8E8=1（但 aa0=5 非 6/8；cam+0x16A2=0） |
| D4 (0x15C893D4) | 0 | 首调有利 |
| status+0x98/9C/6D/B4/B5/B8/C0 | 0/0/0/0/0/0/0 | 无环命中（C0=0） |
| cam+0xAA0 | 5（+0xAA3=0xff） | 影片待机 |
| cam+0x17E4（C.eSM） | 0 | idle 未运行 |
| P1 (lens+0x528) / P2 (cam+0x2F47,tag) | **0** / 0/0 | 44B 谓词 P1=0、P2=0（有利） |
| eep 0x188DA / 0x188DE | **0x0018 / 0x0480** | 与预期一致（bit1=0/bit11=0；bit7=1） |
| lens+4 / lens+0x44 | 0x0104 / 0 | class=2、bit5=0 |
| ring flag / head / 8 槽 | **1** / 0 / 8 槽全注册（addr 0x4_5F6A1800+…/size 0x400000/tag 0x400000） | PAS ring 已注册 |
| e3：SM B64 / shadow B8 / C+0xB64 / live B64 | 2 / 2 / **0** / 0（live C98/CA4=0） | idle 态；C+0xB64=0 |
| ctx+0=0x24E112；ctx+8=0；ctx+A=1；ctx+B=1；ctx+0x7FC=1；ctx+0x9DD=0 | — | route A；ctx+8=0（非 0x101，idle）；ctx+B=1 |
| plan=0x1_17875938(type 2) / Q=0x1_17868CA8 | Q rect **全 0**、Q+0x4A8=0；ctx+0x368=0；record+0x1C6C=0 | 未录制：Q 未填、product 链断（R4） |
| CE_STAT_PAS | 未配置（unit 0..3 +0x710=2、+0x08=0） | idle 未跑 StatPas |
| AFPB | TRG=2、窗 [0,0,2,1]、LPD=0（“已武装”=残留/默认） | idle 残留 |
| 0x16EA4148 | 0/0 | predicate=false |
| PD_CTX / 快照 | 全 0 | 无 PD 数据 |
| ring(默认 16 槽 AF 环) | head=13；槽 key 2318/2317；geom [0,0,41,19] | 空/旧残留 |

## 下一步（等相机重新进 2370）
G1 装桩 → G7 装 361 batch A/B + T0 → G2 读回（T0[46]=10、SDM10 4/1/4/1）→ 第 1 步 E1 v9.3b。

## 10:53–11:10 写操作记录（G1/G7/E1-探针）

- G1 装桩：`install_resume.py` → slot verify OK、switch `0xFDB5 0x97FF`、RESULT PASS。
- G7 361：批 A（4 desc/241 B）APPLIED=4；批 B（t0_46）APPLIED=1 → **T0[46]=10**；T0 包（area 4 项）APPLIED=4 → **SDM10 4/1/4/1**（T0[42]=18、T0[63]=0xFFFF）。
  - 注：`stage_pkg` 默认等待 `cam.read32(MB_DONE)`；首次批 A 因 `write16` USB 超时失败（重试成功）；触发后读取也可能超时（USB 重插可恢复）。
- E1 探针 v9.3b-1：`stage_v93b1.py --apply --allow-baseline-mismatch --wait-done 120` → 写入/ARM OK；快门后 `APPLIED=8`、**洞 magic 0xf9d1**、cave `f0aefef0`、hooks 已打（`hook_call80b=e78edd17`、`hook_fentry=d28edd17`）。
  - `t0_63` 门禁期望 10（批 D 变体）→ A+B+T0 基线为 0xFFFF，用 `--allow-baseline-mismatch`。
- **卡死教训**：v9.3b-1 触发后继续在服务模式读 → USB 超时（handler 卡）；拔插 USB 恢复并读到 `DONE=0x5A5AA5A5/APPLIED=8`。之后 v9.3b-2 预读再次超时（`v91-cave` 0x41ca37bb0）→ 需电源周期。
  ⇒ 后续：ARM → 快门 → **直接电源周期** → 正常模式录制 → 电源周期 → 服务模式读回（洞 magic 证明成功）。
- 相机在 11:10 后处于关机/未枚举状态（等待用户重开进 2370）。
- 待办：365+T0 与 v9.3b-1 是否经电源周期保留（读洞/T0 确认）→ 重装桩 → 装 v9.3b-2（ARM→快门→电源周期）→ 录 10s 60p → 电源周期 → 服务模式 read_v93b。

## 11:19–11:35 E1（v9.3b-1 + b2）+ 读回

- 重装桩；stage v93b2（6 desc）→ 洞 `0xf9e1` ✓；录 10 s（用户执行：快门→电源周期→普通模式录→电源周期→服务模式）；读回：
  - `e1_read_v93b.json`：b1/b2 magic 全对；**product 99 帧全过**（call1 (0,0,0,0)/call2 (4,8,4,8)/null fail=0/CEE6C0 99/99 → CHAIN_CEE6C0_PASSED）；PAS pre=1444 pass=440 fail=1004、ff_w26=0xBD8000、last_pass=0x14E000；fentry=110、call80b=45945；b2 SDM23=39/SDM10=260/other=8501、range 0x10A=260、consistency=299 pass。
  - `e1_req44_dto.json`：SDM10 f8c=0/gate_open=false；SDM18 f8c=1/gate_open=true；desc 环 B counter=0；**DTO 链活跃**：cb=0x1D2D6F10、req0=1、last data_ptr=DTO[3]、DTO[0] 面1 已写、face0/df 全 0；PD_CTX[0] 头 W=41/H=19、cells 0xff7f…
  - `e1_dto_idx3.json` / `e1_pdctx_idx3.json`：DTO[3] face1 frame=2/41×19、face0/df 0；PD_CTX[3] tag=1/frame=17/hdr 41×19/df84=180/df86=0x01…；begin_res 0x7FFF7FFF。
- 结论：**product 链与 PBLM→DTO→PD_CTX 有数据**；A0 未装导致 SDM10 被 PAS 容量门拒（fail=1004）。
- 下一步 E4：A0 已 ARM（11:35）→ 用户快门 → 电源周期 → 录 10s → 读回（累计差值）。

## 11:35–11:27 事故：A0 触发后相机卡住 → 拔插 → 黑屏重启

- 11:35 装桩 + ARM A0（`MB_REQ=0xA5A55A5A`、switch=0xFDB5）。
- 用户按快门后：服务 handler 卡住（0x48 超时；USB 仍 2370）→ 用户拔插 → **黑屏重启** → 重新进服务模式。
- 重启后状态：`switch=FC64`（桩清）、**T0[46]=7、T0[42]=18（361+T0 丢失）**、SDM10 `+0x408/40A/418=0`（**A0 未写**）、b1/b2 探针代码/钩子丢失（app 重载 stock）；**洞 0x4_1A017300/0x4_1A017480 旧 magic（f9d1/f9e1）仍在（stale）**。
- 即：重启只重置 app（flash 重载），DRAM 洞区未清 → stage 需 `--allow-stale` 或拔电池清 DRAM。
- 教训：**在"探针 live + A0 触发"组合下相机可能卡死/重启**（E1 时 b1/b2 触发也卡过但可拔插恢复；这次叠加 A0 触发直接黑屏重启）。后续重建建议：先拉电池清 DRAM → 361 A/B → T0 → A0 → b1 → 录 → 读；若 A0 再出问题，单独隔离验证 A0（不叠探针）。
- NAND 零写；相机重启后功能正常。

## 11:4x–11:5x 重建 + E4（A0）结果

- 逐步重建（每步用户按快门）：361 批 A（APPLIED=4）→ 批 B（APPLIED=1，T0[46]=10）→ T0 包（APPLIED=4，SDM10 4/1/4/1）→ **A0**（APPLIED=3，408=6064/40A=334/418=334）→ v9.3b-1（--expect-a0 OK；ARMED→快门→电源周期→录 10s→电源周期）。本次 A0 触发**未卡死**。
- `e4_read_v93b.json`（b2 未装）：**fentry=611**（E1=110）；**PAS pre=2444 / pass=2444 / fail=0**（E1: 440/1004）；无首败；last_pass=0x14E000；call1/call2(4,8,4,8)/null/CEE6C0 均 611/611 → **CHAIN_CEE6C0_PASSED**；`A0_EFFECTIVE`、`PAS_PASS`。
  ⇒ **A0 使 PAS 容量门全开、product 链在 611 帧全通。**
- `e4_req44_dto.json`：SDM10 +0x8C=0（gate_open=false）、SDM18 gate_open=true；desc 环 B counter=0；**DTO[0] 全 0、last ptr=0**（本次 DTO/PD_CTX 未读到；可能写入其它 idx 或 PBLM 未产出——待查 --pdctx-all / --dto-idx 1..4）。
- 待办：v9.4a-r3（L0 CE 写点）+ `--buf`（CE 产数）+ `--dto-idx`/`--pdctx-all` + E5。
