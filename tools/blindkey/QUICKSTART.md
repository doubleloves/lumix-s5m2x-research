# QUICKSTART — 一页纸上机清单

> 打印这一页，照着做。目标机型：**DC-S5M2X V2.7**。
> 只读。不要把钥匙截图/上传。
> 详细说明见 `README.md`，原理见 `doc/01-原理.md`。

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

### 第 3 步：读 16 KiB

```bash
python blindkey.py fetch --window window.bin
```

> `window.bin` 含明文钥匙。放独立目录，不要提交到 git、不要发群。

期望：

```
[fetch] COMPLETE 16384/16384 B, sha256=9d7163...
```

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
| `0x48 anchor` 不对 | 等 2 秒重跑；工具会自动 reset/reopen；不行重进 |
| 镜像表首字不是 `a00038d5` | `probe --rtos-base 0x4_0F926000`；还不对就停 |
| `fetch` 读完但 manifest 不是 complete | 重跑同一条命令续跑；不要删 `window.bin` |
| `ANCHOR DEAD` | 重进服务模式，按 Enter；进度保留 |
| `NO KEY FOUND` | 检查包/机型/`--window-off`/`--step 4`；见 README §8.2 |
| `NO KEY FOUND` 但窗口确定对 | 加 `--window-len 0x8000` 重读再扫 |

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
| fetch | 5–8（含 1 次重进） |
| scan | < 0.1 |
| 合计 | 10–15，预留 20 |

## 关键数字（S5M2X V2.7）

```
RTOS 基址        0x4_0F926000
窗口             RTOS + 0xC0000 .. +0xC4000（16 KiB）
钥匙槽           RTOS + 0xC0B90（窗口 +0xB90）
候选             4,093（step 4）/ 1,024（step 16）
组件复核         58/58（43 加密 + 11 明文 + 4 空）
窗口 SHA-256     9d7163cb87aad59d18ab8eb10b0645ee97086c388a6c4811bc9c909256c7f52e
密钥指纹         1948cf9f9517602f
```
