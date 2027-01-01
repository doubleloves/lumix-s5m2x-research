# BACKFILL 119.50 NOTE（u208，2026-12-16 18:10 后）

## 1. 本次改动

| 文件 | 改动 |
|---|---|
| `analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md` | 文件末尾**追加** §119.50（标题在 **54399 行**，至 **54563 行**；含前置 `---` 分隔块 54396–54563，共 168 行；§119.50 本体 165 行）；未改旧文（`head -54395` 与追加前逐字节相同） |
| `analysis/443-S5M2X_V27_交付包/README.md` | §119.45–§119.49→§119.45–§119.50；`03_报告` 54,395→**54,563 行**；3.9→**4.0 MB**；§四十二 加 §119.50 行；增 §119.50 摘要 1 行 |
| `analysis/443-S5M2X_V27_交付包/README-给接收方.md` | 同上统计/日期/索引：§119.45–§119.50、54,563 行、2026-12-16 追加说明 |
| `analysis/443-S5M2X_V27_交付包/MANIFEST_SHA256.txt` | 全量重算（`work/deep443/make_manifest.py`）：**5270 条**（磁盘 5271 文件含 manifest 自身）；仅 3 个受影响文件条目变化 |
| `analysis/822-上机交接-round11-20261215.md` | 末尾**追加** §13（标题 **460 行**，至 **527 行**；含前置分隔 457–527，共 71 行） |
| `work/round11/BACKFILL_11950_NOTE.md` | 本短注 |

## 2. §119.50 结构（12 小节）

119.50.1 v95pd2（13:37:55，60p 广域+动目标，D58=2；冷 941/941、score fail 99.4%、state0=96.5%）
119.50.2 v95s74（13:15:15，60p AF 区臂；76 拍 other=5、state1→2、S+B0=9822=A8、S74 哨兵、S+0xC0=0）
119.50.3 `out+0x80`=5 / state 0..8 / D58 口径（u181–u191）
119.50.4 停机/地址/block/评分结构更正（u194–u196、u199）
119.50.5 41×19 vs 41×13 排除（u195）
119.50.6 v95pd3（未上机）+ v95pd4（17:52:04，`60P_PD4_A_SOURCE_SPARSE`）
119.50.7 payload 生产者（u202：PBLM 链/plane2 两分支/recval0 公式）+ v95pb
119.50.8 取景线（u182/u192/u200：3042→TG、960×640→avio_vfmt、LDIV=SEN、OVW 指纹、H3 优先）
119.50.9 44B/验收（u193）+ 试错台账（u185）
119.50.10 更正与口径（35 行表）
119.50.11 当前状态与下一步
119.50.12 索引

## 3. 关键读数（已与 JSON 对账）

- `pd2_read_60p_rec.json`（13:37:55）：y1=1037、st hist `[1001,0,0,6,12,0,10,0,8]`、sa4_0=1037、s74=3485、s70=19793679(0x12E070F)、s78=1、arm=213、cold=941、snap head=0/src8=6/recval=0/recv=1 W/H=41×19、score fail 4024/pass 23/last 0/thr 4、NULL 2064/4073、E00 4024、E94 7、W 5/3/64/64/1/3/50/2、d56=2/d58=2。
- `s74_read_60p_afzone2.json`（13:15:15）：y1=76、s78_hist 全 5、st1=38/st2=38、s74=0xFF800000、sb0=9822、sa8=9822/sac=42081、sd0=10637、sb8=1、sa4=0。
- `pd4_read_60p_rec.json`（17:52:04）：y1=39、s78 hist `[24,6,0,0,1,8,0]`、state0=39、sa4=1、sa8=9822/sac=42081/s74=sentinel/sb0=19808/sd0=16842、p_mode=2/p60=0/anchors=0x4980/p_a8=180/p_b0=4/p_ac=0x153、blk n=708 slot=4 flag0/1=1 recval0=0/recval1=2 head0=0/head1=2 ROI 41×19、score total 1128 fail 1128 hist `[1126,2,0,0,0,0]` fb 51 arg10=1 cand 27/11、GATE `[24,16,0,…]`、nscans=89 bit0/1 empty、ph2_0 1.011/扫 全相3 行18、ph2_1 0.045。
- `pd4_aux_read_service.json`（17:52）：EEP W+0x5C48..5C5F u16 `[981,981,6407,257,25750,6407,257,25750,5897,5897,32767,0]`；W+0x5C80..5C8C 5/3/64/64/1/3/50、5C8E=2、5C9C=500；desc 60p idx4(0x16E5BF14)=30p idx0(0x16E5B414)=`[1,0,1,2,0xE,0x24,0x7D0,0x538,1,0,…]`。

## 4. 发现的不一致 / 缺口（均已写入正文 ○）

1. `work/round11/pdctx6_read_service.json` **不存在**（任务书列名）；实际服务模式读为 `pdctx_probe.log`（13:55，6 点全 0）。
2. **u205–u207（pcur_s74_sentinel.md / main_score_reconcile.md / pblm_gate_static.md）不存在**；u203/u204 亦无；17:52 后只有 pd4 JSON+aux 与 18:05–18:10 的 v95pb/pb_probe_plan。
3. pd4 warnings：`P_cur+0xAC=0x153 != src8 6`；`P_cur+0xB0=4` vs 同轮 BLK last `head0=0`；`P_A8=180` vs `S+A8=9822`；`anchors=0x4980`。均标 ○，不得替换 S+A8/AC 判读。
4. pd4：`Y1=39` 而 `GATE total=40`，`GATE code1=16` vs Y1 `S78=1` 的 6（GATE 是 `0x380FB0` 返回后计数）→ 口径差未对账。
5. pd4 `S+A4=1`/`P_cur+0xB0=4` ⇒ 该轮 recval0≠0（与 13:37 的 sa4=0 不同）；`pd4_aux` 30p idx0 表 recval0=0 与 11:30 30p `S+A4=1` 不一致 → 需 30p 同轮直读 `S+A0`/`cam+0x2F4F`/表写入时刻。
6. `v95pd2` state6=10/state8=8 而 `0x384840`/`0x384884` 入口 0 命中（S8/R110=0）→ 解释未定。
7. `v95pd4` 里 `BLK0_ONLY` 仅由 ph2_0 1.011/扫的阈值得出（不是 block0 有数据）；`ph2_0` 全部落在行 18/相 3（band 外）。

## 5. 校验

- 443 报告旧文未改：`head -54395` 与追加前备份 `/tmp/S5M2X_report_before_11950.md` 逐字节一致（diff 空）。
- 822 旧文未改：`/tmp/822_before_13.md`（456 行）为追加前副本。
- MANIFEST：全量重算后 `5270` 条；逐条 sha256 复核 0 不匹配；磁盘 5271 文件（含 `MANIFEST_SHA256.txt` 自身）；只 3 个受影响条目变更（报告 / README.md / README-给接收方.md）。
- `make_manifest.py` 输出：`manifest entries 5270 bytes ...`（见执行日志）。
