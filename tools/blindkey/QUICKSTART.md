# QUICKSTART — 一页纸上机清单

> 打印这一页，照着做。目标机型：**DC-S5M2X V2.7**。
> 只读。不要把钥匙截图/上传。
> 详细说明见 `README.md`，原理见 `doc/01-原理.md`。

> **⚡ 最快路径（2026-12-03 真机实测）**：钥匙固定在 `window+0xB90`（2,960 B），
> 读 **4 KiB / 4 个会话 / 约 8 秒**就够；16 KiB 只在要看运行态差异时需要。
> 直接跳到[第 3 步](#第-3-步读-4-kib最快约-8-秒)。

---

## 上机前 3 件事

```bash
# 1) 装依赖（一次）
python -m pip install -r requirements.txt

# 2) 自检（不连相机）
python blindkey.py selftest
#    期望：全部 [OK]（当前 9 项），最后一行 [OK] full verification of the synthetic package

# 3) 准备好 UPD 包
#    S5M2X V2.7 = S5m2XV27.bin（179,207,168 B）
```

相机：电量 > 50%，一张卡，USB 线直连电脑（不要 hub）。

---

## 5 步上机

### 第 1 步：进服务模式

```
关机 → P 档 → 单拍 → 按住 PLAY + AF-ON → 拨电源
→ 亮屏 2–3 秒后松开 → 电脑出现 04DA:2370 / DC-S5M2X
```

期望：设备管理器里有 `04DA:2370`，product string 是 `DC-S5M2X`。

### 第 2 步：探针

```bash
python blindkey.py probe
```

期望（关键是最后一行）：

```
[probe] anchor: 9B=0x03E0 48=e0031faa
[image-table] RTOS base = 0x40f926000, first word = a00038d5
```

- 首字不是 `a00038d5` ⇒ **停**，不要往下跑；先用 `--rtos-base` 修正。
- `0x9B` 都不回 ⇒ 没进模式/线/口，重来。

### 第 3 步：读 4 KiB（最快，约 8 秒）

```bash
python blindkey.py fetch --window window.bin --window-len 4096
```

> `window.bin` 含明文钥匙。放独立目录，不要提交到 git、不要发群。

期望（4 个会话）：

```
[fetch] COMPLETE 4096/4096 B, sha256=cf36f4ab...
```

**要看运行态 vs 静态差异时**，才读完整 16 KiB：

```bash
python blindkey.py fetch --window window.bin        # 默认 0x4000 = 16 KiB
# 或（更稳，推荐）：
python d48dump.py --out window.bin --length 0x4000
```

期望：`COMPLETE 16384/16384 B, sha256=b8242e38...`（19 个会话 ≈26 秒）。

> 会话默认配方：`--cap 260` 字（1,040 B）、`--pace 0.002`（每帧 2 ms，
> **0 会挂**）、`--session-seconds 1.9`、不设会话总数上限。不要改 pace=0。

- 中途提示“需要重进服务模式”：按提示重新按键，按 Enter 继续。
- 中途断/关机：直接重跑同一条命令，会从断点继续。
- 已经重进过：加 `--reentered`。

### 第 4 步：离线扫描

```bash
python blindkey.py scan --window window.bin --pkg S5m2XV27.bin
```

期望（S5M2X V2.7）：

```
[anchor] FAST PATH: all 58 components verified; full scan skipped
FOUND KEY  <KEY>
fingerprint SHA-256(key)[:16] = 1948cf9f9517602f
window offset = +0xB90  (PA = RTOS + 0xC0B90)
all 58 components verified
```

想强制纯盲扫（4093 个候选）：

```bash
python blindkey.py scan --window window.bin --pkg S5m2XV27.bin --no-anchor
```

### 第 5 步：留证

```bash
# 不含钥匙的 JSON（可以给别人看）
python blindkey.py scan --window window.bin --pkg S5m2XV27.bin --report scan.json
```

保存：

- `window.bin` + `window.bin.json`（**含钥匙，不上传**）
- `scan.json`（不含钥匙，只有指纹/偏移）
- 控制台截图**只截指纹行**，不要截 `FOUND KEY` 那一行

---

## 每步失败怎么办

| 卡在哪 | 先做什么 |
|---|---|
| 设备管理器没有 `04DA:2370` | 重进服务模式；换线/换口；确认不是 `2382` |
| `0x9B anchor failed` | 点触屏/半按快门；重跑；不行重进 |
| `0x48 anchor` 不对 | 等 2 秒重跑；工具会自动 close/reopen（不 reset）；不行重进 |
| 镜像表首字不是 `a00038d5` | `probe --rtos-base 0x4_0F926000`；还不对就停 |
| `fetch` 读完但 manifest 不是 complete | 重跑同一条命令续跑；不要删 `window.bin` |
| `ANCHOR DEAD` | 重进服务模式，按 Enter；进度保留 |
| `NO KEY FOUND` | 先确认窗口 ≥2,960 B；再查包/机型/`--window-off`/`--step 4`；见 README §8.2 |
| `NO KEY FOUND` 但窗口确定对 | 先试 `--window-len 4096`；还不行加 `--window-len 0x8000` 重读再扫 |

---

## 绝对不要做

- ❌ 不要用 `0x9C`/`0x4A` 或任何写命令。
- ❌ 不要把 `0x48` 的高位（`[12:14]`）改成非零。
- ❌ 不要在已经失步的链路上反复重试。
- ❌ 不要把 `window.bin`、`key.txt`、`FOUND KEY` 行上传/发群。
- ❌ 不要在服务模式里刷固件——它不是恢复通道。

---

## 预期时间

| 阶段 | 分钟 |
|---|---|
| 进服务模式 | 1–2 |
| probe | 0.2 |
| fetch 4 KiB（只找钥匙） | **≈0.15（4 会话 / 8 秒）** |
| fetch 16 KiB（完整窗口） | ≈0.5（19 会话 / 26 秒） |
| scan | < 0.1 |
| 合计（4 KiB 路径） | **2–3，预留 5** |

## 关键数字（S5M2X V2.7）

```
RTOS 基址        0x4_0F926000
窗口             RTOS + 0xC0000 起；4 KiB（快）/ 16 KiB（完整）
钥匙槽           RTOS + 0xC0B90（窗口 +0xB90，第 2,960 字节）
候选             4,093（step 4）/ 1,024（step 16）
组件复核         58/58（43 加密 + 11 明文 + 4 空）
真机窗口 SHA    4 KiB cf36f4ab…；16 KiB b8242e38…（本次快照）
静态重建窗口     9d7163cb…（与真机差 414 B，正常）
密钥指纹         1948cf9f9517602f
会话配方         cap=260 / pace=0.002 / session-seconds=1.9
```
