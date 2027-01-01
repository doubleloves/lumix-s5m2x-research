#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""生成 rows.csv / relations.csv / graph.json（03-sensor-af）。
纯离线：只读 work/compress_pr_app.bin（校验用），不写其他目录。
用法：python3 build_outputs.py
"""
import csv, json, os, struct

HERE = os.path.dirname(os.path.abspath(__file__))
OUTDIR = os.path.dirname(HERE)  # 03-sensor-af/
BASE = 0x11CA36000


def va(fo):  # app VA
    return 0x1_1CA36000 + fo


def pa(fo):
    return 0x4_1CA36000 + fo


def hx(v):
    if v is None or v == '':
        return ''
    if isinstance(v, int):
        if v == 0:
            return '0x0'
        if v >= 0x1_00000000:
            return '0x%X_%08X' % (v >> 32, v & 0xFFFFFFFF)
        return '0x%X' % v
    if isinstance(v, str):
        return v
    if v >= 0x1_00000000:
        # 36-bit grouping
        return '0x%X_%08X' % (v >> 32, v & 0xFFFFFFFF)
    return '0x%X' % v


def app(fo):
    return dict(file_offset=hx(fo), va=hx(va(fo)), pa=hx(pa(fo)))


# ---------------- rows ----------------
R = []


def add(rid, wf, seq, stage, lane, layer, comp, fo=None, ln=None, v=None, p=None,
        reg='', bits='', val='', mean='', ev='', conf='◆', tags=''):
    R.append(dict(rid=rid, workflow=wf, stage_seq=str(seq), stage=stage, lane=lane,
                  layer=layer, component=comp, file_offset=hx(fo), length='' if (ln is None or ln == 0) else str(ln),
                  va=hx(v), pa=hx(p), register=reg, bits=bits, value=val,
                  meaning=mean, evidence=ev, confidence=conf, tags=tags))


APP = 'work/compress_pr_app.bin'
EV = '本表实测；' + APP

# ---- WF05 基础注册 ----
add('SEN5-0001', 'WF05', 1, '传感器模式表注册', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C3120)['file_offset'], 4608, app(0x20C3120)['va'], app(0x20C3120)['pa'],
    val='base=0x20C3120', mean='SDM 结构体数组基址：24 slot×0xC0=4608B，按 slot 物理排列（不是按 id）', ev=EV + ':0x20C3120；D:09o-sensor §2', tags='sdm;array;base')
add('SEN5-0002', 'WF05', 1, '传感器模式表注册', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C4320)['file_offset'], 384,
    app(0x20C4320)['va'], app(0x20C4320)['pa'], val='24×16B', mean='id→slot 指针表：entry.id 恒等于下标，entry.ptr 指向 slot 结构体；id 序与 slot 序不同',
    ev=EV + ':0x20C4320；D:09o-sensor §3.1', tags='sdm;pointer-table')
add('SEN5-0003', 'WF05', 1, '传感器模式表注册', 'RTOS', 'data', 'compress_pr_app.bin', '', 24, '', '', val='id→slot=' + str([0, 1, 2, 3, 23, 4, 15, 16, 17, 5, 6, 18, 7, 19, 20, 21, 22, 8, 9, 10, 11, 12, 13, 14]),
    mean='slot→id 置换表：任何按 id 的写入都必须先经该置换，否则改错结构体', ev='D:09o-sensor §0/§3.1；本表按指针表逐项复核', tags='sdm;permutation')
add('SEN5-0004', 'WF05', 1, '传感器模式表注册', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C44B0)['file_offset'], 960,
    app(0x20C44B0)['va'], app(0x20C44B0)['pa'], val='24×40B', mean='per-slot 40B 描述符（class_ptr/gate/bigcfg_ptr/timing_ptr/area_ptr 五件套），24 项全满',
    ev=EV + ':0x20C44B0；D:09o-sensor §3.2', tags='sdm;descriptor')
add('SEN5-0005', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C3120)['file_offset'], 192,
    app(0x20C3120)['va'], app(0x20C3120)['pa'], reg='SDM+0x24', bits='[15:0]', val='1/2/3', mean='SDM+0x24=h 水平相数：h=1 保留 L/R 相位（PDAF 前提），h=2 片内相加使相位归零', ev=EV + ':0x20C3120+0x24；D:09o §2；09e §4.1', tags='sdm;h;pdaf')
add('SEN5-0006', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C3120)['file_offset'], 192,
    app(0x20C3120)['va'], app(0x20C3120)['pa'], reg='SDM+0x26', bits='[15:0]', val='1/2/3/6/12', mean='SDM+0x26=v 垂直分条数（senStripNum 家族）：v=3 需要 3 条带，直接影响 PDAF 条带装配', ev=EV + ':0x20C3120+0x26；09e §4.1；579/638', tags='sdm;v;strip')
add('SEN5-0007', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C3120)['file_offset'], 192,
    app(0x20C3120)['va'], app(0x20C3120)['pa'], reg='SDM+0x8E', bits='[15:0]', val='0/1', mean='SDM+0x8E=PD 输出使能字节（本表由 24 项原始字节复核：=1 恰 {1,12,13,23}）',
    ev=EV + ':0x20C3120..0x20C4320；D:09o raw192；579/638 语义', tags='sdm;pd-enable')
add('SEN5-0008', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', '', 24, '', '',
    val='h=1 集合={0,1,2,3,10,11,12,13,14,23}（10 个）', mean='24 SDM 的 h=1 集合（逐字节复算）：**728a §2.3 写 7 个 {1,10,11,12,13,14,23} 是错的，漏 0/2/3**',
    ev=EV + ':SDM+0x24 24 项；D:09o raw192；errata vs 728a §2.3', tags='sdm;errata;h1')
add('SEN5-0009', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', '', 24, '', '',
    val='+0x8E=1 集合={1,12,13,23}', mean='PD enable=1 的 4 个 SDM：1/12/13（可录）与 23（仅 live 引用）', ev=EV + ':SDM+0x8E', tags='sdm;pd;set')
add('SEN5-0010', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', '', 24, '', '',
    val='tail 非零集合={1,12,13,23}', mean='SDM+0xA0..+0xBB（14×u16）非零集合与 +0x8E=1 完全重合：是 PD 的第二个（独立）字节标记；09o §2.1/585/728a 均写错（只写 SDM23）',
    ev=EV + ':SDM+0xA0 24 项；errata vs D:03-sensor-isp §2.1（源头）/09o §2.1/585 §1.2/728a U6', tags='sdm;tail;errata')
add('SEN5-0011', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C31E0)['file_offset'], 28,
    app(0x20C31E0)['va'], app(0x20C31E0)['pa'], reg='SDM1+0xA0', bits='14×u16', val='81,4,12,0,6055,3997,13,81,4,12,0,6055,3997,0',
    mean='SDM1 的 tail 全 14 值（第一族：两半结构，v13=0）', ev=EV + ':0x20C31E0+0xA0', tags='sdm;tail;value')
add('SEN5-0012', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C40E0)['file_offset'], 28,
    app(0x20C40E0)['va'], app(0x20C40E0)['pa'], reg='SDM12+0xA0', bits='14×u16', val='83,4,12,0,0,0,13,83,4,12,0,0,0,0',
    mean='SDM12 的 tail 全 14 值（585 勘误只列 SDM1/13/23，漏了 SDM12）', ev=EV + ':0x20C40E0+0xA0', tags='sdm;tail;value')
add('SEN5-0013', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C41A0)['file_offset'], 28,
    app(0x20C41A0)['va'], app(0x20C41A0)['pa'], reg='SDM13+0xA0', bits='14×u16', val='85,4,12,0,0,0,13,85,4,12,0,0,0,0',
    mean='SDM13（APS-C/PIXEL 16:9 h1v1，唯一 60p+PD 原生可录）的 tail 全 14 值', ev=EV + ':0x20C41A0+0xA0', tags='sdm;tail;value')
add('SEN5-0014', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C3420)['file_offset'], 28,
    app(0x20C3420)['va'], app(0x20C3420)['pa'], reg='SDM23+0xA0', bits='14×u16', val='37,4,4,0,6055,1333,13,37,4,4,0,6055,1333,1',
    mean='SDM23（h1v3 6084×1352）的 tail 全 14 值；tail[4]=6055=Hwin-29、tail[5]=1333=Vwin-19，像末像素坐标（◇，读者未定位）',
    ev=EV + ':0x20C3420+0xA0；D:09o §3.4', tags='sdm;tail;value')
add('SEN5-0015', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', '', 24, '', '',
    val='+0x8A 全 24 项=0', mean='+0x8A（senStripNum 家族）本机 24 项全 0；S9 版本才=1（不能把 S9 值当 S5）', ev=EV + ':SDM+0x8A；738a §3.1', tags='sdm;+8a')
add('SEN5-0016', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C41A0)['file_offset'], 192,
    app(0x20C41A0)['va'], app(0x20C41A0)['pa'], reg='SDM13', bits='整表', val='Hwin4164/Vwin2348/Htot4184/Vtot2362/Hact4160/Vact2320/h1/v1/class12/stride2112',
    mean='SDM13 全几何（APS-C/PIXEL 16:9）：584–586 Mpix/s（59%），h=1 且 +0x8E=1 ⇒ 原生 60p+PDAF 唯一可录档', ev=EV + ':0x20C41A0；D:09o §2', tags='sdm;sdm13')
add('SEN5-0017', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C3420)['file_offset'], 192,
    app(0x20C3420)['va'], app(0x20C3420)['pa'], reg='SDM23', bits='整表', val='Hwin6084/Vwin1352/Vst24/Htot6104/Vtot1358/Hact6064/Vact1342/h1/v3/class12/stride3072',
    mean='SDM23 全几何（h1v3，3:2）：原生 PD 结构保留，但只被 live 行引用（非录制格式）', ev=EV + ':0x20C3420；D:09o §2；728g §一', tags='sdm;sdm23')
add('SEN5-0018', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C3A20)['file_offset'], 192,
    app(0x20C3A20)['va'], app(0x20C3A20)['pa'], reg='SDM7', bits='整表', val='3042×2026/h2v2/+0x8E=0/class12',
    mean='SDM7：FULL 1080p59.94 MP4 录制行（eSM46）解析结果，h=2 ⇒ 录制层无相位', ev=EV + ':0x20C3A20；728g §一；T0[46]=7', tags='sdm;sdm7;full60')
add('SEN5-0019', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C3960)['file_offset'], 192,
    app(0x20C3960)['va'], app(0x20C3960)['pa'], reg='SDM18', bits='整表', val='3042×1718/h2v2/+0x8E=0/class12',
    mean='SDM18：FULL 1080p59.94 MOV 菜单主行（eSM42）解析结果，h=2 ⇒ 无相位', ev=EV + ':0x20C3960；728g §一；T0[42]=18', tags='sdm;sdm18;full60')
add('SEN5-0020', 'WF05', 2, 'SDM 结构体', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C4020)['file_offset'], 192,
    app(0x20C4020)['va'], app(0x20C4020)['pa'], reg='SDM11', bits='整表', val='6084×2388/h1v1/+0x8E=0/+0x8C=0x0101',
    mean='SDM11（2.55:1 全宽 h1）：h=1 但 PD enable=0 ⇒ 只差一个使能字节的候选（738a U2 的 443 原始字节）', ev=EV + ':0x20C4020；D:09o §11#7', tags='sdm;sdm11')

# ---- TG ----
add('SEN5-0021', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C4870)['file_offset'], 1264,
    app(0x20C4870)['va'], app(0x20C4870)['pa'], val='79×16B', mean='TG 索引表：79 项 {u32 mode,u32 fps,u64 rec_ptr}，idx78 是 mode24 哨兵（fps=0）', ev=EV + ':0x20C4870；D:09o §4.1', tags='tg;index')
add('SEN5-0022', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BD1B0)['file_offset'], 3120,
    app(0x20BD1B0)['va'], app(0x20BD1B0)['pa'], val='78×40B', mean='TG 40B 参数记录池（clock/flag_a/HD/HD2/VD/linebase/ext_ptr/flag_b）；78 条 sha 全不同', ev=EV + ':0x20BD1B0；D:09o §4.2', tags='tg;record')
add('SEN5-0023', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BD548)['file_offset'], 40,
    app(0x20BD548)['va'], app(0x20BD548)['pa'], reg='TGrec23', bits='整记录', val='clock96000/HD800/HD2=800/VD2002/linebase120',
    mean='新事实：TGi18(mode4,5994) 与 TGi78(mode24 哨兵,fps0) 共用 rec23；若新注 mode24 直接用 idx78 会拿到 mode4 的时序',
    ev=EV + ':0x20C4870+16*18/+16*78 指针均指 0x20BD548；本表逐项复核', tags='tg;sentinel;new')
add('SEN5-0024', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BD4F8)['file_offset'], 40,
    app(0x20BD4F8)['va'], app(0x20BD4F8)['pa'], reg='TG(23,5994)', bits='整记录', val='sha4832e2d1/clock96000/flag_a0xFFFC0000/HD616/HD2616/VD2600/linebase200/ext0x11EAF4BC0/flag_b0xFFFC0000',
    mean='TG(23,5994)=TGi74→rec21：SDM23 h1v3 的时序记录', ev=EV + ':0x20C4870+16*74→0x20BD4F8', tags='tg;tg23')
add('SEN5-0025', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BD868)['file_offset'], 40,
    app(0x20BD868)['va'], app(0x20BD868)['pa'], reg='TG(7,5994)', bits='整记录', val='sha6b7fd816/flag_a0/HD616/HD2616/VD2600/linebase200/ext0x11EAF71E8/flag_b0xFFFE0000',
    mean='TG(7,5994)=TGi24→rec43：SDM7 的时序记录；与 TG23 只 5 B 不同 ⇒ **728a「逐字节相同」错**', ev=EV + ':0x20C4870+16*24→0x20BD868；errata vs 728a §2.4', tags='tg;tg7;errata')
add('SEN5-0026', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', '', 0, '', '',
    val='TG23 vs TG7 差异：+0x06..0x07(flag_a)、+0x18..0x19(ext_ptr)、+0x22(flag_b)，共 5 B',
    mean='TG23/TG7 精确差异字节：相同的是 clock/HD/HD2/VD/linebase 与零字段，不同的是 flag_a/ext_ptr/flag_b 三处（sha 不同）',
    ev=EV + ':0x20BD4F8 vs 0x20BD868 逐字节 diff；errata vs 728a §2.4', tags='tg;diff;errata')
add('SEN5-0027', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', '', 0, '', '',
    val='flag_a=flag_b=0xFFFC0000 只出现在 rec18..21（mode23×4）', mean='新事实：TG 记录 flag 家族里 0xFFFC0000/0xFFFC0000 是 mode23 专属（modes 4/7/15/16 用 0xFFFE0000/0xFFFF0000），可作 SDM23 族的第二识别',
    ev=EV + ':78 条记录 flag 聚合（34 组为 0）', tags='tg;flag;new')
add('SEN5-0028', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20C4D60)['file_offset'], 2472,
    app(0x20C4D60)['va'], app(0x20C4D60)['pa'], val='103×24B', mean='TG VFR 表：103 条 {mode,fps,HD,HD2,VD,linebase,p1,p2}；扫描到 mode==24 终止（实测 103 条）', ev=EV + ':0x20C4D60..0x20C5708', tags='tg;vfr')
add('SEN5-0029', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BDD18)['file_offset'], 40,
    app(0x20BDD18)['va'], app(0x20BDD18)['pa'], reg='TG(13,5994)', bits='整记录', val='HD616/VD2600/linebase190',
    mean='TG(13,5994)=TGi46→rec73：SDM13（APS-C 60p/PDAF）时序；linebase=190 是 APS-C 独有', ev=EV + ':0x20C4870+16*46', tags='tg;tg13')
add('SEN5-0030', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BDBD8)['file_offset'], 40,
    app(0x20BDBD8)['va'], app(0x20BDBD8)['pa'], reg='TG(11,5994)', bits='整记录', val='HD616/VD2600/linebase160/ext=0',
    mean='TG(11,5994)=TGi38→rec65：SDM11（2.55:1 h1 live）时序，linebase=160 且无 ext 块', ev=EV + ':0x20C4870+16*38', tags='tg;tg11')
add('SEN5-0031', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BD7C8)['file_offset'], 40,
    app(0x20BD7C8)['va'], app(0x20BD7C8)['pa'], reg='TG(18,5994)', bits='整记录', val='HD616/VD2600/linebase200/ext=0x11EAF6408',
    mean='TG(18,5994)=TGi62→rec39：SDM18 时序（PAT-0028 的原值 616/616/2600 与本次直读一致）', ev=EV + ':0x20C4870+16*62；P:06 PAT-0028', tags='tg;tg18')
add('SEN5-0032', 'WF05', 3, 'TG 时序表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BDB38)['file_offset'], 40,
    app(0x20BDB38)['va'], app(0x20BDB38)['pa'], reg='TG(10,5994)', bits='整记录', val='HD616/VD2600/linebase320',
    mean='TG(10,5994)=TGi36→rec61：SDM10 时序（361 七件套把 linebase 320→200，本行原值直读一致）', ev=EV + ':0x20C4870+16*36；P:06 PAT-0033', tags='tg;tg10')

# ---- VdOut ----
add('SEN5-0033', 'WF05', 4, 'VdOut 派生副本', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BB280)['file_offset'], 1056,
    app(0x20BB280)['va'], app(0x20BB280)['pa'], val='24×44B', mean='VdOut 24 项×11 u32：{id,0,0,Hwin,Hst-2,Vst,Vwin-2,+1C,+20=Htot,+24=Vst副本,+28}', ev=EV + ':0x20BB280；D:09o §8；598 §一', tags='vdout;array')
add('SEN5-0034', 'WF05', 4, 'VdOut 派生副本', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BB3B4)['file_offset'], 44,
    app(0x20BB3B4)['va'], app(0x20BB3B4)['pa'], reg='VdOut[7]', val='3042/8/26/2024/+1C=2530/+20=512/+24=26/+28=8',
    mean='SDM7 的 VdOut：record 家族（+1C=2530、+28=8）；598 的「D1 用 h1v1 家族值 26」与本次直读的 stock 值吻合',
    ev=EV + ':0x20BB280+7*0x2C；598 §一', tags='vdout;sd7')
add('SEN5-0035', 'WF05', 4, 'VdOut 派生副本', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BB598)['file_offset'], 44,
    app(0x20BB598)['va'], app(0x20BB598)['pa'], reg='VdOut[18]', val='3042/8/26/1716/+1C=2536/+20=512/+24=26/+28=8',
    mean='SDM18 的 VdOut（record 家族）；+1C=2536 与 SDM7 的 2530 不同（H 输出/裁剪参数，语义 ○）', ev=EV + ':0x20BB280+18*0x2C', tags='vdout;sd18')
add('SEN5-0036', 'WF05', 4, 'VdOut 派生副本', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BB6AC)['file_offset'], 44,
    app(0x20BB6AC)['va'], app(0x20BB6AC)['pa'], reg='VdOut[23]', val='6084/18/24/1350/+1C=0/+20=6104/+24=24/+28=6',
    mean='SDM23 的 VdOut（live h1v3 家族：+1C=0、+28=6）；D1 的 VdOut[7] 曾采用它的同族值', ev=EV + ':0x20BB280+23*0x2C；598 §一', tags='vdout;sd23')
add('SEN5-0037', 'WF05', 4, 'VdOut 派生副本', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BB438)['file_offset'], 44,
    app(0x20BB438)['va'], app(0x20BB438)['pa'], reg='VdOut[10]', val='6084/18/30/4068/+1C=0/+20=6104/+24=30/+28=26',
    mean='SDM10 的 VdOut（h1v1 全幅）；+28=26 是 598 判定「D1 隐式一致性」的关键值来源', ev=EV + ':0x20BB280+10*0x2C；598 §一', tags='vdout;sd10')
add('SEN5-0038', 'WF05', 4, 'VdOut 派生副本', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BB40C)['file_offset'], 44,
    app(0x20BB40C)['va'], app(0x20BB40C)['pa'], reg='VdOut[9]+0x08', val='1（其余 23 项=0）', mean='新事实：VdOut[9] 的 +0x08=1，是 24 项中唯一非 0；语义 ○（候选：单条带/单相开关）',
    ev=EV + ':0x20BB280 24 项逐字段', tags='vdout;new')
add('SEN5-0039', 'WF05', 4, 'VdOut 派生副本', 'RTOS', 'app', 'compress_pr_app.bin', app(0x97E190)['file_offset'], 0,
    app(0x97E190)['va'], app(0x97E190)['pa'], reg='fn 0x97E190', val='key=plan+0x14 扫 24 条 stride 0x2C', mean='VdOut 唯一读者：按 key 扫 24 项，读 +0x0C/+0x10/+0x14/+0x18 写输出描述符 +0x18..+0x1E', ev=EV + ':0x97E190；D:09o §8', conf='◆', tags='vdout;reader')

# ---- map / ims ----
add('SEN5-0040', 'WF05', 5, 'ims 映射与装表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BADC8)['file_offset'], 24,
    app(0x20BADC8)['va'], app(0x20BADC8)['pa'], val='06 08 0B 0E 11 14 17 1A 1D 20 23 23 26 26 00 14 14 14 1A 1D 1D 1D 1D 03',
    mean='SDM id→preset 映射字节表（24 B）：byte = 4B handler 偏移单位；本表用 0x97A49C handler 链逐项解码', ev=EV + ':0x20BADC8；0x97A470/0x97A49C', tags='ims;map')
add('SEN5-0041', 'WF05', 5, 'ims 映射与装表', 'RTOS', 'app', 'compress_pr_app.bin', app(0x97A470)['file_offset'], 0,
    app(0x97A470)['va'], app(0x97A470)['pa'], reg='fd 0x97A470', bits='cmp w0,#0x17', val='id>23 → 0xFFFF', mean='map 消费者 GetPreset：id cap=24（0..23），越界返回 -1；这是 S5 第二处「24 槽」硬上限', ev=EV + ':0x97A470', tags='ims;cap')
add('SEN5-0042', 'WF05', 5, 'ims 映射与装表', 'RTOS', 'data', 'compress_pr_app.bin', '', 0, '', '',
    val='id→preset: 0→0,1→1,2→4,3→6,4→8,5→9,6→13,7→19,8→20,9→15,10→2,11→2,12→5,13→5,14→7,15..17→9,18→19,19..22→20,23→25',
    mean='map 解码结果（handler 0x97A49C + 4×byte）：14 个实现的 preset，与 D:09o §5.1 逐项一致', ev=EV + ':0x97A49C handler 表逐条；D:09o §5.1', tags='ims;preset')
add('SEN5-0043', 'WF05', 5, 'ims 映射与装表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x1DB9CB0)['file_offset'], 416,
    app(0x1DB9CB0)['va'], app(0x1DB9CB0)['pa'], val='26×16B {u32 count,u8 flag4,u8 flag5,u64 body_ptr}',
    mean='新事实：ims 描述符数组共 **26 项**（不是 24）：9 项头组(count 1/20/1/3/6/1/3/1/3)+14 项主表(13×181+1×130)+3 项尾组(1/3/1)',
    ev=EV + ':0x1DB9CB0（0x73CB50 经 GOT 0x73CBA8 取用）', tags='ims;desc;new')
add('SEN5-0044', 'WF05', 5, 'ims 映射与装表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x1DB7500)['file_offset'], 2900,
    app(0x1DB7500)['va'], app(0x1DB7500)['pa'], val='13×181 + 1×130 = 2483 条 {u16 reg,u16 val}', mean='ims 主表 14 张：13×181 条 + preset15 的 130 条；val 最大 238、无 ≥256（与 D:09o §5.1 一致）', ev=EV + ':14 张表体直读；D:09o §5.2', tags='ims;table')
add('SEN5-0045', 'WF05', 5, 'ims 映射与装表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x1DB8060)['file_offset'], 724,
    app(0x1DB8060)['va'], app(0x1DB8060)['pa'], reg='ims25:0x001/0x734/0x735/0x736/0x739/0x73A', val='47/3/1/16/4/4',
    mean='preset25（MDSEL47，h=1 家族）签名寄存器；SDM23 map=0x03→preset25；对比 h=2 家族 0x734/0x735=5/5', ev=EV + ':0x1DB8060 逐条；D:09o §5.3', tags='ims;ims25')
add('SEN5-0046', 'WF05', 5, 'ims 映射与装表', 'RTOS', 'data', 'compress_pr_app.bin', app(0x1DB8BC0)['file_offset'], 724,
    app(0x1DB8BC0)['va'], app(0x1DB8BC0)['pa'], reg='preset19(0x734/0x735)=5/5', val='5/5', mean='h=2 家族 ims 签名为 0x734/0x735=5/5（preset19/20）：与 h=1 的 3/1 形成可判据对照', ev=EV + ':0x1DB8BC0/0x1DB8E98；D:09o §5.2', tags='ims;h2-family')
add('SEN5-0047', 'WF05', 5, 'ims 映射与装表', 'RTOS', 'app', 'compress_pr_app.bin', app(0x73CA20)['file_offset'], 0,
    app(0x73CA20)['va'], app(0x73CA20)['pa'], reg='fd 0x73CA20', val='count=[desc+0]、body=[desc+8]、cap 0x3FF', mean='ims 装表器：按 desc{count,body} 逐条拷贝到寄存器缓冲（u16 对，4B 步长），写入索引超过 0x3FF 报错；只在「SDM 号变了」时装表（0x97B118 门）', ev=EV + ':0x73CA20；D:09o §5.4', tags='ims;loader')

# ---- T0..T4 ----
add('SEN5-0048', 'WF05', 6, 'eSM→SDM 索引', 'RTOS', 'data', 'compress_pr_app.bin', app(0x209E810)['file_offset'], 384,
    app(0x209E810)['va'], app(0x209E810)['pa'], reg='T0 u32[96]', val='T0[42..45]=18, T0[46..49]=7, T0[30..33]=13, T0[66..69]=13',
    mean='T0：eSM(96 项)→SDM id 主索引；引用集={1,4,5,6,7,11,12,13,15,16,18,19,20,22,23}，零引用 9 个', ev=EV + ':0x209E810；D:09o §3.4', tags='t0;esm')
add('SEN5-0049', 'WF05', 6, 'eSM→SDM 索引', 'RTOS', 'data', 'compress_pr_app.bin', app(0x209E990)['file_offset'], 384,
    app(0x209E990)['va'], app(0x209E990)['pa'], reg='T1 u32[96]', val='T1[42..45]=0x40000005/06/08/08；T1[46..49]=0x1000000E/0F/11/10',
    mean='T1：eSM 第二维（高位像 class 0x4=视频族 / 0x1=live 族，◇）；60p 两条链分属不同族', ev=EV + ':0x209E990；D:09o §2.2', tags='t1')
add('SEN5-0050', 'WF05', 6, 'eSM→SDM 索引', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20A1DB0)['file_offset'], 384,
    app(0x20A1DB0)['va'], app(0x20A1DB0)['pa'], reg='T2 u32[96]', val='低 eSM=3；42/46 等=0xFFFF', mean='T2：第三维（只用低 eSM，其它 FFFF）；对 60p 两行均为 FFFF', ev=EV + ':0x20A1DB0', tags='t2')
add('SEN5-0051', 'WF05', 6, 'eSM→SDM 索引', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20A2050)['file_offset'], 192,
    app(0x20A2050)['va'], app(0x20A2050)['pa'], reg='T3 u16[96]', val='T3[42..45]=5994/5000/4795/4800', mean='T3：fps×100（**u16 不是 u32**；按 u32 读会得到垃圾）', ev=EV + ':0x20A2050；D:09o §2.2 勘误', tags='t3;width')
add('SEN5-0052', 'WF05', 6, 'eSM→SDM 索引', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20A2130)['file_offset'], 192,
    app(0x20A2130)['va'], app(0x20A2130)['pa'], reg='T4 u16[96]', val='T4[42..45]=60/50/48/48', mean='T4：fps 整数（u16）；60p 行 T4=60', ev=EV + ':0x20A2130', tags='t4')
add('SEN5-0053', 'WF05', 6, 'eSM→SDM 索引', 'RTOS', 'data', 'compress_pr_app.bin', app(0x209E8B8)['file_offset'], 4,
    app(0x209E8B8)['va'], app(0x209E8B8)['pa'], reg='T0[42]', val='0x12(18)→候选 0x17(23)/0x0B(11)', mean='FULL 1080p59.94 MOV 行的 eSM42 解析到 SDM18（h2v2）；P:06 PAT-0022 给出 4B 施工项（候选 11/23）', ev=EV + ':0x209E8B8；P:06 PAT-0022', tags='t0;full60;patch')
add('SEN5-0054', 'WF05', 6, 'eSM→SDM 索引', 'RTOS', 'data', 'compress_pr_app.bin', app(0x209E8C8)['file_offset'], 4,
    app(0x209E8C8)['va'], app(0x209E8C8)['pa'], reg='T0[46]', val='7', mean='FULL 1080p59.94 MP4 行的 eSM46 解析到 SDM7（h2v2）；345 已测 T0[46]=23 花屏非 fatal', ev=EV + ':0x209E8C8；728g §4.1', tags='t0;full60')

# ---- CE/SEN 读出 ----
add('SEN5-0055', 'WF05', 7, 'CE/SEN 读出前端', 'RTOS', 'app', 'compress_pr_app.bin', app(0x108BA90)['file_offset'], 0,
    app(0x108BA90)['va'], app(0x108BA90)['pa'], reg='fd 0x108BA90', val='SDM+0x14..+0x8A 60×u16 → 0xC4B', mean='SDM→CE packer：窗口/时序字段打包进 CE 参数字块（out+0x40={Hwin,Hst}、+0x44={Vst,Vwin}、+0x48={row_pre,Htot}、+0x50={h,v}）', ev=EV + ':0x108BA90；D:09o §7.2', tags='ce;packer')
add('SEN5-0056', 'WF05', 7, 'CE/SEN 读出前端', 'RTOS', 'data', 'compress_pr_app.bin', app(0x20BD120)['file_offset'], 32,
    app(0x20BD120)['va'], app(0x20BD120)['pa'], reg='CE area 模板', val='enable[4]=0,pos[4]=0,size[4]=16,16,16,16',
    mean='CE 面积模板 +0x18=size[4]={16,16,16,16}（14-bit 域，0..16383）；runtime 0x16000C54/58+ch*0x200', ev=EV + ':0x20BD120；D:09o §7.2；17_ISP页 真机', tags='ce;area')
add('SEN5-0057', 'WF05', 7, 'CE/SEN 读出前端', 'HW', 'chip', 'IO_PRO.SEN', '', 0, '', '', reg='SEN.LDIV[0]@0x16003000',
    bits='+0x10/+0x64/+0x80/+0xA0', val='17_ISP会话: 3050/3042/3004/2052；11_会话: 2032/2028/2008/1376',
    mean='新事实：LDIV 真机页两会话 A/B 实测（h=2 vs h=3 两档）：LDIVIHW 0xBEA=3050 vs 0x7F0=2032、LDIVOH[1]=3042 vs 2028、LDIVOHW[0]=3004 vs 2008、LDIVOVW=2052 vs 1376',
    ev='P:17_ISP页/page_16003000.bin vs P:11_真机服务模式/page_16003000.bin；23_ISP寄存器字典 LDIV 名表', tags='ldiv;hw;new')
add('SEN5-0058', 'WF05', 7, 'CE/SEN 读出前端', 'HW', 'chip', 'IO_PRO.SEN', '', 0, '', '', reg='0x16003000 LDIV 判据',
    val='h=1 时 LDIVIHW≈Hwin+?（3042+8 / 2028+4）', mean='LDIV 是 h-mix 硬件块：两会话分别对应 SDM7 族（3042×2026 h2v2，VOVW=2052=2026+26）与 SDM5 族（2028×1352 h3v3，VOVW=1376=1352+24）⇒ 切 h=1 SDM 后只读读 LDIVOH[1] 应≈6064/4160，可作 P1/P6/H2 的硬件判据',
    ev='本表两页 diff；17_ISP页 writer_module_map.csv（SEN.LDIV 写者 0x1089280）', conf='◇', tags='ldiv;criterion')
add('SEN5-0059', 'WF05', 7, 'CE/SEN 读出前端', 'HW', 'chip', 'IO_PRO.SEN', '', 0, '', '', reg='SEN.SENTOP.PDW@0x16000224',
    val='1（两会话均=1）', mean='SEN 帧控制块里唯一名字带 PD 的寄存器；两次真机会话都=1 ⇒ 不能单凭它区分 h=1/h=2（更像「PD 通道已存在」静态事实）',
    ev='P:17/page_16000000.bin;0x224 与 P:11/page_16000000.bin;0x224；23_ISP字典第 97 行', tags='sentop;pdw')
add('SEN5-0060', 'WF05', 7, 'CE/SEN 读出前端', 'HW', 'chip', 'IO_PRO.SEN.AFPB', '', 0, '', '', reg='AFPB[0..3]@0x1600E800+ch*0x100',
    bits='TRG[1:0]/V,H,VW,HW[13:0]/LPD[2:0]', val='4ch×6 regs；真机值 ○（两套页都不含 0x1600E800）',
    mean='AFPB=PD 像素块抽取窗（窗 V/H/VW/HW + AFPBLPD 3-bit 行相位）；名字表 ◆，写者链 StatPas 0xCED240→0x1096170→0x1089BB0（729a）', ev='P:23_ISP寄存器字典 AFPB 24 行；729a §二/§三', conf='◆', tags='afpb;hw')
add('SEN5-0061', 'WF05', 7, 'CE/SEN 读出前端', 'HW', 'chip', 'IO_PRO.STAT.AF', '', 0, '', '', reg='STAT.AF[0/1]@0x16022004/0x16024004',
    bits='各 513 regs', val='AF[1]=AF[0]+0x2000；真机值 ○（页清单不含）', mean='对比度 AF 统计块（AFPAEN/AFWIN 18 窗/AFTIL 2），不是 PD 41×19 网格来源；app 内 0 处代码引用（729a）', ev='P:23_ISP字典 1026 行；729a §九', conf='◆', tags='stataf;hw')

# ---- PD 生产者链（新） ----
add('SEN5-0062', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0x8A5B80)['file_offset'], 0,
    app(0x8A5B80)['va'], app(0x8A5B80)['pa'], reg='fd 0x8A5B80', val='args(w0=u16 area id,w1=mode,w2=flag,x3=44B req)',
    mean='PD 区请求入口：校验 x3+1 标志 → memcpy 0x2C B 到 GOT+0xD40 全局 → 缓存 id/mode → tail b 0xA1DE20（唯一 BL 调用点 0x896810）', ev=EV + ':0x8A5B80；调用点 0x896810', tags='pd;producer')
add('SEN5-0063', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0xA1DE20)['file_offset'], 3220,
    app(0xA1DE20)['va'], app(0xA1DE20)['pa'], reg='fd 0xA1DE20', val='804 inst / 0xC94 B', mean='PD 区请求校验与分派：检查 request+0xC bit0、request+0x18(IntervalH)≤0x40；w1==2 时 bl 0xA13770，否则 tail b 0xA13770', ev=EV + ':0xA1DE20（0xA1DEB0/0xA1E020/0xA1E0D0）', tags='pd;producer')
add('SEN5-0064', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0xA13770)['file_offset'], 2320,
    app(0xA13770)['va'], app(0xA13770)['pa'], reg='fd 0xA13770', val='580 inst / 0x910 B', mean='PD 区参数构建器（443 记 0xA13774 入口，实际入口 0xA13770 的 cbz x2 保护）', ev=EV + ':0xA13770；443 D:09e-af AF4-0028', tags='pd;producer')
add('SEN5-0065', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0xA1379C)['file_offset'], 0,
    app(0xA1379C)['va'], app(0xA1379C)['pa'], reg='req+0x18/+0x1C/+0x20', val='IntervalH / IntervalV[0] / IntervalV[1]',
    mean='新事实：PD 区请求结构（44B）的 +0x18/+0x1C/+0x20 就是 tPdafPixel.IntervalH/IntervalV[0]/IntervalV[1]（由 0xA13E4C/0xA13C4C 的错误串实参反证）',
    ev=EV + ':0xA13798/0xA1379C 读入；0x20E8760/0x20E87B0 字符串实参', tags='pd;interval;new')
add('SEN5-0066', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0xA13C94)['file_offset'], 8,
    app(0xA13C94)['va'], app(0xA13C94)['pa'], reg='ldp w5,w6,[x19,#0x24]', val='w5=req+0x24,w6=req+0x28', mean='h/v 类值来源：**不是 SDM 结构体**——x19=调用者传入的 44B PD 区请求（0x8A5B80→0xA1DE20 传 x3+4），+0x24/+0x28 是 h/v 回退字段（w5==0 时才用；主源=模式对象 0xAB67A0 返回对象+0x30/+0x34）',
    ev=EV + ':0xA13900 cbz→0xA13C94；0xA1DE20 传参；0xAB67A0 索引数组 stride 0x2D0', tags='pd;h;errata')
add('SEN5-0067', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0xA1396C)['file_offset'], 0,
    app(0xA1396C)['va'], app(0xA1396C)['pa'], reg='align Hstart', val='w24 -= h; w24 = (w24 + IntervalH-1)/IntervalH*IntervalH',
    mean='PD 区对齐算术：先减 h/v，再把起点向上对齐到 IntervalH/IntervalV 的整数倍（udiv+madd，0xA1396C–0xA139A0）', ev=EV + ':0xA1394C..0xA139A0', tags='pd;align')
add('SEN5-0068', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0x20E6388)['file_offset'], 0,
    0x1_1EB1C388, 0x4_1EB1C388, reg='str ActiveH>IntervalH', val='%d:%s:%s(%i): ActiveH(%d) > IntervalH(%d) PrmErr',
    mean='PAS/PD 参数校验错误串：把 ActiveH 与 IntervalH 显式比较（字符串直读；同族 tPdafPixel.IntervalH/V 与 lrsb/ldivhmix 共 4 条）', ev=EV + ':0x20E6388（及 0x20E8760/0x20E87B0/0x20E8808/0x20E8850）', tags='pd;string')
add('SEN5-0069', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0x20E8760)['file_offset'], 0,
    0x1_1EB1E760, 0x4_1EB1E760, reg='str lrsb/ldivhmix', val='parameter error(lrsb/ldivhmix on). (tPdafPixel.IntervalH = %d)',
    mean='新硬依赖：lrsb 或 ldivhmix 打开时 PAS 直接报参数错 ⇒ 改 SDM h=1 后必须同时确认 LDIV hmix 关闭，否则 PD=0（738a U5 的独立复核）', ev=EV + ':0x20E8760；0x21A0F88 同族串', tags='pd;lrsb;gate')
add('SEN5-0070', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0xA9FD50)['file_offset'], 196,
    app(0xA9FD50)['va'], app(0xA9FD50)['pa'], reg='fd 0xA9FD50', val='49 inst / 0xC4 B', mean='PD 像素 pattern 构建：对 64-bit 基 pattern 按 period(≤0x40) 做移位/或合成，写 [x4]；period 上限 0x40 与 IntervalH≤0x40 一致', ev=EV + ':0xA9FD50（0xA9FDDC udiv/msub/lsr/lsl/orr）；443 D:09e-af AF4-0030', tags='pd;pattern')
add('SEN5-0071', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0xA23B40)['file_offset'], 2040,
    app(0xA23B40)['va'], app(0xA23B40)['pa'], reg='fd 0xA23B40', val='510 inst / 0x7F8 B', mean='DSP 侧 PD 区参数记录构建：把 7 个 u32 写到 arg2+0x20..0x38（对齐/窗口值），并清 arg2+0x38 字节；调用点 0x8A6A8C/0x8CA5D4', ev=EV + ':0xA23B40（0xA24248 stp w2,w7,[x20,#0x20] 等）；443 AF4-0029', tags='pd;dsp')
add('SEN5-0072', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0x8A5D50)['file_offset'], 0,
    app(0x8A5D50)['va'], app(0x8A5D50)['pa'], reg='fd 0x8A5D50', val='tail b 0xA1E1F0', mean='第二类 PD 区请求入口（与 0x8A5B80 同构，request 0x2C B）；调用点 0x896824，紧跟在 SRO/SDC 请求之后', ev=EV + ':0x8A5D50；0x896824', tags='pd;producer')
add('SEN5-0073', 'WF05', 8, 'PD 生产者（SRO/SDC 参数层）', 'RTOS', 'app', 'compress_pr_app.bin', app(0xA13CB0)['file_offset'], 0,
    app(0xA13CB0)['va'], app(0xA13CB0)['pa'], reg='PLT 0x8DC', val='bl 0x8DC → 0x10F94ED80（外部模块）', mean='边界：0xA13770/0xA1DE20/0xA23B40/0xA9FD50 全部只通过 PLT 0x8DC 调外部模块，函数体内 **0 条 MMIO 立即数**；「写 SRO/CE 寄存器」不在 app 内 ⇒ 443 该行措辞需降级',
    ev=EV + ':0x137/0x1DE/0x23B/0xA9F 各函数 BL 扫描 + 立即数扫描；errata vs 443 AF4-0028/738a U4', tags='pd;boundary;errata')

# ---- PD 使能位 ----
add('SEN5-0074', 'WF05', 9, 'PD 使能位', 'RTOS', 'app', 'compress_pr_app.bin', app(0x5CC650)['file_offset'], 92,
    app(0x5CC650)['va'], app(0x5CC650)['pa'], reg='begin_in+0xB64', bits='u8', val='0/1（=arg&0xFF）', mean='sdc_pdaf_enable 设置器：写 begin_in(+0x10000)+0xB64 与影子(+0x6000)+0x998；shadow!=1 且 arg==1 时先清 +0xB65/+0x999；arg==0 时尾部 b 0x565020', ev=EV + ':0x5CC650（0x5CC67C/0x5CC688）', tags='pd;enable')
add('SEN5-0075', 'WF05', 9, 'PD 使能位', 'RTOS', 'app', 'compress_pr_app.bin', app(0x205808)['file_offset'], 8,
    app(0x205808)['va'], app(0x205808)['pa'], reg='case 0x5E', val='ldrh w0,[x20,#0xBDA] → bl 0x5CC650', mean='per-mode 分派：从模式下对象(模式表对象+0x4000)+0xBDA 取 u16，作为 sdc_pdaf_enable 实参 → 写 begin_in+0xB64', ev=EV + ':0x205808；0x5CC650', tags='pd;per-mode')
add('SEN5-0076', 'WF05', 9, 'PD 使能位', 'RTOS', 'app', 'compress_pr_app.bin', app(0x204DF4)['file_offset'], 8,
    app(0x204DF4)['va'], app(0x204DF4)['pa'], reg='dispatch cmp w0,#0x5E', val='0x204DF4 cmp w0,#0x5E / 0x204DF8 b.eq 0x205808', mean='事件分发：事件码 0x5E → PD enable 分支；事件码由 getter 0x1589B0 读 DRAM 对象 0x10FA3A1AA 的 u16 得到', ev=EV + ':0x204DDC–0x204DF8；0x1589B0', tags='pd;event')
add('SEN5-0077', 'WF05', 9, 'PD 使能位', 'RTOS', 'app', 'compress_pr_app.bin', app(0x1589B0)['file_offset'], 16,
    app(0x1589B0)['va'], app(0x1589B0)['pa'], reg='GOT 0x11CB8E9C0→0x10FA3A1AA', val='ldrh w0,[x0]', mean='事件码 getter：从 DRAM 对象 0x10FA3A1AA 读 u16（事件/命令字），分发给 0x204xxx 分发器', ev=EV + ':0x1589B0（GOT@file 0x1589C0=0x10FA3A1AA）', tags='pd;event;getter')
add('SEN5-0078', 'WF05', 9, 'PD 使能位', 'RTOS', 'app', 'compress_pr_app.bin', app(0x8A5B80)['file_offset'], 0,
    app(0x8A5B80)['va'], app(0x8A5B80)['pa'], reg='req header+1', val='flag byte 必须非 0', mean='PD 区请求的 header 字节 x3+1 为 0 时直接返回；说明 PD 区请求有「启用」标志（与 begin_in+0xB64 是两个独立使能，不可混同）', ev=EV + ':0x8A5B8C/0x8A5B94', tags='pd;flag')

# ---- AF 门/资格 ----
add('AF5-0001', 'WF07', 1, 'AF 模块/上下文', 'RTOS', 'data', 'compress_pr_app.bin', '', 0, 0x1_15C0C1E0, 0x4_15C0C1E0, val='ctx 基址', mean='AF 全局上下文 ctx：状态位/PD 快照/779 覆盖图/历史环（VA 直证自 09e §3）', ev='443 D:09e-af §3；R351', conf='◆', tags='af;ctx')
add('AF5-0002', 'WF07', 1, 'AF 模块/上下文', 'RTOS', 'data', 'compress_pr_app.bin', '', 0, 0x1_172BC3E0, 0x4_172BC3E0, val='+0xAA0 录制态/+0xD38 AF 驱动态/+0x1488 帧率', mean='相机主状态 cam：录制态 +0xAA0、AF 驱动态 +0xD38、帧率 +0x1488（09e §3）', ev='443 D:09e-af §3', conf='◆', tags='af;cam')
add('AF5-0003', 'WF07', 2, 'PDAF 输入链', 'RTOS', 'app', 'compress_pr_app.bin', app(0x374450)['file_offset'], 0,
    app(0x374450)['va'], app(0x374450)['pa'], reg='fd 0x374450 光圈门', val='返回 0/1/2', mean='光圈门：镜头位置→F×100（0xC0C0C0C1 + umull + lsr #0x26 ÷85），与 eep 门限比较；返回 0=PD 可用、1=特殊镜头/状态、2=F 超门限/曝光越界', ev=EV + ':0x374450（0x374490/0x37449C/0x3745A8/0x374510/0x374654）', tags='af;aperture-gate')
add('AF5-0004', 'WF07', 2, 'PDAF 输入链', 'RTOS', 'app', 'compress_pr_app.bin', app(0x374490)['file_offset'], 8,
    app(0x374490)['va'], app(0x374490)['pa'], reg='0x374490', bits='magic', val='mov w5,#0xC0C1; movk 0xC0C0', mean='÷85 魔数：umull x4,w4,w5 / asr/lsr #0x26 = /85，索引=3*(x>>8)+(x&0xFF)/85 ⇒ F 表 28 项（F1.0–F22 的 1/3 档×100）', ev=EV + ':0x374490–0x3744B4', tags='af;aperture-gate')
add('AF5-0005', 'WF07', 2, 'PDAF 输入链', 'RTOS', 'data', 'compress_pr_app.bin', app(0x14F4DF0)['file_offset'], 56,
    app(0x14F4DF0)['va'], app(0x14F4DF0)['pa'], reg='F 值表 28×u16', val='100,110,120,140,160,180,200,220,250,280,320,350,400,450,500,560,630,710,800,900,1000,1100,1300,1400,1600,1800,2000,2200',
    mean='F100 表（28 项）：门限 eep+0x5C26=800(F8.0) / +0x5C40/+0x5C7E=1800(F18.0) 与该表同域比较', ev=EV + ':0x14F4DF0；09e §5', tags='af;f-table')
add('AF5-0006', 'WF07', 2, 'PDAF 输入链', 'HW', 'board', 'eep_fix', '0x5C26', 2, 0x1_0F875C26, 0x4_0F875C26, reg='eep+0x5C26', val='静态=800(F8.0)；真机活值=0x0708(1800,F18.0)', mean='AF 默认光圈门限：静态 V2.7 eep 是 800，但真机 af_thresholds.txt 出现 3 次 0x0708 且无 0x0320 ⇒ 静态默认≠本机活值（453 E19/E48；V2.4 起 0→800）',
    ev='P:35_V-Log_CNR回退/S5M2X_V2.7_18_eep_fix_P2V11.bin@0x5C26=0x0320；P:11_真机服务模式/af_thresholds.txt（UTF-16 hex→96B，0x0708×3、0x0320×0）', tags='af;eep;live-vs-static')
add('AF5-0007', 'WF07', 2, 'PDAF 输入链', 'HW', 'board', 'eep_fix', '0x5C40', 2, 0x1_0F875C40, 0x4_0F875C40, reg='eep+0x5C40/+0x5C42/+0x5C7E', val='1800/1835/1800（静态）', mean='特殊路径门限组：0x5C40=1800、0x5C42=1835、0x5C7E=1800；0x5C46=0（下限）；静态与真机 dump 逐一复核一致', ev='本表直读 eep；09e §15；P:06 PAT-0002/0003', tags='af;eep;special-gate')
add('AF5-0008', 'WF07', 2, 'PDAF 输入链', 'RTOS', 'app', 'compress_pr_app.bin', app(0x3745A8)['file_offset'], 0,
    app(0x3745A8)['va'], app(0x3745A8)['pa'], reg='ldrh w3,[eep+0x5C26]', val='F100 > 门限 → 返回 2', mean='门限比较点：F100 > eep+0x5C26 时返回 2（收小光圈关 PDAF）；特殊门 0x374510(eep+0x5C40)/0x374654(eep+0x5C7E)', ev=EV + ':0x3745A8/0x374510/0x374654', tags='af;aperture-gate')
add('AF5-0009', 'WF07', 3, 'PD 区资格', 'RTOS', 'app', 'compress_pr_app.bin', app(0x388100)['file_offset'], 0,
    app(0x388100)['va'], app(0x388100)['pa'], reg='fd 0x388100 PD 资格', val='返回值 0/1', mean='PD 区资格：先 bl 0x374450 存 status+0x9C；非 0→return 1（本帧不建 PD 区）；0 则按 41×19 网格查 779 B 覆盖图', ev=EV + ':0x388100（0x388114/0x38811C/0x388180）', tags='af;pd-qual')
add('AF5-0010', 'WF07', 3, 'PD 区资格', 'RTOS', 'app', 'compress_pr_app.bin', app(0x388180)['file_offset'], 8,
    app(0x388180)['va'], app(0x388180)['pa'], reg='0x388180/0x3881AC/0x3881E0/0x3881E8', val='41(0x29)/19(0x13)/20(0x14)/9/madd',
    mean='41×19 写死：`col=(w+2x-41)/2+20`、`row=(h+2y-19)/2+9`、`idx=row*41+col`（0..778）——AF 软件不读画幅/帧率，只按网格查覆盖图', ev=EV + ':0x388180–0x3881EC；09e §6.1', tags='af;grid;779')
add('AF5-0011', 'WF07', 3, 'PD 区资格', 'RTOS', 'data', 'compress_pr_app.bin', '', 0, '0x1_15C893D8', '0x4_15C893D8',
    reg='status+0x9C', val='0=PD 区建立 / 1=门返回 1 / 2=门返回 2 / 3=区不在 PD 格 / 4=形态不支持',
    mean='PD 区码五态（09e §6.2）：0 才是本帧建区成功；1/2 由光圈门直接写', ev='443 D:09e-af §6.2', conf='◆', tags='af;status9c')
add('AF5-0012', 'WF07', 3, 'PD 区资格', 'RTOS', 'app', 'compress_pr_app.bin', app(0x37DC50)['file_offset'], 0,
    app(0x37DC50)['va'], app(0x37DC50)['pa'], reg='fd 0x37DC50 PD 快照', val='memcpy 0x30D8→status+0xB0；memcpy 0x30B→status+0x3188', mean='PD 快照：0x30D8=两平面×779 格×16B+0x28 头；0x30B=779 B 覆盖图；头 ctx+0xAEA4 帧号/宽≤41/高≤19', ev=EV + ':0x37DC50；09e §7.1', tags='af;snapshot')
add('AF5-0013', 'WF07', 3, 'PD 区资格', 'RTOS', 'app', 'compress_pr_app.bin', app(0x38A620)['file_offset'], 0,
    app(0x38A620)['va'], app(0x38A620)['pa'], reg='16 槽帧环', val='槽 0x96B8B、索引=帧号&0xF', mean='PD 快照入 16 槽帧环；查找 0x37DE40 在最近 16 槽里找有效项（[+0]!=0）', ev=EV + ':0x38A620/0x37DE40；09e §7.2', tags='af;ring')
add('AF5-0014', 'WF07', 3, 'PD 区资格', 'RTOS', 'app', 'compress_pr_app.bin', app(0x38A020)['file_offset'], 0,
    app(0x38A020)['va'], app(0x38A020)['pa'], reg='fd 0x38A020 PD wrapper', val='返回 (0x388100(w0)&0xFF)^1', mean='PD wrapper：取 mode(1..6)、查环记录、光圈门收小时返回 0；否则 0x388100 的返回值取反 = PD 区有效', ev=EV + ':0x38A020；09e §6.3', tags='af;pd-wrapper')
add('AF5-0015', 'WF07', 3, 'PD 区资格', 'RTOS', 'app', 'compress_pr_app.bin', app(0x37BF50)['file_offset'], 0,
    app(0x37BF50)['va'], app(0x37BF50)['pa'], reg='fd 0x37BF50 散焦除法', val='4*b-a*a → sqrt → 16.16 定点 udiv', mean='相位→散焦：fixed-point 除法 + sqrt(0xE9EF8)；c==0 返回 0x7FFFFFFF（无解）', ev=EV + ':0x37BF50；09e §8.1', tags='af;defocus')
add('AF5-0016', 'WF07', 3, 'PD 区资格', 'RTOS', 'app', 'compress_pr_app.bin', app(0x382CF0)['file_offset'], 0,
    app(0x382CF0)['va'], app(0x382CF0)['pa'], reg='fd 0x382CF0 镜头驱动', val='183 inst；回差≤9、稳定±3', mean='镜头驱动：方向 +0xD9/+0xDA、到位 +0xDB；步数=散焦量/每步散焦量（vReadDefocusData 等镜头自带数据）', ev=EV + ':0x382CF0；09e §8.3', tags='af;lens-drive')
add('AF5-0017', 'WF07', 3, 'PD 区资格', 'RTOS', 'app', 'compress_pr_app.bin', app(0x38F144)['file_offset'], 0,
    app(0x38F144)['va'], app(0x38F144)['pa'], reg='PD 残差 7 条件', val='cam+0x2F32==1 等 7 条', mean='DFD 残差 7 条件（录动态/非录制/状态帧数/DFD 就绪/无请求/无忙/镜头数据）；失败不换通道，下一帧重判', ev=EV + ':0x38F144；09e §9.3；R194/R238', tags='af;dfd')
add('AF5-0018', 'WF07', 3, 'PD 区资格', 'RTOS', 'app', 'compress_pr_app.bin', app(0x374BD0)['file_offset'], 0,
    app(0x374BD0)['va'], app(0x374BD0)['pa'], reg='DFD 初始化 5 条件', val='cam+0xAA0==8 且 ctx+0x6F0==1 等', mean='DFD 初始化判定 5 条件 AND；DFD 使能字节写 0x15BE35F7（0x33F7F0）', ev=EV + ':0x374BD0/0x33F7F0；09e §9.3', tags='af;dfd')

# ---- AE/AWB/镜头 ----
add('AF5-0019', 'WF07', 8, 'AE/AWB', 'RTOS', 'data', 'compress_pr_app.bin', app(0x14F3E30)['file_offset'], 416,
    app(0x14F3E30)['va'], app(0x14F3E30)['pa'], reg='AE ISO 表 52×8B', val='{u16 code,s16 frac,u32 ISO}：首(2,-256,50) 末(80,2816,204800)', mean='AE 曝光/ISO 表 52 项；12800/25600/51200/102400/204800 各重复 2 次（双增益档点，◇）', ev=EV + ':0x14F3E30；09e §10', tags='ae;iso-table')
add('AF5-0020', 'WF07', 8, 'AE/AWB', 'RTOS', 'data', 'compress_pr_app.bin', app(0x1CB8398)['file_offset'], 648,
    app(0x1CB8398)['va'], app(0x1CB8398)['pa'], reg='AWB 描述符 27×0x18B', val='{u32 K,u32 mired,u64 A_ptr,u64 B_ptr}：1800K..11500K', mean='AWB 色温描述符 27 项（1800..11500K）；消费者 0x434F20 二分（26 项上限）、0x434FE0 插值', ev=EV + ':0x1CB8398；09e §11.1', tags='awb;table')
add('AF5-0021', 'WF07', 8, 'AE/AWB', 'RTOS', 'data', 'compress_pr_app.bin', app(0x14F4050)['file_offset'], 160,
    app(0x14F4050)['va'], app(0x14F4050)['pa'], reg='分数步表 0x14F4050', val='-85,+85,-171,+171,-256,+256,0,…', mean='AE 分数步表（1/3、1/2 档），与 ISO 表 frac 同域', ev=EV + ':0x14F4050；09e §10', tags='ae;frac')
add('AF5-0022', 'WF07', 9, '镜头协议 CSIO8', 'RTOS', 'protocol', 'compress_pr_app.bin', app(0x1D229D50)['file_offset'], 0,
    app(0x1D229D50)['va'], app(0x1D229D50)['pa'], reg='IC 12→CSIO8', val='8B 命令 + 2B 00 00 尾', mean='镜头命令帧：读=`80 00 CMD_HI CMD_LO 00 00 00 00`、写=`00 00 CMD_HI CMD_LO 00 00 DATA_HI DATA_LO`；有效数据在应答 [6:8]', ev=EV + ':0x1D229D50；09e §12.1', tags='lens;csio8')
add('AF5-0023', 'WF07', 9, '镜头协议 CSIO8', 'RTOS', 'protocol', 'compress_pr_app.bin', app(0x1D02AD0)['file_offset'], 0,
    app(0x1D02AD0)['va'], app(0x1D02AD0)['pa'], reg='lens state 0x116D02AD0', val='+0 attached/+1/+2/+4 通道就绪', mean='镜头状态结构：+0 已连接、+4 通道就绪；成功码 0x00200001；释放 GPIO 0x0DFFB000 bit2=1 未按', ev=EV + ':0x1D02AD0；09e §12.2', tags='lens;state')
add('AF5-0024', 'WF07', 9, '镜头协议 CSIO8', 'RTOS', 'data', 'compress_pr_app.bin', app(0x1E23F91)['file_offset'], 0,
    app(0x1E23F91)['va'], app(0x1E23F91)['pa'], reg='lens strings 0x1E23F91+', val='vReadDefocusData/vReadFocusLimitPulseData/…/vReadFkDefocusPerStepData', mean='镜头自带数据命令 21 条（每步散焦量/限位/速度/DFD 数据）：步数≈散焦量/每步散焦量', ev=EV + ':0x1E23F91/0x1E24069/0x1E240B9 等；09e §12.2', tags='lens;vread')
add('AF5-0025', 'WF07', 10, 'AF Info/PTP', 'HOST', 'protocol', 'compress_pr_app.bin', app(0x20F7BD0)['file_offset'], 0,
    0x1_1EB2DBD0, 0x4_1EB2DBD0, reg='PTP 0x9401[0x01000010]', val='4936 B=13×(8B头)+4832B载荷', mean='AF Info GetAlI：13 条 TLV 恰好填满 4936 B（4+1264+350+16+2+2+64+2+2+2+3120+2+2=4832）', ev='work/pdaf_verify 帧 dump；D:93-af-tlv §1；09e §13', tags='af;ptp;tlv')
add('AF5-0026', 'WF07', 10, 'AF Info/PTP', 'HOST', 'protocol', '14_postboot5_r_2.bin', '0xB4228', 0, '', '', reg='schema 组头 0xB4228', val='tag=0x01000010 count=13；成员 0xB4240 起 13×0x18B', mean='AF Info schema 表：{tag u32,type u32,kind u16,size u16,count u32,ptr u64}；无 TLV 长度字段无回调', ev='14_postboot5_r_2.bin 0xB4228；D:93-af-tlv §2', tags='af;schema')
add('AF5-0027', 'WF07', 10, 'AF Info/PTP', 'HOST', 'protocol', 'work/pdaf_verify/frames*', '', 0, '', '',
    reg='PDAF tag 0x1A / PDAFFrame 0x1B', val='123 份 dump=3 个唯一内容；PDAF=0、PDAFFrame 3120 B 全 0', mean='PTP 面对 PD 不可判：APS-C/FF 三组帧 dump 的唯一内容集合完全相同，PDAF 恒 0、PDAFFrame 全 0 ⇒ 既不能证也不能否 PD 在产',
    ev='本表重算 123 份 dump sha + TLV；D:93-af-tlv §0；738a U7', tags='af;ptp;undecidable')
add('AF5-0028', 'WF07', 10, 'AF Info/PTP', 'HOST', 'protocol', 'work/pdaf_verify/frames*', '', 0, '', '',
    reg='AFFace 0x13', val='146/146 的 +0x12..+0x15D 全零', mean='AFFace 350B 只有 14 个非零字节（e8 03 e8 03 03 00 ff×8 00 00 0f 00），无真实人脸坐标 ⇒ 该 PTP 面不能做 AF 成功判据',
    ev='D:93-af-tlv §2；本表 sha 复核', conf='◆', tags='af;ptp;face')

# ---- 未决 ----
add('SEN5-0079', 'WF05', 11, '读出边界/未决', 'RTOS', 'app', 'compress_pr_app.bin', '', 0, '', '', reg='SDM25 槽',
    val='resolver cmp #0x18 / map cmp #0x17 / VdOut cmp #0x18', mean='S5 的 3 处 24 槽硬上限（SDM 解析、map、VdOut）：全新建 SDM24 需同时改 3 处 + TG 记录 + ims 描述，不是纯数据能完成（718 的硬边界复核）', conf='◆', ev='D:09o §10；738a §3.5；718 §一', tags='boundary;24slot')
add('SEN5-0080', 'WF05', 11, '读出边界/未决', 'HW', 'chip', 'IO_PRO.SEN.AFPB', '', 0, '', '', reg='AFPB.LPD', val='○（真机未读）',
    mean='PD 行号/间隔候选源：①tPdafPixel.IntervalH/V（app 请求结构 +0x18/+0x1C/+0x20，已验证）②AFPBLPD 3-bit 行相位（写者链已知，值 ○）③STAT.AF/AFPB 真机值（页不在清单）④SDM h/v（片内相位开关，不是行号）',
    conf='○', ev='0xA13770/0xA1DE20；729a §四；本表 §8', tags='open;pd-row')
add('AF5-0029', 'WF07', 11, '未决', 'RTOS', 'app', 'compress_pr_app.bin', '', 0, '', '', reg='PAS 产品链',
    val='ctx+0x238→record+0x1C68→param+0x90→ctx+0x368→address_lsi', mean='60p PD=0 的静态断点链（652）：C1 选择门/ C4 record 数组 / C6 产品装 ctx / C7 另一 begin_in 门 / C8 多记录门 —— 全部需运行期观测，不能静态闭环', conf='◆',
    ev='652 §五；627/645 实测边界', tags='open;pas')
add('AF5-0030', 'WF07', 11, '未决', 'RTOS', 'app', 'compress_pr_app.bin', '', 0, '', '', reg='AF 未决 4 项',
    val='PD 模式号↔菜单 / lens 能力表 / h=1 后 PAS 是否自开 / 779 在 16:9 覆盖', mean='AF 域 4 个未决（09e §17 的 #1/#4/#7 与本轮）：均需运行期或真机观测；本表把「PD 使能来自事件 0x5E + 模式对象 +0xBDA」这条静态链钉死，但「h=1 后是否/何时开」仍未证',
    conf='○', ev='443 D:09e-af §17；本表 §9', tags='open;af')

# ---------------- relations ----------------
REL = []


def rel(rid, subject, writer, reader, cond, ev, conf='◆'):
    REL.append(dict(rid=rid, subject=subject, writer=writer, reader=reader,
                    condition=cond, evidence=ev, confidence=conf))


rel('SEN5-0001', 'SDM 数组(24×0xC0)', '静态 app 文件（0x20C3120，V2.7 镜像）', '0x8AE420 几何核心 / 0x108BA90 CE packer / TG 0x9829A0 / VdOut 0x97E190',
    '任何模式切换/几何查询', 'app@0x20C3120；09o §3/§4')
rel('SEN5-0002', 'id→slot 指针表', '镜像内静态表（0x20C4320）', 'SDM 解析器（id 索引）/ 本表复算', '按 id 取结构体', 'app@0x20C4320')
rel('SEN5-0005', 'SDM+0x24 h', 'SDM 表（静态）', '0x8AE420（W=Hact×h）/ CE packer 0x108BA90（+0x50={h,v}）/ 本表 PD 请求对象 +0x24 回退',
    '模式装载/几何构造', 'app+0x24；09o §3.4')
rel('SEN5-0007', 'SDM+0x8E PD enable', 'SDM 表（静态）', '（无直接读者定位）PD 链按 +0x8A/+0x8C 装配；+0x8E 的实际读者 ○', '仅作静态判据', 'app+0x8E；638/579', '◇')
rel('SEN5-0010', 'SDM tail[14]', 'SDM 表（静态）', '读者未定位（○）', 'PD 三标记之一（与 +0x8E 同集）', 'app+0xA0；09o §11#1', '◆')
rel('SEN5-0021', 'TG 索引 79', '镜像静态表 0x20C4870', '0x9823D0（查 (mode,fps)→记录）', '模式/fps 查时序', 'app@0x20C4870；09o §4.3')
rel('SEN5-0022', 'TG 记录 78', '镜像静态表 0x20BD1B0', '0x9829A0（合成 40B 时序块）/ CE 时序', '查表命中后', 'app@0x20BD1B0')
rel('SEN5-0023', 'TGi78 哨兵', 'TG 索引 idx78（mode24/fps0）', '与 TGi18 共用 rec23 ⇒ 新注 mode24 会拿 mode4 时序', '只有在新增 mode24 注册/查表时暴露', 'app@0x20C4D50→0x20BD548', '◆')
rel('SEN5-0033', 'VdOut 24×44', '镜像静态表 0x20BB280', '0x97E190（唯一读者，key→输出描述符）', '每个 plan/显示更新', 'app@0x20BB280；09o §8')
rel('SEN5-0034', 'VdOut[7]', '静态（stock record 家族）', '0x97E190；361/D1 运行期补丁写', 'FULL60/D1 录制', '598 §一；本表直读')
rel('SEN5-0040', 'map 24B', '镜像静态表 0x20BADC8', '0x97A470 GetPreset(id) → 0x97A49C handler', '模式装载取 preset', 'app@0x20BADC8')
rel('SEN5-0041', 'map 消费者 0x97A470', 'map 表', 'ims 装表选择（preset）/本表', 'id≤23', 'app@0x97A470')
rel('SEN5-0042', 'preset 值', '0x97A49C handler 表（每 preset 一条 mov/str/ret）', 'ims 装表器 0x73CBD0/0x73CA20', 'SDM 号变化时（0x97B118）', 'app@0x97A49C')
rel('SEN5-0043', 'ims 描述符 26×16B', '镜像静态表 0x1DB9CB0', '0x73CB00/0x73CB50（经 GOT 0x73CBA8）→ 0x73CA20 装表', 'ims 下发命令', 'app@0x1DB9CB0')
rel('SEN5-0047', 'ims 装表器 0x73CA20', 'desc{count,body} + 运行期写索引', '逐条写 u16 对到寄存器缓冲（SENTOP 组帧 0x73DB60）', 'SDM 变化/命令触发', '09o §5.4')
rel('SEN5-0048', 'T0 eSM→SDM', '镜像静态表 0x209E810', '0x83CCF0（ldr [ctx+0x1C]）/0x83B280 行解析', '每个模式行解析', 'app@0x209E810')
rel('SEN5-0049', 'T1 eSM 第二维', '镜像静态表 0x209E990', '本表/609/612 已读；线路判别未用（○）', '模式族判别', 'app@0x209E990', '◆')
rel('SEN5-0055', 'CE packer 0x108BA90', 'SDM 现场字段（+0x14..+0x8A）', 'CE 参数字块 → 0x1013950/0xAC1570/0x10931A0/0x1087970（面积/窗口）', '模式 apply 一次', '09o §7.2')
rel('SEN5-0057', 'SEN.LDIV 页', '0x1089280/0x1089350/0x1089240（ce_imgpipe_sen 调用者循环 0xA8E778 等）', '真机只读（P:17 / P:11 两页）', 'SEN 前端配置/启停', 'P:17/writer_module_map.csv；本表 A/B')
rel('SEN5-0059', 'SENTOP.PDW=1', 'SEN 帧控制（静态复位/启动路径；写者 ○）', '硬件（PD 通道使能）', '两次真机会话均 1', 'P:17/page_16000000.bin@0x224')
rel('SEN5-0060', 'AFPB[ch] 窗/LPD', 'StatPas 0xCEEE80→0xCED240→0x1096170→0x1089BB0（窗）/0xCEC860（LPD=8-Δ）', 'SEN 前端硬件（PD 像素块抽取）；回读 0x1096200', '每帧 StatPas（strip 几何）', '729a §三；本表引用')
rel('SEN5-0061', 'STAT.AF 513 regs', '未找到 app 写者（RTOS/postboot 或硬件默认 ○）', '对比度 AF 统计（硬件/其它模块）', '未知', '729a §九', '○')
rel('SEN5-0062', 'PD 区请求 0x8A5B80', '帧任务（调用点 0x896810，args x20+4/x20+8/x20+0xE8、x3=x21+0xC4）', '0xA1DE20（tail）', 'AF 区/条带变化', 'app@0x8A5B80/0x896810')
rel('SEN5-0063', 'PD 区校验 0xA1DE20', '0x8A5B80（memcpy 后）', '0xA13770（bl/tail 两路）', 'request+0xC bit0=1、IntervalH≤0x40', 'app@0xA1DE20')
rel('SEN5-0064', 'PD 区参数 0xA13770', '0xA1DE20/0x8A5D50 链', 'DRAM 参数块 + PLT 0x8DC 外部模块', '每帧 PD 区重配', 'app@0xA13770')
rel('SEN5-0065', 'tPdafPixel.IntervalH/V', 'PD 区请求 44B 结构 +0x18/+0x1C/+0x20（由帧任务填）', '0xA13770 对齐/范围校验 + PAS 错误串（0x20E6388 等）', 'PD 区构建', '本表 0xA1379C/0xA13E4C/0xA13C4C；0x20E6388', '◆指令/◇上游填充')
rel('SEN5-0066', 'h/v 类值', '模式对象数组（0xAB67A0：base 0x117875938+idx*0x2D0，+0x30/+0x34）', '0xA13770（+0x24/+0x28 为回退）', 'w5==0 时回退到请求结构', 'app@0xA13900/0xA13C94；0xAB67A0')
rel('SEN5-0069', 'lrsb/ldivhmix 门', 'LDIV/SDC 配置（begin_in 家族；开=1）', 'PAS 参数校验（报 tPdafPixel.IntervalH 错）', 'lrsb||ldivhmix 开', 'app@0x20E8760/0x21A0F88')
rel('SEN5-0070', 'PD pattern 0xA9FD50', '调用点 0xAA1654/0xAA1FC4', '写 [x4] 的 64-bit pattern（PLT 0x8DC 外部模块消费）', 'period=w1≤0x40', 'app@0xA9FD50')
rel('SEN5-0071', 'DSP PD 区记录 0xA23B40', '调用点 0x8A6A8C/0x8CA5D4', 'arg2+0x20..0x38（7×u32）与 arg2+0x38 清 0', 'PD 区参数生成', 'app@0xA23B40/0xA24248')
rel('SEN5-0074', 'begin_in+0xB64 sdc_pdaf_enable', '0x5CC650（strb，arg&0xFF）', 'PAS/PD 使能消费（begin_in 交由 CE/StatPas）', '事件 0x5E 或其它 3 个调用点（0x2564A4/0x5ABA24/0x5ACEB8）', 'app@0x5CC650/0x5CC67C')
rel('SEN5-0075', 'shadow +0x998', '0x5CC650 同步写', '0x203D60 的日志路径（ldrb [x19+0x6000+0x998]）', '事件 0x5E 记录', 'app@0x5CC688/0x203DB8')
rel('SEN5-0076', '事件 0x5E→PD enable', '事件分发 0x204xxx（cmp #0x5E）', 'case 0x205808', '事件码==0x5E', 'app@0x204DF4')
rel('SEN5-0077', '事件码', 'DRAM 对象 0x10FA3A1AA（写者 ○）', '0x1589B0 getter → 0x204xxx 分发', '每事件循环', 'app@0x1589B0')
rel('AF5-0003', '光圈门 0x374450', '镜头位置（lens+0x28/+0x2A/+0x2C）、eep 0x5C26/0x5C40/0x5C7E/0x5C42/0x5C46、cam+0x14F8/+0xBA4、ctx+0x818 bit4', '0x388100（status+0x9C）、0x3746A0/0x374A98（3 个调用点）', '每帧 AF', 'app@0x374450；09e §5')
rel('AF5-0009', 'PD 区资格 0x388100', '0x374450 返回值、status+0x56/+0x58/+0xB8、cam+0xAA0', 'status+0x9C 区码 / 0x38A020 wrapper', '每帧/每次 AF 区变化', 'app@0x388100')
rel('AF5-0010', '41×19 网格', '写死常量 0x29/0x13/0x14/9（app 代码）', '779 B 覆盖图（status+0x3188）', '每次建区', 'app@0x388180')
rel('AF5-0012', 'PD 快照 0x37DC50', 'PAS 完成回调 0x379738/0x3796E4', 'status+0xB0（0x30D8）/status+0x3188（0x30B）→ 0x38A620 入环', '每帧 PAS 完成', 'app@0x37DC50；09e §7.1')
rel('AF5-0013', '16 槽帧环', '0x38A620', '0x37DE40 查找（帧号&0xF）→ 0x388100', 'PD 消费', 'app@0x38A620/0x37DE40')
rel('AF5-0019', 'AE ISO 表', '镜像静态表 0x14F3E30', 'AE 曝光计算（消费者未静态钉死 ○）', 'AE 决策', 'app@0x14F3E30；09e §10', '◆')
rel('AF5-0020', 'AWB 描述符', '镜像静态表 0x1CB8398', '0x434F20 二分/0x434FE0 插值', 'AWB 决策', 'app@0x1CB8398')
rel('AF5-0022', '镜头命令帧', '0x1D229D50（w0=12,x1=tx,x2=rx,w3=len）', 'CSIO8 0x1D51E490/0x1D51EB20 → 镜头 CPU', '每次镜头读/写', 'app@0x1D229D50；09e §12')
rel('AF5-0025', 'AF Info 4936B', 'postboot5 schema 0xB4228 + 运行期 tag 缓存', 'PTP 0x9401 GetAll（HOST）', '主机请求', 'D:93-af-tlv；本表 dump 复核')
rel('AF5-0027', 'PTP PD 面', 'PD 硬件/软件链（不刷新该 tag）', 'HOST PTP', '固定为 0 ⇒ PTP 不可判', '本表 123 dump 重算')

# ---------------- write ----------------
HDR = ['rid', 'workflow', 'stage_seq', 'stage', 'lane', 'layer', 'component', 'file_offset',
       'length', 'va', 'pa', 'register', 'bits', 'value', 'meaning', 'evidence', 'confidence', 'tags']
with open(os.path.join(OUTDIR, 'rows.csv'), 'w', newline='', encoding='utf-8') as f:
    cw = csv.DictWriter(f, fieldnames=HDR)
    cw.writeheader()
    for r in R:
        cw.writerow(r)
with open(os.path.join(OUTDIR, 'relations.csv'), 'w', newline='', encoding='utf-8') as f:
    cw = csv.DictWriter(f, fieldnames=['rid', 'subject', 'writer', 'reader', 'condition', 'evidence', 'confidence'])
    cw.writeheader()
    for r in REL:
        cw.writerow(r)

# ---------------- graph ----------------
g_wf05 = {
    'workflow': 'WF05',
    'title': '传感器读出：SDM/TG/VdOut/ims → CE/SEN → PD 生产者',
    'summary': '从 24 SDM + 78 TG 记录 + 516 行模式表解析出读出几何与时序，经 CE packer/area 与 SEN 前端（LDIV/AFPB）落到 PD 参数层；PD 使能来自事件 0x5E + 模式对象，寄存器写不在 app 内',
    'lanes': ['RTOS', 'HW'],
    'nodes': [
        dict(id='wf05-01', lane='RTOS', seq=1, label='模式行 516 行', sub='18 容器×24B {key,f4,eSM,fps,param}', addr='0x209EBB8 行表', kind='data', rows=['SEN5-0048']),
        dict(id='wf05-02', lane='RTOS', seq=2, label='T0..T4 五表', sub='eSM→SDM/fps（T3/T4 是 u16）', addr='0x209E810/0x209E990/0x20A1DB0/0x20A2050/0x20A2130', kind='data', rows=['SEN5-0048', 'SEN5-0049', 'SEN5-0050', 'SEN5-0051', 'SEN5-0052']),
        dict(id='wf05-03', lane='RTOS', seq=3, label='SDM 24×0xC0', sub='h/v/窗口/class/stride/+0x8E/tail', addr='file 0x20C3120', kind='data', rows=['SEN5-0001', 'SEN5-0005', 'SEN5-0007', 'SEN5-0010']),
        dict(id='wf05-04', lane='RTOS', seq=4, label='40B 描述符', sub='class/gate/bigcfg/timing/area', addr='file 0x20C44B0', kind='data', rows=['SEN5-0004']),
        dict(id='wf05-05', lane='RTOS', seq=5, label='TG 79+78+103', sub='(mode,fps)→40B 时序记录', addr='0x20C4870/0x20BD1B0/0x20C4D60', kind='data', rows=['SEN5-0021', 'SEN5-0022', 'SEN5-0028']),
        dict(id='wf05-06', lane='RTOS', seq=6, label='VdOut 24×44', sub='显示/输出派生副本', addr='file 0x20BB280', kind='data', rows=['SEN5-0033']),
        dict(id='wf05-07', lane='RTOS', seq=7, label='map→preset→ims', sub='24 map 字节 + 14 preset 表 2483 条', addr='0x20BADC8/0x97A470/0x1DB9CB0', kind='data', rows=['SEN5-0040', 'SEN5-0042', 'SEN5-0043']),
        dict(id='wf05-08', lane='RTOS', seq=8, label='CE packer 0x108BA90', sub='SDM 60×u16 → CE 参数字块', addr='file 0x108BA90', kind='fw', rows=['SEN5-0055', 'SEN5-0056']),
        dict(id='wf05-09', lane='HW', seq=9, label='SEN 前端 LDIV/AFPB', sub='h-mix 窗口 + PD 像素抽取窗/LPD', addr='0x16003000 / 0x1600E800', kind='hw', rows=['SEN5-0057', 'SEN5-0059', 'SEN5-0060']),
        dict(id='wf05-10', lane='RTOS', seq=10, label='PD 区请求 0x8A5B80→0xA1DE20', sub='44B 请求：IntervalH/IntervalV/h/v', addr='0x8A5B80/0xA1DE20', kind='fw', rows=['SEN5-0062', 'SEN5-0063', 'SEN5-0065']),
        dict(id='wf05-11', lane='RTOS', seq=11, label='PD 区参数 0xA13770', sub='对齐到 IntervalH/V + PLT 0x8DC 外部模块', addr='file 0xA13770', kind='fw', rows=['SEN5-0064', 'SEN5-0066', 'SEN5-0073']),
        dict(id='wf05-12', lane='RTOS', seq=12, label='PD 使能 事件0x5E→0x5CC650', sub='模式对象+0xBDA → begin_in+0xB64', addr='0x204DF8/0x205808/0x5CC650', kind='fw', rows=['SEN5-0074', 'SEN5-0075', 'SEN5-0076', 'SEN5-0077']),
        dict(id='wf05-13', lane='RTOS', seq=13, label='DSP PD 区 0xA23B40 / pattern 0xA9FD50', sub='7×u32 记录 + 64-bit pattern', addr='0xA23B40/0xA9FD50', kind='fw', rows=['SEN5-0070', 'SEN5-0071']),
    ],
    'edges': [
        dict(**{'from': 'wf05-01', 'to': 'wf05-02', 'label': 'eSM'}), dict(**{'from': 'wf05-02', 'to': 'wf05-03', 'label': 'SDM id'}),
        dict(**{'from': 'wf05-02', 'to': 'wf05-05', 'label': 'TG (mode,fps)'}), dict(**{'from': 'wf05-03', 'to': 'wf05-04', 'label': 'desc 指针'}),
        dict(**{'from': 'wf05-03', 'to': 'wf05-06', 'label': '几何派生'}), dict(**{'from': 'wf05-03', 'to': 'wf05-07', 'label': 'map[id]→preset'}),
        dict(**{'from': 'wf05-03', 'to': 'wf05-08', 'label': '60×u16'}), dict(**{'from': 'wf05-08', 'to': 'wf05-09', 'label': 'CE/SEN 配置'}),
        dict(**{'from': 'wf05-10', 'to': 'wf05-11', 'label': 'bl/tail'}), dict(**{'from': 'wf05-11', 'to': 'wf05-09', 'label': 'PD 区（外部模块写）'}),
        dict(**{'from': 'wf05-12', 'to': 'wf05-09', 'label': 'begin_in+0xB64'}), dict(**{'from': 'wf05-13', 'to': 'wf05-09', 'label': 'PD 区/DSP'}),
    ],
}
g_wf07 = {
    'workflow': 'WF07',
    'title': 'AF：PDAF 输入链 → 光圈门 → PD 区资格 → 相位/DFD → 镜头',
    'summary': 'PDAF 优先、光圈门收小则回退 DFD；AF 软件只认「这一帧有没有 PD 数据、光圈让不让用」，不读画幅/帧率；PTP AF Info 对 PD 不可判',
    'lanes': ['RTOS', 'HW', 'HOST'],
    'nodes': [
        dict(id='wf07-01', lane='RTOS', seq=1, label='SDM h / +0x8E', sub='h=1 保留相位；h=2 片内相加', addr='SDM+0x24/+0x8E', kind='data', rows=['SEN5-0005', 'SEN5-0007']),
        dict(id='wf07-02', lane='RTOS', seq=2, label='PdafPixel.IntervalH/V 请求', sub='44B PD 区请求 +0x18/+0x1C/+0x20', addr='0x8A5B80→0xA13770', kind='fw', rows=['SEN5-0065']),
        dict(id='wf07-03', lane='RTOS', seq=3, label='PD 快照 0x37DC50', sub='0x30D8+0x30B → status+0xB0/+0x3188', addr='file 0x37DC50', kind='fw', rows=['AF5-0012']),
        dict(id='wf07-04', lane='RTOS', seq=4, label='16 槽帧环 0x38A620', sub='槽 0x96B8、索引 帧号&0xF', addr='0x38A620/0x37DE40', kind='fw', rows=['AF5-0013']),
        dict(id='wf07-05', lane='RTOS', seq=5, label='光圈门 0x374450', sub='F100 表 28 项；eep 0x5C26=800/1800 门限', addr='file 0x374450', kind='fw', rows=['AF5-0003', 'AF5-0004', 'AF5-0005', 'AF5-0006', 'AF5-0008']),
        dict(id='wf07-06', lane='RTOS', seq=6, label='PD 区资格 0x388100', sub='41×19 网格 + 779B 覆盖图 + status+0x9C', addr='file 0x388100', kind='fw', rows=['AF5-0009', 'AF5-0010', 'AF5-0011']),
        dict(id='wf07-07', lane='RTOS', seq=7, label='相位→散焦 0x37BF50', sub='4b-a² → sqrt → 16.16 定点', addr='file 0x37BF50', kind='fw', rows=['AF5-0015']),
        dict(id='wf07-08', lane='RTOS', seq=8, label='镜头驱动 0x382CF0', sub='方向/限位/回差；步数依镜头数据', addr='file 0x382CF0', kind='fw', rows=['AF5-0016']),
        dict(id='wf07-09', lane='RTOS', seq=9, label='DFD 残差/调度', sub='7 条件；失败不换通道，下一帧重判', addr='0x38F144/0x374BD0/0x33F920', kind='fw', rows=['AF5-0017', 'AF5-0018']),
        dict(id='wf07-10', lane='HW', seq=10, label='AFPB / STAT.AF / LDIV', sub='PD 像素块窗 + LPD；对比度 AF 统计；h-mix 真机 A/B', addr='0x1600E800/0x16022004/0x16003000', kind='hw', rows=['SEN5-0057', 'SEN5-0060', 'SEN5-0061']),
        dict(id='wf07-11', lane='RTOS', seq=11, label='AE/AWB 表', sub='ISO 52 项 / 色温 27 项', addr='0x14F3E30/0x1CB8398', kind='data', rows=['AF5-0019', 'AF5-0020']),
        dict(id='wf07-12', lane='RTOS', seq=12, label='镜头 CSIO8 协议', sub='8B 命令+2B 尾；21 条 vRead*', addr='0x1D229D50/0x1E23F91', kind='proto', rows=['AF5-0022', 'AF5-0023', 'AF5-0024']),
        dict(id='wf07-13', lane='HOST', seq=13, label='PTP AF Info 4936B', sub='13 TLV；PDAF/PDAFFrame 恒 0 ⇒ 不可判', addr='0x9401[0x01000010]', kind='proto', rows=['AF5-0025', 'AF5-0027', 'AF5-0028']),
    ],
    'edges': [
        dict(**{'from': 'wf07-01', 'to': 'wf07-02', 'label': 'h=1/PD enable'}), dict(**{'from': 'wf07-02', 'to': 'wf07-03', 'label': 'PAS 完成'}),
        dict(**{'from': 'wf07-03', 'to': 'wf07-04', 'label': '入环'}), dict(**{'from': 'wf07-04', 'to': 'wf07-06', 'label': '查环命中'}),
        dict(**{'from': 'wf07-05', 'to': 'wf07-06', 'label': '门结果→status+0x9C'}), dict(**{'from': 'wf07-06', 'to': 'wf07-07', 'label': 'PD 区有效'}),
        dict(**{'from': 'wf07-07', 'to': 'wf07-08', 'label': '散焦量'}), dict(**{'from': 'wf07-06', 'to': 'wf07-09', 'label': '不可用→DFD 残差'}),
        dict(**{'from': 'wf07-10', 'to': 'wf07-03', 'label': 'PAS 统计硬件'}), dict(**{'from': 'wf07-06', 'to': 'wf07-13', 'label': 'PTP 面（不可判）'}),
    ],
}
with open(os.path.join(OUTDIR, 'graph.json'), 'w', encoding='utf-8') as f:
    json.dump([g_wf05, g_wf07], f, ensure_ascii=False, indent=1)

print('rows=%d relations=%d' % (len(R), len(REL)))
from collections import Counter
print('confidence:', Counter(r['confidence'] for r in R))
print('workflow:', Counter(r['workflow'] for r in R))
