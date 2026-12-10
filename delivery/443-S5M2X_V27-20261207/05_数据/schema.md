# 443 数据集统一规范（所有子代理必须遵守）

> 目标：把 S5M2X V2.7 的每一层拆解结果汇成**一张可检索、可核对、可生成图**的总表。
> 本文件是数据合同。字段不符、证据缺失、地址口径混乱的行会被生成器丢弃或在 QA 中标红。

---

## 1. 目录约定

```
analysis/443-data/
  00-base/                 根代理维护：容器/组件/子镜像基线 + 生成器 + 本规范
  01-container-boot/       WF01 / WF02 / WF16
  02-hw/                   WF03 / WF04
  03-sensor-isp/           WF05 / WF06
  04-af/                   WF07
  05-media/                WF08 / WF09 / WF10 / WF11
  06-io/                   WF12 / WF13
  07-sw/                   WF14 / WF15 / WF17
  90-qa/                   QA 报告与修正建议
```

每个领域目录固定四个产物：

| 文件 | 必需 | 说明 |
|---|---|---|
| `rows.csv` | ✅ | UTF-8（无 BOM），逗号分隔，表头必须是下方 18 列，顺序一致 |
| `section.md` | ✅ | 该领域的正文，含逐字节/逐寄存器表格；生成器会按目录顺序拼接进总报告 |
| `graph.json` | ✅ | 单个 workflow 对象，或 workflow 对象数组（见 §4） |
| `evidence/` | 可选 | hexdump、反汇编摘录、解析脚本、JSON 中间件；文件名自解释 |

**不要**改别人的目录；**不要**改 `00-base/`；**不要**写最终三件套（根代理生成）。

---

## 2. rows.csv 字段（18 列，顺序固定）

| # | 字段 | 类型 | 必填 | 规则 / 示例 |
|---|---|---|---|---|
| 1 | `rid` | string | ✅ | 全局唯一。前缀=`BASE/BOOT/HW/SEN/ISP/AF/MED/IO/SW/QA` + 4 位序号，如 `BOOT-0007` |
| 2 | `workflow` | enum | ✅ | `WF01`…`WF17`（见 §3） |
| 3 | `stage_seq` | int | ✅ | 该 workflow 内的阶段顺序，从 1 开始；同一阶段的多行可同号 |
| 4 | `stage` | string | ✅ | 阶段名，如 `loader1→RTOS`、`R2Y 色彩矩阵`、`PTP 枚举` |
| 5 | `lane` | enum | ✅ | `HOST`/`HW`/`BOOTROM`/`EL3`/`RTOS`/`LINUX`/`USER`/`STORAGE` |
| 6 | `layer` | enum | ✅ | `chip`/`board`/`container`/`boot`/`kernel`/`driver`/`middleware`/`app`/`data`/`protocol` |
| 7 | `component` | string | ✅ | 组件或文件，如 `01_loader1.bin`、`program#2 uboot`、`vmlinux.elf`、`rootfs0:/etc/init.d/S10-ifup` |
| 8 | `file_offset` | hex | ◇ | 相对该组件文件起点的偏移，`0x1A5C00`；未知留空。**必须写清相对谁**（见 §5） |
| 9 | `length` | int | ◇ | 字节数；单字节写 `1`，结构体写总长 |
| 10 | `va` | hex | ◇ | 虚拟地址，36 位以上用下划线分组：`0x1_1CA36000` |
| 11 | `pa` | hex | ◇ | 物理地址：`0x4_1CA36000`；低 4 GiB MMIO 可与 va 相同 |
| 12 | `register` | string | ◇ | MMIO 地址或寄存器名：`0x16480208`、`DISP0+LISIZE`、`IMX410:0x0734` |
| 13 | `bits` | string | ◇ | 位域：`[31:16]`、`bit7`、`[15:0]+[31:16]`；整字写 `[31:0]` |
| 14 | `value` | string | ◇ | 常量/实测值：`0x028003C0`、`800 (F8.0)`、`0x12→0x17` |
| 15 | `meaning` | string | ✅ | 中文语义，一句话说清“这是什么、干什么” |
| 16 | `evidence` | string | ✅ | 报告号+章节 / 工件路径+行号 / 命令，如 `R236-a §3；work/unpacked/uboot/uboot_env.txt:12` |
| 17 | `confidence` | enum | ✅ | `◆` 直证（字节/指令/实测）、`◇` 强推断、`○` 未验证 |
| 18 | `tags` | string | ◇ | 分号分隔：`boot;ddr;signature`、`isp;lut;gamma` |

**硬规则**
- 一行只表达**一个**事实；不要把整张表塞进一格。
- 有地址就必须能回到本地文件/反汇编/DTB；不能回的写 `○` 并在 evidence 注明“推断”。
- **流程性行**（脚本/进程/设备节点/协议步骤等确实没有字节地址的事实）：`tags` 必须含 `flow`；`file_offset/va/pa/register` 留空；QA 的地址覆盖率不把 `flow` 行计入。当前全库 729 条 flow 行，地址可核行覆盖率为 100%。
- 不允许空 `meaning`、空 `evidence`、空 `confidence`。
- CSV 内不要出现英文逗号未转义；用 Python `csv.writer` 生成。
- 不要写密钥本体、机身序列号、公网 IP、口令；S9 细节不写（只可引用报告号）。

---

## 3. Workflow 编号（固定，不得增删）

| ID | 名称 | 主要归属 |
|---|---|---|
| WF01 | 固件包与信任链（UPD→AES→ECDSA→program） | 01 |
| WF02 | 上电与启动（PMIC→BootROM→loader1→RTOS/U-Boot→kernel→init→UI） | 01 |
| WF03 | 内存与地址空间（PA/VA、carveout、IPC 共享内存） | 02 |
| WF04 | 时钟/复位/电源/中断/GPIO | 02 |
| WF05 | 传感器读出（IMX410/TG/SDM/I2C/曝光） | 03 |
| WF06 | ISP 与色彩管线（B2B→…→JPEGC） | 03 |
| WF07 | AF/AE/AWB 与镜头控制 | 04 |
| WF08 | 拍照（快门→RAW/JPEG/DNG→文件） | 05 |
| WF09 | 视频录制（模式→采集→编码→封装→写卡） | 05 |
| WF10 | 取景与显示（CE→MONI→DISP→LCD/HDMI/OSD） | 05 |
| WF11 | 音频（MIC→ADC→DSP→PCM/AAC→封装） | 05 |
| WF12 | 存储（NAND/DFS/SD/UHS-II/exFAT/USB SSD） | 06 |
| WF13 | USB/PTP 与网络（gadget/PTP/WiFi/RTSP/HTTP） | 06 |
| WF14 | RTOS 内核与服务（T-Kernel/任务/SVC/ICC/驱动） | 07 |
| WF15 | Linux 用户态（init/finit/守护进程/IPC/文件系统） | 07 |
| WF16 | 升级与恢复（updater/盲刷/可恢复边界） | 01 |
| WF17 | 调试与服务模式（service mode/EL3 桩/UART/日志） | 07 |

---

## 4. graph.json 规范

单对象或对象数组。每个对象：

```json
{
  "workflow": "WF02",
  "title": "上电与启动链",
  "summary": "一句话说明这条工作流的起点、终点和关键交汇点",
  "lanes": ["HW", "BOOTROM", "EL3", "RTOS", "LINUX", "USER"],
  "nodes": [
    {
      "id": "wf02-01",
      "lane": "HW",
      "seq": 1,
      "label": "PMIC 上电",
      "sub": "电轨稳定/复位释放",
      "addr": "PMIC I2C 0x??",
      "kind": "hw",
      "rows": ["BOOT-0001", "BOOT-0002"]
    }
  ],
  "edges": [
    {"from": "wf02-01", "to": "wf02-02", "label": "RESET"}
  ]
}
```

- `id` 在文件内唯一，建议 `wfXX-NN`。
- `lane` 必须在 `lanes` 数组里；`seq` 决定同 lane 内纵向顺序（1 在上）。
- `rows` 关联 rows.csv 的 rid，点击节点时展示这些行；可为空数组。
- `kind`：`hw`/`cpu`/`fw`/`data`/`proto`/`human`，用于配色。
- 节点 8–25 个/图；边只连存在的节点；不要画环（必要时用两条单向边）。
- 图是“工作流骨架”，细节放 rows.csv 与 section.md。

---

## 5. 地址口径（最容易出错，务必先读 CANON.md）

| 记号 | 含义 |
|---|---|
| `file` | 组件文件内偏移。**必须在该行 component 或 evidence 里说明是哪个文件的 file** |
| `VA` | 虚拟地址。RTOS/app 常见 `0x1_xxxxxxxx`；Linux 内核 `0xffffff8xxxxxxxxx` |
| `PA` | 物理地址。DRAM `0x4_xxxxxxxx`；MMIO 低 4 GiB 写作 `0x0xxxxxxx` |
| 规则 1 | app（compress_pr 解压后）：`VA = file + 0x1_1CA36000`，`PA = VA + 0x3_00000000` |
| 规则 2 | RTOS：`VA = file + 0x1_0F926000`，`PA = VA + 0x3_00000000` |
| 规则 3 | EL3/loader1：file `0x800` 载到 PA `0x08200000`；`VA = file + 0x081FF800` |
| 规则 4 | 未注明 file/VA 的 `0x0xxxxxxx` 一律视为 32 位 MMIO（VA=PA） |
| 规则 5 | 36 位地址必须写下划线，禁止截成 32 位；`0x1_...`≠`0x0_...` |

---

## 6. 证据等级与写法

- `◆`：本机二进制字节、反汇编指令、DTB 属性、rootfs 文件、模拟器/真机实测可直接复核。
- `◇`：多源自洽的强推断，缺一个直接实验；必须写“推断依据”。
- `○`：单源/待验证/黑箱；必须写“待验证点”。

`evidence` 推荐格式：
```
R236-a §3；work/unpacked/uboot/uboot_env.txt:12
R142 §2 表3；work/videopipe/01_SENSOR_SDM.md:880
本表实测；python work/upd_tools/upd_tool.py info fw/S5m2XV27.bin
```

---

## 7. 质量门槛（每个领域）

- 行数达到任务书下限；`◆` 占比 ≥ 50%。
- 至少覆盖该领域全部 workflow 的“输入→处理→输出→落盘/显示”闭环。
- `section.md` 必须有：一张端到端流程图（ASCII 可）、逐字节结构表、逐寄存器表、未决清单。
- 所有“表”都给：表地址（file/VA/PA）、条目大小、条目数、字段偏移、消费者函数地址。
- 不复制大段既有报告；用自己的话重组，并给报告号。

---

## 8. 合规红线

1. 不写 AES 密钥本体；只可写 `analysis/keys/KEY_*.txt` 路径或指纹。
2. 不写机身序列号、公网 IP、SSH 口令/账号。
3. 不复制固件本体、签名/公钥原始字节到报告；可写长度/指纹。
4. S9 相关内容不展开（只可引用报告号）。
5. 全部产物留在本地，不上传、不发布。
