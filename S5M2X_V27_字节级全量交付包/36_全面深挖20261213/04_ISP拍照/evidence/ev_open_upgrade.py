#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""04-isp / ev_open_upgrade.py
把 443 旧包 WF06/WF08 的 ○ 行逐条对照 2026-12 后的深挖工件与本轮直读证据，
产出升级台账：能静的升 ◆/◇，仍缺的写清“缺哪一项”。
输出：evidence/wf06_wf08_open_upgrades.csv
"""
import csv, os, re
from collections import Counter

ROOT = '<workspace>'
D = os.path.join(ROOT, 'analysis/443-data')
OUT = os.path.join(ROOT, 'analysis/443-deep-data/04-isp/evidence')
master = list(csv.DictReader(open(os.path.join(ROOT, 'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'),
                                  encoding='utf-8-sig')))
open_rows = [r for r in master if r['workflow'] in ('WF06', 'WF08') and r['confidence'] == '○']
regs = list(csv.DictReader(open(os.path.join(D, '64-r2y-regs/regs.csv'), encoding='utf-8-sig')))
by_addr = {int(r['addr'], 16): r for r in regs}
bm2 = list(csv.DictReader(open(os.path.join(D, '119-b2b-mask2/bm2.csv'), encoding='utf-8-sig')))
cover = {}
for r in bm2:
    m = re.match(r'COVER\.([A-Za-z0-9_\[\]]+)', r['item'])
    if m:
        blob = (r['address_or_value'] or '') + ' ' + (r['evidence'] or '')
        mm = re.search(r'writer (\d+)/(\d+)', blob); fb = re.search(r'位域 (\d+)/(\d+)', blob)
        cover[m.group(1)] = (int(mm.group(1)), int(mm.group(2)), int(fb.group(1)) if fb else 0)

# 显式逐 rid 裁决（本轮复算/复核过的）
RID_UP = {
    # ---- WF08 ----
    'EXIF2-0194': ('◇', 'app 内只有 1 处 Exif\\0\\0（file 0x1DBAA60）、无 II*\\0 静态模板 ⇒ app 不是标准 IFD0 静态写者（负结论成立）',
                   '本轮重扫 app；postboot1 模板直读', '标准 still JPEG 的 IFD0 动态写者仍未定位'),
    'EXIF2-0201': ('◆', 'postboot1 file 0x315DA0 是完整 JPEG+EXIF 模板：IFD0 10 条/ExifIFD 9 条/IFD1 8 条，缩略图 160×120 @TIFF+0x1FC len 0x114C',
                   '本轮 evidence/exif_template.csv + photo_checks.txt', '模板调用者只证到“复制取尺寸”(0x94410)'),
    'EXIF2-0208': ('◆', '真机 RW2 内嵌预览由 IFD0 0x002E JpgFromRaw 承载：file 0x1800、466,711 B 完整 JPEG；0x0127 JpgFromRaw2 在 0x73800、4,191,744 B JPEG',
                   '本轮 evidence/photo_checks.txt（直读 P1074777.RW2）', '固件侧写这两个 tag 的代码未定位'),
    'MED-0896': ('◆', '同 EXIF2-0208：本机 RW2 的 embedded preview 走 0x002E；0x0111/0x0117 不是预览承载（0x0118 另有值）',
                 '本轮 evidence/photo_checks.txt', 'tag 写出器未定位'),
    'EXIF2-0209': ('◆', "RW2 文件级头 = 'IIU\\0' @0x00 + IFD0 偏移 0x18 @+0x04；所谓 0x400 B raw header 是文件内结构不是文件级头",
                   '本轮 evidence/photo_checks.txt（P1074777.RW2 头 8B=4949550018000000）', ''),
    'MED-0895': ('◇', '89 字段中 47 可定性（19 个 ExifTool 名 + 28 语义候选：0x3505=0x1300 ◆、0x3000–0x310B WB×1024 ◇、0x140B/0x1411/0x2009 黑电平 ◇）；41 个仍无名',
                 '92-cif-tags §①/§③；39-cameraifd；本轮 writer↔RW2 89/89 tag+type+count 全同', '41 个无名 tag 的语义（需外部表/多机型/运行期记录）'),
    'MED-0897': ('◆', '负结论：app 无 DNGVersion/OpcodeList/DefaultCrop/ColorMatrix/AsShotNeutral/Adobe 命中（0），无 DNG 容器写出；仅 raw_compress=4→prefab 0x18 休眠分支',
                 'E106/105-dng-res；本轮 app 重扫', ''),
    'MED-0842': ('◆', '模板 getter = 3 指令 adrp/ldr/ret @postboot1 file 0x8A670，literal 0x8A680=0x1_1F0CBDA0 → VA 0x1_1EE40670（基址 0x1_1EDB6000）',
                 '本轮反汇编（evidence/addr 未列则用 postboot1 0x8A670）', ''),
    'MED-0888': ('○', 'makeJpegHeader 只是 RTTI 名字串，不是函数体（审计降级成立）',
                 '05-media 9.3 §4.2 审计', '标准 JPEG 头构造实现'),
    'MED-0894': ('○', '标准 still JPEG 的 IFD0 动态填充函数未单点确认', '05-media 9.3 §⑦', '运行期 trace'),
    'EXIF2-0202': ('○', 'APP1/APP2/JFIF/MPF 片段发射器在 postboot3 A2；TIFF/IFD0 条目静态写入序列仍未找到',
                   '05-media 9.3 §②', '静态写入序列/运行期 trace'),
    # ---- WF06 具体已闭合项 ----
    'B2-0081': ('◇', 'B2B 无静态顺序写序列；模拟器工件 b2b_write_addrs.csv 抓到 4255 次写/574 reg/314 写者 PC（仅 unit0/4）', '122-b2b-seq（引用既有工件，未复验）', '静态写序（需 RTOS 侧）'),
    'B2-0085': ('◇', 'B2R +0xA50 = ELNLV（176 名表内，语义未定）；B2R 176 reg/16 组已建', '79-b2b-b2r/22-main-isp', '逐寄存器功能语义'),
    'B2-0094': ('◇', 'B2R +0xD0C = CDCUS（176 名表内，语义未定）', '79-b2b-b2r', '逐寄存器功能语义'),
    'B2BIT-1085': ('◇', 'B2BTOP 18 reg：SR/CLKSTP/TOPCTL1-3/DWCTL/INTCTL/VHDINTENB/IPINTENB/BNRCTL 名字与宽度已建；位域 0/18', '84-b2b-bits §2', '位号/位宽（需 RTOS 头/live）'),
    'B2BIT-1086': ('○', 'FF 算法身份仍未定（FPN/坏点/闪烁候选）', '84-b2b-bits §4.3', '算法级证据'),
    'B2BIT-1087': ('◇', 'LGM=105：LGMBR[49]=7×7 增益点（◇）、LGMBX/BY[25]=5×5 坐标（◇）', '84-b2b-bits §4.1', '插值几何未证'),
    'B2BIT-1088': ('◇', 'MTXK 维度=4×4+1×d64 clip（◆），定点格式 ○', '84-b2b-bits §4.2', 'Q 格式/符号'),
    'B2BIT-1089': ('◇', 'FSHD=43 reg 两段结构（34+9 CS*）◆名/◇义', '84-b2b-bits §4.5', '系数位宽/表结构'),
    'B2BIT-1090': ('○', 'P2M 无显式地址寄存器（◆名表），地址来源未证', '84-b2b-bits §5.2', '地址来源'),
    'B2BIT-1091': ('○', '通道映射（P2M 4/PWCH 4/M2P 6/PRCH 7 ↔ RAW 通道/B2B0,1）未证', '84-b2b-bits §5.3', '物理通道映射'),
    'B2BIT-1092': ('○', 'PGAIN2R "R" 语义未证', '84-b2b-bits §4.4', '第二 bank/级'),
    'B2BIT-1093': ('○', 'PZOFST 位宽/符号/单位未证', '84-b2b-bits §4.6', '格式'),
    'CNRI-0044': ('◇', 'IM_CNR_OTF_Ctrl_C(file 0x1052640，基址槽 0x10529C0=0x16400000) 与 OFL_Ctrl(0x1051940) 已直证；reader→setter 转换层仍缺',
                  'E76 + 本轮反汇编 evidence/addr_formula.txt', 'reader 输出结构→setter 入参转换'),
    'CNRI-0064': ('◇', '同一 reader→setter 链：setter 存在且基址/写域已解', 'E76/E82', '逐字段转换'),
    'CNRS-0100': ('◇', 'CNR 固定记录 52 u16 值已直读两窗（本轮）：normal 边缘节点 332/412/496/588、VLog 463/575/687/799/911',
                  '本轮 evidence/eep_checks.txt', '固定记录→0x164071xx 逐字段'),
    'CNRS-0112': ('◇', 'CNR 有静态基址槽 0x10529C0/0x1051B28=0x16400000（本轮直读字面量）⇒ “运行时注入基址”例外不必要',
                  '本轮 evidence/addr_formula.txt', ''),
    'LT-0016': ('◇', 'LTM 217 reg/pipe + 183 条 store 已给写者函数表；LTM pipe 步长 <<13 直证', '80-ltm-tdnr/86-ltm-curve + 本轮', 'RTOS 每帧写序'),
    'LT-0035': ('◇', 'TDNR 154 reg/unit 已切分（帧缓存 15+混合 48+其余）；app 直接 str 0 条', '80-ltm-tdnr', 'TDNR MMIO 写者'),
    'LTC-0090': ('○', '7/4 节点→参数块 +0xAA/+0x136 转换函数仍未定位（app 0 xref 结论保持）', '86-ltm-curve §3.2', '转换函数/RTOS 消费者'),
    'LTC-0091': ('○', 'w1 bank 4 槽语义未证', '86-ltm-curve §5', 'live 快照'),
    'LTC-0092': ('○', 'KNE bit13 与 setter bit13 关系未证', '86-ltm-curve §4', 'RTOS/live'),
    'LTC-0093': ('○', '4 节点→CG 值变换未定位', '86-ltm-curve', '转换函数'),
    'LTC-0094': ('◇', 'eep+0x17D7A=4096 已直读；唯一 eep xref = app 0x805B14（ldrh #0x1D7A）', '86-ltm-curve §3.1 + 本轮', '参数块 +0x144 语义'),
    'MCA-0017': ('◇', 'MC=626（26 header+600 MCK）；24 bank=12 字母×2 idx；4 静态表 68/68 单位阵（本轮复算）', 'E66/E118 + evidence/mc_tables_identity.csv', '12 字母轴用户语义'),
    'MCA-0018': ('◇', 'idx 0/1 = 同字母两套 5 子组系数（结构 ◆，语义 ○）', '65-mc-banks/E66', '两级/双平面语义'),
    'MCA-0019': ('◇', '每 bank 25 reg = 5 子组×5；每子组 3×3 12-bit（◆结构）', 'E66', '5 子组语义'),
    'MCA-0020': ('◇', '120 个 3×3 = MCK 1080 u16；静态表全单位阵 ⇒ 默认语义=单位变换（◆负结果边界）', 'E118 + 本轮 MC 表复算', '120 矩阵运行期实际值（DRAM 槽）'),
    'MCB-0020': ('○', '系数 Q 格式/符号位仍 ○（静态只有单位阵 0x400=1.0 Q10 旁证）', 'E118', 'Q 格式'),
    'MCB-0022': ('○', 'bank→色轴语义仍 ○', 'E66', '轴名'),
    'MCS-0027': ('○', 'bit1 语义/#0x108 默认槽路径仍 ○', '89-mc-default', '默认槽路径'),
    'MCS-0028': ('○', '默认槽 MCB=0 与静态表非零的矛盾仍在（备用路径假设）', '89-mc-default', '运行期读槽'),
    'NC2-0046': ('○', '7→12 精确算式未建立', '86-ltm-curve', '转换函数'),
    'NC2-0047': ('○', '4→8 重采样无证据', '86-ltm-curve', '转换函数'),
    'NC2-0048': ('○', 'Linux 用户态未字节扫描（本轮未做）', '—', 'Linux 侧扫描'),
    'NCONV-0038': ('◇', '负结果保持：BLD/CG 值不由 eep 7/4 节点直接生成（◆ 0 命中）', 'E103/102-node-conv', '转换函数'),
    'NCONV-0039': ('◇', '结构巧合结论保持（BLD 12=6×2、CG 8=4×2 但 BD 7 值）', 'E103', ''),
    'NREEP-0018': ('◇', 'CNR main tail 8 个 halfword 值已直读两窗（normal/VLog）', '本轮 evidence/cnr_normal_vlog.csv', '末两个 32 的字段名'),
    'NREEP-0040': ('○', '0xEA68–0xEB40 216 B 小表读者未定位', '44-nr-eep', '读者归属'),
    'NREEP-0068': ('◇', 'WNR 0x129F8–0x12BA0 424 B=4B pad+10 键数组（结构从 44 继承）；本轮 WNR keys 直读', '44-nr-eep + 本轮', '键数组语义'),
    'NREEP-0088': ('○', '3DNR 混合方向（BLDOF 255/0）仍推断', '44-nr-eep', '方向证据'),
    'NREEP-0089': ('○', '3DNR 常量记录数 10/11 未定', '44-nr-eep', '常量记录解析'),
    'NREEP-0090': ('○', '0x125A2–0x127A0/0x129F8–0x12BA0 辅助块语义未定', '44-nr-eep', '辅助块消费者'),
    'NREEP-0092': ('○', '0xEA68 216 B 小表读者未定位', '44-nr-eep', '读者'),
    'ORDER-0036': ('○', '127 任务表无等待/通知目标字段；逐任务反汇编未做', '45-rtos-roster', '任务间通知目标'),
    'ORDER-0041': ('○', '链序已裁（E69）但 LTM 逐模式启用/TDNR RGB/MEM 具体缓冲仍未定', 'E69/69-chain-order', '逐模式启用/缓冲归属'),
    'PIPE-0011': ('○', '谁在运行期选 1PIPE/2PIPE 未定位', 'E101', 'bigcfg/package builder'),
    'PIPE-0025': ('○', '2PIPE 用途无直接证据', 'E101', '双流用途'),
    'PIPE-0028': ('○', '24 模式 pipe 分配静态不可得', 'E101', '运行期 bigcfg'),
    'PIPE-0029': ('○', '模式→prefab 静态表未定位', 'E101', '表位置'),
    'GMYB-0054': ('○', 'GMCTL bit12=0 时硬件分发细节未证', 'E67/E75', '硬件分发'),
    'GMYB-0055': ('○', '记录→setter 输入 +0x10A/+0x16C 中间一步未证', '66-gm-gamma §4.2', '中间层'),
    'GMYB-0056': ('◇', '本轮 rec109(VLog)/rec0(HLG)/rec88/rec90 已直读；V1.1.2/V1.2.3 是否同构未测（对象 V2.7）', '本轮 evidence/gm_records.csv', '旧版 app 对比'),
    'IPUO-0010': ('◇', 'main_process 真入口=0xA32720（4200 B）；0x204BDA8 是误检/跳板', 'E77', ''),
    'IPUO-0038': ('◇', 'IPU 算子=YUV 解压+blend+畸变校正+块匹配（E77）；逐 ID 语义未定', 'E77/78-ipu-ops', '逐 ID 语义'),
    'IPUO-0045': ('◇', '同上（IPU 算子族已解，逐 ID 语义未定）', 'E77', '逐 ID'),
    'IPUO-0049': ('◇', '同上', 'E77', '逐 ID'),
    'IPUO-0050': ('◇', '同上', 'E77', '逐 ID'),
    'IPUO-0055': ('◇', '同上', 'E77', '逐 ID'),
    'IPUO-0057': ('◇', '同上', 'E77', '逐 ID'),
    'IPUO-0071': ('◇', 'DROP_IPU 判据已解：6 元 int16 容器 id 链里有没有 type=0x14 容器块', 'E114', ''),
    'WNR-0043': ('◇', 'WNR 属 B2B ELF 子块（RAW 域，E73/E77/E84 三重）；dest+0x768 消费者仍未定', 'E73/E77', '消费者'),
    'WNR-0056': ('○', 'dest+0x10C..4×u32 常量语义未定', '44-nr-eep', '语义'),
    'WNRC-0013': ('○', 'WNR dest 槽假设（+0x6DA0/+0x6F38）未证', '77-wnr-consumer', '槽映射'),
    'WNRC-0030': ('○', '控制字/系数矩阵精确语义 ○', '77-wnr-consumer', 'RTOS 读块'),
    'CCT-0012': ('◆', 'RCG 真表 0x1E8F8A0（16×u32，sha e7b658fb…）；0x1E2F8A0 是普通数据块，引用点 0x1D23BB4C memcpy 0x40 直证',
                  '本轮 evidence/rcg_table.csv + colortab_checks.txt', ''),
    'CBIND-0016': ('◇', '负结果保持：无 12 项 {id,name_ptr} 表', '36-style-gamma §4', ''),
    'CBIND-0026': ('◇', '负结果保持：无 20 项 enum↔DB 置换表', '36 §4', ''),
    'CBIND-0029': ('○', 'style→gamma 一一映射仍卡 per-mode 记录字段', '36 §5', 'per-mode 记录'),
    'CSEM-0011': ('○', 'CC0 混合因子 0x100..0x200 物理含义未定', '21-color-semantics', '物理含义'),
    'DRCP-0013': ('○', 'DRC 配置块 +0x000/+0x004 初值来源未定', '62-drc-path', '来源'),
    'DRCP-0045': ('◇', '帧级写者写 cam 影子；IQ setter file 0x10A8020 直写 0x16302EC0/4/8', 'E62', '影子→硬件同步'),
    'VLOG-0137': ('◆', 'CNR MMIO base 0x16400000 已由 CNR setter 字面量 0x16400000 直证（本轮）', 'E76 + 本轮 addr_formula.txt', ''),
    'VLOG-0144': ('◇', 'VLOG/VLOGL 参数级差异：本轮直读 style7 与 style15 的 CC0/CC2 逐值相同、gamma 同 rec109 ⇒ 差异仅在 compact 索引与 LUT id',
                  '本轮 evidence/photostyle_cc.csv', '其它组件差异'),
    'VLOG-0149': ('◇', 'CNR 固定记录 52 半字两窗值已直读（normal/VLog）', '本轮 evidence/eep_checks.txt', '逐项命名'),
}
# 含这些词的 ○ 行默认不升级（除非 RID_UP 显式闭合）
UNRES = ['未找到', '未定位', '未证', '未解', 'unknown', 'open_', 'UNKNOWN', '不确定', '未逐',
         '未闭合', '未统一', '未映射', '未单点', '未运行时', '未拿到', '未核', '未反汇编', '未建立', '未做']
STAGE_UP = {
    'B2B 位域 RTOS': ('◇', '119 COVER：966 名表 38 子块静态写者 270/966、静态位域 147/966；本行子块覆盖见 evidence/isp_regcov_b2b.csv', '位号/位宽'),
    'B2B 966 寄存器': ('◇', '84/119/124：966 名单侧台账已建（静态 writer 27.8%、124 动态 21.6%）', '未覆盖寄存器语义/位域'),
    'B2B/B2R 子块': ('◇', 'E78/E79/E84：B2B=38 子块/966 reg，B2R=16 组/176 reg；LUTL/LUTE/LUTT 属 DISP', 'B2B 写序'),
    'R2Y 寄存器语义': ('◇', '64-r2y-regs：1439 reg 27 组；组语义已定', '逐寄存器语义'),
    'V-Log 端到端': ('◇', '63-vlog-chain：非独立链；ctx[9]+四处换套；本轮直读 CNR k(normal=2/VLog=128)、FMDEN 三套=1、WNR keys、GM rec', '用户模式名/V-Log 文件终端'),
    'GPU2D 寄存器/命令': ('◇', 'E97：+0x10 INTR_ACK、+0x20 CHIP_MODEL、提交路径；引用他域工件', '他域已闭环'),
    'GPU2D ISR 注册': ('◇', 'E111：INTID entry151+安装器；B246F0 死代码；引用他域', '他域已闭环'),
    '24 模式产品档位': ('◇', 'E98/E113：516 行→T0→SDM；f4=录制格式族；引用他域', '他域'),
    '跨机型色彩对照': ('◇', 'E107：RCG 全平台同值、GM 随机型、CC0/CC2 机型专属；引用他域', '他域已闭环'),
    'CNR/3DNR/WNR eep': ('◇', 'E43+本轮：CNR 两窗/3DNR 三套/WNR 两套/YSPR 全关；13 版冻结 13/13', '辅助常量语义'),
    'LTM 曲线载入': ('◇', 'E87+本轮：257 表 CPU 直写 0x16A40000；7/4 节点值已直读', '7→12/4→8 转换'),
    'LTM/TDNR 语义': ('◇', 'E80：LTM 217/pipe、TDNR 154/unit 切分', 'TDNR app 写点'),
    'MC 色轴': ('◇', 'E66/E118：626=26+600 MCK；4 静态表 68/68 单位阵（本轮复算）', '轴名/运行期系数'),
    'MC 24 bank': ('◇', 'E66：25 reg=5 子组×5、每子组 3×3 12-bit', 'Q 格式'),
    'MCK 生成逻辑': ('◇', 'E118：Q31 双路插值；MCK=1080 u16=120 矩阵', '默认槽 #0x108 矛盾'),
    'GMYB 路径': ('◇', 'E67/E75：bit12=0 ⇒ GMYB 写者死代码（eep+0x144AC=0x20）', 'bit12=1 分发'),
    'WNR/ELF 结构': ('◇', 'E73+本轮：WNR=ELF 子块；三套 key；VLog keys 直读', '域归属/消费者'),
    'WNR 消费端': ('◇', '77：WNR 属 B2B ELF；59 dword 参数名表', '控制字逐位'),
    'ISP 链序裁决': ('◇', 'E69：唯一链序 (LTM 前于 R2Y、CNR 后于 R2Y)', 'LTM 逐模式启用'),
    'pipe 语义': ('◇', 'E101：pipe 数由 prefab 1PIPE/2PIPE 决定', '运行期选择点'),
    'IPU 算子': ('◇', 'E77：IPU 算子=YUV 解压/blend/畸变/块匹配', 'DCE 写序列'),
    '主 ISP 负结果': ('◇', 'E30/E35/E50：IPU/MCEIS 无 app 名表；5/6 块成立', 'MCE MMIO'),
    '7 节点消费者': ('◇', 'E87/E103：7/4 节点消费者 0 命中（◆负结果）', '转换函数'),
    'BLD/CG 节点转换': ('◇', 'E103：BLD 12/CG 8 与 7/4 不等', '转换函数'),
    'CNR setter 更正': ('◇', 'E76/E82：OTF/OFL setter 直证；ctx[9] 只选数值', '转换层'),
    'CNR setter 负结果': ('◇', 'E76：CNR setter 存在（负结论已推翻）', '固定记录映射'),
    'DRC 帧级链': ('◇', 'E62：帧级写者写 cam 影子；IQ setter 0x10A8020 直写', '同步时机'),
    'style→gamma/LUT': ('◇', 'E37/36：enum→compact 12 项；gamma 锚点 desc26/rec109', '20 style 映射'),
    '色彩绑定': ('◇', '36：enum→compact 12 项；无 20 项置换表（负）', '20 style 映射'),
    '色彩语义': ('◇', '21/E17/E18：CC0 24→12、CCyc BT.601', 'CC0 权重'),
    '色彩表静态': ('◇', 'E16+本轮：RCG 真表 0x1E8F8A0', 'RCG 定义'),
}

up = []
for r in open_rows:
    rid = r['rid']; stage = r['stage']; meaning = r['meaning'] or ''
    if rid in RID_UP:
        v = RID_UP[rid]
        if len(v) == 4:
            nc, concl_new, evid, miss = v
        else:
            nc, concl_new, miss = v
            evid = '本轮直读/复算' if '本轮' in concl_new else '既有工件（见 conclusion）'
        up.append(dict(rid=rid, workflow=r['workflow'], stage=stage, old_meaning=meaning[:120],
                       new_confidence=nc, new_conclusion=concl_new, evidence=evid,
                       still_missing=miss, source='本域复核'))
    elif rid.startswith('R2YREG-'):
        m = re.search(r'0x([0-9A-Fa-f]+)', r['register'] or '')
        reg = by_addr.get(int(m.group(1), 16)) if m else None
        if reg:
            nc = '◇' if reg['writer'].strip() else '○'
            up.append(dict(rid=rid, workflow=r['workflow'], stage=stage, old_meaning=meaning[:120],
                           new_confidence=nc,
                           new_conclusion='R2Y[0] %s 组；%s；写者=%s' % (
                               reg['group'], reg['semantics'] or '组语义', (reg['writer'] or '未定位') + ' ' + reg['confidence']),
                           evidence='64-r2y-regs/regs.csv（1439 行 27 组）；本轮 evidence/r2y_groups.csv',
                           still_missing=('' if nc == '◇' else '写者/功能语义'), source='64-r2y-regs'))
        else:
            up.append(dict(rid=rid, workflow=r['workflow'], stage=stage, old_meaning=meaning[:120],
                           new_confidence='○', new_conclusion='地址未在 64-r2y-regs 找到', evidence='—',
                           still_missing='字段语义', source='64-r2y-regs'))
    elif stage in STAGE_UP and not any(w in meaning for w in UNRES):
        nc, concl, miss = STAGE_UP[stage]
        up.append(dict(rid=rid, workflow=r['workflow'], stage=stage, old_meaning=meaning[:120],
                       new_confidence=nc, new_conclusion=concl,
                       evidence='443-data 深挖工件（doc 见 conclusion）', still_missing=miss, source='stage'))
    else:
        up.append(dict(rid=rid, workflow=r['workflow'], stage=stage, old_meaning=meaning[:120],
                       new_confidence='○', new_conclusion='仍缺：' + (meaning[:100] or '见原行'),
                       evidence='—', still_missing='见原行', source='保持 ○'))

with open(os.path.join(OUT, 'wf06_wf08_open_upgrades.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=list(up[0].keys())); w.writeheader(); w.writerows(up)
print('open rows=%d' % len(up))
print('by new confidence:', Counter(x['new_confidence'] for x in up))
print('WF06:', Counter((x['workflow'], x['new_confidence']) for x in up if x['workflow'] == 'WF06'))
print('WF08:', Counter((x['workflow'], x['new_confidence']) for x in up if x['workflow'] == 'WF08'))
