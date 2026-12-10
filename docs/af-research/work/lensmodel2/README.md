# lensmodel2 — 镜头应答引擎与"镜头已装"（报告 226 产物）

## 这里有什么

```
s5m2_lens2.c        QEMU 机器模型（CSIO8 应答引擎 + MICON 三档开关覆盖）
lm2_build.sh        把 s5m2_lens2.c 换进源码树编译，产出 qemu-lens2，再恢复默认二进制
lm2_run.sh          启动（默认 NAND），等 bootup done
lm3_run.sh          启动（可用 NAND=... 覆盖 NAND 镜像）
launch3.sh          QEMU 命令行（NAND/QEMU 可覆盖）
cap.py              Z1 断点抓 0x11D229D50 / 0x11D4F0190 描述符与帧
capcheck.py         断在 0x11D17F230 内部，看 0x1886/0x02A5/0x2AB 的局部变量
capvals.py          断在 0x2A5/0x2AB 取值点，直接读 w0
capapi.py           断在命令 API 组装点，读 rx buffer 与组装值
bpcnt.py            Z1 多点计数（AF 观测）
clearbp.py          清 Z1 断点并 detach
afseq.sh            清断点 → 恢复 VM → 可选半按 → AF 计数
qstate.py           QMP 读 guest 物理内存（状态结构 / OSD）
qkey.py / qhold.py  QMP 按键 / 长按
qcont.py            恢复 VM
cap1.log            一组完整抓取（0x1886/0x02A5/0x2A3/0x2AB）
resp6.err           应答引擎 trace（4554 次 LENSREPLY）
resp8.err/.log      全状态那次运行的日志
shots/ + *.png      对话框、镜头信息页、取景页、P 档截图
```

## 核心结论（详见 `analysis\226-镜头协议逆向与AF跑通.md`）

- 镜头 = **CSIO8**，逻辑通道 12 → port 8（表 `0x11EC7ECE0[12]=8`）。
- 线上帧：**8 字节命令 + 2 字节 `00 00` 尾**；读 `80 00 CMD16 00 00 00 00`，
  应答数据在 `[6:8]`（大端 16 位）。
- **最小应答：`0x2AB → 0x002A`** 就能让 `0x116D02AD0+0 = 1`（attached）。
- 对话框的真凶是 `0x0DFFB000 bit2` 的镜头释放开关极性：
  `S5M2_LENS_GPIO=4`（bit2=1，未按）就消失。
- 验证：`setup_ui.py` 走到 `VIEWFINDER OK`；DFD 每帧服务 `0x11CD75920`
  从 0 变 30–36/s。AF 执行器/IAFPTSK 仍是 0。

## 复现（服务器）

```bash
cd ~/lensmodel2
./lm2_build.sh                                  # 产出 ~/lensmodel2/qemu-lens2
QEMU=/home/yp/lensmodel2/qemu-lens2 ./lm2_run.sh t1 50 \
  S5M2_LENS_GPIO=4 S5M2_LENS_RESP=1 S5M2_LENS_TRACE=1
python3 ~/emufirst/setup_ui.py /tmp/qmp-lm2-t1.sock --screen-dir ~/lensmodel2/shots
python3 qstate.py /tmp/qmp-lm2-t1.sock 0x116D02AD0 8
```

启动时不要用 `S5M2_SPI_QUIET_MS` / `S5M2_SPI_KEEP`；`S5M2_GPU_VG=gc355`
由 `run.sh` 自动设置。

## 合规

只动模拟器，不碰真机；不含密钥/凭据。
