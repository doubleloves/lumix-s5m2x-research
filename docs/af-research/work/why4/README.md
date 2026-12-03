# why4 · 「四个为什么」产物说明

对应报告：`../../003-四个为什么.md`

| 文件 | 内容 |
|---|---|
| `evidence.csv` | 29 条结论 → 地址 → 证据等级（可直接做核对表） |
| `repro.ps1` | 全部复现命令（只读）；执行策略受限时用 `powershell -ExecutionPolicy Bypass -File repro.ps1` |
| `dump_388100_pd_area.txt` | `0x388100` PD 区资格检查 + 建区（含 41/19 中心格计算、779 覆盖图命中、码 3/4） |
| `dump_38a020_wrapper.txt` | `0x38A020` 双重门 + `eor #1` |
| `dump_374450_dfd_avail.txt` | `0x374450` DFD 可用性判定（0/1/2） |
| `dump_379430_pd_precheck.txt` | `0x379430` PD 区前置门 |
| `dump_status6_gate.txt` | `0x389C58` status 6 写入门（`status+0x6D`） |
| `dump_fps_gate.txt` | `0x376B6C` / `0x376BBC` fps>30/>120 |
| `dump_afcont_speed_full.txt` | `0x326E44–0x3271CC` af_cont 预测段（eep+0x5DB2/5DB0/5DAE 读点） |
| `dump_center_crop.txt` | `0x346C64` 中心保留 eep+0x56A0（clamp 10–100） |
| `dump_37d310_pd_table_init.txt` | PD 结果表初始化：2 面 × 779 格 × 16 B，跨面 0x30B0 |
| `dump_37dc50_snapshot.txt` | 每帧快照 0x30D8 + 779 B 覆盖图 |
| `dump_pdaf_callers.txt` | `0x3797A8` 调用点与 `0x389390` 直调路径 |
| `dump_grid_3915b0_s5m2x.txt` | S5M2X 13×5 几何映射函数（0x3915B0） |
| `dump_grid_callers_s5m2x.txt` | 13×5 调用者（0x3921E8 / 0x39521C / 0x395248 / 0x39532C） |
| `dump_grid_s1r2.txt` | **S1R2 同函数（0x11D78ECF0）—— 逐指令相同** |

## 三条最关键的复现

```powershell
# 1) eSM42 的 SDM = 18（0x12）；mode18 = 3042x1718 h=2 v=2；mode23 = 6084x1352 h=1 v=3
python -c "import struct;d=open(r'local-work/compress_pr_app.bin','rb').read();print(hex(struct.unpack_from('<I',d,0x209E8B8)[0]));print([struct.unpack_from('<H',d,0x20C3960+o)[0] for o in (0x14,0x1a,0x24,0x26)]);print([struct.unpack_from('<H',d,0x20C3420+o)[0] for o in (0x14,0x1a,0x24,0x26)])"

# 2) 两处补丁字节
python -c "import struct;d=open(r'local-work/compress_pr_app.bin','rb').read();print(hex(struct.unpack_from('<I',d,0x38A078)[0]),hex(struct.unpack_from('<I',d,0x38811C)[0]))"

# 3) S1R2 也有 13×5（找到 sub w0,w0,#6 的位置）
python -c "import struct;d=open(r'local-work/afcompare\s1r2_pr_V16.bin','rb').read();i=d.find(struct.pack('<I',0x51001800));print(hex(i),hex(i+0x11D3D6000))"
```
