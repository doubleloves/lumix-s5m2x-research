# 259 — `blindkey.py fetch` 真机首跑


> **2026-12-03 晚补记**：4 KiB / 4 个会话 / 约 8 秒的真机配方已经跑通
> （58/58，见 261 与 `tools/blindkey/README.md`）；本报告只保留第一次失败的记录。

> **⚠ 2026-12-03 14:32 追加（报告 261，重要）**：本报告“真机 `fetch` 未做”的结论已作废。相机重新进服务模式后，旧参数的真实 `fetch` 读到 **1,584 B（4 个会话）** 后 wedge；随后 `d48dump.py` / `smu_dump.py` 用 **190 字 / 1.9 s**（35–36 会话读满 16 KiB）和 **260 字**（12 会话扫完 1000 槽）证明“每会话新进程 + 短会话”可行。`blindkey.py` 的 114 字、36 会话上限、in-process close/reopen 已按 261 修正为 190 字、无 entry 上限、一进程一会话、无 USB reset。本报告下面的“真机现场”保留为第一次失败的记录。

> 日期：2026-12-03
> 对象：S5M2X 服务模式（`04DA:2370`，product string `DC-S5M2X`），工具 `work/blindkey/`
> 结论：**真机首跑没有完成。** 相机在 13:56 曾以服务模式枚举，但 `probe` 的 0x9B 锚点超时；
> 一次 USB reset 后设备从总线消失，之后无法再打开。离线部分（`scan` / `fetch --simulate` /
> 重进提示）已全部跑通。

---

## ① 一句话结论

**`blindkey.py fetch` 的真机链路没有验证；但离线链路已经逐字节验证：**

- `scan` 在保存的 16 KiB 窗口上唯一命中 `+0xB90`，58/58 组件复核通过；
- `fetch --simulate` 走满 36 个会话（旧版参数），读回 16,384 B，与原窗口**逐字节相同**；
- 重进预算逻辑正确：10 会话后以 exit 5 退出并打印重进步骤，`--reentered` 续跑完成。

真机卡在第一步：相机虽在 `04DA:2370`，但 0x9B 锚点无应答（`Errno 10060` 超时），
随后 USB reset 使设备 de-enumerate。

---

## ② 真机现场记录

### 2.1 设备状态

| 时间 | 观察 |
|---|---|
| 13:56 | `Get-PnpDevice` 出现 `USB\VID_04DA&PID_2370`，FriendlyName `DC-S5M2X`，Status OK |
| 13:56 | `blindkey.py probe --timeout 3000` → `[probe] anchor: 0x9B anchor failed: [Errno 10060] Operation timed out`，exit 4 |
| 13:57 | libusb `dev.reset()` 成功；设备重新枚举为 `04DA:2370` |
| 13:58 | 再次 `probe` → 仍然 0x9B 超时；直接控制传输返回 `Pipe error` |
| 13:59 | `blindkey.py fetch --restart` → `04DA:2370 not found`；之后 PnP 不再出现该设备 |

### 2.2 结论

- 不是“相机不在服务模式”：PID 2370、product string 都对；
- 不是“工具找不到设备”：`Link` 能打开、能读描述符；
- 是服务模式固件/USB 端点没有响应 0x9B 读，属于**相机侧状态问题**（可能上次会话 wedge，
  或需要重新进服务模式）。
- 本次没有做任何写操作；reset 是标准 USB 复位，不写 flash。

### 2.3 给 lead 的恢复步骤

1. 相机断电（取电池或关机）；
2. 按住 **PLAY + AF-ON** 再上电，保持 2–3 秒后松开；
3. 确认 Windows 出现 `04DA:2370` 且 product string = `DC-S5M2X`；
4. 先跑最便宜的 `probe`，**不要**直接 `fetch`：

```powershell
cd work/blindkey
python blindkey.py probe
```

期望：

```
[probe] target 04DA:2370 product='DC-S5M2X' ep_out=0x01 ep_in=0x81
[probe] anchor: 9B=0x03E0 48=e0031faa
[probe] ... 首字 a00038d5
```

如果 `probe` 仍然 0x9B 超时：不要再连续重试；重新断电进服务模式，或换 USB 口/线。

---

## ③ 离线验证（已跑通）

### 3.1 `scan`：16 KiB 窗口 → 唯一 `+0xB90`，58/58

输入：`work/blindkey_local/window_s5m2x.bin`（16,384 B，之前 d48dump 保存的窗口）

```
[pkg] S5m2XV27.bin: model=MC8223X version=2.7.4 enc_mode=3 records=58 encrypted=43
[anchor] 1 descriptor(s) at window+0x0BA0; testing 2 candidate(s)
[anchor] descriptor window+0x0BA0 -> candidate window+0x0B90 (before)
[anchor]   candidate passes quick test; full verify 58/58 components
[anchor] FAST PATH: all 58 components verified; full scan skipped
[verify] window+0x0B90 ... fingerprint=1948cf9f9517602f  58/58 components
```

- 命中偏移：**+0xB90**（PA = RTOS + 0xC0B90）
- 指纹：`1948cf9f9517602f`（**不写钥匙本体**）
- 58/58 组件全过，走的是锚点 fast path，没有退回全扫
- 报告：`work/blindkey_local/scan_report_batch6.json`

> 注意：`scan` 默认会把钥匙写到 stdout/可选 `--key-out`；本轮只写 JSON 报告，没有把
> 钥匙写进任何会发布的位置。

### 3.2 `fetch --simulate`：36 会话，16,384 B，逐字节相同（**旧版参数，历史输出**）

> 下面是 1.0.0 的 114 字 / 36 会话模拟；现行 1.1.0 用 190 字 / 无 entry 上限，22 个会话同样逐字节一致（261 §3.5）。

构造一个 `0xC0000` 零 + 16 KiB 窗口 + `0x1000` 尾巴的合成镜像，作为 `--simulate` 的本地图像：

```
[fetch] base=0x0 window=+0xc0000..+0xc4000 (16384 B)
[session] 114 words (456 B) ... entry session 1/36
...
[session] 106 words (424 B) ... entry session 36/36
[fetch] COMPLETE 16384/16384 B, sha256=9d7163cb87aad59d18ab8eb10b0645ee97086c388a6c4811bc9c909256c7f52e
```

与原始窗口比较：

```
orig     16384 B  sha256=9d7163cb87aad59d...
fetched  16384 B  sha256=9d7163cb87aad59d...
identical True
```

这验证了：

- 会话循环、每会话 114 words、36 会话预算；
- 窗口文件按偏移续写/拼接；
- 完成后的 SHA-256 自检。

### 3.3 重进提示：exit 5 + `--reentered` 续跑

第一次：

```
python blindkey.py fetch --simulate sim_image.bin --window part.bin \
  --max-sessions-entry 10 --non-interactive
...
[reentry] non-interactive: exiting (exit 5); rerun with --reentered
exit=5
```

第二次：

```
python blindkey.py fetch --simulate sim_image.bin --window part.bin \
  --max-sessions-entry 10 --non-interactive --reentered
...
[fetch] COMPLETE 16384/16384 B, sha256=9d7163...
exit=0
```

最终文件与原始窗口逐字节相同。这验证了“预算用尽 → 提示重进 → 续跑不丢进度”的封装逻辑。

---

## ④ 真机命令（相机恢复后照这个跑）

```powershell
cd work/blindkey

# 0) 最便宜：锚点 + 首字
python blindkey.py probe

# 1) 读 16 KiB 窗口（190 字/会话，无 36 会话上限；约 2–3 分钟）
python blindkey.py fetch --window window.bin

# 2) 离线扫（唯一命中 +0xB90，58/58）
python blindkey.py scan --window window.bin --pkg S5m2XV27.bin

# 可选：一步完成
python blindkey.py run --window window.bin --pkg S5m2XV27.bin
```

期望：

| 步骤 | 期望 |
|---|---|
| `probe` | `9B=0x03E0`、`48=e0031faa`、首字 `a00038d5` |
| `fetch` | `16384/16384 B`，`[fetch] COMPLETE` |
| `scan` | 唯一 `+0xB90`，指纹 `1948cf9f9517602f`，`58/58` |

如果 `fetch` 中途出现 exit 5：

```
1. 关机，按住 PLAY + AF-ON 上电
2. 确认 04DA:2370 / DC-S5M2X
3. 同一条命令加 --reentered 续跑
```

---

## ⑤ 未做 / 限制（必须写清）

| 项 | 状态 |
|---|---|
| 真机 `probe` | **未完成**（0x9B 超时，设备随后消失） |
| 真机 `fetch` | **已做但未完成**（2026-12-03 14:32：4 个会话 / 1,584 B 后 wedge；旧参数）。修正后的 190 字/一进程一会话版本待相机重进后复跑 |
| 真机 `scan` | **未做**（离线用保存窗口做了） |
| 真实 close/reopen + `dev.reset()` | **未验证**；`--simulate` 用的是 `FakeLink`，只验证会话/续写/预算，不验证 USB 复位后的重新枚举 |
| 真机 timing / wedge | **未验证**；模拟器里 26–45 KB/s，实际 USB 可能不同 |
| 相机序列号 | 已从所有报告/输出中排除，不写 |

---

## ⑥ 一句话

**离线链路全通（+0xB90、58/58、16 KiB 逐字节、exit 5 续跑），真机卡在 0x9B 锚点无响应；
相机重新进服务模式后，先 `probe`，再 `fetch`，最后 `scan`。**
