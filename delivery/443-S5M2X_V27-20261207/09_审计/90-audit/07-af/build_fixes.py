#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Build 07-af fixes.csv from the verified audit findings.
Columns: rid,field,old,new,action,reason,evidence,confidence
action: fix | reword | upgrade | downgrade | annotate
"""
import csv, io

OUT = r"analysis\443-data\90-audit\07-af\fixes.csv"

R = []
def add(rid, field, old, new, action, reason, evidence, conf):
    R.append(dict(rid=rid, field=field, old=old, new=new, action=action,
                  reason=reason, evidence=evidence, confidence=conf))

# ---------------- A. 光圈门 / EEP AF 参数 ----------------
add("AF4-0061", "meaning",
    "特殊镜头分支：cam+0x14F8 == 0x101 才进 eep+0x5C40/0x5C7E 分支",
    "特殊镜头分支双条件：cam+0x14F8==0x101 且 cam+0xBA4>0x401F 才进 eep+0x5C40/0x5C7E 门限分支；否则走默认 eep+0x5C26",
    "reword",
    "capstone 复核 0x3744C8 cmp #0x101 + 0x3744D0 ldrh [cam+0xBA4] / cmp #0x401F / b.ls 回默认路径；原行漏了第二条件",
    "capstone work/compress_pr_app.bin file 0x374450-0x374670（evidence/verify_bin.out.txt L144-287）；R284 ④；af-global/01 §7.2/§7.5",
    "◆")
add("AF4-0064", "file_offset", "0x374510", "0x37451C", "fix",
    "读点应为 ldrh w3,[x0,#0x1C40] 指令本身（file 0x37451C）；0x374510 只是该分支的 adrp 起点，不是 eep 读指令",
    "capstone 0x374510 adrp / 0x37451C ldrh w3,[x0,#0x1c40]（evidence/verify_bin.out.txt L193-197）；R284 ④；af-global/01 §7.5",
    "◆")
add("AF4-0064", "meaning",
    "特殊门限 1：ldrh w3,[eep+0x5C40]（=1800=F18.0）",
    "特殊分支兜底门限：cam+0x14F8==0x101 且 cam+0xBA4>0x401F、且不满足 0x5C7E 的三个条件时取 eep+0x5C40=1800(F18.0)",
    "reword",
    "0x5C40 是特殊分支的兜底读点（0x37451C），0x5C7E 才是优先的特殊镜头上路门限；两值同为 1800 但触发条件不同",
    "capstone 0x374450-0x374670（verify_bin.out.txt L144-287）；af-global/01 §7.5",
    "◆")
add("AF4-0065", "meaning",
    "特殊门限 2：ldrh w3,[eep+0x5C7E]（=1800=F18.0）",
    "特殊镜头上路门限：cam+0xCA8==5、或 lens_info+0x10A==1 且 (cam+0xD19==0 或 lens_info+0x1E2!=0)、或 lens_info+0x111==2 且 lens_info+0x2A4==1 时取 eep+0x5C7E=1800(F18.0)",
    "reword",
    "capstone 0x374634/0x374648/0x37465C 三个条件汇合到 0x374654 ldrh [x0,#0x1C7E]；原行未写触发条件",
    "capstone 0x374634-0x374670（verify_bin.out.txt L266-281）；af-global/01 §7.5",
    "◆")
add("AF3-0026", "meaning",
    "光圈门：读镜头+0x28 光圈编码→F 值表；F100>eep+0x5C26(800) 或 lens+0x2C>1835 返回 2",
    "光圈门 0x374450：读 lens+0x28（或 ctx+0x720 路径）光圈编码→÷85 索引 28 项 F 表；默认门限 eep+0x5C26=800(F8.0)，特殊路径 eep+0x5C7E/0x5C40=1800(F18.0)；再检 lens+0x2C>eep+0x5C42(1835) 与 lens+0x2A<eep+0x5C46(0)→返回 2；末尾 cam+0x818 bit4=0 才保留判定",
    "reword",
    "原行只写了默认门限与一条曝光界，漏了特殊门限选择、0x5C46 界与 cam+0x818 bit4 旁路位（bit4=1 时强制返回 0）",
    "capstone 0x374450-0x3745F0（verify_bin.out.txt L144-249）；R284 ②/④；af-global/01 §7.6",
    "◆")
add("AF4-0063", "register", "0x5C26", "eep+0x5C26（file 0x3745A8）", "annotate",
    "默认门限读点复核：0x3745A8 ldrh w3,[x0,#0x1C26]；0x5C26=800 已用 V2.6/V2.7 双版本复读一致",
    "capstone 0x3745A8；18_eep_fix V2.6/V2.7 +0x5C26=800（verify_bin.out.txt L78-84）",
    "◆")
add("AF4-0066", "register", "eep+0x5C42", "eep+0x5C42（file 0x3745C0）", "annotate",
    "复核：0x3745C0 ldrsh w3,[x2,#0x1C42]=1835；cmp w3,w5(lens+0x2C)；b.lt 返回 2 即 lens+0x2C>1835 才越界（符号比较已确认）",
    "capstone 0x3745C0-0x3745C8（verify_bin.out.txt L237-239）；eep V2.6/V2.7 +0x5C42=1835",
    "◆")
add("AF4-0067", "register", "eep+0x5C46", "eep+0x5C46（file 0x3745CC）", "annotate",
    "复核：0x3745CC ldrsh w0,[x2,#0x1C46]=0；cmp 0,lens+0x2A；cset gt/lsl#1 → lens+0x2A<0 时返回 2",
    "capstone 0x3745CC-0x3745D8（verify_bin.out.txt L240-243）；eep +0x5C46=0（V2.6/V2.7 同）",
    "◆")
add("AF4-0315", "confidence", "◇", "○", "downgrade",
    "0x5C22 确被读取，但读点是 PD/焦点范围校验区（0x38AABC/0x38AAFC，ctx+0x6F0==2 时与 buf+0x278 / ctx+0x726 比较），不在 0x374450 光圈门内；'备用光圈门限' 无代码支撑",
    "ldrh imm 0x1C22 全镜像扫描 5 命中：0x38AABC/0x38AAFC/0x514C70/0x5155D8/0x82482C；0x38AA80-0x38AB40 capstone（evidence/verify_readsites.out.txt；verify_dis 输出）；af-global/01 L924 亦只标 ◇",
    "○")
add("AF4-0315", "meaning",
    "EEP AF 参数 +0x5C22 = 800：备用光圈门限（与 0x5C26 同值）",
    "EEP AF 参数 +0x5C22 = 800：被 PD/焦点范围校验区 0x38AABC 读取（ctx+0x6F0==2 时与 buf+0x278 或 ctx+0x726 比较），与 0x374450 光圈门无关；'备用光圈门限' 为无依据标签 ○",
    "reword",
    "同上；值 800 与 0x5C26 相同只是巧合，二者读点/用途不同",
    "ldrh 0x1C22 扫描 + 0x38AA80-0x38AB40 capstone；eep V2.7 +0x5C22=800",
    "○")

# ---------------- B. AE ISO 表 ----------------
add("AF3-0002", "meaning",
    "AE ISO 增益表：ISO 50–204800；8 B/项；增益码 ~6/stop，重复 ISO 为双增益/扩展档切换点（◇）",
    "AE ISO 增益表：0x14F3E30 起 52 项×8 B（u16 整数码 + s16 分数码 + u32 ISO），ISO 50–204800；整数码 ISO≤6400 每档 +6、≥12800 每档 +7；分数码按 1/6 档量化（0x55/0x80/0xAB=85/128/171）；12800/25600/51200/102400/204800 各出现两次（同 ISO、分数码相同、整数码 +1）——双增益切换点（◇ 语义，消费者未静态钉死）",
    "reword",
    "原行 '~6/stop' 只在 ISO≤6400 成立；上段每档 +7；重复项不是随机重复而是固定 5 对、码差恒 1；表长 52 项、416 B 已实测",
    "work/compress_pr_app.bin 0x14F3E30-0x14F3FD0（evidence/verify_bin.out.txt L103-141）；R379 ②；R148 §PDAF",
    "◆")
add("AF4-0236", "meaning",
    "ISO 表双增益/扩展档点：12800 出现 2 次（项 32/33，码 51/52）；25600/51200/102400/204800 同样成对出现",
    "ISO 表双增益/扩展档点：12800/25600/51200/102400/204800 各出现 2 次，成对项分数码相同、整数码 +1（51/52、58/59、65/66、72/73、79/80）——结构上符合双增益切换，语义仍为 ◇",
    "annotate",
    "五对重复项逐项复核；码差恒 1、frac 恒同，比原行更精确；未找到消费者代码把两套码分开使用",
    "work/compress_pr_app.bin 0x14F3E30 dump（verify_bin.out.txt L111-141）",
    "◇")

# ---------------- C. AWB temp[2] ----------------
add("AWB2-0013", "confidence", "◇", "◆", "upgrade",
    "量纲结论已由四条独立代码链闭合：B→mired(0x435240)→K(0x4353A0)；A−k·B 残差→tint(0x4356B0)；temp 对→2 增益仿射(0x435AC0)；3 增益输出(0x4406A0)。仅原始像素比值公式仍 ○",
    "capstone 0x435240/0x4356B0/0x435AC0 0x438...（evidence/verify_dis.out.txt L411-495、L471-491）；AWB2-0002/0007/0008/0009/0010 已逐行 ◆；R443 09k §1.6",
    "◆")
add("AWB2-0013", "meaning",
    "结论：A/B 不是色温、也不是增益，而是 AWB 内部 2 分量色度坐标 temp[2]；B 轴通过描述符 mired 映射成 CCT（0x435240→0x4353A0），A 轴是 locus 的正交/tint 轴（0x4356B0 残差）；实际 R/B 增益再由 temp 仿射得到（0x435AC0/0x4406A0）。原始比值公式（R/G、B/G 或 G/R…）仍未静态钉死，见 §5 ○",
    "结论：A/B 是 AWB 内部 2 分量色度坐标 temp[2]（非 Kelvin、非 gain）◆：B 轴经 27 点描述符 mired 映射成 CCT（0x435240→0x4353A0，端点 1800K/11500K mired 常量），A 轴为 locus 正交 tint 分量（0x4356B0 用 A−k·B 残差，tint 钳 ±0x20000），增益再由 temp 仿射导出（0x435AC0 映射 1712..2112 端点取自参数块；0x4406A0 输出 3×u16 clamp 0x1FFF>>6）。唯一未决：A/B 的原始像素比值公式（R/G、B/G…）仍 ○",
    "reword",
    "把原行同一句里的 ◆ 级结论与 ○ 级未决项分开表述；避免读者把 '原始比值公式未钉死' 当成整个量纲结论未定",
    "同上行；AWB2-0004/0007/0008/0009/0010/0011",
    "◆")
add("AF-0725", "meaning",
    "曲线第 12 项（5000K）那一对 u16；另有独立 getter 直接读该对并原样返回（file 0x439108 与 0x43B5A8），说明此对另有“固定参考对”用途（○ 语义）",
    "eep+0x32C 是 AWB 27 点曲线第 12 项（K=5000，A/B=2060/2054）；0x439108 与 0x43B5A8 两个 getter 均直接 ldrh eep+0x32C/0x32E 并原样写回（指针槽 0x439280/0x43B5D0 均=0x10F870000），'固定参考对'用途仍未定 ○",
    "annotate",
    "两个读点逐指令复核成立（read pair + store pair）；'固定参考对'语义无新增证据，保持 ○",
    "capstone 0x439108-0x439128 / 0x43B5A8-0x43B5C0（evidence/verify_dis.out.txt L76-136）；eep+0x32C=(2060,2054)（verify_misc.out.txt L94-96）",
    "◇")
add("AWB2-0041", "confidence", "◇", "◆", "upgrade",
    "填块函数 0x587B00 在 0x587C98/0x587CA0/0x587CA8/0x587CB0 写 +0x48/+0x4A/+0x4C/+0x4E 四个 u16（源 x19+0xd6/0xee/0xf0/0xf2）；冲刷端 0xE893D4/0xE89414 把 +0x48/+0x4C 当 u32 读出——双端一致，32 位打包两路 u16 成立（动态未跑，但指令级直证）",
    "capstone 0x587C90-0x587CE0（verify_misc.out.txt L67-89）；capstone 0xE893D4-0xE8941C（verify_dis.out.txt L228-246）；寄存器名表 IO_R2Y.WBGA[0]/[1]（verify_scan.out.txt L20-21）",
    "◆")
add("AWB2-0045", "meaning",
    "参数上下文固定全局指针 0x1_15D96BC0（字面量槽 0x587FC0；函数 0x587B00 用 adrp 0x1CFBD000 + ldr #0xFC0 取得）。该上下文在 +0x48..+0x74 的布局与 R2Y 冲刷端完全一致，故推定为 R2Y 参数上下文/镜像块（◇ 身份待动态确认）",
    "参数上下文固定全局指针 0x1_15D96BC0（字面量槽 0x587FC0 直读=0x115D96BC0；0x587B20 ldr x20,[x23,#0xFC0] 取得）；+0x48..+0x74 布局与 R2Y 冲刷端一致——身份仍为 ◇（动态未确认）",
    "annotate",
    "字面量值与取用指令已复核；身份推断未变",
    "work/compress_pr_app.bin 0x587FC0 字面量 + capstone 0x587B00-0x587C20（verify_dis.out.txt L138-212）",
    "◇")
add("AF-0733", "register", "0x16300080", "0x16300080", "annotate",
    "映射表条目复核：file 0xE89B00 = {u64 addr=0x16300080, u64 name*=0x11EBFED70} → 'IO_R2Y[0].F_R2Y.CC0CTL'；写入者仍未定位 ○",
    "work/compress_pr_app.bin 0xE89B00 直读（verify_misc.out.txt L1-5）；IO 名表 0x21C8D70",
    "◇")
add("AF-0734", "register", "0x163000a0", "0x163000a0", "annotate",
    "映射表条目复核：0xE89B18 = {0x163000A0, 'IO_R2Y[0].F_R2Y.CC0K[0]'}，K[0..4] 连续；写入者仍未定位 ○",
    "work/compress_pr_app.bin 0xE89B18 直读（verify_misc.out.txt L6-10）；名表 0x21C8D88-0x21C8DE8",
    "◇")
add("AF-0735", "register", "0x163000c0", "0x163000c0", "annotate",
    "映射表条目复核：0xE89B68 = {0x163000C0,'CC0YBOF[0]'}/0xC4 'CC0YBOF[1]'/0xC8 'CC0YBGA[0]'/0xCC 'CC0YBGA[1]'；0xD0/D4 为 CC0YBBD[0/1]；写入者仍未定位 ○",
    "work/compress_pr_app.bin 0xE89B68 直读（verify_misc.out.txt L11-15）；名表 0x21C8E00-0x21C8EA0",
    "◇")
add("AF-0744", "meaning",
    "参数块 +0x40..0x74 与 R2Y 寄存器 0x16300040..0x16300074 一一对应（OFST/WBGA/WBLV），说明上层只需填“寄存器镜像块”；填块函数未静态钉死（○）",
    "参数块 +0x40..0x74 与 R2Y 寄存器 0x16300040..0x16300074 一一对应（OFST/WBGA/WBLV）；填块函数部分可见（0x587B00 写 +0x48..+0x4E），但 0x40..+0x74 全段填块者仍未钉死 ○",
    "annotate",
    "本轮只闭合了 +0x48..+0x4E（AWB2-0041），其余偏移未定位，故保持 ○",
    "verify_dis.out.txt L138-212；verify_misc.out.txt L67-89",
    "○")
add("AF-0763", "meaning",
    "awb_adjust.c 引用的参数块指针数组（目标 0x10F850200-0x10F8507xx，步长 0x20）；该区在 eep 副本 0x10F870000 之下 0x20000，性质 ○（候选：RTOS 侧共享参数块）",
    "awb_adjust.c 引用的参数块指针数组：file 0x1CB8298 起 15×u64，目标 0x10F850200-0x10F850520（步长 0x20/0x40，低 4 位对齐区）；位于 eep 副本 0x10F870000 之下 0x20000，用途仍 ○",
    "annotate",
    "数组内容直读复核（15 个目标全部落在 0x10F8502xx-0x10F8505xx）；用途无新增证据",
    "work/compress_pr_app.bin 0x1CB8298 dump（verify_misc.out.txt L22-37）",
    "◇")
add("AF-0764", "confidence", "◇", "◆", "upgrade",
    "读点复核：0x43AEA0 起 ldrh [x0,#0x384]/[x0,#0x386]（x0 为 eep 基指针）→ 值 2136/2095 与曲线第 13 项一致；'参考点'语义仍 ○",
    "capstone 0x43AEA0-0x43AEC8（verify_dis.out.txt L497-517）；eep +0x384 = 2136/2095（verify_bin.out.txt L336）",
    "◆")
add("AF-0765", "register", "0x3C0", "eep+0x3C0-0x3E2（0x43947C 等）", "annotate",
    "成对读点复核：0x43947C 读 eep+0x3E0/0x3E2；0x4394B4 读 0x3C4/0x3C6；范围 0x3C0-0x3E2 成立，语义 ○",
    "capstone 0x43947C-0x4394C8（verify_dis.out.txt L519-539）",
    "◆")
add("AF-0766", "register", "0x44C", "eep+0x44C-0x45A（0x434090 + 0x434620 两段）", "annotate",
    "两段合起来正好 8×u16：0x434620 读 0x44C/0x44E/0x450/0x452，0x434090 读 0x454/0x456/0x458/0x45A（均 lsl#6 后存出）",
    "capstone 0x434620-0x434660（verify_misc.out.txt L38-60）、0x434090-0x4340C8（verify_dis.out.txt L541-561）",
    "◆")
add("AF-0767", "register", "0xC00", "eep+0xC00-0xC1E（0x4404B8 区）", "annotate",
    "读点复核：0x4404B8-0x4404E0 读 eep+0xC0C/0xC0E/0xC1C/0xC1E（另 0xC0A/0xC1A 等），范围 0xC00-0xC1E 成立",
    "capstone 0x4404B8-0x441... （verify_dis.out.txt L563-583）",
    "◆")
add("AF-0768", "confidence", "◇", "◆", "upgrade",
    "读点复核：0x442560/0x442588/0x4425A0 读 eep+0x690/0x692 并调用 0x434B30 比较；'夜景/合并阈值'语义仍 ○",
    "capstone 0x442560-0x4425B0（verify_dis.out.txt L585-605）；eep +0x690/0x692=3000/3600（verify_bin.out.txt L339）",
    "◆")
add("AF-0769", "meaning",
    "eep+0x200/0x220 两条 16 项单调 u16 序列（1261→2966、996→2399），结构与 0x300 曲线同族；消费者未在本轮 AWB 代码区命中（○）",
    "eep+0x200/0x220 两条 16 项严格单调 u16 序列（1261→2966、996→2399，本轮逐项复核仍单调）；结构与 0x300 曲线同族但偏移不同；消费者仍未命中 ○",
    "annotate",
    "数值与单调性复核成立；消费者未定位，保持 ○",
    "eep 0x200/0x220 dump（verify_bin.out.txt L341-343）",
    "◇")

# ---------------- D. 其它 WF07 歧义行 ----------------
add("AWB2-0063", "meaning",
    "在 postboot1 全镜像（含资源）与 app/rtos 中均未找到 50Hz/60Hz 字串或成对的 50/60 判断常量；ucFlickerRd 只有 0/1 状态位，没有频率数值或阈值比较——⇒ 检测算法/阈值不在本组件，候选在传感器/镜头 MCU 或 DSP，阈值仍 ○",
    "08e/09k 全串扫 + 本区反证复核：postboot1/app/rtos 均无 50Hz/60Hz 字串或成对 50/60 判断常量；ucFlickerRd 只有 0/1 状态位；检测算法/阈值不在已解组件（候选传感器/镜头 MCU/DSP），阈值仍 ○",
    "annotate",
    "本轮未发现反例；负结果保持，'阈值 ○' 明示",
    "08e §6；R443 09k §4.4；work/compress_pr_app.bin 全串扫",
    "◇")
add("AWB2-0064", "meaning",
    "app 侧唯一 flicker 痕迹：DriveInfo 打印函数 0x4FDCD0 打印 sDriveInfo.eFlicker（与 eSensorMode/eCcdMode/eSyncMode/ulSyncOutFps 同函数）；app 只用该字段，不做检测。postboot1 侧把 ucFlickerRd 当 0/1 状态导出/显示 ⇒ 消费者是 DriveInfo/诊断链，非曝光量化闭环（◇）",
    "app 侧唯一 flicker 痕迹：DriveInfo 打印函数 0x4FDCD0 打印 sDriveInfo.eFlicker（与 eSensorMode 等同函数）；字串 'sDriveInfo.eFlicker' 在 app 0x1D2CC90 直读确认；app 只用该字段不做检测；postboot1 把 ucFlickerRd 当 0/1 状态导出 ⇒ 消费者是 DriveInfo/诊断链，非曝光量化闭环（◇）",
    "annotate",
    "字符串与同函数字段簇复核成立；消费者链仍为 ◇",
    "work/compress_pr_app.bin 0x1D2CC90 'sDriveInfo.eFlicker'（verify_misc.out.txt L18）；0x1D2CBF0 'sDriveInfo.eSensorMode'；08e §6",
    "◇")
add("AF-0755", "meaning",
    "串 use CAM_Bm_CopyAeAwbBm() 与 CAM_BM_MergeAeAwb （0x1D06AD0）：AE/AWB 的 BM 统计块拷贝/合并接口名（实现地址 ○）",
    "串 'CAM_Bm_CopyAeAwbBm'（app 0x1D067D4）与 'CAM_BM_MergeAeAwb'（0x1D06AD0）确认：AE/AWB 的 BM 统计块拷贝/合并接口名；实现地址仍 ○",
    "annotate",
    "两串在 app 直读命中；实现函数未定位",
    "work/compress_pr_app.bin 0x1D067D4/0x1D06AD0（verify_misc.out.txt L16-17）",
    "◆")
add("AF-0013", "confidence", "◇", "○", "downgrade",
    "AE 测光模式/权重表→曝光表的具体表地址本轮仍未定位（R379 只到 CE 统计/ae_*.c 源名，AE 评估函数本体不在 36 MB 可重定位段）；保持 ○",
    "R379 ② 边界（○）；本轮未新增表地址；AF2-0014/AF2-0017 同为 ○",
    "○")
add("AF-0014", "meaning",
    "色温/白平衡增益进入 R2Y WB/CC0；具体增益表待定位",
    "白平衡增益不是查表得到，而是由 temp[2] 经仿射计算（0x435AC0 temp→2 增益；0x4406A0 输出 3×u16 clamp 0x1FFF>>6），再写入 R2Y WBGA/WBLV/CC0 寄存器；'增益表'前提不成立",
    "reword",
    "反汇编确证 gain 由 temp 计算而非查表；原行 '具体增益表待定位' 是错误前提",
    "capstone 0x435AC0-0x435B74 / 0x4406A0（verify_dis.out.txt L437-470）；AWB2-0008/0009/0010",
    "◆")
add("AF2-0007", "confidence", "◇", "○", "downgrade",
    "AF 区域（区域/组/全屏）的网格仍待定位；本轮未新增网格地址，去掉 ◇ 的'强推断'外观，明确 ○",
    "R351；R379 只给 13×5 量化层 0x3915B0，具体 AF 区网格未定位",
    "○")
add("AF2-0014", "meaning",
    "多模式测光权重；表地址未定",
    "多模式测光权重：CE 统计窗口/权重经 Set_Draw_Window 等落到 CE_STAT_AEAWB，但'多模式权重表'地址本轮仍未定位（AE 评估本体不在可重定位 36 MB 段）○",
    "annotate",
    "R379 ②已给窗口落点；权重表仍无地址，保持 ○",
    "R379 ②；AF3-0007~0011",
    "○")
add("AF2-0017", "meaning",
    "50/60 Hz 闪烁检测；未定位",
    "50/60 Hz 闪烁检测：检测算法/阈值不在已解组件（postboot1/app/rtos 无 50/60 常量），候选传感器/镜头 MCU/DSP；消费链候选 DriveInfo.eFlicker/自检错误码，仍未定位 ○",
    "annotate",
    "与 AWB2-0063/0064 合并结论；检测本体仍 ○",
    "08e §6；R443 09k §4.4",
    "○")
add("AF3-0017", "meaning",
    "PTP 测光模式：0x020000B1，4 值 [1,2,0,3] = 多重/中央加权/点/高光加权（值↔菜单 ○）",
    "PTP 测光模式：0x020000B1 取 4 值 [1,2,0,3]（实测，R379/97）；映射为多重/中央加权/点/高光加权仍为候选，值↔菜单顺序 ○",
    "annotate",
    "4 值本身有实测；菜单↔值映射无新增证据",
    "R379 ②；R97",
    "◇")
add("AF-0776", "meaning",
    "50/60Hz 检测结果消费链未静态钉死（○）：候选为 DriveInfo.eFlicker → 录音模式/快门防闪烁选择；以及 postboot1 自检错误码上报（FLICKER FREQ OVER/UNDER）",
    "50/60Hz 检测结果消费链仍未静态钉死 ○：候选 DriveInfo.eFlicker（打印/显示）→ 录音模式/快门防闪烁选择；postboot1 自检错误码 FLICKER FREQ OVER/UNDER 是另一条诊断链；两条都未与曝光量化闭环",
    "annotate",
    "本轮确认 eFlicker 仅进 DriveInfo 打印链（AWB2-0064），未找到快门/录音消费点",
    "08e §6；AWB2-0064；verify_misc.out.txt L18",
    "○")
add("AWB2-0022", "meaning",
    "AWB BM 层（awb_bm.c / awb_bm_task.c）：Awb_Bm_GetTemp 函数体 0x437A90；DivideColorZone/JudgeOutdoorish 名字槽 0x437A50/0x437A70；awb_bm_task.c 槽 0x438368/0x438558/0x438738。BM 统计→色温候选：0x437A90 起读 BM 结果结构并按 (Δ通道/Δ亮度) 做 Q16 斜率与截距，写回结果结构 +0x10/+0x14——这是 temp[2] 的上游来源之一；任务侧三处槽表明 BM 有独立 task",
    "AWB BM 层（awb_bm.c/awb_bm_task.c）：Awb_Bm_GetTemp 0x437A90；DivideColorZone/JudgeOutdoorish 名槽 0x437A50/0x437A70；awb_bm_task 槽 0x438368/0x438558/0x438738；0x437A90 读 BM 结果结构做 Q16 斜率/截距写回 +0x10/+0x14，是 temp[2] 上游之一；本轮未推翻，任务侧槽位仍支持独立 task",
    "annotate",
    "地址/槽位与既有反汇编一致；本轮未新增反证",
    "analysis/443-data/08e-awb/evidence/awb_ptr_hits.txt；awb_strings.txt",
    "◆")
add("AWB2-0029", "meaning",
    "AWB merge_bm 层（awb_merge_bm.c）：CalcCzStdDarkY / GetTemp / CalcSunsetColor / DivideColorZone / JudgeNightDarkCoef / JudgeSunsetColor；数据块 0x1CBB930(10×09) 等。夜景/日落/暗部合并层 6 个具名函数；配合 0x1CBB930 的 10×0x09 分区表，把 BM 统计按九宫/暗部再合并，输出的 temp 候选供 calc 层使用",
    "AWB merge_bm 层（awb_merge_bm.c）：6 个具名函数（CalcCzStdDarkY/GetTemp/CalcSunsetColor/DivideColorZone/JudgeNightDarkCoef/JudgeSunsetColor）；数据块 0x1CBB930（10×9）；把 BM 统计按九宫/暗部再合并，输出 temp 候选供 calc 层；本轮未推翻",
    "annotate",
    "与既有证据一致；无新增错误",
    "analysis/443-data/08e-awb/evidence/awb_ptr_hits.txt；awb_strings.txt",
    "◆")
add("AF4-0291", "meaning",
    "AF Info 总长 4936 B = 13 条 TLV × 8 B 头 + 载荷 4832 B；逐条长度 4+1264+350+16+2+2+64+2+2+2+3120+2+2 = 4832",
    "AF Info 总长 4936 B = 13 条 TLV × 8 B 头 + 载荷 4832 B；逐条 4+1264+350+16+2+2+64+2+2+2+3120+2+2=4832；5 份实测 dump 逐字节消费 4936/4936",
    "annotate",
    "用 5 份真机 dump 重算合计与逐条消费，13×8+4832=4936 完全闭合",
    "work/rmread/census/afinfo_0..2.bin、work/pdaf_verify/state/afinfo_0.bin、APSC_FHD60/afinfo_live.bin；analysis/443-data/09i-usb/evidence/afinfo_tlv.txt；R148/R182",
    "◆")
add("AF4-0295", "meaning",
    "AF Info 标签 0x01000013 = AFFace，载荷 350 B：人脸数据（头部 e8 03 e8 03 02 00 …，疑似坐标/尺寸/置信）",
    "AF Info 标签 0x01000013 = AFFace，载荷 350 B；实测 dump 头部 e8 03 e8 03 00 00…（u16=1000/1000，坐标/尺寸候选），部分样本为 e8 03 e8 03 03 00 ff ff…；350 B 内部布局/字段语义仍 ○",
    "annotate",
    "长度 350 与 tag 名由 5 份 dump + postboot5 schema 双证；载荷解析无新增证据，'疑似坐标/尺寸/置信' 保持 ○",
    "work/rmread/census/afinfo_0.bin 0x0504 TLV；analysis/443-data/09i-usb/evidence/afinfo_tlv.txt；R14 §2.3",
    "◇")
add("AF4-0305", "value", "0x0531（1329）", "0x2911（10513）", "fix",
    "当前 5 份 4936 B dump 的 0x133E 载荷均为 bytes 11 29（LE u16=0x2911=10513）；R148/R182 亦记 10513；R14 的 0x0531=1329 是旧样本/早期读数，已不可复现，应标注样本相关",
    "work/rmread/census/afinfo_0.bin @0x133E+8；work/pdaf_verify/state/afinfo_0.bin；afinfo_tlv.txt L16/35/54/73/92；R148 §PDAFFrameNum（0x2911=10513）；R182 L357",
    "◆")
add("AF4-0335", "meaning",
    "未决：AFS/AFC/MF 菜单值写进哪个字节未定；AF 主状态机只读翻译后的 cam+0xD38/cam+0xB92/cam+0xAA0/ctx+0x6F0",
    "未决 ○：AFS/AFC/MF 菜单值写进哪个字节仍未定；AF 主状态机只读翻译后的 cam+0xD38/cam+0xB92/cam+0xAA0/ctx+0x6F0；本轮未新增映射证据",
    "annotate",
    "未决项保持 ○",
    "R351 §3.4/§12（未确认 #1）",
    "○")
add("AF4-0336", "meaning",
    "未决：支持 AF 的镜头 ID/能力表未定位（0x2AB 只回 ID 不足以让 AF 任务创建）",
    "未决 ○：支持 AF 的镜头 ID/能力表未定位（0x2AB 只回 ID，合法 ID 区间判定 attached；不足以解释 AF 任务创建条件）；本轮静态搜索未命中该表",
    "annotate",
    "0x2AB/attached 链见 R226 §5.2/§7.2；能力表仍无地址",
    "R226 §5.2/§7.2；AF4-0283/0284",
    "○")
add("AF4-0295", "evidence", "R14 §2.3 实测；4936 B 总长核算见本目录对应行",
    "5 份真机 dump（work/rmread/census/afinfo_0..2.bin、work/pdaf_verify/state/afinfo_0.bin、APSC_FHD60/afinfo_live.bin）+ analysis/443-data/09i-usb/evidence/afinfo_tlv.txt；R14 §2.3",
    "annotate", "补齐可复现证据路径", "见上", "◇")

with io.open(OUT, "w", encoding="utf-8", newline="") as f:
    w = csv.DictWriter(f, fieldnames=["rid","field","old","new","action","reason","evidence","confidence"])
    w.writeheader(); w.writerows(R)
print("wrote", OUT, len(R), "rows")

# coverage check against ambiguous.csv WF07
import csv as _csv
amb = [r["rid"] for r in _csv.DictReader(io.open(r"work\audit\ambiguous.csv", encoding="utf-8-sig")) if r["wf"] == "WF07"]
covered = {r["rid"] for r in R}
missing = [x for x in amb if x not in covered]
print("WF07 ambiguous:", len(amb), "covered:", len(amb)-len(missing), "missing:", missing)
