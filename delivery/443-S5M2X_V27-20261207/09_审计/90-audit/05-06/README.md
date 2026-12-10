# AUD-05/06 传感器/ISP 审计（暂停快照 2026-12-07）

> 任务：task-49 / 90-audit 05-06。状态：**in_progress（用户要求中午后继续）**。
> 本目录只读源文件；未改 app/固件/eep/源 rows，无密钥、无 S9、未上传。

## 产物

| 文件 | 说明 |
|---|---|
| `fixes.csv` | 39 条修正建议 / 30 个 rid；字段 rid,field,old,new,action,reason,evidence,confidence |
| `evidence.txt` | 412 行只读复核输出（本机直读 + 反汇编锚点） |
| `verify_wf0506.py` | 复核脚本（SDM/TG/ims/CE/LTM/LUT/eep/函数锚点） |
| `build_fixes.py` | 从 master_rows.csv 现场取 old 生成 fixes.csv |
| `README.md` | 本文件 |

## 已确认（直读，◆）

1. **SDM 24 项**：24×0xC0 @0x20C3120、指针表 24×16 @0x20C4320、40B 描述符 24×0x28 @0x20C44B0 全量直读；
   master 的 144 条 `SDM[x].field` 行 + 24 条摘要行 **0 差异**；SDM10=slot19。
   - **新发现**：尾部 `+0xA0..+0xBB` 非零的不止 SDM23——SDM1/12/13/23 四项非零（09o section“只有 SDM23”需更正）。见 fixes.csv `SEN4-0043`。
2. **TG**：79 索引（idx78=mode24 终止项）+78 唯一 40B 记录+103 VFR+1 哨兵；总表项 182。
   fps 复算 fps>0 共 179 条，178 条<1%，mode10 3467 条 1.01% 越界。
   - `SEN2-0248` 是 idx79=VFR[0] 的边界伪项（与 SEN4-0074 重复）→ 建议删除。
3. **ims**：map 24 字节 14 个不同 preset；22 描述符=14 张主表（13×181+1×130=2483）+8 张小表；
   14 表逐条直读 **val 最大 240**（desc8/9 reg 0x72A），不是 238；ims25 单表最大 238、28 条为 0。→ `SEN4-0182`。
4. **CE 面积 14-bit**：0x1087950 `bfxil #0,#0xe` + `str [x0,#0x54]/[x0,#0x58]`；area 模板 `size[4]={16,16,16,16}`、pos=0。→ `SEN-0015` 的“24-bit”改正。
5. **LTM/R2Y 归属**：program_images.csv 行0 `load_pa=0x40F926000` ⇒ VA 基址 `0x1_0F926000`；
   rtos.bin 0x135230/0x135860/0x135A90/0x1362A0/0x136AB0/0x136EC0 直读；0x135A90 与 0x1362A0 同内容；
   0x135AB0 落在 YLOG 主表内（+0x20）⇒ 236-g §4.2 的 MAP 偏移写错。→ `SEN-0028` component/meaning。
6. **3D LUT 指针表**：0x827BD0 起 36 个 u64（12 组×3 平面），第 37 项越界；0x827C40 是表内第 14 个指针。→ `SEN-0031`。
7. **ISP 分级**：`SEN4-0274` 的顺序 B2B→B2R→R2Y→CNR→TDNR→IPU→LTM→JPEGC 与 236-g §13 一致（keep）。
8. **CNR**：eep_fix 0xD800–0xE800 = 4096 B；主记录 683/1023/768/512/256…；k@0xE71E=128；+0x144AC=32；+0x17B20=1、+0x17B28=2 均直读吻合。

## 12 条歧义的处理（全部进 fixes.csv）

- HW-0281/0377/0473/0569：**维持 ○**（328 §5.4：Set_Area 写 +0x54/+0x58，不写 +0x60；名表↔驱动 4–8 B 歧义）。
- SEN4-0036 类小表：锚点/值◆但语义 ○、无 code xref → **降 ○**。
- SEN4-0043 tail：**改“只有 SDM23”→“SDM1/12/13/23”** + **降 ○**。
- SEN4-0052 flag_a：0x9829A0 不读 +0x04 → **降 ○**。
- SEN4-0057 ext_ptr：结构◆（24×0x378 正好接 SDM 数组）但字段语义 ○ → **降 ◇**。
- SEN4-0058 flag_b：0x9829A0 不读 +0x20 → **降 ○**。
- SEN4-0059 扩展块：锚点◆但字段语义 ○ → **降 ◇**。
- SEN4-0241 bigcfg：偏移清单可复核、完整字段表 ○ → **维持 ◇ annotate**。
- MISC-0114 LUT 消费者：函数级 xref 未完成 → **维持 ○ annotate**。

## 未完成 / 恢复后待办

1. `fixes.csv` 尚未应用到源 rows（按约定只提建议）。
2. `09o-sensor/evidence/evidence_fix_03.csv` 的 296 条“主证据”补充**未**并入 master；恢复后决定是否批量套用。
3. 09o-sensor section 的 3 处口径需同步勘误：①“tail 只有 SDM23 非 0”；②“14 表 val 最大 238”（实为 240；238 仅 ims25）；③`SEN-0011` value=0x12 与 h=1 语义不符（应为 0x0B）。
4. 03-sensor-isp section §3 的旧管线顺序（…→IPU/RSZ→LTM→CC2→gamma→…）与 §9/236-g 冲突；rows 已按 236-g 写，section 需改（非 row 级）。
5. 可选深挖（未做，用户暂停）：类小表语义 xref、TG 扩展块字段、bigcfg 完整字段表、MISC-0114 函数级 xref。
6. 12 条歧义之外，SEN-0018..0027 仍把 MMIO 放在 `file_offset`（共 12 行，未列入 fixes.csv，避免过度扩张；与 SEN-0015/16/17 同类，恢复后可决定是否批量 move）。
