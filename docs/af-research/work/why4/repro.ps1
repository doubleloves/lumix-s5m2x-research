# 003 四个为什么 —— 复现脚本（全部只读，不碰相机）
# 用法：pwsh -File repro.ps1
#
# 前置条件（不在本仓库内）：
#   - 本地已解包的 V2.7 compress_pr_app.bin 与 S1R2 V1.6 pr 镜像；
#   - 本地工作目录（local-work/af_re）里有 dd.py / blscan.py / s1r2_tools.py 等反汇编辅助脚本。
# 本脚本只把原始命令保留下来，便于核对地址与偏移；不会写任何固件或相机。

$ErrorActionPreference = 'Stop'
$PY = 'python'
$AF = 'local-work/af_re'
$OUT = $PSScriptRoot
Set-Location $AF

# ---- Q1: eSM42 的 SDM、24 模式结构、TG 时序 ----
& $PY -c "import struct;d=open(r'local-work/compress_pr_app.bin','rb').read();print('eSM42 SDM =',hex(struct.unpack_from('<I',d,0x209E8B8)[0]))"
& $PY -c "import struct;d=open(r'local-work/compress_pr_app.bin','rb').read();print('mode18 H,V,h,v =',[struct.unpack_from('<H',d,0x20C3960+o)[0] for o in (0x14,0x1a,0x24,0x26)]);print('mode23 H,V,h,v =',[struct.unpack_from('<H',d,0x20C3420+o)[0] for o in (0x14,0x1a,0x24,0x26)])"
& $PY dd.py 0x83CCF0 0x83CD10 | Out-File -Encoding utf8 "$OUT\repro_q1_lookup.txt"

# ---- Q2: 门控 ----
& $PY dd.py 0x374450 0x3746B0 | Out-File -Encoding utf8 "$OUT\dump_374450_dfd_avail.txt"
& $PY dd.py 0x388100 0x388310 | Out-File -Encoding utf8 "$OUT\dump_388100_pd_area.txt"
& $PY dd.py 0x38A020 0x38A0F0 | Out-File -Encoding utf8 "$OUT\dump_38a020_wrapper.txt"
& $PY dd.py 0x389C48 0x389C70 | Out-File -Encoding utf8 "$OUT\dump_status6_gate.txt"
& $PY dd.py 0x376B58 0x376BD0 | Out-File -Encoding utf8 "$OUT\dump_fps_gate.txt"
& $PY dd.py 0x326E44 0x3271D0 | Out-File -Encoding utf8 "$OUT\dump_afcont_speed.txt"
& $PY dd.py 0x346C40 0x346CB0 | Out-File -Encoding utf8 "$OUT\dump_center_crop.txt"

# ---- Q3: 建区 / 快照 / 调用点 ----
& $PY blscan.py 0x38A020
& $PY blscan.py 0x388100
& $PY blscan.py 0x389390
& $PY blscan.py 0x37D310
& $PY blscan.py 0x37DC50
& $PY dd.py 0x37D310 0x37D480 | Out-File -Encoding utf8 "$OUT\dump_37d310_pd_table_init.txt"
& $PY dd.py 0x37DC50 0x37DCB0 | Out-File -Encoding utf8 "$OUT\dump_37dc50_snapshot.txt"
& $PY -c "import struct;d=open(r'local-work/compress_pr_app.bin','rb').read();print('patch1 @0x38A078 =',hex(struct.unpack_from('<I',d,0x38A078)[0]));print('patch2 @0x38811C =',hex(struct.unpack_from('<I',d,0x38811C)[0]))"

# ---- Q4: 13x5 网格（S5M2X + S1R2）----
& $PY dd.py 0x3915B0 0x391650 | Out-File -Encoding utf8 "$OUT\dump_grid_3915b0_s5m2x.txt"
& $PY dd.py 0x3951C0 0x395360 | Out-File -Encoding utf8 "$OUT\dump_grid_callers_s5m2x.txt"
& $PY -c "import sys;sys.path.insert(0,r'local-work/afcompare');import s1r2_tools as t;t.dis(0x11D78ECF0,32)" | Out-File -Encoding utf8 "$OUT\dump_grid_s1r2.txt"
& $PY -c "import struct;d=open(r'local-work/afcompare/s1r2_pr_V16.bin','rb').read();i=d.find(struct.pack('<I',0x51001800));print('S1R2 sub w0,#6 at file',hex(i),'VA',hex(i+0x11D3D6000))"

Write-Host "done -> $OUT"
