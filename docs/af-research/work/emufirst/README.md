# emufirst — 让 S5M2X 模拟器过首屏的最小可复现材料

> 2026-12-02 / 报告 221
> 结论：QMP 按键（6×`ret` + 1×`wheel-up`）可 3/3 通过「Please set the time zone」；
> 过首屏后帧循环/DFD 每帧服务从 0 变 ~5 次/s；AF 执行器仍 0（无镜头模型，相机停在 MF）。

## 一键流程（在模拟器主机上）

```bash
# 1) 冷启动（每次用新的 NAND 拷贝；必须 GPU）
cp ~/emus5m2x/nand/s5m2x-pristine.raw ~/emufirst/runX.raw
S5M2_RTOS_ANY=1 S5M2_TIMEOUT=0 S5M2_GPU_VG=gc355 \
S5M2_LOG=$HOME/emufirst/runX-uart.log \
GDB_PORT=12404 python3 ~/emufirst/boot_ui.py runX $HOME/emufirst/runX.raw

# 2) 过首屏（等 booted in ~40s 之后）
python3 ~/emufirst/setup_ui.py /tmp/qmp-runX.sock --screen-dir $HOME/emufirst/shotsX
# 期望最后一行 VIEWFINDER OK

# 3) 断点（可选）
bash ~/emufirst/bp_all.sh 12404 2
```

## 文件

| 文件 | 作用 |
|---|---|
| `boot_ui.py` | 冷启动 + 等 `bootup done`，保留 QMP/gdb |
| `setup_ui.py` | 自动过首屏（OSD 校验 + 按键 + 截图） |
| `qmp_tool.py` | QMP：shot/key/btn/hmp/read |
| `rtos_tasks.py` | 读当前任务表 |
| `bp_all.sh` | 批量步进断点（需 `~/emuirq/bpstep.py`） |
| `shots3/` | 首屏→时区→时钟→镜头信息→取景（PNG/PPM） |
| `run3-uart.log` | 启动日志，含 `SET_CONFIG … ClockSetting: 0` |

## 关键点（坑）

- **不要** `S5M2_SPI_QUIET_MS`：会摘掉 Micon 的 UART5 中断，按键失效（报告 215 的假象）。
- `screendump` 用**绝对路径**（相对路径是 QEMU 进程 cwd）。
- gdb 客户端断开后 QEMU 停在 paused：QMP `cont` 恢复。
- 断点必须 `z0→s→Z0`；裸 RSP 会得到 ~786/s 假频率。
- 首设不写 NAND（md5 不变），每次冷启动都回到首屏。

## 实测数（run3 全新启动，2 s/地址）

```
0x11CD75920  DFD 每帧服务   11  (5.2/s)
0x11D36FF40  帧循环         10  (4.7/s)
0x11CDAA450  DFD 可用性      0
0x11CDC3EF0  AF 执行器       0
0x11DA79620  IAFPTSK         0
0x11D5E659C  idle（对照）    89 (43.9/s)
```

下一道门：镜头模型（`s5m2_lens_gpio_read()` 恒返回"镜头未装" → MF → AF 链不调用）。
