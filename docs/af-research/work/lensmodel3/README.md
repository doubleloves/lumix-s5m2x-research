# lensmodel3 — AF 任务阻塞点与喂帧实验（报告 227 产物）

## 一句话

AF 没跑起来，但**"AF 任务没创建"这个前提被推翻**了：
`IAFPTSK` 在启动时就创建并阻塞在邮箱 `IAFMQMB`（ID `0x0100015D`）上，
没有任何代码往这个邮箱投消息；相机把假镜头判成 `Unknown Lens`
（`cam+0xBE1 = 0`），从不读镜头寄存器表，也不产生 AF 启动事件。

## 这里有什么

| 文件 | 内容 |
|---|---|
| `s5m2_lens3.c` | 机器模型：`S5M2_LENS_ID`/`_1886`/`_2A5`/`_DEFVAL`、`RESP=3`、`LENSREAD`/`LENSWRITE` trace、`S5M2_FOCUS_SW_PA`/`_SEQ` |
| `lm3_build.sh` | 编译脚本（换入 → ninja → 恢复默认），产出 `~/lensmodel3/qemu-lens3` |
| `lm3c_probe.sh` | 定时焦点序列探针（4 个时间点截图 + 断点计数） |
| `lenscmd.py` | `LENSTX` 字节流 → 命令直方图 |
| `cmdcalls.py` / `cmdcalls.txt` | 165 个读命令 API 调用点的 cmd 常量回溯 |
| `lensmaster.py` / `lensmaster.out` | `0x1_1E8BB808` 的 121 条镜头名表 |
| `tcbmulti.py` | 批量读 TCB（名字/入口/等待队列） |
| `qcont2.py` | QMP cont/stop/status（gdb 断点后恢复 VM） |
| `resume.py` / `gwrite.py` | gdbstub 恢复/写内存 |
| `bars.rgb` | 960×640 彩条裸 RGB24（喂帧实验） |
| `lm3a-now.png` 等 | 取景页截图（含 ADC 四档逐字节相同、彩条喂帧） |

## 核心证据（详见报告 227）

- IAFPTSK TCB `0x1_17DA62F0`：TID `0x10001F7`、入口 `0x11DA79620`、
  `next=prev=0x1_17DD5710`（邮箱对象），邮箱 `+0x40 = "IAFMQMB"`、`+0x10 = 0x0100015D`。
- 运行时只读 3 条镜头命令（`0x1886`/`0x02A5`/`0x02AB`，各 1785 次/约 2 min），
  130 条寄存器读表一条没用。
- `S5M2_PREVIEW_RGB` 只写 LCD 背景（`fb->preview`），不进 ISP/DFD；
  喂彩条前后 DFD 33±2/s、AF 三个断点仍然 0。
- ADC[1] 四档（0x800/0x2e2/0x96a/0x800）截图逐字节相同 ⇒ 不是焦点开关。

## 复现（服务器）

```bash
cd ~/lensmodel3 && ./lm3_build.sh
cd ~/lensmodel2
QEMU=/home/yp/lensmodel3/qemu-lens3 ./lm2_run.sh t1 120 \
  S5M2_LENS_GPIO=4 S5M2_LENS_RESP=2 S5M2_LENS_TRACE=1
python3 ~/emufirst/setup_ui.py /tmp/qmp-lm2-t1.sock --screen-dir ~/lensmodel2/shots
python3 bpcnt.py <gdbport> 6 0x11DA79620 0x11CDAA450 0x11CDC3EF0 0x11CD75920
```

喂帧：启动时加 `S5M2_PREVIEW_RGB=/home/yp/lensmodel3/bars.rgb`。

## 合规

只动模拟器，不碰真机；不含密钥/凭据/公网地址。
