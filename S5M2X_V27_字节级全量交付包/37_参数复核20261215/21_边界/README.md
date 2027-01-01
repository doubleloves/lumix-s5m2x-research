# 手工还原机器代码中的 11 个成像与媒体位置

本附件复核视频对焦、统计、模式、图像处理、录音和媒体输入。两个 B2B 存储点同属一个函数。三条音频 API 各自有独立入口。pb3 的五槽辅助对象和 27 槽管理器可由构造、析构和槽内容区分。机器代码按 AArch64 小端解释，文中代码位置、字段偏移和寄存器编号均按十六进制表示，结构偏移以字节计。伪代码中的普通数量采用十进制，带 0x 的值采用十六进制。伪代码中的 `u8/u16/u32/u64` 指定无符号宽度，`s16` 表示有符号半字，`ptr` 表示取 8 字节引用。`tail` 表示当前函数在恢复自己的栈后转交控制，不能仅凭该位置推断完整返回契约。

[主表裁决](rid.csv) 逐项关联 21 个主表编号。[代码点清单](manual.csv) 前 11 项是指定位置，其后是辅助定位。所有主结论都来自已落盘的本地文件。app 样本为 `work/compress_pr_app.bin`，36160000 字节，SHA-256 前 16 位 `75a4946f2b762f0b`，基址 `0x11CA36000`。pb3 使用 `analysis/comps/09_postboot3_r.bin`，8257536 字节，摘要 `e34626eecd271ae4`。与本地 V27 同名提取副本逐字节一致。按 LOAD 头第 5 个 u64 得基址 `0x11F416000`。另一编号 13 的同名类组件在两个目标处全零，不可混用。

## 1　视频回调 A　app 3796D0

```text
video_cb(dst=x0, completion=x1)
    src = ptr(completion+8)
    if src == NULL or u32(completion) != 0: return
    snapshot_37DC50(src, dst)
    state = external_1A4C(11)
    published_object = dst
    tail external_C9C(11, state)
```

3796D0–DC 先判指针再看状态，任一失败都从 3796E0 直接返回。3796E4 才建立栈帧。3796EC–F4 将原 x0 放入 x1，把源指针放入 x0。37DC50 从源 AEAC 复制 30D8 字节，到目标 B0，再从 DF86 复制 30B 字节至目标 3188。379700–08 经字面量 379720 取得发布对象，更新其加 8 的引用。379718 尾跳后为对齐与常量。静照入口 379730 也使用快照，调用点是 37976C。

这能解释只有错误完成事件时看不到快照的现象。没有证据表明每次调用都命中帧环。外部两个参数为 11 的调用呈成对形态，其确切同步原语名称未由本函数确认。

## 2　统计流对象　app DC9F00

这是大函数的请求恢复与 StatPas 两条相关子路径。省略日志、其他统计模块和调度收尾，不能将下列结构当作完整函数。DC9F0C 保留 x1，DC9F48 保留 w0，DCA2CC–DCA310 证实请求为空时有返回 0xD 的路径。非空时按 w0 为零和非零选择不同的事件参数。

```text
stat_path(stream=w0, req=x1)
    if req == NULL: return 0xD
    choose_task_parameters(stream == 0)
    if low8(E10380(0)) != 0: alternate_path()
    ctx = stream_base + stream * 0xA18
    zero(ctx, 0xA18)
    ctx.id = u32(ptr(req+0x30)+4)
    ctx.record = ptr(req+0x40)
    for group in 0..2:
        for slot in 0..15:
            delta = group*0x80 + slot*8
            ptr(ctx+0x320+delta) = ptr(req+0x48+delta)
    if selected_route_A:
        require matched_mode_key
        ctx.route = 1
        require record.B2E != 0 or record.B2C == 0
    if plan_D72DC0(ctx,0,1,0) == 0 and remaining_tests_pass:
        ctx.stat_result = StatPas_CEEE80(ctx)
```

|证据点|可复核的含义|
|---|---|
|DCA374–398|以 DE6DA0 所指 0x117CDA6F8 为流数组基址。流 1 得 0x117CDB110。清空长度与步长同为 2584 字节|
|DCA39C–530|先写标识和当前记录，再交错复制三组 16 项。最后一组末项来源 1C0，目的 498。总共 48 个 u64，384 字节|
|DCA48C–4A0|槽 9 对应源 90、110、190 和目的 368、3E8、468。首项是产品指针，另两项是伴随对象。900 不在这段复制区|
|DCB340–3C4|一路检查模式键，保存快照键，置 7FC 为 1。B2E 非零或 B2C 等于零才汇入 DCB9C8|
|DCBB48–60 与 DCCA38–50|两处都用相同四实参建立计划。失败进入各自异常路径，不能直接算作 StatPas 失败|
|DD0108–120 与 DDF8EC–F904|两处都将上下文传给 CEEE80，返回值保存至同流加 4B4。该字段属于单项状态，不能代表整函数最后的返回值|

两处调用点不能简单按 w0=0 与 1 归类。真实选中的流、同一帧经过哪条子路径以及计划建立后的状态仍需独立原始记录。

## 3　菜单行到驱动请求　app 83E7D0

```text
request(key=x0)
    container = resolve_83D7F0(key)
    i = low16(key)
    esm = 0
    if container and container.rows and i < container.count:
        esm = u32(container.rows + 24*i + 8)
    if esm == 96: esm = 0
    conditional_enter_if_needed()
    request_mode = esm
    request_info = make24_83E780(key)
    conditional_leave_if_needed()
```

83B280–2CC 的检查约束**行号**，83E7E8–EC 的比较只处理 eSM 恰好等于 96。两处条件的对象不同。83E7F0–854 按外部 170C 的低字节选路。非零直接发布并尾调 83E780，零时先取 19FC 返回状态，完成相同处理后交给 1034。两个分支均引用 83E858 和 83E860 所指请求对象。83E780 清空 24 字节，再分别用 83B2D0、83B220、83B380、83B320 填入偏移 0、4、8、10，宽度依次 4、4、1、8 字节。

与历史 144 的上限说相比，696、698、774b 及 816 的哨兵解释更符合指令。请求值建立不等于后级采用了该几何，原生 T0 映射也不能从该函数独立读出。

## 4　B2B 通知　app 9F68C4 和 9F6988

实际入口 9F48B0，w0 是通知号，w1 低 16 位按有符号解释成上下文索引。索引选取步长 2D0 的上下文，取其加 8 的 u32 作为单元 u。单元大于 1 返回 2。通知号大于 36 返回 1。9F49AC–C0 查 37 个有符号半字构成的跳表，表文件位置 20DFB38。第 2 项按 `0x9F49C4 + 4 × s16(table[2])` 得 9F5110。

```text
case 2:
    inspect_external_state(u, sample)
    if sample.word3 != 15: return 0
    if read_status_107F2F0(u, st) != 0: return 2
    if st.word1 != 1 or st.word0 != 1: return 0
    if prepare_1080140(u, 0) != 0: return 2
    observe control88.bit0 cleared
    rc = internal_update_107F850(u, 1, 5)
    if rc != 0: return 2
    observe control88.bit0 set
    return 0
```

9F5128 的 15 来自外部返回结构加 C。107F2F0 解析单元状态加 8 的 bit0、bit4，分别对应栈偏移 88 和 8C。9F5AB8–CC 要求二者均为 1。9F68BC–C4 与 9F6980–88 对同一单元字段各自先读后改，只改变最低位。单元步长 0x8000。第一次取值不会被保存到第二次。9F68D4 的成功分支才能到达 9F697C，错误出口经 9F5F3C 或 9F5B48 返回 2。

**可见分支与实际可达性须分开。** 107F850 的普通错误出口要求单元大于 2，而外层已经限制在 0、1。由当前镜像的直接调用推断，本分支的内部错误出口通常不可达。返回 0 还包含条件未满足的无动作分支。不能只凭最终返回值判定两个写点都执行。字段代表的实际硬件状态仍未命名。

## 5　DCE 完成回调　app A2E630

```text
dce_cb(factor=w0, core=w1, index=w2)
    if verbose: log(context[index].cid, core, factor)
    if s16(core_records + 6*core) != index and diagnostics:
        report_mismatch()
    flags = factor OR ((factor AND 3) << 8)
    tail external_6BC(u32(event_ids + 4*core), flags)
```

A2E640–48 保存三个实参。A2E670–88 计算 3×core 再乘 2 取有符号半字。诊断分支 A2E734–788 最终回到 A2E6AC。索引不同不直接阻断末端转交。A2E6AC–C0 保留原有位并扩展最低两位，输入 0、1、2、3 时分别得到 0、101、202、303。A2E6E0 是尾跳。A2E78C 为对齐，A2E790–7DF 为常量池。A35888 和 A38790 两个指针均为 0x11D464630。日志使用的 CID 取自 2D0 步长记录加 4，与 index 不能直接等同。外部接收任务和视频运行时的回调频率未确定。

## 6　音频策略和参数组　app 3D0650 与 3E1820

|独立入口|名字槽→字符串文件偏移|输入和后续行为|
|---|---|---|
|3D0650|3D06B0→1530FA8，XLR|取低 8 位，成对同步期间仅在字节变化时调用 3D02C0|
|3D06C0|3D0720→1530F80，DMS|同一变化检测，状态字节与 XLR 相邻但各自独立|
|3D0730|3D0760→1530ED8，HFR|记录低 8 位后直接保存并返回，无上述变化判断|

早期同名交叉引用误差来自相邻函数。3D0600 只有尾跳，3D0610 另有镜头噪声控制。3D02C0 首次读取 XLR，值为零才在 3D03B0 读取 DMS。这里只能确认软件选择顺序。

```text
codec_group(a=low8(w0), b=low8(w1))
    prepare_audio_state()
    send_common_parameters()
    mark_state_field_25()
    reuse_dynamic_level_on_four_channels()
    send_pair(b == 0 ? 0x73 : 0x63)
    if a != 0: tail 3E1640()
    return
```

3E1850–94 中共同参数包括 300 对 F、30C 对 2，以及 311、315、319、31D 对 2180。3E18B4–F0 的四个音量字段共同采用取样字节与 8000 按位或的结果。3E1904 控制 740 与 748 的配对分支。3E1930 属于同一函数。3E192C 为直接返回，3E1954 为尾跳，3E1958 和 1960 是两个字面量。实际代码跨度 `0x3E1958−0x3E1820=0x138`，即 312 字节。旧表 544 字节还涵盖其他函数。名称表与旧 DRC/EQ 分组有冲突，仅对实参与调用关系作判断，不据此确认具体编解码芯片或物理音量。

## 7　镜头配置的中间拷贝　app F7D70

```text
collect(src=x0)
    if src == NULL: return
    enter_shared_group()
    if src.byte910: collect_front_fields() and mark bit0
    if src.byte911:
        detail = ptr(src+0x900)
        staging.byte528 = u8(detail)
        collect_remaining_fields() and mark bit1
    if src.byte912: collect_tail_fields() and mark bit2
    leave_shared_group()
```

F7D9C–DB0 三个字节可同时有效。第一段完成于 F91B8–DC 后回到第二段判断。F8E9C–F10 的加 8F0 对象与加 900 对象是两个独立来源。前者的 FA0 半字进入 526，后者首字节原样进入 528。F8FA4–FB8 更新完成掩码第 1 位后继续判断第三段。F7DD0–DF4 第三段从加 8F8 引用复制 9A0 字节。

消费者 F77F0 再按完成掩码决定三段复制。各段起点与长度分别为 `(0,518)`、`(518,40)`、`(558,9A0)`。第二段涵盖 528，偏移为段内 10。消费者读出掩码后清零，并返回先前保存的掩码。故末次掩码为零可以表示已消费。

§119.38 的上游候选 6309E0 先看 5B17D0 低字节，未通过时可直接退出。其余路径按状态位 3 和第二状态字选择 0、1、2。已核中间拷贝本身不把 2 截为布尔值。尚缺 `src+900` 指向该生产对象及消费者目的恰为当帧镜头信息的同一时点证据。不能据此断言 44 字节命令已执行。

## 8　pb3 12F020 与 3CC0F0

```text
manager_ctor(this=x0, arg=x1)
    parent_ctor_1750E0(this)
    this.table = module_base + 0x5A1650
    this.argument = arg
    initialize_arrays_and_members()
    construct_member(this+0x768)
    construct_member(this+0x7B0)
    construct_member(this+0x7E0, 0xFFFF)
    this.qword810 = 1
    finalize_zero_ranges()

helper_slot3(this=x0)
    clear u32 at 8 and u8 at D
    clear ranges [10,30), [30,38), [38,50), [50,5C)
```

12F048 调父构造，12F050–58 建表。458 至 5E8 的跨度 190，步长 28，恰有 10 条记录。5E8 至 6E8 是另一个 256 字节区域。72C 起的四个 u32 默认值为 2、0、6、1。7F8 起为两个全 1 字和两个零字。12F21C 是最后一段清零的尾跳，12F220 已是独立分配函数。132F10 恢复同一张表，132FA0 的释放尺寸为 828。

5A15C0 的五个目标依次为 3CC140、3CC190、3CC460、3CC0F0、3CC2C0。第 3 号槽只见字段清理，未读取速率参数。3CC13C 尾跳后 3CC140 已进入相邻析构路径。3CC460 另检查第二参数与 6 的关系。与 117-vcl-av 对读，旧 109 中的管理器候选应归为辅助对象。该解释由虚表族和相邻方法支持，精确类名仍有推断成分。

## 审核范围

改前按症状、位置、函数名核对 144、696、698、774b、774c、816、443 的 09h、52、109、117 与第 119 章。只在本目录增加独立分析附件。将读取点、生产条件、返回路径和缺失的运行期关联分开。未连接网络、设备或模拟器，原件未改。大函数 DC9F00、F7D70 和 9F48B0 仅还原相关分支。未识别的外部原语保留编号，未推断跨组件执行结果。
