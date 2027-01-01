# 07-linux-debug · WF15/WF17 深度补充（S5M2X V2.7）

> 30 秒入口：这是 443 全面深挖任务的 **Linux 用户态 + 调试/服务模式域**（WF15/WF17）。
> **纯离线**：未连相机、未起 QEMU、未联网、未写 NAND、未改交付包/443-data。
> 所有结论都能回到 `evidence/` 里的可复跑脚本与大工件（file/VA/PA/反汇编/字节）。

## 一屏结论

1. **rootfs0 是点火器**：3,497,984 B / 238 实体文件；`/usr/pvc/bin` 只有 `nwa`+`dfs` 实体，其余 38 项是 `/mnt/rfs2` 符号链接。
2. **启动链**：`sysvinit → inittab(fini::sysinit) → finit → rc.local → S02/S03/S10 → nwa`；原厂 S 脚本只有 3 个，其余 46 个由运行期进程按事件调用。
3. **nwa = 事件执行器**：ICC unit1 收 RTOS `0x5004` → `netstart→usbdevstart→usbhostinit` → 回包 `0x5010/status=2`；`nwa_execute_shell`/`nwa_execute_dev_stop` 逐指令解出。
4. **net 子进程表 11 项**（`picm,link,psm,lvdp,nws,bt,rtmp,rtp,rtsp,linuxutil,frameio`）——443 旧文写 10 项，缺 `bt`（勘误）。
5. **ICC 内核面**：`unlocked_ioctl=.text+0x1944`，只接 0x5C01/0x5C02/0xC0085C03/0x5C04/0x5C05 ⇒ **nwa 的 0x5C07 必 -ENOTTY**；ring 0x18 B @PA `0x4_00100018`。
6. **服务模式 04DA:2370 字段级**：bcdUSB 0x210、FF/A0/B0、EP 01/81/82；两级 0x40 prepare + EP1 OUT/EP81 IN；0x9B/0x9C/0x5C/0x48/0x4A 帧布局+校验+应答码全表。
7. **预算**：420 请求/会话（0x5C 1 请求/页 = 430,080 B）、0x48 cap 190 帧、0x9C 3 ms/半字、v4 桩 588 B≈18 s。
8. **UART**：DTB 8×USIO，仅 e700010/ttyUSI0=okay；原厂 `console=null loglevel=0` ⇒ 串口默认静默（不是 console）；ttyUSI1 是潜伏 root shell；major=246（运行时动态分配）。
9. **安全姿态**：SUID/SGID=0；root 空口令；39×0666 设备；证书运行期生成、不预置私钥。

## 产物

| 文件 | 说明 |
|---|---|
| [section.md](section.md) | 主报告（§0–§8：启动链/ICC 内核面/服务模式/UART/安全/勘误/未闭环/复跑） |
| [rows.csv](rows.csv) | 96 行 × 18 列（`LD-0001..0096`；◆89 / ◇7） |
| [relations.csv](relations.csv) | 26 条「谁写→谁读→何时」关系 |
| [graph.json](graph.json) | WF15/WF17 工作流图（31 节点，rows 引用全部有效） |
| [qa.py](qa.py) | 自检（行数/列/◆占比/引用/合规）——本轮已运行 PASS |
| `evidence/` | E1–E6 六个可复跑脚本 + 全部大工件（清单见 section §8.1） |

## 复跑

```bash
cd analysis/443-deep-data/07-linux-debug/evidence
P=<workspace>/.venv-mac/bin/python
$P e1_rootfs_inventory.py   # rootfs 清单/权限/设备/脚本
$P e2_bootchain.py          # 脚本命令解析 + net 子进程表 + exec 站点
$P e3_module_ioctls.py      # 模块 fops/ioctl
$P e4_uart_logs.py          # DTS/USIO/console/日志
$P e5_service_mode.py       # 服务模式历史工件归集
$P e6_version_diff.py       # V2.6→V2.7 差分
$P gen_rows.py              # rows.csv
cd .. && $P qa.py           # 自检
```

依赖：`unsquashfs`（squashfs inode 元数据）、`objdump`（elf64-littleaarch64）、Python 3.13。全部只读。

## 边界与合规

- 只写 `analysis/443-deep-data/07-linux-debug/`，未改主包/443-data/INDEX/TODO。
- **不含**密钥、序列号、口令哈希、私钥/证书本体；`/etc/shadow|passwd|group` 原文不落盘（仅字段摘要）。
- USB 枚举/PTP 数据面归 06/08d 域；EL3 写桩逐条语义归 09l；本域只写 usbd 的进程/服务/调试面 + 服务模式协议 + UART/日志 + 静态安全姿态。
- 服务模式 0x4A 为任意写通道，本文只做协议/字段分析，不提供可直接执行的写序列；EL3/loader1 写入红线见 AGENTS 与 09l。
- 与旧文冲突处一律「旧说/本轮/证据/等级」四列（section §6），不静默覆盖。

## 与既有域的关系

- 输入：`analysis/443-data/{07-sw,08d-usb,09b-linux,09l-sw}`、`analysis/500/511/512/521/177`、`work/unpacked/{dtb,kernel,rootfs trees}`、`work/{ctl,el3warm,dumpprep/tools}`、`analysis/443-S5M2X_V27_交付包/11_真机服务模式`。
- 输出（供后续域引用）：`rows.csv`/`relations.csv`/`graph.json` 的 `LD-xxxx` 可被 08d/09x/117 增补引用；`evidence/` 全部可复跑。
