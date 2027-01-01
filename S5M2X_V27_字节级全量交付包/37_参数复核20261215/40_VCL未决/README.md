# 40 · VCL 未决深挖（VCL2-0066、VCLVT-0037、VCLVT-0067–0072）

> 对象：LUMIX DC-S5M2X（MC8223X）V2.7 `09_postboot3_r.bin`（8,257,536 B，sha256 `e34626eecd271ae4f9be1cfb71d227b8fe66ee8ba1129db58fc7d2cdc45929fd`，VA 基址 `0x11F416000`）。
> 范围：`全量逐项复核.csv` 中前缀 `VCLVT`/`VCL2` 且 `总体结论=='未决'` 的 **8 条**。
> 性质：**离线静态只读**。未联网、未接触真机/模拟器、未改动原件；未展开安全/调试或验签绕过操作。新增物仅本目录四件（`rid.csv`、`targets.csv`、`README.md`、`recalc.py`）及自检产物 `自检.txt`。

## 1. 结果总览

| RID | 原判定 | 本次判定 | 一句话结论 |
|---|---|---|---|
| VCL2-0066 | 未决（NO_VTABLE） | **差异** | `VclAudioEncodeManager` 有虚析构与 2 槽 vtable `0x11F9B8228`，并非非多态；5 个业务方法本身非虚且已全定位 |
| VCLVT-0037 | 未决（UNRESOLVED） | **差异** | 地址点 `0x11F9B8228` 落地：D1/D0 两槽 + 紧邻 TU 串 + ctor/factory 闭合 |
| VCLVT-0067 | 未决（name only） | **差异** | `Callback1stVSync` 入口 `0x12EE70`；查 14 项实例表后调虚槽 23(+0xB8)；由 `setVSyncCallback` 注册 |
| VCLVT-0068 | 未决（name only） | **差异** | `Callback2ndVSync` 入口 `0x12EF00`；同构，调虚槽 24(+0xC0) |
| VCLVT-0069 | 未决（name only） | **差异** | `onAsyncCallback` 入口 `0x12EF90`；调虚槽 25(+0xC8)；经 thunk 由 `setASyncCallback` 注册 |
| VCLVT-0070 | 未决（name only） | **差异** | `GetManageInfo` 入口 `0x12F2C0`；非虚，2 处调用点，填 0x40 B 管理信息（回调 thunk 指针组） |
| VCLVT-0071 | 未决（name only） | **差异** | `setInstanceList` 入口 `0x12F750`；`Open` 两分支调用，登记全局 14 项实例表 |
| VCLVT-0072 | 未决（name only） | **差异** | `setVSyncCallback` 入口 `0x12F850`；Rec/Transmit 槽4 调用，注册 1st/2nd VSync 回调 |

- **8/8 全部由“未决/负结论”推进为差异更正**：原证据把“5 条签名函数内无 vptr 写点/无字符串 xref”误当作“无 vtable/无函数体”。实际原因是 (a) vptr 写点在不引用签名的 ctor 里，且为 `stp x0,x20,[x19]` 形态；(b) 字符串/函数指针引用使用了 **两步 ADD**（`adrp; add #imm1; add #imm2`）或纯函数指针装载，旧扫描漏掉。逐条依据见 §2–§4。
- 五列 `rid.csv` 为最终判定（`rid,test,result,detail,source`）；`targets.csv` 为 54 条代码/表/字符串定位（file 偏移，`-` 表示不在离线包内）；`recalc.py` 复算与自检脚本，运行输出 `自检.txt`。

## 2. VclAudioEncodeManager：NO_VTABLE 更正（VCL2-0066、VCLVT-0037）

### 2.1 类身份与 vtable（◆ 字节直读）

- **vtable 地址点 `0x11F9B8228`**（file `0x5A2228`），Itanium 头 `0x5A2218/0x5A2220=[0,0]`（`-fno-rtti`）；**2 槽**：
  - slot0 = `0x11F55D880`（file `0x147880`）= D1：`str x0,[x19]` 写回 `0x11F9B8228`，若有 `[this+0x20]` 则调其虚槽 `+8`，再尾调基类析构 `0x11F58B0D0`；
  - slot1 = `0x11F55D8C0`（file `0x1478C0`）= D0：调 D1 后 `mov x1,#0x48; b 0x11F58B260`（`operator delete`）⇒ **对象大小 0x48 B**。
- 表后紧邻 `0x11F9B8238 = "VclAudioEncodeManager.cpp"`（file `0x5A2238`），与 117 建立的 `[表][本 TU .cpp 串]` 排布一致。
- **ctor `0x11F55D8E0`**（file `0x1478E0`）：`bl 0x11F58B0E0`（基类 ctor）后 `0x1478F4 adrp x0,#0x11F9B8000; 0x1478F8 add #0x228; 0x1478FC stp x0,x20,[x19]`，即写 vptr `0x11F9B8228`。这正是旧扫描漏掉的写点：ctor 不引用任何 `VclAudioEncodeManager::*` 签名串，且写点是 STP 而非 STR。
- **实例工厂 `0x11F5908D0`**（file `0x17A8D0`）：签名串 `0x11F951790 = "VclAudioEncodeManager* VclPathManagerEnc::createAudioEncodeManager(const VCL_INIT_PARAM&, const VCL_AUDIO_ENC_EXTRA&, VP)"`；`0x17A8D8 mov x0,#0x48` → `operator new` → `0x17A908 bl 0x1478E0`（ctor）→ `0x17A914 bl 0x147D20`（CreateComponent）→ `0x17A940 bl 0x148460`（组合初始化/参数装配）。工厂调用者：
  - `0x16541C`：`VclDirectorEncBgm::open`（族表 `0x11F9BBBF0` slot2 = file `0x1652E0`）内，结果存 `[this+0x170]`；
  - `0x16A960`：`VclDirectorEncMov::open`（族表 `0x11F9BC208` slot2 = file `0x16A4F0`）内，结果存 `[this+0x1b8]`。

### 2.2 五个业务方法全部定位（◆）

| 方法（签名串） | 入口 file | 断言行 | 说明 |
|---|---:|---|---|
| `SetEndPts(uint64_t&)` | `0x147A20` | 0x94/0x99 | 取 `[this+8]`、`[this+0x10]`，经对象虚槽 `+0x70` 下发，无本地 PTS 算术 |
| `SetAudioMemoryInfo(uintptr_t,uint32_t)` | `0x147B40` | 166/182 | 经 `[this+0x18]` 与 0x11F41C960 查询，写 `[this+0x28..0x44]` |
| `CreateComponent(VclPathManagerEnc*)` | `0x147D20` | 257/260 | 从 path manager 取两路端口并保存 `[this+0x10/+0x18]` |
| `SetInitParamSource(...)` | `0x147E80` | 343..380 | 填 `VCL_AUDIO_ENC_INIT`/路由/ASO 初始化 |
| `SetInitParamEncode(...)` | `0x148180` | 407..435 | 填 `VCL_AUDIO_ENC_INIT`/EXTRA/AEN 初始化 |

- 5 个方法**均非虚**（不占 2 槽表），与原“方法非 virtual”一致；但“类非多态/无 vtable”被 vtable 事实反证。
- 旧 `109`/`35` 的负结论边界：`109` 只在引用 5 条签名串的函数里找 `STR/STP` vptr 写点，未覆盖 ctor；`35` 沿用该结论。本轮以 vtable 地址点 + TU 串 + ctor/factory/方法访问链闭合类归属。
- 遗留边界（○）：无符号表/RTTI，`D1/D0` 归属由 2 槽布局 + 对象大小 + vptr 写点推得；`0x148460` 的方法名未从串池确认（工厂直接调用，文中按组合初始化描述）；各业务方法内部逻辑未逐行反编译，仅边界/关键调用已读。

## 3. VclAVInputManager 类家族、27 槽表与六法（VCLVT-0067–0072）

### 3.1 类家族与 vtable（◆）

- 基类 **`VclAVInputManager` vtable `0x11F9B7650`**（file `0x5A1650`，27 槽，对象 `0x828 B`；表后 `0x11F9B7728` 起为 `BundleNum <= 6` 断字符串）。旧 `117` 已定；本轮复核 27 槽无六法。
- 派生表同族（均 27 槽，覆盖情况见 `targets.csv`/脚本）：`Rec 0x11F9B7808`（0x840 B）、`Transcode 0x11F9B7990`（0x8c0 B）、`Transmit 0x11F9B7AA8`（0x858 B）。基类 ctor `0x12F020` 写 `0x11F9B7650`；D1/D0 `0x132F10/0x132FA0`。
- 三个关键虚槽：
  - **slot23（+0xB8）**：Rec `0x134EE0` = `notifyFirstVsync`；Transmit `0x1389F0` = `notifyFirstVsync`；Transcode 沿用基类默认桩 `0x3CC090`。
  - **slot24（+0xC0）**：Rec `0x134480` = `notifySecondVsync`；Transmit `0x137CD0` = `notifySecondVsync`；Transcode 沿用基类桩。
  - **slot25（+0xC8）**：Rec `0x134650`、Transmit `0x137490`（异步回调处理；串池未证实方法名）；Transcode 沿用基类桩。
- **六法均不在基类/三个派生类的 27 槽表内**：`GetManageInfo`、`setInstanceList`、`setVSyncCallback` 是**非虚成员函数**；`Callback1stVSync`、`Callback2ndVSync`、`onAsyncCallback` 是 **static 函数/回调函数指针**。因此旧“未落入 vtable 槽”这点成立，但“name only / 无 xref / 无入口”不成立。

### 3.2 六法入口与调用链（◆）

| RID | 方法 | file 入口 | 断言/引用 | 调用链与行为 |
|---|---|---:|---|---|
| VCLVT-0067 | `static Callback1stVSync(VP)` | `0x12EE70` | 串 `0x11F937190` @`0x12EEC4` line1934 | 查全局 14 项实例表 `0x121FD7F70`；命中后调 `[[x0]+0xB8]`（slot23）；空参返回 2，未命中返回 3。**由 `setVSyncCallback` 在 `0x12F8F8` 装入函数指针** |
| VCLVT-0068 | `static Callback2ndVSync(VP)` | `0x12EF00` | 串 `0x11F9371C8` @`0x12EF54` line1954 | 同构，调 `[[x0]+0xC0]`（slot24）；**由 `setVSyncCallback` 在 `0x12F908` 装入** |
| VCLVT-0069 | `static onAsyncCallback(VP,uintptr_t,uint32_t)` | `0x12EF90` | 串 `0x11F937200` @`0x12EFE4` line1989 | 空参断言返回 2；查表命中后调 `[[x0]+0xC8]`（slot25）并透传 x1/x2。**函数地址 `0x11F544F90` 在 thunk `0x12EE50`（`0x12EE54`）装入；`setASyncCallback 0x131D30` 将回调对象 `0x11F544E50` 交 `0x11F5619D0` 注册；`clearASyncCallback 0x131E10` 注销** |
| VCLVT-0070 | `GetManageInfo(VCL_AVINPUT_MANAGE_INFO&)` | `0x12F2C0` | 串 `0x11F937250` @`0x12F3A0`(line362)/`0x12F550`(line357) | 非虚；调用者 `VclDirectorEncBgm::open(0x1652E0)` 内 `0x16537C`（对象 `[this+0x168]`）与 `VclDirectorEncMov::open(0x16A4F0)` 内 `0x16A5E8`（对象 `[this+0x190]`）。memset 0x40 B 输出结构；按 this 在 14 项实例表的下标选 3 或 5 个回调 thunk 指针（`0x3CC8A0..0x3CCD60`，均尾跳 `0x11F5481A0`）写入 |
| VCLVT-0071 | `setInstanceList()` | `0x12F750` | 串 `0x11F937298` @`0x12F77C` line728 | 非虚；`Open 0x130C40` 在 `0x130CF4` 与另一模式分支 `0x130D98` 直接 BL。扫 14×8 B 表 `0x121FD7F70`：已登记/表满 → 断言返回 3；否则写首个空槽返回 0。D1 `0x132F10` 内联从同表移除；`0x12F810` 为独立移除 helper |
| VCLVT-0072 | `setVSyncCallback()` | `0x12F850` | 串 `0x11F9372C8` @`0x12F864` line766 | 非虚；调用者 Rec 槽4 `0x1331C0`（`0x1331F0`）与 Transmit 槽4 `0x137060`（`0x137090`）。若 `[this+0x718]` 非 0 断言返回 1；否则按 `[this+0x738]` 经 `0x11F5AAA60/0x11F5AAA70` 选模式，构造 `{0x11F544E70,this,0x11F544F00,this}` 调 `0x11F5AAA9A0` 注册，句柄存 `[this+0x718]`；注销 helper `0x12F960` 调 `0x11F5AAA30` 并清零 |

### 3.3 关键路径串图

```text
Open (0x130C40)
 ├─ 0x130CF4/0x130D98 ─BL─▶ setInstanceList (0x12F750) ──▶ 登记 this 到 0x121FD7F70[14]
 └─ 0x130D20 ─vptr slot3(+0x18)─▶ Rec::openInternal (0x133710)

Rec/Transmit 槽4 (0x1331C0 / 0x137060) ─BL─▶ setVSyncCallback (0x12F850)
   └─ 0x11F5AAA9A0({Callback1stVSync(0x12EE70), this, Callback2ndVSync(0x12EF00), this})
        └─ VSync 到达 → 回调查 0x121FD7F70 → 调 vtable slot23/24 → notifyFirst/SecondVsync

setASyncCallback (0x131D30) ─▶ 0x11F5619D0(cb=thunk 0x12EE50) ─▶ onAsyncCallback (0x12EF90)
   └─ 查 0x121FD7F70 → 调 vtable slot25 (+0xC8)（Rec 0x134650 / Transmit 0x137490）

VclDirectorEncBgm::open (0x1652E0) / VclDirectorEncMov::open (0x16A4F0)
   ├─ Open 建 AVInputManager，随后 GetManageInfo (0x12F2C0) 取管理信息回调组
   └─ createAudioEncodeManager (0x17A8D0) ─▶ new(0x48)+ctor 0x1478E0 ─▶ vtable 0x11F9B8228
```

## 4. 与既有产物关系与更正

- 更正 `109-vcl-vt2` §3.5、`35_未决媒体固件` §3 的 `VclAudioEncodeManager` “无 vtable/非多态”负结论；`98` 的“VclAudioEncodeManager 未定位”一并闭环。
- 延续并复核 `117-vcl-av` 的 `VclAVInputManager vtable 0x11F9B7650`、27 槽、类族与 dtor 结论；本轮补齐 slot23–25 的语义与六法入口/调用链。
- 复核 `772c` 的 `setInstanceList 0x12F750` 结论：地址与 Open 调用点（`0x130CF4/0x130D98`）逐条一致。
- 方法学：旧扫描的漏点有两类——**(1) 只按签名串反查函数，漏掉不引用签名的 ctor；(2) 只认单步 `adrp+add`，漏掉两步 `adrp+add+add` 与函数指针装载**。`recalc.py` 已内置修复后的扫描并自检。

## 5. 保留边界（○，不夸大）

1. 无 ELF/map/符号表与 RTTI；类归属由 vtable 地址点、TU `.cpp` 串邻接、ctor/factory/方法访问链联合闭合，非符号级证明。
2. `VclAudioEncodeManager::D1/D0` 的 ABI 角色由 2 槽布局 + `0x48` 释放大小推得；`0x148460` 方法名未从串池证实。
3. `GetManageInfo` 输出结构 `VCL_AVINPUT_MANAGE_INFO` 的字段语义、14 个下标对应的业务实例类型，以及各 thunk 的常量 `(w0,w1)` 含义未逐一命名；只闭合了“填 0x40 B + 按实例下标写 3/5 个回调 thunk”这一机制。
4. `Rec/Transmit slot25` 的具体方法名未在串池确认；`slot4`（0x1331C0/0x137060）自身方法名亦未确认。
5. `0x11F5AAA9A0/0x11F5AAA30/0x11F5619D0` 等外部注册 API 仅按调用形态描述（注册/注销 VSync/ASync 回调），未展开其内部实现。
6. 以上均为静态结论；未做运行期/模拟器/真机验证（相机实验暂缓）。负结果均按“本轮扫描范围”限定。

## 6. 复跑与自检

```sh
python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/40_VCL未决/recalc.py
```

脚本会：①按主表复算 8 条未决清单与五列结构；②校验 pb3 sha256、vtable 槽与地址点、ctor/D1/D0/factory/方法入口；③用改进的 ADRP+ADD（含两步 ADD）与 VCL_ASSERT 线性跟踪核对 5+6 条签名引用和断言行号；④核对 BL 调用者、函数指针装载、全局实例表与 slot23–25；⑤核对 `targets.csv`/`rid.csv`/README 覆盖与关键数字；⑥输出 `自检.txt`，任何断言失败非零退出。

边界：仅新增本目录；其余原件与既有专题保持只读。未联网、未动设备/模拟器、未改固件/包/NAND。
