# 02-core · WF03/WF04/WF14 深挖交付（S5M2X V2.7）

> 2026-12-13 ｜ 核心系统域子代理 `deep-core` ｜ 任务板 `task-2`
> 对象：LUMIX DC-S5M2X（MC8223X）V2.7.4 `fw/S5m2XV27.bin`（179,207,168 B）。
> **纯离线只读**：未连接相机、未启动 QEMU/模拟器、未联网、未修改任何固件包/镜像/共享文件。
> 本目录只写 `analysis/443-deep-data/02-core/`；未触碰 `analysis/443-S5M2X_V27_交付包/`、
> `analysis/443-data/`、`INDEX.md`、`TODO.md` 等共享文件。

## 1. 交付物

| 文件 | 说明 |
|---|---|
| `section.md` | 正文：链图/逐字段表/未决/纠正表（WF03 §2–4、WF04 §5–9、WF14 §10–12、纠正表 §13、未决 §14） |
| `rows.csv` | **172 行 × 18 列**（schema 严格按 443 交付包 `05_数据/schema.md`）。WF03 37 / WF04 90 / WF14 45；◆**156（90.7%）**、◇10、○6 |
| `relations.csv` | **41 行**「rid,subject,writer,reader,condition,evidence,confidence」写者→读者→条件；覆盖 40 个 rid，其中 WF14 12 行（旧包 20,063 行里 WF14 写者-读者=0） |
| `graph.json` | WF03 / WF04 / WF14 三张工作流图；节点 `rows` 全部回指 rows.csv 的 rid |
| `evidence/` | 原始提取 CSV/TXT（loader1/DTS/RTOS/app）、capstone 反汇编摘录、可复跑脚本、sha256 |
| `qa.py` | 15 项自动检查（列/枚举/rid 唯一/◆ 占比/地址可回文件/证据存在/计数复算/graph/relations/sha256/合规） |
| `README.md` | 本文件 |

复跑（本机 Python 用 `.venv-mac`，capstone 5.0.7）：

```bash
cd analysis/443-deep-data/02-core/evidence
../../../../.venv-mac/bin/python build_evidence.py    # 重新提取原始证据（只读输入）
../../../../.venv-mac/bin/python build_artifacts.py   # 重新生成 rows/relations/graph
cd ..
<workspace>/.venv-mac/bin/python qa.py  # 期望：FAIL 0 / WARN 0 / OK 15
```

## 2. 关键新增结论（10 条）

1. **T2-IPC 描述块逐字段直证**：loader1 `0x08200464` 写 `PA 0x4_AC000000` 9 个 8 B 字段
   （4 / buf 0x4_AC100000 / 0xC0000 / sync 0x4_AC1C0000 / 0x60 / video 0x4_C27E0000 / 0xB400000 /
   audio 0x4_ACF08000 / 0x180000），随后 `dsb sy`；DTB `/shared_commem` 的 8 个属性值是**字段地址**
   （0x4AC000008…），`/snipcufs_rtos` 是唯一可静态确证的消费者（Linux ipcufs）。
2. **T1/T2 命名冲突被分开**：loader1 SRAM 写表 T1=0x0820CFF0（122 项）、T2=0x0820D410（207 项）
   与 09d-boot 的 program T1 / IPC T2 是两套对象；引用必须带基址（纠正表 C2/C11）。
3. **PMU 电源域全链**：boot 期 19 项 PD 名单 + ON/OFF 掩码（`0x0DFFF020/040`）+ `0xAA00|flags` +
   `0x0DFFF00C` ACK 轮询；运行期 `DD_PMU_PD_On/Off` 共 **25 个静态调用点、14 个不同 PD**
   （旧“板级 8 PD”是日志子集）。
4. **CCU 活频率收窄**：PLL 由 bootloader 固定，本册给出确定性计算值
   **PLL7=196.608 MHz、PLL1-2=2.4 GHz、PLL1-3=1.6 GHz、PLL5-2=2.16 GHz**；CPU/总线当前频率仍 ○。
   另定位 PLLCNT 影子区为 **0x08400238**（443 写的 0x08401238 偏 0x1000）。
5. **INTID 描述符表全量解出**：RTOS file 0x1866F0，**448×0x38 B**；flags 恒 0x20001；118 项跳过、
   **330 项安装**、313 项带 callback；每 INTID 一条 0xF0 B app 句柄（0xBB5F80+i*0xF0）。
6. **IRQ 安装/路由链**：app 0xBB5D80（448 循环 + descriptor_lookup + SVC 0x80430200→irq_attach）+
   app 0xBB5E80（GICD_IGROUPR0 + **GICD_IROUTER** 目标 CPU affinity）；查表函数 literal
   app 0xBD03D0=0x10FAAC6F0 与 RTOS 表 VA 交叉一致。
7. **“0x38B 消息”勘误**：实为 **0x38 B 的 `ipcu_mng` 消息头**（mode/src_ch≤0xF/dst_ch_bit≠0/
   dst_ch_num/data[36]/data_size≤0x24）；IPCU 窗口=0xC851000+0x100+unit*0x1000+mb*0x80。
8. **SVC 面量化**：146 站（#6×86/#8×52/#4×4/#7×3/#9×1）、87 携码、84 个有效 `0x80MMFF00`
   （参数 0–5）、127 项功能表、边界字面量 `0xFFFF807E`（rtos file 0x34CB0）；app 内 0 个 `svc #6`、
   app→RTOS 直接 BL **0 个**。
9. **T-Kernel 任务面**：B 表 127×0x68（126 任务 + KEY），126/126 入口在 app；栈合计 **1,046,528 B**
   （443 的 1,047,552 含 KEY 哨兵 1,024 B）；TCB 池 0x4_17D7D2B0 仍 ○（运行期）。
10. **内存边界**：RTOS BSS 边界由 rtos file 0x1E0/0x1E8 字面量直证（0x1_1464EE20–0x1_17D3A5F0，
    54.92 MiB）；纠正 02-hw“VA 1 GiB ↔ PA 3 GiB”窗口的不自洽（应按 PA=VA+0x3 得 1 GiB 映射）。

## 3. 边界（不做/做不到）

- **禁止项**：连接相机、QEMU/模拟器、网络、写 NAND、修改固件包/镜像、写共享文件——全部未做。
- 运行期对象一律 ○：TCB 池（0x4_17D7D2B0）、两级 IRQ 表内容（0x117D2A850/0x117D2CA98）、
  CCU/CPU 当前频率、PMIC 型号/地址、MCE 真实 ISR、NoC bank/range 地址、T2 各环的生产者/消费者。
- 置信口径：◆ 含“直证字节 + bootloader 表 + GPL 公式”的确定性推导（PLL 频率、BSS 大小等），
  推导链在 `section.md` 对应行写明；未把推断写成直证。

## 4. 证据索引（evidence/）

| 文件 | 内容 |
|---|---|
| `sha256.csv` | 4 个输入工件 SHA-256/大小（qa.py 会复算） |
| `loader1_t1_table.csv` / `loader1_t2_table.csv` | T1 122 项 / T2 207 项逐项 {addr,value}（t1 带 block 分类） |
| `loader1_t1_summary.txt` / `loader1_summary.json` | T1/T2 计数、指针 literal、块分类 |
| `loader1_ipc_t2_disasm.txt` | T2-IPC 写入函数 0x08200464 逐指令（含 9 次 str/dsb/memset/boot-latch） |
| `loader1_pd_init_t1_applier_disasm.txt` | PD 初始化 + T1 应用器 0x082016A8 逐指令（19 PD/掩码/0xAA00/ACK/PLLCNT 影子） |
| `dtb_nodes.csv` / `dtb_key_props.csv` | DTB 131 节点 835 属性全量 / 关键节点属性 |
| `dtb_shared_commem.csv` / `dtb_pmic_negative.txt` | T2 属性地址表 / PMIC 负结果 |
| `rtos_intid_table.csv` / `rtos_intid_summary.txt` | INTID 448×0x38 全量 / 分布、118 跳过、330 安装、313 callback、stub 几何 |
| `rtos_b_tasks.csv` / `rtos_b_tasks_summary.txt` | B 表 127 条 / 栈合计、attr、TID、IPCUS/IPCUR |
| `rtos_svc_sites.csv` / `rtos_svc_table.csv` / `rtos_svc_summary.txt` | 146 站 / 127 功能表 / 84 码与参数分布、0xFFFF807E |
| `rtos_resources.csv` / `rtos_resources_summary.txt` | 资源表 330×0x28（PMUCRSC id=0xB8） |
| `rtos_mceis.csv` / `rtos_clock_reads.csv` / `rtos_bss_literals.txt` / `rtos_noc_init.csv` | MCEIS/时钟读/ BSS 边界 / NoC 6 记录 |
| `app_pmu_callers.csv` | PMU On/Off/Get_Status 调用点原始清单（另有 25 点人工逐指令复核表见 section §6.2） |
| `app_intid_lookup_disasm.txt` / `app_irq_installer_disasm.txt` / `app_gic_program_disasm.txt` / `app_intid_stub_samples.txt` | 查表/安装/GIC 编程/句柄样例逐指令 |
| `app_ipcu_disasm.txt` / `app_ipcu_callers.csv` | IPCU Ctrl/寄存器写/Start 逐指令 + 调用点 |
| `app_svc_trampolines.csv` / `app_svc_and_crossbl.txt` | SVC 跳板 / app 内 SVC 与跨镜像 BL 负结果 |
| `mmio_constant_counts.txt` / `app_rtos_pmic_tokens.txt` | MMIO 常量出现次数 / PMIC token 负结果 |
| `build_evidence.py` / `build_artifacts.py` | 可复跑生成器（只读输入，输出本目录） |

## 5. 与其他子代理的接口

- **01-boot**：program T1/loader1 逐字节以 01-boot 为主；本册只保留 WF03 内存落点与 T2-IPC/PD 初始化。
- **03-sensor-af / 05-media**：T2/IPCU 只给结构与地址；IPCU 业务命令码、视频/音频环语义不展开。
- **07-linux-debug**：ipcufs/ICC 用户态协议属 WF15/17；本册只给“T2→ipcufs”映射与边界。

## 6. 合规

- 不含 AES 密钥本体/密钥指纹、相机序列号、公网 IP、口令、构建机用户名；未出现本机盘符路径。
- `qa.py` 的合规扫描对 rows/relations/section/README/graph 全文执行；32 位十六进制串仅可能来自
  本机 SHA-256 前缀（必要证据），不含密钥。
