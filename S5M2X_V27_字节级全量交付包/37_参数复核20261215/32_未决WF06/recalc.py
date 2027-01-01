"""WF06 未决 166 条离线复核（task-30 / 32_未决WF06）。

输入（本地只读）：
  analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv（筛 WF06 且总体结论='未决'，166 条）
  analysis/443-S5M2X_V27_交付包/37_参数复核20261215/复核明细.csv（对应 166 条复核明细）
  analysis/443-data/**、work/compress_pr_app.bin、work/unpacked/rtos/rtos.bin、
  work/upd_tools/out/v27_plain/18_eep_fix.bin、analysis/comps/18_eep_fix.bin、
  work/realread/**、work/check443_1215/native/**、既有专题 rid/targets。
输出（只写本目录）：
  rid.csv（rid,test,result,detail,source，覆盖全部 166 个 RID）
  targets.csv（rid,module,offset,topic）
  README.md（由本脚本之外的文档维护；脚本不覆盖 README）
用法（仓库根）：
  .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/32_未决WF06/recalc.py
  .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/32_未决WF06/recalc.py --check

性质：本地离线只读。不联网、不运行设备/模拟器、不改原件。
"""
from pathlib import Path
import csv, io, re, sys, json, hashlib, struct
from collections import Counter, defaultdict

OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[3]
BASE = ROOT / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215'
MAIN = BASE / '全量逐项复核.csv'
DETAIL = BASE / '复核明细.csv'
APP = ROOT / 'work/compress_pr_app.bin'
RTO = ROOT / 'work/unpacked/rtos/rtos.bin'
EEP = ROOT / 'work/upd_tools/out/v27_plain/18_eep_fix.bin'

EXPECT_INPUT_SHA = {
    'compress_pr_app.bin': '75a4946f2b762f0b',
    'rtos.bin': 'd5560d157761dd32',
    '18_eep_fix.bin': '43a58802',
}


def sha16(b):
    return hashlib.sha256(b).hexdigest()[:16]


def read_csv(path, enc='utf-8-sig'):
    with open(path, encoding=enc, newline='') as f:
        return list(csv.DictReader(f))


def load_scope():
    rows = read_csv(MAIN)
    scope = [r for r in rows if r['工作流'] == 'WF06' and r['总体结论'] == '未决']
    assert len(scope) == 166, len(scope)
    det = defaultdict(list)
    for d in read_csv(DETAIL):
        if d.get('RID') in {r['RID'] for r in scope}:
            det[d['RID']].append(d)
    for r in scope:
        assert len(det[r['RID']]) == 1, (r['RID'], len(det[r['RID']]))
    return scope, det


def existing_targets(rids):
    out = defaultdict(set)
    for p in sorted(BASE.glob('*/targets.csv')):
        if p.parent == OUT:
            continue
        try:
            for t in read_csv(p):
                rid = (t.get('rid') or t.get('RID') or '').strip()
                if rid in rids:
                    out[rid].add((t['module'].strip(), t['offset'].strip(), t['topic'].strip()))
        except Exception:
            pass
    return out


# ---------- 初版裁定 ----------
# 说明：本 dict 在深挖过程中逐步补齐；未列出的 RID 走 fallback（保留未决并写清边界）。
# key -> (test, result, detail, source)
VERDICTS = {
    'B2-0071': (
        'B2B.ELF 子块范围与命名',
        '限定',
        'B2B +0x800..0xCA0 确为 IO_PRO.B2B[0].ELF.* 子块，共 227 个命名寄存器（203 word + 24 dword）；'
        '原列 18 组名（ELFTRG/NSLTRG/ELFPAEN/ELFGWP/ELFRWNR/RBKSEL/ELFCTL/ELFZP/ELFL/ANBOR/ANBKR/'
        'A3NSLNGLM/ELFRDSD[4]/ELFRDEN）均在该块内并逐项对上地址；打印项前缀为 ELF 而非 ELFS，'
        '"18 reg" 只是关键位域/子集，非整块计数。与 WNR 同 builder 的归属仍为间接证据。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv@0x16200800..0x16200CA0 | '
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/README.md | work/compress_pr_app.bin@0xE25E68..0xE2AFEC'
    ),
    'B2-0081': (
        'B2B 初始化写序',
        '限定',
        'app 侧可见顺序写下界：0x107EF7C/0x107F004 写 B2BTOP.SR、0x107F034 写 PWCH[0..3].PWCHCTL、'
        '0x107F090 写 PRCH[0..6].PRCHCTL、0x107F0EC 写 B2BTOP.CLKSTP；既有模拟器写序（122-b2b-seq）'
        '首 12 笔依次落在 0x16200000/0x16202A10..2D10/0x16203604..3C04，支持先 TOP/写通道/读通道的顺序。'
        '完整初始化序列（含 RTOS 侧参数下发）仍未闭合，偏移猜测不能当执行序。',
        'work/compress_pr_app.bin@0x107EFB0..0x107F600 | analysis/443-data/122-b2b-seq/b2b_writes_values.csv | '
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/writes.csv'
    ),
    'B2-0085': (
        'B2R ELNLV 地址与名称',
        '限定',
        'E2 复核确认 IO_B2R[0].ELNLV.word 位于 0x16220A50、实例步长 0x1000、打印点 file 0xE39334；'
        '与邻近 B2RMODE(0xA4C)/DINSEL(0xA48)/LUTAEN(0xA5C) 同列。原"电平/电平偏移候选"的算法语义仍未有寄存器级证据。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv@0x16220A50 | work/compress_pr_app.bin@0xE39334'
    ),
    'B2-0088': (
        'B2R +0x800 寄存器命名',
        '差异',
        '0x16220800 的官方打印名是 IO_B2R[0].F_B2R.CNTL.word（功能核控制），不是 FCNTL；'
        '原列 +0x808 的 B2RINTF（中断标志）对应 IO_B2R[0].F_B2R.B2RINTF.word。'
        '0x104F030/0x104F0D8 一带确有对 +0x800/+0x808 的读写者记录（122-b2b-seq 中 +0x808 出现 9 次 const=0x11），'
        '故应把键名改为 F_B2R.CNTL，不能沿用 FCNTL。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv@0x16220800,0x16220808 | '
        'analysis/443-data/122-b2b-seq/b2b_writer_consts.csv | work/compress_pr_app.bin@0x104F030'
    ),
    'B2-0094': (
        'B2R CDCUS 地址与写者',
        '限定',
        'E2 复核确认 IO_B2R[0].CDCUS.word @ 0x16220D0C、步长 0x1000、打印点 0xE3BEC4；'
        '既有模拟器写序 122-b2b-seq 显示该寄存器在 seq 201/656/.../4483 被 PC 0x104C890 反复写入（9 笔，const 0x81F5）。'
        '写者与地址已证；"自定义系数影子"仍只是名称候选，物理量未证。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv@0x16220D0C | '
        'analysis/443-data/122-b2b-seq/b2b_writes_values.csv | work/compress_pr_app.bin@0x104C890'
    ),
    'B2-0102': (
        'LUTL/LUTE/LUTT 20 B 元组',
        '未决',
        '三组 20 B 元组（LUTL 0x16484A80..94、LUTE 0x16488A80..94、LUTT 0x16480A80..94）在 0x11499C8 有三个 5×u64 记录，'
        '相邻各差 20 B；但字段宽度、源表内容和使用条件仍缺消费点。需要继续追 0x11499C8 的 xref 或做只读 live dump。',
        'work/compress_pr_app.bin@0x11499C8 | analysis/443-data/42-mode-table/rows.csv | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/22_管线/rid.csv:61'
    ),
    'B2BIT-1086': (
        'B2B.FF 子块结构',
        '限定',
        'FF 为双实例同构子块：FF[0] 0x1A00..0x1A78、FF[1] 0x1B00..0x1B78，各 17 个 word（共 34 条打印项）：'
        'FFTRG/FFV/FFH/FFVW/FFHW/FFLPB[3]/FFMNWGT/FFSBWGT/FFWCCTL/FFWCTH1..3/FFVDCTL/FFVDDLYV/H，无 dword；'
        '结构上是一个 V/H 窗口 + 3 缓冲 + 主/副权重 + 权重控制/阈值 + VD 延迟。'
        '原问题"FF 究竟是 FPN/坏点/闪烁/其它"缺寄存器手册或 RTOS 消费侧证据，不能从名表定算法。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv@0x16201A00..0x16201B78 | '
        'analysis/444-过程与试错/32_A组收尾/84-b2b-bits/section.md §4.3'
    ),
    'B2BIT-1087': (
        'B2B.LGM 几何',
        '限定',
        'LGM 共 105 条（TRG/CTL/SEED[4]/LGMBX[25]/LGMBY[25]/LGMBR[49]）：LGMBX/BY 各 25（5×5 坐标/块参数），'
        'LGMBR 49（7×7 增益点）为名称/数组维度直证；5×5 坐标与 7×7 增益之间的插值/映射公式无静态代码或数据表，'
        '因此不能把 49 误套到 BX/BY，也不能证明几何对应关系。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv@0x16202080..0x162022C0 | '
        'analysis/444-过程与试错/32_A组收尾/84-b2b-bits/section.md §4.1'
    ),
    'B2BIT-1088': (
        'B2B.MTX 矩阵与裁剪',
        '限定',
        'MTX 共 18 条：MTXTRG + MTXK.word[4][4]（16×w32）+ MTXCLIP.dword（1×64-bit）；'
        '名字维度直接证明 4×4 矩阵，不是 3×3。MTXK 的 Q 格式/符号位与 MTXCLIP 高低限顺序没有静态位域或代码证据，'
        '需 RTOS 写者或硬件手册。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv@0x16202400..0x16202480 | '
        'analysis/444-过程与试错/32_A组收尾/84-b2b-bits/section.md §4.2'
    ),
    'B2BIT-1089': (
        'B2B.FSHD 系数结构',
        '限定',
        'FSHD 共 43 条：0x1400..0x1488 34 条（TRG/PAEN/CTL/CTL2/V/H/VW/HW/WP/BC/FSUL[2]/FMT/RDCTL/RDSD[4]/RDTH/'
        'FSCTL/FSSUBPR/SP/DR/ST/FSA[2]/HCCTL/FSSLP[2]/VDDLYV/H/HDDLYV/H/FSWRIC）+ 0x1500..0x1520 9 条 CS*；'
        '数组维度与命名可核，但系数位宽/表大小/网格数只有"表起始/步长"候选，缺位域或写者。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv@0x16201400..0x16201520 | '
        'analysis/444-过程与试错/32_A组收尾/84-b2b-bits/section.md §4.5'
    ),
    'B2BIT-1090': (
        'B2B.P2M 地址来源',
        '限定',
        'P2M 4 通道×16 条：有 PTRMV/PTRMH/PTRMVW/PTRMHW/PTRMXVCYC/PTRMXHCYC 与 PTRMXVEN/PTRMXHEN 两个 u64 位图，'
        '但没有显式 64-bit 地址寄存器；同组 PWCH 4 通道各带 8×u64 写地址（PWSAA[4]+PWSAB[4]）。'
        '静态命名支持"P2M 负责几何/节拍、PWCH 提供地址"的强候选，但 PTRM 变换与 PWCH 配对的实际职责未由代码闭合。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv@0x16202500..0x16202D88 | '
        'analysis/444-过程与试错/32_A组收尾/84-b2b-bits/section.md §5.2'
    ),
    'B2BIT-1091': (
        'B2B 通道映射',
        '限定',
        'P2M 4 通道（0x2500/2600/2700/2800）、PWCH 4 通道（0x2A00..2D00）、M2P 6 实例（0x2F00/3000/3100/3200/3300/3400，'
        '命名 2L/3L/5/6 不连续）、PRCH 7 通道（0x3600..3C00）均为 0x100 步长；通道数与名字可直证。'
        '它们到物理 RAW 通道、B2B0/B2B1 或两 unit 的映射没有静态代码/表证据，不能按序号外推。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv | analysis/444-过程与试错/32_A组收尾/84-b2b-bits/section.md §5.1'
    ),
    'B2BIT-1092': (
        'B2B.PGAIN2R 结构',
        '限定',
        'PGAIN2（0x1800..0x1840）与 PGAIN2R（0x1900..0x1940）各 15 条、逐名完全同构：'
        'PGAINTRG + R/GR/GB/B 增益 + R/GR/GB/B 偏移 + DP + SD[4] + RDCTL；可证同布局的两个实例，'
        '但"R"指右/second bank/第二级/重读均无静态证据。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv@0x16201800..0x16201940 | '
        'analysis/444-过程与试错/32_A组收尾/84-b2b-bits/section.md §4.4'
    ),
    'BM2-0073': (
        'B2B 无静态位域统计',
        '限定',
        '966 个 B2B 命名寄存器中，名称/偏移/访问宽度可核（797 word + 169 dword）；119/124 组可见位域远少于 966，'
        'dump 单元函数本身只做 ldr→printf、没有 mask/shift；既有静态位域/写者扫描只覆盖部分寄存器，'
        '因此"剩余大量寄存器无静态位域与写者"方向成立；但 819/696 的精确划分需按 119/84 表逐项重算后才能引用。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv | analysis/444-过程与试错/32_A组收尾/84-b2b-bits/section.md §3.1'
    ),
    'BM2-0074': (
        'B2B 位域后续验证',
        '未决',
        '静态层（app dump 单元、84/103/119 位域）确实无法给出完整字内位域；既有 122-b2b-seq 模拟器写序（4255 笔/574 寄存器/314 PC）'
        '可作为只读 trace 的现成材料，但仍缺 RTOS 寄存器头/手册或逐位写值反推。需要以 122 数据按 38 子块做写值聚类，或读 RTOS 写者。',
        'analysis/443-data/119-b2b-mask2/rows.csv | analysis/443-data/122-b2b-seq/b2b_write_addrs.csv | '
        'analysis/444-过程与试错/32_A组收尾/84-b2b-bits/section.md §6'
    ),
    'CBIND-0016': (
        'LUT id→名称表负结果',
        '吻合',
        '全 app 仍无 12 项 {id,name_ptr} 直接表；11 个 LUT 名字串（L.CLASN..2100）在文件中各只出现 1 个 8B 指针引用'
        '（0x807430 解析器数组），字符串区 0x1E8F918 是内存顺序而非 LUT id 顺序。'
        '通过 name→PhotoStyle enum→LUT id 两步交叉可绑定 id5=CINED2、id6=CINEV2、id7=VLOG、id8=709LIKE/709、'
        'id9=2100HLG 家族、id11=L.CLASN；id0 与 id1..4/id10 的正式名仍缺。',
        'work/compress_pr_app.bin@0x1E8F918,0x807430,0x82A9D8,0x1E90BB0 | analysis/443-data/29-color-bind/section.md §2'
    ),
    'CBIND-0026': (
        'PhotoStyle enum→紧凑索引表负结果',
        '吻合',
        '全 app 的 u8/u16/u32 滑窗搜索均未发现 20 项 enum→紧凑索引置换表；但 LUT 合成函数 0x1CEED920 的两张表'
        '（u8 表 0x1D19330 + s16 跳转表 0x1D19288 + case 常量）给出 12 项 LUT 类型/同名 enum→紧凑索引映射：'
        '1→1、2→2、5→3、6→4、9→9、10→15、11→7、12→10、14→12、15→16、16→17、18→19、34→10。'
        '其余 enum 0/3/4/13/17/30/48 不在 LUT 类型域内，由设置 setter 直接写紧凑索引。',
        'work/compress_pr_app.bin@0x1D19330,0x1D19288,0x1CEED920 | analysis/443-data/36-style-gamma/section.md §3'
    ),
    'CBIND-0027': (
        'gamma 18 项映射表',
        '吻合',
        '0x1D0B5D0 处 18×u32 实读为 [9,9,9,18,10,16,18,11,12,13,13,18,18,14,15,16,18,18]；'
        '0x1D3C7790 以动态 index（来自 ctx+0x10C/+0x117/u16@0x1B4/+0x1F9）取表值，18 为 invalid；'
        '值域落在描述符 id 9..16 的 8 个曲线族。原表对此映射的描述与实测一致。',
        'work/compress_pr_app.bin@0x1D0B5D0 | analysis/443-data/29-color-bind/section.md §4 | '
        'analysis/443-data/36-style-gamma/section.md §4'
    ),
    'CBIND-0028': (
        'gamma 选择器输入来源',
        '吻合',
        '完整解码 0x1D3C7790：w28=ctx+0x10C、w20=ctx+0x117、w4=u16@ctx+0x1B4、w27=ctx+0x1F9，经 w27/w4 分档与分支得到 0..17；'
        '这些输入由 0x1D2DA300 从 per-mode 32 B 记录展开（0x1D3CB580 按模式索引取表），不是 PhotoStyle enum/紧凑索引。'
        '因此"与 PhotoStyle 无静态一一绑定"的负结论成立。',
        'work/compress_pr_app.bin@0x1D3C7790,0x1D2DA300,0x1D3CB580 | analysis/443-data/36-style-gamma/section.md §4.5'
    ),
    'CBIND-0029': (
        'PhotoStyle→gamma 静态结论',
        '限定',
        '两卡点复核：①全 app 无 20 项 enum→紧凑置换表（负结果成立）；②选择器输入已追到 per-mode 运行时记录，'
        '且决策树/18 项表完整，说明不是数据缺失而是"风格→紧凑→模式记录"的运行期组合未定位。'
        'V-Log→desc26/rec109、HLG→desc45、Std 候选→desc0/rec88 三个锚点可用；其余 17 style 在 desc9..16 八族内仍不可静态逐一分配。',
        'work/compress_pr_app.bin@0x1D3C7790,0x1D3C89B0,0x1D2DA300 | analysis/443-data/29-color-bind/section.md §4 | '
        'analysis/443-data/36-style-gamma/section.md §4.5,§5'
    ),
    'SG-0024': (
        'enum→紧凑索引缺项',
        '吻合',
        'LUT 合成表的 LUT 类型域 1..34 不含 enum 0/3/4/13/17/30/48；这些风格由设置 setter 0x1D026400 直接写 +0xAE8 紧凑字节，'
        '全 app 也不存在 20 项完整 enum→紧凑置换表。原行缺项集合与"表不在 app"结论复核一致。',
        'work/compress_pr_app.bin@0x1D19330,0x1CEED920,0x1D026400 | analysis/443-data/36-style-gamma/section.md §3.5,§2.2'
    ),
    'SG-0025': (
        '20 项置换表负结果',
        '吻合',
        '按 u8/u16/u32 滑窗重扫 app，未命中 20 项 enum→紧凑置换表；现有映射由 34 项 LUT 类型表 + case 跳转 + 设置 setter 两条路径产生，'
        '不是单一查表。是否在 UI/PTP/Linux 用户态另做换算仍未扫描用户态，属限定边界。',
        'work/compress_pr_app.bin（全镜像 u8/u16/u32 滑窗） | analysis/443-data/36-style-gamma/section.md §3.5'
    ),
    'SG-0038': (
        'PhotoStyle→gamma 20 项状态',
        '吻合',
        'gamma 输入确为 per-mode 记录字段（经 0x1D2DA300/0x1D3CB580），不是 style 直表；三个静态锚点复核：'
        'V-Log(compact15/7)→desc id26/rec109（Y max 771）、HLG(compact10)→desc id45、Std→desc id0/rec88 候选；'
        '其余 17 style 只能界定在 desc9..16 的 8 个 4-记录族内，单族归属不可静态证明。',
        'work/compress_pr_app.bin@0x1D0B5D0,0x1D12A30,0x1D3C7790 | analysis/443-data/36-style-gamma/section.md §4,§5'
    ),
    'SG-0056': (
        'LUT id→名称表负结果',
        '吻合',
        '复核无 12 项 {id,name_ptr} 表：11 个 LUT 名串各有且仅有 1 处指针引用，0x807430 是名→enum 解析器数组；'
        'id→名称只能经两条独立链交叉得到，能定 6 组，id0/1..4/id10 的正式名仍缺。',
        'work/compress_pr_app.bin@0x1E8F918..0x1E8F970,0x807430 | analysis/443-data/36-style-gamma/section.md §6'
    ),
    'CNRI-0064': (
        'CNR reader 输出与 pq 容器字段对应',
        '限定',
        'reader 0x801C10 的 R+0xEC..R+0x17C 与 OTF 写者 0x1052640 的 34 字段逐项对应（28 条直接 str/strh + 6 条 *SCL 经 helper 0x7FF730），'
        '字段级映射已闭合；但 reader 输出指针 R 与 pq 容器 P（base+idx*0x9A00+0x8FF8）是两份实例，R→P 的拷贝/同指针未定位。',
        'work/compress_pr_app.bin@0x801C10,0x8013A0,0x1052640,0x7FF730 | analysis/443-data/81-cnr-map/section.md §3'
    ),
    'CNRI-0044': (
        'CNR reader 到 OFL/OTF 写者的入参来源',
        '限定',
        '原设想的"reader→IM_CNR_OFL_Ctrl_* 转换层"不需要：pq CNR 的 OFL 落地 0x8017E0 直接 '
        'add x1,x19,#0xEC → bl IM_CNR_OFL_Ctrl_C(0x10522A0)，并 add x1,x19,#0x180 → bl OFL Ctrl_Y(0x10529D0)；'
        'OTF 落地 0x8013A0 同样 add x1,x19,#0xEC → bl IM_CNR_OTF_Ctrl_C(0x1052640)。'
        'x1 就是 reader 输出结构 R 的 +0xEC/+0x180 子块，无需搬运/转换。仍余：IM_CNR_OFL_Ctrl(0x1051940, 写 OFL_REG) '
        '的入参来源与 reader 不同，未在本题范围内闭合。',
        'work/compress_pr_app.bin@0x8017E0,0x8018C4,0x8018CC,0x8018D8,0x8018E0,0x8013A0,0x80147C,0x801484,0x10522A0,0x10529D0,0x1051940 | '
        'analysis/443-data/81-cnr-map/section.md §1.2,§1.5 | analysis/443-data/75-cnr-ipc/section.md §4.4'
    ),
    'CEC-0040': (
        'CE 函数 ctx 偏移归属',
        '吻合',
        '复核 7 个 CE 函数（0xA61C60/0xA65CA0/0xA67D80/0xA68A60/0xA69790/0xA6CA90/0xA6EBA0）反汇编：'
        '0x1FA/0xA74 均 0 命中，0x1CE 仅在 0xA6AB54 作为 [sp,#0x1CE] 栈槽出现；'
        '而 pq/CNR reader 0x801C10 的 x0 上下文确有 ldrsh [x0,#0x1FA]、ldr [x0,#0xA74]（并在 R 输出 +0x1CE 清零）。'
        '因此原冲突源于两套 ctx 混用：0x1FA/0x1CE/0xA74 属于 pq CNR reader 的参数结构，不是这 7 个 CE 函数的 ctx。',
        'work/compress_pr_app.bin@0x801C10,0x802158,0xA61C60,0xA65CA0,0xA67D80,0xA68A60,0xA69790,0xA6CA90,0xA6EBA0 | '
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/22_管线/rid.csv:186'
    ),
    'CNRS-0101': (
        'V-Log 4 KB 参数落点',
        '限定',
        'reader 内 ctx[9] 只选 eep 0xD800(V-Log)/0xC800(普通) 两套数值并写入同一 R+0xEC..0x17C 布局；'
        '哪一套落到 OTF_CSPR(0x16405000) 还是 OFL_CSPR[ch](0x16406000+ch*0x1000) 由 pq 工作项类型（0x89657C vs 0x89658C）决定，'
        '不由 ctx[9] 决定。V-Log 运行时实际走 OTF 还是 OFL 仍缺工作项生产者/运行证据。',
        'work/compress_pr_app.bin@0x8021C4..0x802258,0x8013A0,0x8017E0,0x89657C,0x89658C | analysis/443-data/81-cnr-map/section.md §4'
    ),
    'CNRS-0102': (
        '普通 4 KB 参数落点',
        '限定',
        '与 V-Log 同一 reader/写者布局：普通 4 KB 只是 ctx[9]=0 时选 eep 0xC800 数值；OTF/OFL 落点由 pq 工作项类型决定，'
        '不是固定写 OFL_CSPR[0]。0x8013A0/0x8017E0 均不读 ctx[9]；运行时工作项与通道分配仍未证。',
        'work/compress_pr_app.bin@0x8021DC,0x8013A0,0x8017E0,0x1052640,0x10522A0 | analysis/443-data/81-cnr-map/section.md §4'
    ),
    'CNRS-0103': (
        'CNR setter 位置',
        '吻合',
        'CNR setter 已在 app 内定位：IM_CNR_OTF_Ctrl_C = file 0x1052640..0x1052968，34 条 str 写 0x16405000..0x16405214'
        '（base 槽 [0x10529C0]=0x16400000，+0x4000，再 +0x1000..0x1214）；OFL 平行写者 0x10522A0 写 0x16406000+ch*0x1000（ch=0..3）。'
        '旧"全 app 无 0x1640xxxx 写指令"的扫描结论因未解析全局基址槽而失效。',
        'work/compress_pr_app.bin@0x1052640..0x1052968,0x10522A0..0x10525C0,0x10529C0 | analysis/443-data/81-cnr-map/section.md §1.1,§1.5'
    ),
    'CNRS-0095': (
        'CNR 主记录 7 节点→阈值寄存器',
        '吻合',
        'eep V-Log 主记录 0xD800 / 普通 0xC800 经 reader 0x801C10（[0x1E8F3D8]=eep+0xD800、[0x1E8EF78]=eep+0xC800）'
        '写入 R+0xF8..R+0x152 阈值字段，落入 0x801FA4/0x801FC4/0x801FE4/0x802004 的 4 节点循环与 0x802038/0x802054 的 10/9-bit 打包；'
        'R+0xEC 子块由 IM_CNR_OTF_Ctrl_C(0x1052640) 逐字段写 OTF_CSPR 0x16405000..（MCYTHH/MCYTHV/MCCTHH/MCCTHV/MCYDYMDT/LC* 等）。'
        '字段到寄存器组映射可闭合；各 OFL CSPR 通道的风格分配仍是另一问题。',
        'work/upd_tools/out/v27_plain/18_eep_fix.bin@0xD800,0xC800 | work/compress_pr_app.bin@0x801C10,0x801FA4..0x802054,0x1052640 | '
        'analysis/443-data/81-cnr-map/section.md §3.2 | analysis/443-data/71-cnr-setter/section.md §4'
    ),
    'CNRS-0096': (
        'CNR 模式表→阈值寄存器',
        '吻合',
        '模式表 9×7×0x2C 位于 eep 0xDBE2..（t0–t7 步长 0x134，t8 默认 0xE582）；t3=0xDF7E、t5=0xE1E6 实读 '
        'MCCTH=[102,76,51,25]、LCCTH=[102,48,12,6]（其余模式为 1023/768/512/256 等），与 17_画质/53 报告的 t3/t5 只放松色度阈值一致；'
        'reader 0x801C10 按 ctx[0xA74] 选表并把模式记录展开进 R+0x19C..0x1C6（22 hw），阈值经同一 OTF_CSPR 写者落地。'
        '因此"模式表 22 hw→MCCTH/LCCTH 为主"与值差异复核成立；模式编号到用户可见档位仍非本题。',
        'work/upd_tools/out/v27_plain/18_eep_fix.bin@0xDBE2,0xDF7E,0xE1E6,0xE582 | work/compress_pr_app.bin@0x801C10,0x802134..0x8021A0,0x1052640 | '
        'analysis/443-data/53-cnr-modes/section.md | analysis/443-data/81-cnr-map/section.md §3.2'
    ),
    'CNRS-0099': (
        'BLENDSET→0x164071D4 写者',
        '吻合',
        '名表直证 0x164071D4=IO_CNR.OFL_CSPR[1].BLENDSET（对应 OTF 0x164051D4）。OFL 写者 IM_CNR_OFL_Ctrl_C(0x10522A0) '
        '在 0x10525D0 str w2,[x0,#0x21D4]，而 x0=0x16400000+0x4000+ch*0x1000，ch=1 时正好 0x164071D4；'
        'OTF 写者 0x1052640 在 0x105295C 写 0x164051D4。原"仅名字对应"已升级为写者直证。',
        'work/compress_pr_app.bin@0x10525D0,0x105295C,0x10522A0,0x1052640 | analysis/443-data/08e-awb/evidence/io_regmap.csv@0x164071D4 | '
        'analysis/443-data/81-cnr-map/section.md §2'
    ),
    'CNRS-0100': (
        'CNR 固定记录 52 u16 与边缘曲线映射',
        '限定',
        '固定记录 V-Log eep 0xE6B6 / 普通 0xD6B8 的 u16[44..48] 实读为 463/575/687/799/911（普通 64/256/320/384/640），'
        'reader 0x8025E0..0x802650 把它们与首尾 0/0x3FF 组成 7 点曲线，经 0x7FF3E0/0x7FF800 写入 R+0x180/R+0x228 子块；'
        '下游 OTF 写者 IM_CNR_OTF_Ctrl_Y(0x1052B10) 写 0x16401D00 区、IM_CNR_OTF_IQ_Set_Purplefringe_Param(0x1055CB0) '
        '写 OTF_CSPR 0x16405400(PFCMD/BREX/BRLPFH) 区。故 [44..48] 是边缘曲线节点而非直接落到 0x164071D4/0x164071xx；'
        '与 OFL 侧的逐字段对应、以及 CFG 固定系数其余字段仍需逐项核。',
        'work/upd_tools/out/v27_plain/18_eep_fix.bin@0xE6B6,0xE70E | work/compress_pr_app.bin@0x8025E0..0x8026A4,0x1052B10,0x1055CB0,0x802AF8,0x802B00 | '
        'analysis/443-data/81-cnr-map/section.md §3.2'
    ),
    'CNRS-0104': (
        'CNR setter 位于 app 之外',
        '差异',
        '原行把 setter 判在 app 之外（RTOS 0x40F926000/Linux 内核/DSP 或 IPC）；实际 app 内存在直接 MMIO 写者：'
        '0x1052640 写 OTF_CSPR 0x16405000..0x16405214，0x10522A0 写 OFL_CSPR[ch] 0x16406000+ch*0x1000，'
        '两者均由静态基址槽 0x16400000 构造地址，无需外部注入。',
        'work/compress_pr_app.bin@0x1052640,0x10522A0,0x10529C0 | analysis/443-data/81-cnr-map/section.md §1.1,§1.5'
    ),
    'CNRS-0107': (
        '0x1072EF0 序列化器归属',
        '差异',
        '0x1072EF0 不是 CNR/IPC 序列化器：它属于 HDR 元素寄存器打包器 0x1072D60–0x1073B14，'
        '目的基址 [0x1073B78]=0x162D0000（固定 MMIO），写 +0x10..+0x7CC；唯一调用者是 ce_imgpipe_hdr 配置函数（0xA281FC bl 0x1072D60），'
        '不经 IPCU 邮箱/共享内存/RTOS 服务。CNR 真写者是 app 内 0x1051xxx–0x1056xxx 的 IM_CNR_* 家族。',
        'work/compress_pr_app.bin@0x1072D60..0x1073B14,0x1073B78,0xA281FC,0x1052640,0x10522A0 | analysis/443-data/75-cnr-ipc/section.md §2,§3,§4'
    ),
    'CNRS-0112': (
        'CNR setter 运行时注入基址例外',
        '差异',
        '原 caveat 认为"运行时注入基址的通用 setter 无法按地址检出"；实际同族 R2Y 的静态全局槽写法在 CNR 同样存在：'
        'OTF/OFL 写者通过 [0x10529C0]/[0x10528??] 一类静态槽取 0x16400000，再 +0x4000/+0x1000 写 CNR 页。'
        '基址不是运行时参数；原 caveat 不再适用，setter 已可静态定位。',
        'work/compress_pr_app.bin@0x1052640,0x105269C..0x10526A8,0x10522A0 | analysis/443-data/81-cnr-map/section.md §1.1,§1.5'
    ),
    'ISP2-0009': (
        'app 内 IPU 名字表/基址负结果',
        '吻合',
        '全 app 复核：IO_IPU/IM_IPU/dump_IPU 字面 0 命中；app 只有 ce_imgpipe_ipu_* 日志/驱动串、IPU 参数结构串与 IPUWRAP 代码区（0xA2C000-0xA3C000），'
        '该区设备窗口字面量=0；IPU 主控制 base 仍不可由 app 常量给出。注：RTOS 类别表另给出 IPU YUV-DCE 窗口 0x1668C000（35 报告），'
        '但那是 RTOS 表项而非 app 名表；"app 无 IO_IPU 名表/主 base"的负结果成立。',
        'work/compress_pr_app.bin（全镜像 IO_IPU/IM_IPU/dump_IPU 扫描） | analysis/443-data/35-ipu-wrap/section.md §0,§2 | '
        'analysis/443-data/22-main-isp/section.md §2'
    ),
    'ISP2-0010': (
        'MCEIS app/RTOS 归属',
        '吻合',
        '全 app 复核 MCEIS/MCEI 字面 0 命中；RTOS 中 MCEIS 24 处（0xA58C0..）为组件描述符名，不是 app MMIO 名表/基址。'
        '原行"app 0 命中、MCEIS0-23 是 RTOS 描述符"复核成立。',
        'work/compress_pr_app.bin + work/unpacked/rtos/rtos.bin（MCEIS 扫描） | analysis/443-data/22-main-isp/section.md §2'
    ),
    'GPUDE-0033': (
        'GALCORE_VERSION 常量',
        '吻合',
        '0xB0F224 mov w4,#0xc09a；0xB0F228 movk w4,#2,lsl#16（w4=0x2C09A=180378），随后 0xB0F22C/30/34 设 w3=4/w2=2/w1=6 并调日志函数；'
        '即 6.2.4.180378 已独立复算。原证据写 0xB0F238 处为 mov w4，实际 0xB0F238 是 adrp 取串，立即数在 0xB0F224/0xB0F228（地址小误，版本值正确）。',
        'work/compress_pr_app.bin@0xB0F224..0xB0F240 | analysis/443-data/96-gpu-de/gpud.csv@GALCORE_VERSION'
    ),
    'GPUDE-0036': (
        'VG 命令 opcode 位宽',
        '未决',
        '本机 4-bit VG opcode（bits31:28）仍只有模拟器 s5m2.c:3300 模型与 PRE_STACK/CMD_STACK/PAR_* 状态串旁证；'
        'GPL etnaviv 只有 5-bit FE 定义（bits31:27，LOAD_STATE/END/DRAW_2D 等），不能证明 VG FE 的 4-bit 布局；'
        'app 内未定位到解析/构造 VG 命令头的立即数样本。缺真实 VG 命令流或 GC355/galcore 源码/手册；下一步：动态抓取提交到 0x654 的命令缓冲做逐 8B 头解码。',
        'analysis/443-data/96-gpu-de/section.md §2.2,§5 | research/oss/S5M2X/linux/linux-4.19.124/drivers/gpu/drm/etnaviv/cmdstream.xml.h | work/compress_pr_app.bin@0x2181600..0x21818E0'
    ),
    'GPUDE-0037': (
        'VG_OP_END=0x0 与事件',
        '未决',
        '0x0=END 及 header 低 5 bit=event id 仍仅有模拟器 s5m2.c:3306-3311 模型；固件只证 29 槽事件结构（110）与 ISR 读 +0x10，未抓到 END 头/opcode 立即数或真实命令流。'
        '缺独立固件/硬件证据；下一步：抓取 VG 命令缓冲并与 0xB21570 的槽位事件做对应。',
        'analysis/443-data/96-gpu-de/section.md §2.2 | analysis/443-data/110-gpu-isr/section.md §4.2 | work/compress_pr_app.bin@0xB21570'
    ),
    'GPUDE-0038': (
        'VG_OP_SEMAPHORE=0x1',
        '未决',
        '0x1=SEMAPHORE 仅来自模拟器模型；固件未见对应独立 MMIO 或 opcode 立即数。缺真实命令流/GC355 文档；下一步：动态抓取命令缓冲。',
        'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3312-3317'
    ),
    'GPUDE-0039': (
        'VG_OP_STALL=0x2',
        '未决',
        '0x2=STALL（按序等待）仅来自模拟器模型；固件无独立证据。缺真实命令流/GC355 文档；下一步：动态抓取命令缓冲。',
        'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3312-3317'
    ),
    'GPUDE-0040': (
        'VG_OP_LOAD_STATE=0x3',
        '未决',
        '0x3=LOAD_STATE、count/reg 位段及 0x2800→0xA00 等换算均只有模拟器模型；固件只证提交控制字的计数单位为 8B（(size+7)>>3）与 VG/2D 共用 0x16E00000，未证命令头编码。'
        '缺真实 VG 命令流或 GC355/galcore 源码；下一步：抓取命令缓冲并逐 8B 解码。',
        'analysis/443-data/96-gpu-de/section.md §2.1-2.2 | work/emuhandshake/src/s5m2.c:3318-3335'
    ),
    'GPUDE-0041': (
        'VG_OP_DATA=0x4',
        '未决',
        '0x4=DATA、count 单位 8B 及后随路径数据仅来自模拟器模型；固件未见独立命令样本。缺真实命令流/GC355 文档；下一步：动态抓取命令缓冲。',
        'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3336-3351'
    ),
    'GPUDE-0042': (
        'VG_OP_LINK=0x5',
        '未决',
        '0x5=LINK（argument=新地址、低 16 bit=units）仅来自模拟器模型；固件无独立证据。缺真实命令流/GC355 文档；下一步：动态抓取命令缓冲。',
        'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3352-3355'
    ),
    'GPUDE-0043': (
        'VG_OP_CALL=0x6',
        '未决',
        '0x6=CALL（子流调用、压栈）仅来自模拟器模型；固件无独立证据。缺真实命令流/GC355 文档；下一步：动态抓取命令缓冲。',
        'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3356-3362'
    ),
    'GPUDE-0044': (
        'VG_OP_RETURN=0x7',
        '未决',
        '0x7=RETURN 仅来自模拟器模型；固件无独立证据。缺真实命令流/GC355 文档；下一步：动态抓取命令缓冲。',
        'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3363-3364'
    ),
    'GPUDE-0045': (
        'VG_OP_NOP=0x8',
        '未决',
        '0x8=NOP 仅来自模拟器模型；固件无独立证据。缺真实命令流/GC355 文档；下一步：动态抓取命令缓冲。',
        'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3314-3316'
    ),
    'GPUDE-0046': (
        'VG_OP_RESTART=0x9',
        '未决',
        '0x9=RESTART 仅来自模拟器模型；固件无独立证据。缺真实命令流/GC355 文档；下一步：动态抓取命令缓冲。',
        'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3314-3316'
    ),
    'GPUDE-0060': (
        'VG 状态寄存器映射',
        '未决',
        '0x2800..0x3804 的 16 个 VG 状态偏移/名称来自模拟器 s5m2.c:382-397 与公共 GC355 命名；'
        '固件提交函数只直证 0x654/0x658 与 0x500/0x504 冲突，未在固件内直证 0x2800..0x3804 的 LOAD_STATE 语义。'
        '缺真实命令流或 GC355 寄存器手册；下一步：动态抓取 VG STATE 写序列/查硬件文档。',
        'analysis/443-data/96-gpu-de/section.md §1,§2.2 | work/emuhandshake/src/s5m2.c:382-397'
    ),
    'GPUDE-0061': (
        '静态 VG 命令样本负结果',
        '吻合',
        '复核 app 全段：未找到可判定的 8B 对齐 VG 命令流数组；0x3xxxxxxx 形式的 LOAD_STATE 头立即数只有 3 处且均非命令头；'
        '0xB23D30 接收运行期 cmd_pa，字符串与构造侧显示命令由 OpenVG 客户端运行期生成。因此"静态未定位样本、需动态抓取"成立。',
        'work/compress_pr_app.bin@0xB23D30,0x2183530 | analysis/443-data/96-gpu-de/section.md §2.4'
    ),
    'GPUDE-0062': (
        '重建命令示例性质',
        '限定',
        '复核该"3 条命令示例"为按 LOAD_STATE/END 语义人工构造的字段布局示意（0x30000A00/0x00000000 等），不是固件字节，不能作实测样本；'
        '其字段切分依赖未证实的 VG 4-bit opcode 模型。可用于说明布局，不可用作证据。',
        'analysis/443-data/96-gpu-de/section.md §2.4 | work/emuhandshake/src/s5m2.c:3290-3364'
    ),
    'GPUDE-0073': (
        'GPU API vtable 间接调用',
        '限定',
        '0xB0DB84 ldr x0,[x21,#8]；0xB0DB88 ldr x5,[x0,#0x78]；0xB0DB90 blr x5 已复核，确为经对象+0x78 的间接调用；'
        '调用点是 GPUU002（事件处理 worker），不是 OpenVG API 本体。该 vtable 的具体函数身份未定位，故仅证实"间接回调"结构。',
        'work/compress_pr_app.bin@0xB0DB84..0xB0DB90 | analysis/443-data/96-gpu-de/section.md §3 | analysis/443-data/110-gpu-isr/section.md §1'
    ),
    'GPUDE-0074': (
        '任务体内无 Blit/Fill',
        '限定',
        '复核 5 个 GPU 任务入口（0xB31F80/0xB4D800/0xB2E510/0xB1BAE0/0xB0DAD0）与其直接调用：均为服务/worker/事件队列循环，'
        '未见直接 Blit/Fill/AllocateVideoMemory 调用；绘制入口在 OpenVG 0x2183530 起的 vg* API，经命令流到 0xB23D30。'
        '但间接调用集合未完全枚举，不能绝对证明任务体内无绘制。',
        'work/compress_pr_app.bin@0xB31F80,0xB4D800,0xB2E510,0xB1BAE0,0xB0DAD0,0x2183530,0xB23D30 | analysis/443-data/96-gpu-de/section.md §3'
    ),
    'GPUDE-0079': (
        'ISR 事件位掩码',
        '限定',
        '真实注册 ISR 链（INTID151→0xBBED40→0x10CCE90→0xB2E820）读 +0x10 ACK；0xB21570 中 bit0..28 对应 29 个事件槽，'
        'bit29 被 0xB24738 单独用于错误恢复，bit30=MMU_EXCEPTION（可条件清除）、bit31=AXI_BUS_ERROR（公共定义）。'
        '原"状态位 0..28 按位作为事件掩码"与固件结构一致；但 bit N 是否严格等于 VG END 的 event id N 仍缺命令流/事件名证据。',
        'work/compress_pr_app.bin@0xB21570,0xB246F0,0xB24738,0xB2E820 | analysis/443-data/110-gpu-isr/section.md §4 | '
        'research/oss/S5M2X/linux/linux-4.19.124/drivers/gpu/drm/etnaviv/state_hi.xml.h'
    ),
    'GPUI-0017': (
        'GPU ISR 安装器执行时机',
        '限定',
        'INTID151 的静态描述符表项 @rtos 0x1887F8 为 {id=0x97, flags=0x20001, handler=0x1_1D5F4D40=app 0xBBED40, cb=0x1_1DB02E90=app 0x10CCE90}；'
        'app 安装器 0xBB5D80 遍历 0..0x1BF，经 0xBB5E04 bl 0x8FC (irq_attach) 安装，且表项 +0x04=0 通过跳过条件；'
        '安装器 0xBB5D80 无直接 bl 调用者，是否在启动流程实际执行未证。缺启动时序/运行期表验证（检查 0x117D2A850+151*8=0x1_1D5F4D40）。',
        'work/compress_pr_app.bin@0xBB5D80..0xBB5E20,0xBBED40,0x10CCE90 | work/unpacked/rtos/rtos.bin@0x1887F8 | '
        'analysis/443-data/110-gpu-isr/section.md §1'
    ),
    'GPUI-0030': (
        '0xB246F0 未被注册',
        '吻合',
        'app 内 0xB246F0 的 VA/PA 字面量、adrp+add、u32/u64 偏移引用均为 0；rtos.bin 亦 0；INTID151 真实 handler 为 0xBBED40。'
        '0xB246F0 是未注册的 galcore 事件/恢复路径（或其它组件路径），至少在本 build app+rtos 范围内无引用；postboot/其它组件未扫，保留该边界。',
        'work/compress_pr_app.bin@0xB246F0 | work/unpacked/rtos/rtos.bin@0x1887F8 | analysis/443-data/110-gpu-isr/section.md §1.4,§3'
    ),
    'GPUI-0033': (
        '错误恢复路径读 0x664 命令地址',
        '吻合',
        '0xB246F0 的 bit29 恢复路径在 0xB24874/0xB24894 连续两次读 +0x664，第二次值 w23 被写入 FE_COMMAND_ADDRESS(+0x654)；'
        '0xB248E4 写 +0x654、0xB248F0 调 0xB32D00，随后 0xB24920/0xB24958 重写命令控制字（0x3A4 或 0x658）。指令级行为复核成立；该路径位于本 build 未注册的 0xB246F0 内。',
        'work/compress_pr_app.bin@0xB24844..0xB24968 | analysis/443-data/110-gpu-isr/section.md §3.2'
    ),
    'GPUI-0035': (
        '错误恢复路径控制字',
        '吻合',
        '0xB248E0..0xB24958 实读：w20=0x210002/0x210003（由 [x19+0x24C] 选），w22=0x00010002/0x00010003，'
        '[x19+0x98] 非 0 时取 w22，安全模式写 0x3A4、普通写 0x658；即 0x2100xx=0x200000|0x10000|count（count=2/3）。'
        '与 96/110 的恢复路径一致；同样位于未注册的 0xB246F0 内。',
        'work/compress_pr_app.bin@0xB248DC..0xB24964 | analysis/443-data/110-gpu-isr/section.md §3.2'
    ),
    'GPUI-0037': (
        '第二状态通道',
        '限定',
        '0xB247A0–0xB24840 已复核：仅在 [x19+0x248]!=0 时进入，读 +0xD4(+0x7E4)、count=[0x7E4]&0x7F，循环 0xB32BF0，'
        '并向 [dev+8]+0x150 事件对象调 0xB21550；可证双事件对象结构。该通道是否在运行时启用及备用对象身份仍缺运行证据。',
        'work/compress_pr_app.bin@0xB247A0..0xB24840 | analysis/443-data/110-gpu-isr/section.md §3.3'
    ),
    'GPUI-0040': (
        '0xB32AE0 薄封装语义',
        '限定',
        '0xB32AE0 仅 str x30; bl 0xB365D0; ret；0xB365D0 在锁内对 [x22] 做 orr w19,w20,w19 并写回（另一函数 0xB36630 做 and 清位）。'
        '结构上确认是"按位 or 置位"的事件/信号量式封装；具体 OS 原语名仍未知，故原"疑似 semaphore signal"只能限定。',
        'work/compress_pr_app.bin@0xB32AE0,0xB365D0,0xB36630 | analysis/443-data/110-gpu-isr/section.md §4.1'
    ),
    'GPUI-0043': (
        '0xB21570 选取策略',
        '限定',
        '0xB21570 循环 29 槽，跳过 callback==0 与 pending 位未置项，按 [slot+0] qword 比较取较小者（0xB21610-0xB21624 csel），'
        '并按 [slot+8] 做二次比较；确认"取最小键"的选取算法。该键是事件序号还是时间戳/其它，固件无命名证据，不能定名。',
        'work/compress_pr_app.bin@0xB21570..0xB21664 | analysis/443-data/110-gpu-isr/section.md §4.2'
    ),
    'GPUI-0045': (
        '0xB21570 记录类型 switch',
        '限定',
        '0xB21570 执行体按 [record+8] 分派，实读 case 值为 4/6/0xF/0x12/0x13/0x27/0x35；0xB216C4 起按类型调用不同回调/锁/队列函数。'
        '本地无 galcore event 枚举头，7 个值到事件类型名的映射未证。',
        'work/compress_pr_app.bin@0xB21570..0xB21850 | analysis/443-data/110-gpu-isr/section.md §4.2'
    ),
    'GPUI-0046': (
        '0xB21570 执行体',
        '限定',
        '0xB2166C–0xB217B0 为 0xB21570 的事件执行体：清槽 callback、取 record、按类型走提交/完成/信号分支（含 vtable、0xB324C0、锁函数等）；'
        '结构已复核，但各分支的确切事件语义/对象身份仍缺源码或动态证据。',
        'work/compress_pr_app.bin@0xB2166C..0xB217B0 | analysis/443-data/110-gpu-isr/section.md §4.2'
    ),
    'GPUI-0053': (
        'GPU 中断事件位名',
        '限定',
        '110 复核：Event 结构 +0x38 起 29 槽×0x30B，bit0..28 对应 29 个事件槽；bit29 为固件错误恢复；bit30=MMU_EXCEPTION、bit31=AXI_BUS_ERROR（公共 etnaviv 定义）；'
        '固件无事件位名字符串/静态表，槽 callback 由运行期登记；本机环形队列用 8 位索引。位名映射（bit N=event N）仍属结构推断，缺 galcore 源码或动态事件名。',
        'work/compress_pr_app.bin@0xB21570,0xB2E820,0xB2DF40 | analysis/443-data/110-gpu-isr/section.md §4.3,§6 | '
        'research/oss/S5M2X/linux/linux-4.19.124/drivers/gpu/drm/etnaviv/state_hi.xml.h'
    ),
}

# ---------- 其余 113 条：逐组收口（复核结论 + 明确缺证条件） ----------
BATCH_VERDICTS = {
    # B2 / BM2
    'B2-0102': ('LUTL/LUTE/LUTT 元组', '未决',
        '三组 20 B 元组与 0x11499C8 三条 5×u64 记录已核；字段宽度/源表/使用条件仍无消费点。缺：0x11499C8 xref 或 DISP ch+0xA80 只读 live。',
        'work/compress_pr_app.bin@0x11499C8 | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/22_管线/rid.csv:61'),
    'BM2-0074': ('B2B 位域后续验证', '限定',
        '静态层无完整字内位域（dump 块 ldr→printf，无 mask/shift；119 仅 147/966 位域、270/966 写者）。既有 122-b2b-seq 已提供 4255 笔/574 寄存器/314 PC 只读写序，可作下一步聚类材料；位号/位宽仍需 RTOS 写者或手册。',
        'analysis/443-data/119-b2b-mask2/rows.csv | analysis/443-data/122-b2b-seq/b2b_writes_values.csv | analysis/444-过程与试错/32_A组收尾/84-b2b-bits/section.md'),
    # DRC / DROP
    'DRCP-0013': ('DRC 配置块初值来源', '未决',
        '配置块 +0x000/+0x004 初值来源未定位；全镜像仅 0x3C7278 持有 0x1_15CA5BD0，该函数只写 +0x248/+0x24A/+0x24C。缺：RTOS/共享 BSS 初始化或运行期只读。',
        'analysis/443-data/62-drc-path/rows.csv | work/compress_pr_app.bin@0x3C7278'),
    'DRCP-0045': ('DRC 帧级写者与 MMIO', '限定',
        '帧级写者写 cam 影子；IQ setter 0x10A8020 直接写 0x16302EC0/4/8（与 0x10A803C/054/06C 对应）；cam 影子何时/由谁 flush 到 R2Y 硬件未定位。',
        'work/compress_pr_app.bin@0x10A8020,0x10A803C,0x499E60,0x49A328 | analysis/443-data/62-drc-path/section.md'),
    'DRCP-0046': ('DRC 与 style/ISO 关系', '限定',
        'DRC 不在 50-r2y-iq 的 13 个 IQ 子块，也不在 PhotoStyle DB 已解字段；输入为帧级 ROI 记录+矩形导出值+eep 静态钳位。未发现 style/ISO 静态路径，但负数不等于已证无关。',
        'analysis/443-data/62-drc-path/section.md | analysis/443-data/50-r2y-iq/section.md | analysis/443-data/41-r2y-sharp/section.md'),
    'DROP-0029': ('DROP_IPU 触发条件', '限定',
        '机制已解：still 由 SetContainer 遍历 param+0x16 起 6 元 int16 容器 id 链（-1 结尾）决定建哪些 container；DROP 是选择是否含 IPU 容器（type=0x14 候选）而非运行期二选一；14 报也确认 config_int 设定后不可改。具体拍摄模式→6 元链的数据表仍未定位（13 份 prefab 表只是名字表，0 xref）。',
        'work/compress_pr_app.bin@0xC72C50,0xBFD398,0x21879D8 | analysis/443-data/87-drop-ipu/section.md §3 | analysis/443-data/113-drop2/section.md §2'),
    'DROP2-0025': ('DROP_IPU 用例判据', '限定',
        '4 个 SetContainer 调用点与 param+0x16 的 6 元 int16 链已反汇编；用例→prefab 族（37/38 vs 39/40）的静态模板未找到。缺：4 个调用者向上追 param+0x16 写入者，或运行期读 usecase 描述符。',
        'work/compress_pr_app.bin@0xC72C50,0xC817B8,0xC8C4A0,0xC94D3C,0xCB0CB8 | analysis/443-data/113-drop2/section.md §2'),
    # ELF / GMYB
    'ELFB-0021': ('ELFRWNR 位义', '未决',
        'ELFRWNR 仅占 ELF 侧一个名称位置；14 影像细表复核模板与两个分支均见零值；ELFRWNR 位域/是否 WNR 耦合权重仍为假设。缺：RTOS 打包器或真机读回。',
        'analysis/443-data/85-elf-bits/section.md | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/14_影像细表/README.md | work/compress_pr_app.bin@0x8114F0..0x814428'),
    'GMYB-0054': ('GMCTL bit12=0 硬件分发', '未决',
        'GMAL→Yb 的硬件路由仅有外部 live 读回；固件只证 bit12 控制 GMYB 写者分支。缺：模拟器/真机只读读回 GMYB 与 GMAL（本轮禁止）。',
        'analysis/443-data/74-gmyb/section.md | analysis/443-data/66-gm-gamma/section.md'),
    'GMYB-0055': ('GMYB 记录→setter 中间步', '限定',
        '记录 0x1D12A30 的 X/Y 0..16383/771、setter 0x10A6F90/0x10A7120/0x10A7500 与 bit12 分支已核；记录 +0x10A/+0x16C 到 setter 输入的中间搬运未逐指令闭合。',
        'work/compress_pr_app.bin@0x10A6F90,0x10A7120,0x10A7500,0x1D12A30 | analysis/443-data/66-gm-gamma/section.md'),
    'GMYB-0056': ('旧版 GMYB setter 同构', '未决',
        'V2.7 的 setter 结构已解；V1.1.2/V1.2.3 早期 app 的 setter 未对比（本轮对象 V2.7）。缺：旧版 app 同址反汇编或运行期读回。',
        'analysis/443-data/74-gmyb/section.md | work/compress_pr_app.bin@0x10A7500'),
    # GPU（VG opcode 仅模拟器模型，其余按 96/110 收口）
    'GPUDE-0036': ('VG 4-bit opcode 来源', '未决', '4-bit VG opcode 仅来自模拟器 s5m2.c:3300；GPL 只有 5-bit FE；缺真实 VG 命令流/GC355 手册；下一步抓 0x654 命令缓冲。', 'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3300'),
    'GPUDE-0037': ('VG END=0x0/event id', '未决', 'END/event id 仅模拟器模型；固件只证 29 槽事件结构与 ISR 读 +0x10；缺命令流样本。', 'analysis/443-data/96-gpu-de/section.md §2.2 | analysis/443-data/110-gpu-isr/section.md §4'),
    'GPUDE-0038': ('VG SEMAPHORE=0x1', '未决', '仅模拟器模型；缺命令流/GC355 文档。', 'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3312-3317'),
    'GPUDE-0039': ('VG STALL=0x2', '未决', '仅模拟器模型；缺命令流/GC355 文档。', 'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3312-3317'),
    'GPUDE-0040': ('VG LOAD_STATE=0x3', '未决', '仅模拟器模型；固件只证 8B 计数与 0x16E00000 窗口，未证命令头；缺命令流样本。', 'analysis/443-data/96-gpu-de/section.md §2.1-2.2 | work/emuhandshake/src/s5m2.c:3318-3335'),
    'GPUDE-0041': ('VG DATA=0x4', '未决', '仅模拟器模型；缺命令流/GC355 文档。', 'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3336-3351'),
    'GPUDE-0042': ('VG LINK=0x5', '未决', '仅模拟器模型；缺命令流/GC355 文档。', 'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3352-3355'),
    'GPUDE-0043': ('VG CALL=0x6', '未决', '仅模拟器模型；缺命令流/GC355 文档。', 'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3356-3362'),
    'GPUDE-0044': ('VG RETURN=0x7', '未决', '仅模拟器模型；缺命令流/GC355 文档。', 'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3363-3364'),
    'GPUDE-0045': ('VG NOP=0x8', '未决', '仅模拟器模型；缺命令流/GC355 文档。', 'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3314-3316'),
    'GPUDE-0046': ('VG RESTART=0x9', '未决', '仅模拟器模型；缺命令流/GC355 文档。', 'analysis/443-data/96-gpu-de/section.md §2.2 | work/emuhandshake/src/s5m2.c:3314-3316'),
    'GPUDE-0060': ('VG 状态寄存器映射', '未决', '0x2800..0x3804 映射来自模拟器/公开 GC355 命名；固件只证 0x654/0x658；缺命令流或手册。', 'analysis/443-data/96-gpu-de/section.md §1,§2.2 | work/emuhandshake/src/s5m2.c:382-397'),
    # IPU
    'IPU-0046': ('IPU 亮度/锐化归属', '限定',
        'R2Y 名表内 EG/SLPF/CLPF 是锐度/边缘强候选（0x16302F40..0x16303454）；IPU 无 IO_IPU 名表，28 报只证 DCE/YUV 解压、RAW 复合、块匹配/防抖、blend。443 §9 的“IPU 做亮度/锐化”没有寄存器级证据，IPU 主 base 仍未知。',
        'work/compress_pr_app.bin@0x16302F40,0x16303300,0x16303400 | analysis/443-data/28-ipu/section.md §0,§2 | analysis/443-data/78-ipu-ops/section.md §0'),
    'IPUO-0010': ('IPU main_process 调用者', '吻合',
        'main_process 真实入口为 file 0xA32720（尾池含 "ce_imgpipe_ipu_main_process"）；0x204BDA8 的 4B 虽解码为 bl #0xA33058，但目标落在 0xA32720 函数体中段且相邻字节不是合法 A64 代码，属误检/数据区。',
        'work/compress_pr_app.bin@0xA32720,0x204BDA8 | analysis/443-data/78-ipu-ops/section.md §2.1'),
    'IPUO-0071': ('DROP_IPU 触发条件', '限定',
        '已定位 still 6 元 int16 容器 id 链（param+0x16..+0x20，-1 结尾）与 SetContainer 的 type 白名单；DROP 与否由 usecase 描述符是否含 IPU 容器（type=0x14 候选）决定，非运行期二选一；具体拍摄模式→链的数据仍缺。',
        'work/compress_pr_app.bin@0xC72C50,0xBFD398 | analysis/443-data/113-drop2/section.md §2 | analysis/443-data/87-drop-ipu/section.md §3'),
    'IPUO-0072': ('IPU 是否恒在视频链', '限定',
        'movie 路由名表同时含 MOV_IPU1/0_TO_RSZ_1..4CORE 与 MOV_R2Y1/0_TO_RSZ_1..4CORE 旁路；Judge{Ipu,R2y,Cnr,Rsz}SkipConfig 与 SetSkipConfig 存在。故“恒在”不成立；默认主路径是否为 IPU 依赖 usecase/SkipConfig 运行值，静态未证。',
        'work/compress_pr_app.bin@0xBFD398,0x21879D8,0x218B1D8,0x218B508 | analysis/443-data/87-drop-ipu/section.md §3'),
    'IPUW-0018': ('IPU 版本串引用/主 base', '吻合',
        'IPU 版本串 "IPU 3.1 [ES2] driver v.1.3.1.0" @app 0x114CA70；复核全 app 无 ADRP+ADD 直接引用、无 8B 绝对指针引用，无法由版本串取主 base；主 base 仍未找到（35 报：app IPU 驱动区设备窗口字面量 0）。',
        'work/compress_pr_app.bin@0x114CA70,0x10CDCC0,0x1149A40 | analysis/443-data/35-ipu-wrap/section.md §0,§2.2'),
    'IPUW-0030': ('NoC bridge 数值 id/ipu_remap', '未决',
        'RTOS 0xADE40 的 ipu_remap 5×u32 字面量 5000/5625/6250/10000/7500 无单位；NoC bridge 只有名字串。缺：RTOS 定点反汇编/硬件地址映射文档。',
        'work/unpacked/rtos/rtos.bin@0xADE40,0xAD580 | analysis/443-data/35-ipu-wrap/section.md §3'),
    # LT / LTC
    'LT-0035': ('TDNR MMIO 写者', '限定',
        'TDNR 154 reg/unit 已切分（帧缓存 15+混合 48+其余）；app 对 TDNR base 0x162C0000 的 64 位字面量有 117 个但直接 str 0 条；消费/写者疑在 RTOS/CE 通道，app 内未定位。',
        'work/compress_pr_app.bin@0x162C0000 | analysis/443-data/80-ltm-tdnr/section.md | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/14_影像细表/README.md'),
    'LT-0036': ('TDNR 电源域', '限定',
        '443 §5 电源域表列 PD3=LTM1,TDNR1；与 LTM→TDNR 同域叙述一致；但 117 个 TDNR 基址字面量与转储代码不能单独证明实际电源路由，仍为限定。',
        'analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md §5 | work/compress_pr_app.bin@0x107D7D0'),
    'LTC-0007': ('LTM setter w0 语义', '限定',
        '0x107AF30 mov w21,#1；cmp w0,#1；b.eq 分支显示 w0 被当作 pipe 选择（1/2），而非 0/1/2 的 pipe 索引；w0=0 时 w23=0 走默认路径。物理 pipe 归属与运行时 w0 取值仍需调用者/运行证据。',
        'work/compress_pr_app.bin@0x107AF00..0x107AF40 | analysis/443-data/86-ltm-curve/section.md'),
    'LTC-0091': ('LTM setter w1 bank 语义', '未决',
        'setter 支持 w1=0..3；CE 调用实际用到 w1=0/2 与变量 w26/w22；bank 是双缓冲/每模式 bank 无静态证据。缺：live 只读快照或 RTOS 写序。',
        'work/compress_pr_app.bin@0x107AF00 | analysis/443-data/86-ltm-curve/section.md'),
    # MC / MODE
    'MCA-0017': ('MC 12 bank 色轴语义', '限定',
        'MC 反查 626 名/路（26 header+600 MCK），24 bank = 12 字母 × 2 idx；每 bank 5 子组×5 字；12 字母到 RGB/CMY/12 色相的用户语义无字符串/代码证据。',
        'work/compress_pr_app.bin@0x10A07A0 | analysis/443-data/73-mc-axes/section.md | analysis/443-data/65-mc-banks/section.md'),
    'MCA-0018': ('MC idx 0/1 语义', '限定',
        '同一字母下 idx 0（0x1080 区）与 idx 1（0x1680 区）两套结构完全同构、setter 顺序相同；候选“两级处理/CbCr 双平面/双色域”均无值级证据，不能定名。',
        'work/compress_pr_app.bin@0x10A07A0 | analysis/443-data/73-mc-axes/section.md'),
    'MCA-0019': ('MC 5 子组语义', '限定',
        '每 bank 5 子组、每组 3×3（结构直证）；“5 个亮度/饱和度插值节点”等语义无静态/运行证据。',
        'work/compress_pr_app.bin@0x10A07A0 | analysis/443-data/73-mc-axes/section.md | analysis/443-data/65-mc-banks/section.md'),
    'MCA-0020': ('MC 120 个 3×3 数学语义', '限定',
        '120 组 3×3 = 600 MCK 字×2 路（1080 u16/路）；静态可得的 4 组表为单位阵（0x400 对角），可证默认=单位变换，但运行期 DRAM 槽实际矩阵/色相旋转/饱和度角度未证。',
        'work/compress_pr_app.bin@0x1D13800,0x10A07A0 | analysis/443-data/73-mc-axes/section.md | analysis/443-data/65-mc-banks/section.md'),
    'MCB-0020': ('MC 系数符号/Q 格式', '限定',
        '打包代码只做 12-bit 零扩展、无 sxt；静态单位阵对角 0x400 支持 Q10(1.0) 候选，但无硬件位域/符号说明，不能确定 sN 与 Q 点。',
        'work/compress_pr_app.bin@0x10A07A0 | analysis/443-data/65-mc-banks/section.md | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/14_影像细表/README.md'),
    'MCB-0022': ('MC bank→色轴语义', '限定',
        '结构 12 字母 × 2 组已证；色轴名/顺序（RGB/CMY/12 色相/两级/双平面）无 SDK/文档/运行时读数，无法定。',
        'analysis/443-data/73-mc-axes/section.md | analysis/443-data/65-mc-banks/section.md'),
    'MCD-0026': ('MC 槽区 mapper', '未决',
        '槽区 base 0x110C83000（[0x11D2398B8]）为镜像外固定 DRAM 窗口；由谁建映射/清零（loader1 页表/RTOS/启动表）未闭环，app 内无 0x110C83000 立即数/清零循环。缺：loader1/RTOS 启动表或只读运行确认。',
        'work/compress_pr_app.bin@0x803850,0x11D2398B8 | analysis/443-data/89-mc-default/section.md'),
    'MCS-0027': ('MCK 生成 bit1/默认槽', '未决',
        'bit1 语义、#0x108 默认槽走风格路径还是备用路径、备用表是否运行期填仍未知；默认槽实测 MCB=0 与静态风格表非零矛盾需运行期读槽。',
        'work/compress_pr_app.bin@0x823DF0 | analysis/443-data/118-mc-src/section.md | work/realread/20261208/mc_000.bin'),
    'MCS-0028': ('MCK 默认槽冲突', '未决',
        '默认槽 #0x108 实测 MCB=0、MCK表=0x400；静态风格表 MCB 非零而备用路径 MCK=0，二者均不能同时解释；需运行期读/断点确认实际路径。',
        'analysis/443-data/118-mc-src/section.md | work/realread/20261208/mc_000.bin'),
    'MODE-0017': ('slvs_ec_lane_count', '未决',
        '通道/lane 数在 bigcfg(DRAM) 运行期块，静态 file 无内容；类块无 lane 字段。缺：运行期只读 bigcfg 或模拟器断点。',
        'analysis/443-data/42-mode-table/section.md | analysis/443-data/112-mode-f4/rows.csv'),
    # MPROD（9）
    **{f'MPROD-{n:04d}': ('24 模式产品档位', '限定',
        'SDM 描述符/几何/class/stride/T0 引用计数静态复算一致；零引用/少量引用只能说明当前 516 行 T0 未指向该 SDM，不能据此证明产品永不使用或指定用途。缺：菜单/rec 档位表或运行期模式记录。',
        'work/compress_pr_app.bin@0x20C44B0,0x209EBB8,0x209E810 | analysis/443-data/97-mode-product/section.md | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/22_管线/modes.csv')
        for n in (3, 4, 6, 9, 10, 11, 19, 20, 24)},
    # NC2 / NCONV / NREEP
    'NC2-0046': ('LTM 7→12 节点算式', '未决',
        '0x805CB4–0x805D30 的 12 项数组复制循环已证，前 7 项来自 eep 曲线；后 5 项来源/7→12 精确算术未建立。缺：继续数据流或模拟器快照。',
        'work/compress_pr_app.bin@0x805CB4..0x805D30,0x995580 | analysis/443-data/108-node2/section.md'),
    'NC2-0047': ('LTM CG 4→7/8 映射', '未决',
        '0x17D22 被读作 7 项、CGBD=7 只是数量巧合；未找到 4 节点→7/8 节点的转换公式或函数。缺：CG setter 下游数据流/运行快照。',
        'work/compress_pr_app.bin@0x995580,0x804C80 | analysis/443-data/108-node2/section.md'),
    'NC2-0048': ('LTM Linux 用户态消费者', '未决',
        '目前只扫 app/rtos/postboot；Linux 用户态二进制未做字节扫描。缺：rootfs 各二进制全量扫描或运行期确认。',
        'analysis/443-data/108-node2/section.md | work/unpacked/rootfs0,rootfs1（未扫）'),
    'NCONV-0039': ('BLD/CG/RCG 节点转换', '限定',
        '结构计数：BLD 12 项=6 段×2 端点（7 节点=6 段）；CG 8 项=4×2，但 BD 只有 7 值；未找到按该结构拆分的代码，仅数量巧合假说，未证。',
        'work/compress_pr_app.bin@0x107A2D0,0x8050E0 | analysis/443-data/102-node-conv/section.md'),
    'NREEP-0040': ('eep 0xEA68 残块', '未决',
        '0xEA68–0xEB40 216 B，首 8 u16=4,1,0,14,0,14,0,57344；读者归属未定位。缺：对 eep 指针/偏移扫描消费者或 live 读。',
        'work/upd_tools/out/v27_plain/18_eep_fix.bin@0xEA68 | analysis/443-data/44-nr-eep/section.md'),
    'NREEP-0088': ('3DNR BLDOF 方向', '未决',
        'BLDOF=255/0 的“current/reference”方向来自外部推断；原厂数据只显示 ramp 宽度。缺：单变量运行/RTOS 打包器或文档。',
        'work/upd_tools/out/v27_plain/18_eep_fix.bin@0xFD60 | analysis/443-data/44-nr-eep/section.md | analysis/443-data/54-dnr-trigger/section.md'),
    'NREEP-0089': ('3DNR 常量记录数/偏移', '限定',
        '复核 54/63 数据：V-Log 常量区 0x10B0E–0x10D10 共 514 B = rec0 0x40 + 9×0x32，正好 10 条；原表“10 vs 11”的 11 不成立。字段 +0x14(SPNR0EN)/+0x30 位置与 V-Log 0/第三套 1 的值已列；逐字段名仍部分依赖外部。',
        'work/upd_tools/out/v27_plain/18_eep_fix.bin@0x10B0E..0x10D10 | analysis/443-data/54-dnr-trigger/section.md §3.1,§5'),
    'NREEP-0092': ('eep 0xEA68 读者', '未决',
        '同 NREEP-0040：0xEA68–0xEB40 216 B 小表已直读，读者归属未定。缺：eep 指针引用扫描或 live 读。',
        'work/upd_tools/out/v27_plain/18_eep_fix.bin@0xEA68 | analysis/443-data/44-nr-eep/section.md'),
    # ORDER / PIPE
    'ORDER-0036': ('ISP 任务通知边', '未决',
        '127 任务表只有 name/entry/itskpri/stack/TID，无等待/通知目标；未逐函数反汇编各任务 tk_* 通知边。缺：任务函数级调用图/通知边分析或运行 trace。',
        'analysis/443-data/51-task-map/section.md | analysis/443-data/69-chain-order/section.md'),
    'ORDER-0041': ('ISP 链序未决项', '限定',
        '链序四项裁决已立（LTM 在 R2Y 前、TDNR 在 R2Y 前、WNR 在 RAW、3DNR 在 CNR 前）；仍缺：LTM 逐模式启用、TDNR 内部色彩、MEM 具体缓冲、CNR 输入面、IPU 视频链恒在、V-Log 旁路组合。',
        'analysis/443-data/69-chain-order/section.md §5 | analysis/443-data/63-vlog-chain/section.md §1.3'),
    'PIPE-0011': ('1PIPE/2PIPE 选路', '未决',
        '每模式 0x530 B bigcfg 为 DRAM 运行期块（base 0x10FA680B0+slot*0x530），静态无内容；谁在运行期选 1PIPE/2PIPE 未定位。缺：只读宽读 bigcfg 或运行写序。',
        'analysis/443-data/100-pipe/section.md | analysis/443-data/42-mode-table/section.md'),
    'PIPE-0025': ('2PIPE 双流用途', '未决',
        '无直接证据支持“录制+监看双流”；监看/取景走 CE→MONI→DISP，2PIPE 项全在 SRO/B2B/TDNR 前段；不能完全排除 pipe0 供 HDMI/监看。缺：工作项/pipe 分配运行期证据。',
        'analysis/443-data/100-pipe/section.md | analysis/443-data/22-main-isp/section.md'),
    'PIPE-0028': ('24 模式 pipe 分配', '未决',
        '24 条模式描述符无 pipe 字段，bigcfg 在 DRAM 运行期块；每模式 pipe 分配静态不可得。缺：只读 0x10FA680B0+slot*0x530 的 pipe/container 字段。',
        'analysis/443-data/100-pipe/section.md | analysis/443-data/42-mode-table/section.md'),
    'PIPE-0029': ('模式→prefab 索引', '未决',
        'prefab 名表 73 项与 13 份副本已解，但没有模式→prefab 的静态选择表；选择由运行时 usecase/container 配置给出。缺：setContainer usecase_num 来源/运行期 trace。',
        'work/compress_pr_app.bin@0xBFD398,0x21879D8 | analysis/443-data/100-pipe/section.md | analysis/443-data/113-drop2/section.md'),
    # PS / R2YIQ / R2YTAB / SHARP / WGT / MISC
    'PS-0039': ('PhotoStyle EG/DRC/NR 载体', '未决',
        'EG/DRC/NR 的真正静态载体未定位；已排除 0x1D13800，候选为 style 索引表，需从 0x20F15B0/0x20F15D8 反查。缺：继续反查 IQ 默认路径/表引用。',
        'analysis/443-data/43-photostyle/section.md | work/compress_pr_app.bin@0x20F15B0,0x20F15D8'),
    'R2YIQ-0049': ('R2Y IQ 全局设置块写者', '未决',
        '0x1_0F870000 全局设置块的写者未定位；下一步追写者/查 RTOS/postboot 或运行期只读。缺：RTOS/postboot 扫描或运行读回。',
        'analysis/443-data/50-r2y-iq/section.md | work/compress_pr_app.bin@0x81CF10'),
    'R2YTAB-0067': ('R2Y map_B 另一调用者', '未决',
        'B→槽 0x81F658 另有调用者未定位；与 C 成对（双通道/双 pipe）只是推测。缺：对 0x81F658 槽/0x823DF0 做全 xref。',
        'analysis/443-data/58-r2y-tables/section.md | work/compress_pr_app.bin@0x81F658,0x823DF0'),
    'SHARP-0200': ('R2Y 锐度/DRC 语义', '限定',
        'R2Y DRCCTL 0x16302EC0 与 LTM 0x16240000 独立；DRC=段增益压缩、LTM=局部色调映射；EG/SLPF 候选在 R2Y。但“local contrast=DRC+LTM”及风格→锐度表一一对应未证。',
        'work/compress_pr_app.bin@0x16302EC0,0x10A8020,0x10A8FD0 | analysis/443-data/41-r2y-sharp/section.md | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/17_画质/README.md'),
    'SHARP-0204': ('锐度参数表静态位置', '未决',
        'sett 只从参数指针读位域；唯一表是运行期 DRAM 数组 *0x1_17D20318；app .rodata 无 EG 值常量表。缺：运行期只读或找 IQ 默认/风格路径。',
        'work/compress_pr_app.bin@0x10A8020,0x10A8FD0 | analysis/443-data/41-r2y-sharp/section.md | analysis/443-data/50-r2y-iq/section.md'),
    'WGT-0001': ('R2Y TOP.CNTL 写者/语义', '未决',
        '0x16300000（IO_R2Y.TOP.CNTL）语义与写者未定位；全镜像 129 个指针槽+182 处 adrp/ldr 扫描无 store 到 +0；FGRCTL/SECCTL 同模式仅旁证。缺：RTOS/间接访问或运行读回。',
        'analysis/443-data/82-r2y-wgt/section.md | work/compress_pr_app.bin@0x827D60'),
    'MISC-0114': ('LUT 消费者函数', '未决',
        'lut_data/lut2_data 槽容量/全零、LUT_3D_SIZE 字符串与解析器已核；把槽读进 LUT 硬件/解析 .cube 的函数级 xref 未完成（seed 0x1E8F978 的 ADRP/ADD 全量 xref 未做）。缺：全镜像 xref 或运行 trace。',
        'analysis/443-data/09m-misc/section.md | work/compress_pr_app.bin@0x1E8F978,0x807430'),
    # VLOG
    'VLOG-0007': ('B2B/B2R V-Log 差异', '限定',
        '63/22 复核未找到 B2B/B2R 按 V-Log 选择的静态参数；B2B/B2R 属 RAW/Bayer 域，预期 style 无关；但未逐寄存器核 ctx[9]/flag，且无运行 diff。',
        'analysis/443-data/63-vlog-chain/section.md §1.2,§2.2 | analysis/443-data/22-main-isp/section.md §2.1-2.2'),
    'VLOG-0009': ('B2B V-Log 专属值', '限定',
        'B2B 的 966 个寄存器/名表来自 RAW 域初始化，未见 V-Log 专属值；63 未发现 V-Log 专用 B2B 表/分支。缺：模拟器切 V-Log 做寄存器 diff 才能排除运行期覆盖。',
        'analysis/443-data/63-vlog-chain/section.md §2.2 | analysis/443-data/122-b2b-seq/b2b_writes_values.csv'),
    'VLOG-0023': ('LTM V-Log 专属版本', '限定',
        'LTM 表（7 节点/4 节点、YLOG、RCG、knee）13 版冻结；未找到 LTM 专属 V-Log 静态表，但冻结不等于无 style 分支。缺：运行期对比 V-Log/标准下 0x16240000 写值。',
        'analysis/443-data/63-vlog-chain/section.md §2.3,§4 | analysis/443-data/44-nr-eep/section.md §7'),
    'VLOG-0078': ('CNR setter 反汇编', '吻合',
        'CNR setter 已定位并反汇编：IM_CNR_OTF_Ctrl_C @0x1052640（34 str 写 0x16405000..0x16405214）与 IM_CNR_OFL_Ctrl_C @0x10522A0（34 str 写 0x16406000+ch*0x1000..），入参 x1 均来自 reader R+0xEC；reader→setter 直接交接，无 IPC。',
        'work/compress_pr_app.bin@0x1052640..0x1052968,0x10522A0..0x10525DC,0x80147C,0x8018C4 | analysis/443-data/81-cnr-map/section.md §1-3 | analysis/443-data/75-cnr-ipc/section.md §4'),
    'VLOG-0096': ('普通 3DNR 常量区 SPNR', '限定',
        'V-Log 常量区 SPNR0EN/1EN=0（0x10B0E+0x14）已证；普通套常量区起点约 0xFB5A、布局与 SPNR 位仍未逐字段解（普通记录 0x3A、多 4 hw）。缺：普通常量区逐字节解析/live 读。',
        'work/upd_tools/out/v27_plain/18_eep_fix.bin@0xFB1E..0xFD5C | analysis/443-data/54-dnr-trigger/section.md §3.1,§5 | analysis/443-data/63-vlog-chain/section.md §2.5'),
    'VLOG-0104': ('WNR 辅助块', '限定',
        '0x125A2–0x127A0（11×0x2E PRO_B2B 候选）与 0x129F8–0x12BA0（第二套键/因子，与 HLG 族 512/1194/1195 同源）两区已直读；字段语义/是否 V-Log 专属未证。',
        'analysis/443-data/63-vlog-chain/section.md §2.6 | analysis/443-data/54-dnr-trigger/section.md §4 | work/upd_tools/out/v27_plain/18_eep_fix.bin@0x125A2,0x129F8'),
    'VLOG-0109': ('RSZ V-Log 专属参数', '限定',
        '63/22 未找到 V-Log 专属 RSZ 参数；RSZ 在 R2Y 之后，log 编码不应改变缩放几何；缺运行 diff 排除覆盖。',
        'analysis/443-data/63-vlog-chain/section.md §2.9 | analysis/443-data/22-main-isp/section.md §2.5'),
    'VLOG-0113': ('V-Log 视频文件终端', '未决',
        '17 的三段样片均未标 V-Log，09f-io 0 处 V-Log 命中；缺一段已知 V-Log 文件的 EXIF/colr/画面元数据（colr 需外部/真机文件）。',
        'analysis/443-data/63-vlog-chain/section.md §2.10,§4 | analysis/443-data/17-video-live/section.md §4'),
    'VLOG-0137': ('CNR MMIO 基址', '吻合',
        'CNR 基址 0x16400000 已由静态槽 [0x10529C0]/[0x1051B28]=0x16400000 与 OTF/OFL 写者 +0x4000/+0x6000 直证；io_regmap 有 1990 条 IO_CNR 名表条目。原“仅邻块候选/无基址字面量”已解决。',
        'work/compress_pr_app.bin@0x10529C0,0x1051B28,0x1052640,0x10522A0 | analysis/443-data/08e-awb/evidence/io_regmap.csv | analysis/443-data/81-cnr-map/section.md §1.1,§1.5'),
    'VLOG-0138': ('CNR setter 与寄存器名', '吻合',
        'CNR setter 为 app 内 IM_CNR_OTF_Ctrl_C(0x1052640) 与 IM_CNR_OFL_Ctrl_C(0x10522A0)，不再只到 reader；MCYTHH/LCCTH 等名由本地 io_regmap 直证（0x16407028/2C、0x16407118/1C 等），34 字段与 reader 对应。',
        'work/compress_pr_app.bin@0x1052640,0x10522A0,0x801C10 | analysis/443-data/08e-awb/evidence/io_regmap.csv | analysis/443-data/81-cnr-map/section.md §2,§3'),
    'VLOG-0139': ('R2Y V-Log 常量归属', '未决',
        'V-Log 分支把 1023/2/1024 写到 R2Y 参数块 +0x13E0/+0x14CC/+0x14DC（0x824740–0x82475C 已直读）；对应 NR/EG/CLPF/TC 哪一级未定。缺：R2Y 参数块偏移→IQ setter 逐字段对齐或 live 读。',
        'work/compress_pr_app.bin@0x824740..0x82475C | analysis/443-data/63-vlog-chain/section.md §2.4.4,§4 | analysis/443-data/50-r2y-iq/section.md'),
    'VLOG-0140': ('49 张 R2Y 增益表映射', '未决',
        'eep 0x12C40–0x14B94 的 49 张表只到区域级（Ynr/CLPF/edge），逐表→EG/NR/CLPF 寄存器组与 V-Log 用 C 表未静态闭合。缺：loader 0x1_1D254A20 下游/13 个 IQ setter 的偏移映射。',
        'analysis/443-data/63-vlog-chain/section.md §2.4.4,§4 | analysis/443-data/50-r2y-iq/section.md §5'),
    'VLOG-0141': ('3DNR 字段语义', '限定',
        'V-Log 套 0xFD60–0x10B0C 结构（10×7×0x32，key+24 hw）、常量记录 10 条、值（BLDBD3=0@ISO640、WGHTGOF、SPE0OF、SPNR0EN=0）已核；FDWEIGHT/MVDET/BLDOF/BLDBD3 等名来自外部 pq_3dnr，hw4/5、BLDOF 方向、常量 +0x14 逐字段单变量未证。',
        'work/upd_tools/out/v27_plain/18_eep_fix.bin@0xFD60,0x10B0E | analysis/443-data/54-dnr-trigger/section.md §3,§5 | analysis/443-data/63-vlog-chain/section.md §2.5'),
    'VLOG-0142': ('ctx[0xA74] 模式名', '未决',
        'ctx[0xA74] 的 mode {6,9,0xA..0x11} 已映射到 3DNR 表索引 0..9/默认；这些码对应用户可见模式名未闭合，外部也自述 unknown。缺：模式记录→菜单/拍摄模式映射或运行观测。',
        'analysis/443-data/54-dnr-trigger/section.md §2.3 | analysis/443-data/63-vlog-chain/section.md §4'),
    'VLOG-0143': ('静态照片 mode 0/8', '未决',
        'reader 0x801C34 对 ctx[0xA74] 有 tst #0xfffffff7 分支，显示 mode 0/8 可走另一路径；静态照片是否实际走 mode 0/8（绕过 4KB V-Log CNR）未证。缺：照片+视频单变量（V-Log JPEG vs 视频）或运行 trace。',
        'work/compress_pr_app.bin@0x801C30..0x801C38 | analysis/443-data/63-vlog-chain/section.md §4 | analysis/443-data/53-cnr-modes/section.md'),
    'VLOG-0145': ('49-knot V-Log 表拟合', '限定',
        'rec109 X[49] 0..16383、Y[49] 0..771 已直读（Y 末 771/771）；按 X/16383 直接代入标准式 y=0.241514*log10(5.6x+0.0523)+0.598206 得 Y 约 295..798，残差最大约 295 码、明显不符，说明不能直接套用标准式；尚未做含输入/输出归一化与偏移的最小二乘表级拟合，不能断言非标准 V-Log。',
        'work/compress_pr_app.bin@0x1D12A30,0x1D12A3C,0x1D12A9E | analysis/190-V-Log色度降噪深挖.md §4.4 | analysis/443-data/63-vlog-chain/section.md §4'),
    'VLOG-0146': ('B2B/B2R 是否读 ctx[9]', '限定',
        'ctx[9] 生成点 0x1D3C88A0 及已证读者为 CNR reader 0x801C10、3DNR builder 0x7F76A0；B2B/B2R 的 app 侧只发现 dump/名表与 RTOS 写者，未见 st/ldrb ctx[9] 证据；未穷举所有函数，故按限定。',
        'work/compress_pr_app.bin@0x1D3C8888..0x1D3C88A0,0x801C10,0x7F76A0 | analysis/443-data/63-vlog-chain/section.md §0 | analysis/443-data/54-dnr-trigger/section.md §2.1'),
    'VLOG-0147': ('LTM V-Log 曲线/参数', '限定',
        'LTM 表 13 版冻结且未找到 V-Log 专属曲线/参数；但表冻结不代表无 runtime style 分支，运行期 V-Log/标准 LTM 写值对比未做。',
        'analysis/443-data/63-vlog-chain/section.md §2.3 | analysis/443-data/86-ltm-curve/section.md'),
    'VLOG-0148': ('NR 滑杆与 CNR 4KB', '未决',
        '静态只见 reader 读 ctx[0x1FA](增益键)/ctx[0xA74](mode)/ctx[9]；菜单 NR 走 postboot1/MakeYC 路径（R353 §7.2）；滑杆是否改 4KB/eep 未证。缺：真机 V-Log NR -5/0/+5 单变量或 postboot1 数据流追踪。',
        'analysis/443-data/63-vlog-chain/section.md §4 | analysis/443-data/53-cnr-modes/section.md | work/compress_pr_app.bin@0x801C10'),
    'VLOG-0149': ('CNR 固定记录 24..43', '限定',
        '固定记录 52 u16 两窗值已直读；[24..43] 非零段 [30..34]=0,332,412,496,588、[35]=1、[36..39]=0,0,0,156、[40..41]=400,1；[44..48]=463/575/687/799/911 已证为边缘曲线并接到 reader/OTF 写者；[24..43] 逐项命名仍缺。',
        'work/upd_tools/out/v27_plain/18_eep_fix.bin@0xE6B6 | work/compress_pr_app.bin@0x8025E0..0x8026A4 | analysis/443-data/63-vlog-chain/section.md §2.7'),
    # WNR / WNRC
    'WNR-0043': ('WNR 域归属', '限定',
        'WNR 属 B2B ELF 子块（RAW 域）有 84/72/63 三重结构证据；dest+0x768 的消费者（RTOS/寄存器写循环）仍未定位，不能把“RAW 域”升级为实测。',
        'analysis/443-data/72-wnr/section.md | analysis/444-过程与试错/32_A组收尾/84-b2b-bits/section.md §4.7 | analysis/443-data/63-vlog-chain/section.md §2.6'),
    'WNR-0056': ('WNR dest+0x10C 常量', '限定',
        'builder1/2 都写 dest+0x10C..0x118 的 4×u32 常量（0xCA6B1B0B/0x4AF0F22A/0x45D58DFA/0x88B6…）已核；疑校验 magic/版本戳但语义未证。',
        'analysis/443-data/72-wnr/section.md | work/compress_pr_app.bin@0x1D22xxx'),
    'WNRC-0002': ('WNR builder 调用者', '限定',
        'app 全 36MB 的 BL/B/64bit-literal/ADR/ADRP+ADD 扫描无 builder 直接调用者（builder2 有 1 个 0x1D239CA4）；可见 0x803CA4 调 3DNR。调用链仍在 RTOS/预置函数表/运行期指针，app 内未证；缺 RTOS 交叉引用或动态。',
        'work/compress_pr_app.bin@0x8114F0,0x803CA4 | analysis/443-data/77-wnr-consumer/section.md | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/14_影像细表/README.md'),
    'WNRC-0013': ('WNR/ELF 槽目的假设', '未决',
        '若 WNR builder 与 builder2 同槽同 dest，则 WNR=slot+0x6DA0、ELF=slot+0x6F38；无调用者直证，搜 0x6DA0/0x6F38 读点为 0。缺：运行期槽/dest 直读或 RTOS 消费者。',
        'analysis/443-data/77-wnr-consumer/section.md | work/compress_pr_app.bin@0x803A20,0x8114F0'),
    'WNRC-0014': ('app 读 dest+0x768 负结果', '限定',
        'app 内 scan768b 18 处 ADD #0x768 均非本 builder x28 基底；0x6DA0/0x6F38 ADD/MEM 命中 0；app 无 WNR/ELF 子块读者。结论限于 app 静态；消费在 RTOS/ISP 固件未证。',
        'analysis/443-data/77-wnr-consumer/section.md | work/compress_pr_app.bin (全镜像扫描)'),
    'WNRC-0017': ('WNR 消费模块', '未决',
        '消费模块推测 RTOS 侧 ISP 固件（参数块下发）；具体消费函数/寄存器写序未定位，RTOS 反汇编本轮未做。缺：RTOS 反汇编或 live trace。',
        'analysis/443-data/77-wnr-consumer/section.md | work/unpacked/rtos/rtos.bin'),
    'WNRC-0030': ('WNR 控制字/矩阵语义', '未决',
        '0x808FD0 等候选消费者已定位但 WNR 块控制字/系数矩阵精确语义未解；缺 RTOS 打包/读块函数或运行期单变量读回。',
        'analysis/443-data/77-wnr-consumer/section.md | work/compress_pr_app.bin@0x808FD0'),
    'WNRC-0031': ('WNR dest 槽区', '限定',
        'pq 容器基址槽 0x110C83000（[0x11D239FC8]）与 idx*0x9A00 槽区由 75/81 报直证；WNR builder 的 dest 是否就是该槽区、+0x9A00 内具体偏移仍未证。',
        'work/compress_pr_app.bin@0x8037B0,0x11D239FC8 | analysis/443-data/75-cnr-ipc/section.md §4.2 | analysis/443-data/81-cnr-map/section.md §3.4'),
    'WNRC-0032': ('WNR 最终消费者', '未决',
        'app 内三重负结果（无 0x768 读者、无 B2B 直写、无跨镜像指针）支持消费者不在 app；落 RTOS/ISP 固件但具体函数未定位。缺：RTOS 全镜像消费者搜索/反汇编。',
        'analysis/443-data/77-wnr-consumer/section.md | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/14_影像细表/README.md'),
    # XCOL（跨机型）
    'XCOL-0012': ('S5 镜像长度', '吻合',
        'work/s5_all/03_program.bin 实测 16,674,816 B，与行一致；S5 V2.9 无 36 MB 解压 app/无 compress_pr TOC，老平台结构不能与 S5M2X 应用文件直接对照。',
        'work/s5_all/03_program.bin | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/22_管线/cross.csv'),
    'XCOL-0018': ('S5 RCG 搜索', '限定',
        'S5 03_program.bin 对 S5M2X RCG 64 B 精确命中 0，16 B 锚点 0；仅按文件偏移搜索，老平台若压缩/换表仍可能未命中。',
        'work/s5_all/03_program.bin | analysis/443-data/106-cross-color/section.md'),
    'XCOL-0025': ('G9M2 LUT 搜索', '限定',
        'G9M2 v27 app 对 707,472 B LUT 全体/256 B 前缀命中 0；LUT 资源可能为共享组件（app 外），app_body 非逐字节同源。',
        'work/af-global/w4a/g9m2_v27_app.bin | analysis/443-data/106-cross-color/section.md'),
    'XCOL-0026': ('S1R2 LUT 搜索', '限定',
        'S1R2 app 对 707,472 B LUT 全体/256 B 前缀命中 0；S1R2 共享 8.7 MB lut_data 组件，但 app body 不是逐字节同源。',
        'work/crackflow/s1r2_compress_pr_app.bin | analysis/443-data/106-cross-color/section.md'),
    'XCOL-0031': ('G9M2 GM setter 搜索', '限定',
        'G9M2 基准 GM 前 64 B 精确匹配 0 次；129 条 gamma 记录可证 GM 路径存在，但 writer 未定位。缺：G9M2 反汇编/功能串对照。',
        'work/af-global/w4a/g9m2_v27_app.bin | analysis/443-data/106-cross-color/section.md'),
    'XCOL-0051': ('S5 MC setter', '限定',
        'S5 03_program.bin 对 S5M2X MC 23,432 B 片段/0x8DE 参数块命中 0；老平台 MC 结构未定，不能从旧镜像证明无 MC 功能。',
        'work/s5_all/03_program.bin | analysis/443-data/106-cross-color/section.md'),
    'XCOL-0052': ('MC 系数跨机型比较', '限定',
        '五机型同序 RCG=5/5、LUT 全体=3/5、CC0/CC2 相同数 [(20,20),(20,20),(0,0),(0,0),(7,17)]；MC 系数来自运行期 0x8DE B 块，无静态 per-model 表，cross 只证明结构同构，值不可比。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/22_管线/cross.csv | analysis/443-data/106-cross-color/section.md'),
    'XCOL-0059': ('S5 CC0 搜索', '限定',
        'S5 03_program.bin 对 S5M2X 64 B CC0 窗及 12×s16 变体命中 0；老平台结构/偏移未定。',
        'work/s5_all/03_program.bin | analysis/443-data/106-cross-color/section.md'),
    'XCOL-0066': ('S5 CC2 搜索', '限定',
        'S5 03_program.bin 对 9 个 S5M2X CC2 矩阵+VLog 矩阵命中 0；老平台结构未定。',
        'work/s5_all/03_program.bin | analysis/443-data/106-cross-color/section.md'),
    'XCOL-0072': ('S5 vs S5M2X 色链表', '限定',
        'S5 03_program.bin 对 RCG/VLog gamma/CC0/CC2/MC setter 全 0 命中，不能据此断言同/不同链；S5 老平台结构未定。',
        'work/s5_all/03_program.bin | analysis/443-data/106-cross-color/section.md'),
    'XCOL-0077': ('五机型 SUMMARY', '限定',
        '复核 cross：RCG 五镜像均命中（5/5）；LUT 全体 3/5（G9M2/S1R2 未命中）；CC0/CC2 同序相同数为 [(20,20),(20,20),(0,0),(0,0),(7,17)]；MC 结构同构但系数不可比。仍缺 S5 链位置、G9M2 GM setter、G9M2/S1R2 LUT 表体解释。',
        'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/22_管线/cross.csv | analysis/443-data/106-cross-color/section.md'),
}

# 把上面全量条目合并进最终裁定
VERDICTS.update(BATCH_VERDICTS)

# 缺失靶点 RID 的补充锚点（初版；后续按深挖结果细化）
EXTRA_TARGETS = {
    'B2-0071': [('app', '0xE25E68', 'B2B.ELF 子块打印起址')],
    'B2-0088': [('app', '0x104F030', 'B2R F_B2R.CNTL 启停写者')],
    'B2-0102': [('app', '0x11499C8', 'LUTL/LUTE/LUTT 元组')],
    'CNRS-0095': [('app', '0x801C10', 'CNR reader'), ('app', '0x1052640', 'CNR OTF 写者')],
    'CNRS-0096': [('app', '0x801C10', 'CNR reader'), ('app', '0x1052640', 'CNR OTF 写者')],
    'CNRS-0099': [('app', '0x1052640', 'CNR OTF 写者'), ('app', '0x10522A0', 'CNR OFL 写者'), ('eep', '0xD800', 'CNR eep 窗')],
    'CNRS-0100': [('eep', '0xE6B6', 'CNR 固定记录'), ('app', '0x801C10', 'CNR reader')],
    'CNRS-0101': [('app', '0x801C10', 'CNR reader'), ('app', '0x8013A0', 'OTF 落地'), ('app', '0x8017E0', 'OFL 落地')],
    'CNRS-0102': [('app', '0x801C10', 'CNR reader'), ('app', '0x8013A0', 'OTF 落地'), ('app', '0x8017E0', 'OFL 落地')],
    'CNRS-0103': [('app', '0x1052640', 'CNR OTF 写者'), ('app', '0x10522A0', 'CNR OFL 写者')],
    'CNRS-0112': [('app', '0x1052640', 'CNR OTF 写者'), ('app', '0x10522A0', 'CNR OFL 写者')],
    'CNRS-0107': [('app', '0x1072D60', 'HDR 寄存器打包器'), ('app', '0x1073B78', 'HDR MMIO 基址槽 0x162D0000')],
    'CEC-0040': [('app', '0xA61C60', 'CE R2Y 函数 1'), ('app', '0x801C10', 'pq CNR reader')],
    'CNRI-0044': [('app', '0x8017E0', 'OFL 落地'), ('app', '0x10522A0', 'CNR OFL 写者')],
    'IPU-0046': [('app', '0xA32720', 'IPU 主处理')],
    'IPUO-0010': [('app', '0x204BDA8', 'IPU 主处理候选调用点'), ('app', '0xA32720', 'IPU 主处理真实入口')],
    'IPUO-0071': [('app', '0xBFD398', 'prefab 名表'), ('app', '0xC72C50', 'still SetContainer')],
    'IPUO-0072': [('app', '0xBFD398', 'prefab 名表'), ('app', '0xC72C50', 'still SetContainer')],
    'IPUW-0018': [('rtos', '0xAF208', 'IPU 类别名表'), ('rtos', '0xAF2A0', 'IPU 类别址表')],
    'IPUW-0030': [('rtos', '0xADE40', 'addrconv ipu_remap'), ('rtos', '0xAF208', 'IPU 类别名表')],
    'LT-0035': [('app', '0xE7D7D0', 'LTM/TDNR dump 单元')],
    'LT-0036': [('app', '0xE7D7D0', 'LTM/TDNR dump 单元')],
    'LTC-0091': [('app', '0x107AF00', 'LTM 曲线 setter')],
    'NREEP-0040': [('eep', '0xEA68', 'SRO 残块 216B')],
    'NREEP-0092': [('eep', '0xEA68', 'SRO 残块 216B')],
    'SHARP-0200': [('app', '0x10A8020', 'R2Y DRC 写者'), ('app', '0x10A8FD0', 'R2Y DRC 打包')],
    'SHARP-0204': [('app', '0x10A8020', 'R2Y DRC 写者'), ('app', '0x10A8FD0', 'R2Y DRC 打包')],
    'VLOG-0078': [('app', '0x1052640', 'CNR OTF 写者'), ('app', '0x801C10', 'CNR reader')],
    'VLOG-0137': [('app', '0x801C10', 'CNR reader'), ('app', '0x1052640', 'CNR OTF 写者')],
    'VLOG-0138': [('app', '0x1052640', 'CNR OTF 写者'), ('app', '0x10522A0', 'CNR OFL 写者')],
    'VLOG-0149': [('eep', '0xE6B6', 'CNR 固定记录 52 u16')],
    'WNRC-0014': [('app', '0x803A20', 'WNR/ELF 分派槽')],
    'WNRC-0017': [('app', '0x8114F0', 'WNR/ELF 构造器')],
    'WNRC-0031': [('app', '0x8037B0', 'WNR 槽 dispatcher')],
    'WNRC-0032': [('app', '0x8114F0', 'WNR/ELF 构造器')],
    'B2-0102': [('app', '0x11499C8', 'LUTL/LUTE/LUTT 元组')],
    'XCOL-0012': [('app_s5', '0x0', 'S5 V2.9 program 基址')],
    'XCOL-0018': [('app_s5', '0x0', 'S5 全镜像 RCG 搜索')],
    'XCOL-0025': [('app_g9m2', '0x0', 'G9M2 app 全镜像 LUT 搜索')],
    'XCOL-0026': [('app_s1r2', '0x0', 'S1R2 app 全镜像 LUT 搜索')],
    'XCOL-0031': [('app_g9m2', '0x0', 'G9M2 GM 入口搜索')],
    'XCOL-0051': [('app_s5', '0x0', 'S5 MC 片段搜索')],
    'XCOL-0052': [('app', '0x0', '五机型 MC 系数对照')],
    'XCOL-0059': [('app_s5', '0x0', 'S5 CC0 片段搜索')],
    'XCOL-0066': [('app_s5', '0x0', 'S5 CC2 片段搜索')],
    'XCOL-0072': [('app_s5', '0x0', 'S5 色彩链表搜索')],
    'XCOL-0077': [('app', '0x0', '五机型同序对照')],
}
# 给 MPROD 的 9 条补 app 描述符/模式表锚点
for rid, slot, desc in [
    ('MPROD-0003', 2, '0x20C4500'), ('MPROD-0004', 3, '0x20C4528'), ('MPROD-0006', 5, '0x20C4578'),
    ('MPROD-0009', 8, '0x20C45F0'), ('MPROD-0010', 9, '0x20C4618'), ('MPROD-0011', 10, '0x20C4640'),
    ('MPROD-0019', 18, '0x20C4780'), ('MPROD-0020', 19, '0x20C47A8'), ('MPROD-0024', 23, '0x20C4848')]:
    EXTRA_TARGETS[rid] = [('app', '0x20C44B0', '24 模式描述符基址'), ('app', desc, f'slot{slot} SDM 描述符')]

# GPU/GPUI 锚点（取源行内列出的代码点；不猜）
GPU_ANCHORS = {
    'GPUDE-0033': [('app', '0xB0F224', 'GALCORE_VERSION 构造')],
    'GPUDE-0036': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0037': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0038': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0039': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0040': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0041': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0042': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0043': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0044': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0045': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0046': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0060': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0061': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0062': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0073': [('app', '0xB0DB84', 'galcore vtable 调用')],
    'GPUDE-0074': [('app', '0xB23D30', 'GPU 提交函数')],
    'GPUDE-0079': [('app', '0xB2473C', 'GPU ISR 状态掩码'), ('app', '0xB2E820', 'GPU ISR 注册')],
    'GPUI-0017': [('app', '0xBB5D80', 'GPU ISR 安装器'), ('rtos', '0x1887F8', 'GPU 描述符表')],
    'GPUI-0030': [('app', '0xB246F0', 'GPU 通知代码点')],
    'GPUI-0033': [('app', '0xB24874', 'GPU 恢复-读命令地址')],
    'GPUI-0035': [('app', '0xB248DC', 'GPU 恢复-控制字')],
    'GPUI-0037': [('app', '0xB247A0', 'GPU 第二状态通道')],
    'GPUI-0053': [('app', '0xB2DF40', 'GPU 环形队列')],
}
EXTRA_TARGETS.update(GPU_ANCHORS)
for j in range(1, 11):
    rid = f'GPUI-{j:04d}'
    if rid not in EXTRA_TARGETS:
        EXTRA_TARGETS[rid] = [('app', '0xB246F0', 'GPU ISR 通知路径')]


def build_targets(scope, ex):
    rids = {r['RID'] for r in scope}
    out = defaultdict(set)
    for rid, vals in ex.items():
        for m, o, t in vals:
            out[rid].add((m, o, t))
    for rid, vals in EXTRA_TARGETS.items():
        if rid in rids:
            for m, o, t in vals:
                out[rid].add((m, o, t))
    return out


RESULT_VALUES = {'吻合', '限定', '差异', '未决'}


def fallback_verdict(r, d):
    pref = r['RID'].split('-')[0]
    text = (d.get('说明') or r.get('核心结论') or '').strip()
    # 初版：保留原结论但明确列为本轮仍未闭环；最终版将逐条替换
    return (
        d.get('检查项目') or r.get('复核主题') or f'{pref} 复核',
        '未决',
        f'初版保留未决：{text}；本轮尚需完成后继代码/数据核对（最终版补缺证与下一步）。',
        (d.get('证据来源') or '') + ' | ' + (r.get('代码位置摘要') or '')
    )


def verify_inputs_and_facts():
    """独立复算断言：输入指纹 + 本目录结论依赖的关键字节/指令事实。"""
    a = APP.read_bytes(); r = RTO.read_bytes(); e = EEP.read_bytes()
    assert len(a) == 36160000 and sha16(a) == EXPECT_INPUT_SHA['compress_pr_app.bin']
    assert len(r) == 1726976 and sha16(r) == EXPECT_INPUT_SHA['rtos.bin']
    assert len(e) == 131072 and sha16(e)[:8] == EXPECT_INPUT_SHA['18_eep_fix.bin']
    # CNR setter/base + reader offsets
    assert struct.unpack_from('<Q', a, 0x10529C0)[0] == 0x16400000
    assert struct.unpack_from('<Q', a, 0x1051B28)[0] == 0x16400000
    # reader 0x801C10 reads ctx+0x1FA/0xA74; CEC 7 函数不读
    assert a[0x801C2C:0x801C30] == bytes.fromhex('14f4c379')  # ldrsh w20,[x0,#0x1fa]
    assert a[0x801C30:0x801C34] == bytes.fromhex('00744ab9')  # ldr w0,[x0,#0xa74]
    # B2B/B2R names
    rows = read_csv(BASE / '03_ISP/unit0.csv')
    pa = {x['pa'].lower(): x['name'] for x in rows}
    assert pa['0x16220800'] == 'IO_B2R[0].F_B2R.CNTL.word'
    assert pa['0x16220808'] == 'IO_B2R[0].F_B2R.B2RINTF.word'
    assert pa['0x16220a50'] == 'IO_B2R[0].ELNLV.word'
    assert pa['0x16220d0c'] == 'IO_B2R[0].CDCUS.word'
    assert pa['0x16200800'] == 'IO_PRO.B2B[0].ELF.ELFTRG.word'
    # eep facts
    assert list(struct.unpack_from('<4H', e, 0xD802)) == [1023, 768, 512, 256]
    assert list(struct.unpack_from('<4H', e, 0xDF7E + 10)) == [102, 76, 51, 25]
    assert list(struct.unpack_from('<5H', e, 0xE6B6 + 88)) == [463, 575, 687, 799, 911]
    assert struct.unpack_from('<H', e, 0xE71E)[0] == 128
    # color tables
    assert list(struct.unpack_from('<18I', a, 0x1D0B5D0)) == [9, 9, 9, 18, 10, 16, 18, 11, 12, 13, 13, 18, 18, 14, 15, 16, 18, 18]
    assert a[0x1E8F978:0x1E8F984] == b'LUT_3D_SIZE\0'
    # GPU version constant and INTID151 entry
    assert a[0xB0F224:0xB0F22C] == bytes.fromhex('441398524400a072')  # mov w4,#0xc09a; movk w4,#2,lsl#16
    assert struct.unpack_from('<Q', r, 0x1887F8 + 0x10)[0] == 0x11D5F4D40
    assert struct.unpack_from('<Q', r, 0x1887F8 + 0x30)[0] == 0x11DB02E90
    # VLOG rec109 Y endpoints
    assert list(struct.unpack_from('<2H', a, 0x1D12A30 + 0x6E + 47 * 2)) == [771, 771]
    # S5 image size
    assert (ROOT / 'work/s5_all/03_program.bin').stat().st_size == 16674816


def main(check=False):
    verify_inputs_and_facts()
    scope, det = load_scope()
    rids = {r['RID'] for r in scope}
    missing_verdict = sorted(rids - set(VERDICTS))
    assert not missing_verdict, f'未裁定 RID: {missing_verdict}'
    ex = existing_targets(rids)
    tgs = build_targets(scope, ex)

    rows = []
    counts = Counter()
    for r in scope:
        rid = r['RID']
        d = det[rid][0]
        if rid in VERDICTS:
            test, res, detail, src = VERDICTS[rid]
        else:
            test, res, detail, src = fallback_verdict(r, d)
        assert res in RESULT_VALUES, (rid, res)
        assert test and detail and src, (rid, 'empty field')
        rows.append((rid, test, res, detail, src))
        counts[res] += 1
        if rid not in tgs:
            # 最后兜底：用原表寄存器/file_offset 作为锚点
            fo = (r.get('原始文件偏移') or '').strip()
            rg = (r.get('寄存器') or '').strip()
            m = re.search(r'0x[0-9A-Fa-f]{4,}', fo) or re.search(r'0x[0-9A-Fa-f]{4,}', rg)
            off = m.group(0) if m else '0x0'
            tgs[rid].add(('app', off, test))

    tg_rows = []
    for r in scope:
        rid = r['RID']
        for m, o, t in sorted(tgs[rid], key=lambda x: (x[0], int(x[1], 16) if x[1].startswith('0x') else 0, x[2])):
            tg_rows.append((rid, m, o, t))

    rid_buf = io.StringIO(newline='')
    w = csv.writer(rid_buf, lineterminator='\n')
    w.writerow(['rid', 'test', 'result', 'detail', 'source'])
    w.writerows(rows)
    rid_new = rid_buf.getvalue().encode('utf-8')

    tg_buf = io.StringIO(newline='')
    w = csv.writer(tg_buf, lineterminator='\n')
    w.writerow(['rid', 'module', 'offset', 'topic'])
    w.writerows(tg_rows)
    tg_new = tg_buf.getvalue().encode('utf-8')

    if check:
        ok = True
        for name, new in [('rid.csv', rid_new), ('targets.csv', tg_new)]:
            p = OUT / name
            if not p.exists() or p.read_bytes() != new:
                print('MISMATCH', name)
                ok = False
        print('CHECK', 'OK' if ok else 'FAIL')
        return 0 if ok else 1

    (OUT / 'rid.csv').write_bytes(rid_new)
    (OUT / 'targets.csv').write_bytes(tg_new)
    print('wrote', len(rows), 'rid rows,', len(tg_rows), 'target rows')
    print('results:', dict(counts))
    # 覆盖断言
    assert len(rows) == 166 and len({x[0] for x in rows}) == 166
    assert all(len(x) == 5 and all(x) for x in rows)
    assert all(t[0] in rids for t in tg_rows)
    print('SELF-CHECK OK')
    return 0


if __name__ == '__main__':
    sys.exit(main('--check' in sys.argv))
