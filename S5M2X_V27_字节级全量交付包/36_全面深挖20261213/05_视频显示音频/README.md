# 05-media · WF09/WF10/WF11 深挖交付说明（analysis/443-deep-data/05-media/）

> 对象：S5M2X V2.7（MC8223X）。**纯离线、只读**：未连相机、未跑 QEMU、未联网、未写 NAND、未改任何包/镜像。
> 本目录只新增自身产物，未改 `analysis/443-S5M2X_V27_交付包`、`analysis/443-data`、`INDEX/TODO`。

## 1. 交付物

| 文件 | 内容 | 规模 |
|---|---|---|
| `section.md` | WF09/WF10/WF11 端到端正文：18 容器/516 行、row109/row66 冲突（未闭环）、T0..T4/T1b、GOT 访问函数、VCL/RCP 与 3 个真机文件交叉、DISP/VIF/HDMI/FDL/VdOut、AVIO/Codec/AAC/PCM 环、443 增补/勘误、未闭环清单 | ~330 行 |
| `rows.csv` | 18 列严格按 `443-S5M2X_V27_交付包/05_数据/schema.md` | **86 行**；◆78 / ◇6 / ○2，**◆=90.7%** |
| `relations.csv` | 固定列 `rid,subject,writer,reader,condition,evidence,confidence` 的写者→读者关系 | **30 行** |
| `graph.json` | WF09/WF10/WF11 三张工作流图 | 12/12/11 节点，共 33 边 |
| `evidence/` | e1–e4 可复跑脚本 + `.out.txt`、`rows_516.csv`（516 行全量）、`e2_mp4_files.json`（3 真机文件全 box）、`scanlib.py`、`gen_rows.py`、`MANIFEST.sha256` | 14 文件 |
| `qa.py` | A 行/列/置信/证据；B relations；C graph；D MANIFEST+证据路径；E 合规扫描（密钥式 64-hex/公网 IP/盘符/用户名） | 运行 **PASS** |

## 2. 关键新增事实（摘要；详见 section.md）

1. 516 行 18 容器全量复核；**录制域 f4∈{12,13,14,15} = 422 行**（旧报告 436 为算术错，勘误 E1）。
2. row109（f4=14/eSM46→SDM7）与 row66/67（f4=13/eSM42→SDM18）**并存**；真机归属按**未闭环**处理；新发现 row110 与 row109 共用 param 指针。
3. T1b 辅助表（file `0x209EB10`，42×u32，∈{3,9}）+ 3 张 aux 表（`0x20A1FA0/0x20A21F0/0x20A1FB0`）首次定位。
4. 静态 GOT 块 `0x83BD20..0x83D358` 与访问函数族（容器行查找 `0x83BCC0`、T0..T4/T1b getter）。
5. postboot3 内的 MP4/MOV 封装器盒写入点（ftyp/moov/mdat/stss/stts/avcC/hvcC/esds/mp42/qt 全部带 adrp+add 引用）。
6. 3 个真机文件与 RCP 名（1358 项指针数组）逐项交叉；GOP/IDR 实测：MP4 30 帧、HEVC 15 帧、All-I 每帧。
7. WF10 真机 DISP ch1 全命名槽两会话值（LIDT/LISIZE/pitch/FHSIZE0/THSIZE）、OVSIZE/OHSIZE=640/960、CLBDT[0]=0x00808000；
   **VIF T crop=960×640** 字节级排除 H3′；HDMI-TX1/TX2 真机页 74/150 非零字；FDL/LUT 描述符表 `0x11499C8` 解出。
8. VdOut 唯一读者 `0x97E190` 的完整消费链：GOT `0x97EDA0`→VdOut 表→栈上 14×u16 crop 结构→`0x98B440`。
9. AVIO `0x0E200000` 真机页 40 非零字 + 访问函数 33 个地址；Codec AIF/BCLK 写序（I2S=2、BCLK 0xD→0xF）逐调用点核实；
   AAC 1024 样本/帧由真机 MP4 反证（589×1024=603136=mdhd duration）；MOV=4×LPCM vs MP4=AAC 2ch。
10. **PCM 环静态锚点（新）**：loader1 描述符 +0x38/+0x40 写 `0x4_ACF08000` / `0x180000`（1.5 MiB）；DTB `audio-addr/audio-size` 互证；
    **消费者仍未定位**（0 字面量）⇒ 403/524 的边界保留，未把“static 已定位”写成“运行期已闭环”。

## 3. 边界与未闭环（不逐条展开，详见 section.md §6）

- row109/row66 真机归属、MOV 1080p59.94 读出归属（缺运行期 `drive_info` 三元组）；
- T1 高位段/T1b/aux 表语义；编码器 MCE/RCM MMIO 基址与写者（同 443 旧边界）；
- DISP 66 个未命名 0x2xx 槽、MONI 32 个 ○（缺取景 live 全窗口/四通道 + 名表）；
- FDL/LUT 消费者、VIF D 实时 crop、OSD/FDL 字体位流最后一步；
- PCM 环读写者、AVIO 通道窗语义、HDMI-TX 写者。

## 4. 复跑

```bash
cd <workspace>
.venv-mac/bin/python analysis/443-deep-data/05-media/evidence/e1_mode.py
.venv-mac/bin/python analysis/443-deep-data/05-media/evidence/e2_mp4.py
.venv-mac/bin/python analysis/443-deep-data/05-media/evidence/e3_disp.py
.venv-mac/bin/python analysis/443-deep-data/05-media/evidence/e4_audio.py
.venv-mac/bin/python analysis/443-deep-data/05-media/evidence/gen_rows.py
.venv-mac/bin/python analysis/443-deep-data/05-media/qa.py    # 期望 RESULT: PASS
```

## 5. 合规

无密钥本体/指纹、序列号、公网 IP、口令、构建机用户名；未复制固件/签名原文；全部产物留本地，不上传不发布。
