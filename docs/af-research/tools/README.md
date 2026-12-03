# tools/ —— 只读分析脚本

> 这些脚本只读固件/内存，不写相机。它们来自 af-research 项目，路径按作者的本地布局写死，
> 发布时只把盘符与用户名替换成占位符；使用前请按自己的解包目录改路径。

## 静态分析（离线）

| 脚本 | 作用 |
|---|---|
| `disasm_crop.py` | 反汇编中心裁剪消费者 `0x1_1CD7CC64`（含 `ldrh +0x16A0`、钳位、/200） |
| `roi_math.py` | 复算 r=80 vs 65 的 margin/保留面积；输出 `evidence/roi-calc.txt` |
| `eep_probe.py` | 对比 15/16/17/18_eep 各组件字段，定位 NAND 里的 eep 候选块 |
| `eep_locate.py` / `eep_component_check.py` / `eep_window_cmp.py` | eep 候选块/偏移/窗口的逐步排查（保留失败路径） |
| `check_lz4.py` | 用 `lz4.block` 试解（宿主没装时保留） |
| `try_lz4_offsets.py` | 逐偏移试 LZ4，确认 V2.7 块在 `+0x800` |
| `unpack_v27.py` | 用 liblz4 解 V2.7 块到 36,160,000 B，核对 SHA-256 |

## 运行时探针（QEMU / gdbstub，只读）

| 脚本 | 状态 | 作用 |
|---|---|---|
| `gdbtest.py` / `gdbmode.py` / `gdbmode2.py` | ✅ | 验证 RSP 握手；确认 set 包必须是 `Qqemu.PhyMemMode:1` |
| `af_probe3.py` | ✅ 工具链 | 定点读物理内存；descriptor 读写验证 |
| `af_probe4.py` | ⚠️ 未定位 | S5M2X + 扫 2×16 MiB 找 eep 签名 |
| `af_probe5.py` | ⚠️ 未定位 | `-S` 启动、把 RTOS descriptor 改成 V2.7 尺寸，再扫 |
| `af_probe_v37.py` | ⚠️ 未定位 | V3.7 兄弟固件 + QMP 按键到取景页，再扫 |
| `af_probe_runtime.py` / `af_probe_runtime2.py` | 归档 | 早期 QMP/gdb 版本，保留失败路径 |

## 关键结论（脚本层面）

- QEMU gdbstub 的物理内存模式：`Qqemu.PhyMemMode:1`（不是 `qemu.PhyMemMode:1`）。
- V2.7 容器：头 8 字节 `0x227C200 / 0xE1942B`，LZ4 块在 `+0x800`。
- 当前 QEMU 构建把 V3.7 的 payload 常量写死，这是 S5M2X 模型起不来 UI 的直接原因之一；
  改 descriptor 仍不够，说明还有别的兼容问题（见 `../evidence/eep-runtime-probe.txt`）。

> 未发布的脚本：项目初始化 / 收编 / 复制类脚本（含本地路径与排除规则），不属于只读分析，
> 不在公开树内。`work/why4/repro.ps1` 需要本地 `dd.py` / `blscan.py` 等解包辅助脚本，也未随仓库发布。
