# blindkey — LUMIX 服务模式盲扫 AES 密钥

> 一个**只读**工具：在 LUMIX 服务模式里读出一段 DRAM，离线用官方 UPD 包当
> “试金石”，把 16 字节 AES 密钥从几万个候选中筛出来。
>
> 默认目标：**DC-S5M2X（MC8223X）V2.7**。方法本身是通用的，换机型只需要改
> “怎么读”和“读哪里”；判据部分对任意 5 轮 AES-128-CBC 的 UPD 包都成立。
>
> **脚本里没有任何硬编码密钥**，也不需要你事先知道密钥。
>
> ### ⚡ 最快路径：4 KiB / 4 个会话 / 约 8 秒（2026-12-03 真机实测）
>
> 钥匙固定落在 **`window + 0xB90`**（= `RTOS + 0xC0B90`，第 **2,960** 字节），
> 所以**不需要读 16 KiB**——只读 4 KiB 就够：
>
> ```bash
> python blindkey.py fetch --window window.bin --window-len 4096
> python blindkey.py scan  --window window.bin --pkg S5m2XV27.bin
> ```
>
> 4 个会话、约 8 秒、58/58。16 KiB 是“完整窗口”，只在你要看**运行态 vs 静态**
> 差异（414 B / 115 段）时才需要。三种配方对比见 [§3.1](#31-三种配方读多少才够)，
> 实测数字见 [§9](#9-预期时间)。

---

## 目录

1. [这是什么 / 能做什么、不能做什么](#1-这是什么--能做什么不能做什么)
2. [支持哪些机型](#2-支持哪些机型)
3. [30 秒决策表](#3-30-秒决策表)
4. [安装](#4-安装)
5. [进服务模式](#5-进服务模式)
6. [分阶段跑：probe → fetch → scan → verify](#6-分阶段跑probe--fetch--scan--verify)
7. [每一步会看到什么](#7-每一步会看到什么)
8. [出错了怎么办](#8-出错了怎么办)
9. [预期时间](#9-预期时间)
10. [参数与环境变量](#10-参数与环境变量)
11. [文件清单](#11-文件清单)
12. [风险提示与合规](#12-风险提示与合规)

---

## 1. 这是什么 / 能做什么、不能做什么

### 能做什么

- 在**服务模式**下只读访问相机：`0x9B`（读半字）、`0x5C`（读 1 KiB）、
  `0x48`（读 4 B，64 位物理地址）。
- 自动解析 loader 的镜像表，找到 RTOS 的物理基址。
- 把 `RTOS+0xC0000` 起的窗口读出来：默认 **16 KiB（完整窗口）**；
  `--window-len 4096` 时只读 **4 KiB（找钥匙够用，约 8 秒）**。都支持断点、
  重进服务模式后续跑。
- 离线用 UPD 包的“同明文、不同 IV”记录做 CBC 判据，4093 个候选通常 1–2 秒扫完。
- 命中后用**全部组件**的 SHA-256 复核（S5M2X V2.7 是 58/58），只输出指纹。
- 支持 v3 布局的 UPD 包（`UPD\0` @0，记录表 @0x2EC）、任意窗口范围、
  任意（可配置的）VID/PID/端点；更老的 v2 包不在本工具范围内。

### 不能做什么

- **不能写**相机：没有 `0x9C`、没有 `0x4A`，不改 flash、不改 EEPROM、不注入代码。
- **不能保证**每个机型都能用：G97/GX9 是旧平台，入口/端点/地址空间不同，
  本脚本的 `fetch` 不适用（离线 `scan` 仍可用）。
- **不能恢复砖机**：服务模式不是恢复通道；本工具也不提供刷机功能。
- **不能绕过签名/加密**：它只是把相机运行态里本来就存在的明文密钥读出来。
- **不能凭锚点直接下结论**：锚点只是提示，必须过 CBC 判据 + 全组件复核。
- **不能保证长时间读取稳定**：S5M2X 的 4 KiB `fetch`（4 会话）已在真机跑通；
  但同一封装读到 7,004 B（7 会话）后仍会 wedge。**完整 16 KiB 建议用
  `d48dump.py` 读、`blindkey.py scan` 扫**——两者共用同一套窗口/manifest 格式。

### 一句话原理

```
UPD 目录里，两个组件的明文 SHA-256 相同、IV 不同
        ⇒ 对正确的 K：D_K(C0a) XOR IVa == D_K(C0b) XOR IVb
        ⇒ 每个候选只要解 2 个 AES 块就能判掉
        ⇒ 4093 个候选里只有真钥匙能让两边相等
```

---

## 2. 支持哪些机型

| 机型 | 平台 / 证据 | `probe`/`fetch` | 离线 `scan`/`verify` | 状态 |
|---|---|---|---|---|
| **DC-S5M2X**（MC8223X）V2.7 | Socionext SC2006B / M-Blaze，Cortex-A53 + T-Kernel/Linux | ✅ 目标机型 | ✅ | `0x48` 地址/窗口/CBC 判据/58/58 已验证；2026-12-03 旧参数真机读到 1,584 B 后 wedge，1.1.0 待相机重进后复跑 |
| DC-S5M2（MC8223）V3.7 | 与 S5M2X 同平台、同 RTOS 基址、同钥匙槽 `+0xC0B90` | ◇ 同协议，可试 | ✅ | 离线确认钥匙槽/指纹；`fetch` 未单机验证 |
| DC-S1R2 | 仅平台对照（**S1R2 数据，未在本工具验证**） | 同 SC2006B 平台，钥匙槽 `+0xC1F18`；`+0xC0000` 窗口仍覆盖 | ◇ 未验证 | 仅作参考 |
| **DC-GH7**（MC5231）V1.8 | 极可能同平台：`program`/`compress_pr`/`loader1` 大小逐字节相同；唯一组件名 45/47 重合 | ◇ 可试，地址未验证 | ✅ | 未验证；先 `probe`，镜像表不匹配就手工 `--rtos-base` |
| **DC-G97**（MC3241）V1.3 | 旧 ARM Cortex-A7 / ThreadX 族，与 GX9 同族 | ❌ 不适用 | ✅ | 入口/端点/主程序基址/钥匙位置均未知 |
| **DC-GX9**（MC282）V1.5 | ARM Cortex-A7 / ThreadX SMP | ❌ 不适用（端点 0x82、入口不同） | ✅ | 公开研究有地址；本工具未移植 |

> 判断“是不是 S5M2X 平台”的快速方法：看 UPD 里有没有
> `program`（S5M2X 46,923,776 B）+ `compress_pr`（16,777,216 B）+
> `loader1`（131,072 B）；G97/GX9 是 `program` 9,895,936 B +
> `loader1/2/3` 4K/32K/40K + `zimage`/`rootfs`，一眼就能分开。

---

## 3. 30 秒决策表

| 你的情况 | 做什么 |
|---|---|
| 有 S5M2X + 对应 UPD + 能进服务模式，**只想拿钥匙** | `fetch --window-len 4096` → `scan`：**4 会话、约 8 秒** |
| 还要看运行态 vs 静态差异 | `fetch` 16 KiB（完整窗口）→ `scan`：**19 会话、约 26 秒** |
| 有 S5M2X + 对应 UPD + 能进服务模式 | 按第 6 节跑 `probe → fetch → scan` |
| 有 S5M2（同平台） | 同 S5M2X；窗口默认 `+0xC0000`，钥匙槽也是 `+0xC0B90` |
| 有 GH7 | 先 `probe --product DC-GH7 --any-product`；锚点/镜像表对不上就停，先做机型适配 |
| 有 G97/GX9 | 不要跑 `fetch`；先按 `doc/03-机型差异.md` 做入口/端点适配 |
| 没有相机，只想复算 | `scan --window <已有窗口> --pkg <UPD>`；或 `selftest` |
| 想验证已知钥匙 | `verify.py --pkg <UPD> --key-file <钥匙文件>` |

### 3.1 三种配方：读多少才够？

钥匙固定在 `window + 0xB90`（2,960 B），所以 **4 KiB 窗口已经覆盖钥匙**；
16 KiB 只是把“运行态 vs 静态”的全部差异也包进来。

| 目的 | 读多少 | 会话数 | 耗时 |
|---|---:|---:|---:|
| 只找钥匙 | **4 KiB** | **4** | **≈8 s** |
| 找钥匙 + 看运行态差异 | 16 KiB | 19 | ≈26 s |
| 整个 RTOS 镜像 | 1.73 MB | ≈95 | ≈3 h（**不推荐**） |

- 4 KiB = `RTOS+0xC0000 .. +0xC1000`，覆盖 `+0xB90` 的钥匙和它后面的 16 B 描述符；
- 16 KiB = `RTOS+0xC0000 .. +0xC4000`，完整覆盖运行态差异区
  `+0xC0780 .. +0xC3EC2`（414 B / 115 段，2.53%）；
- 整个 RTOS 不需要读：运行态与静态首 18,324 B 零差异，静态版已经在手。

> 实测数字全部来自同一台 S5M2X V2.7（2026-12-03）：
> `d48dump.py` 读 16 KiB 用 19 个会话、512.7 B/s；
> `blindkey.py fetch` 读 7,004 B（42.75%）用 7 个会话、519.1 B/s。
> **`blindkey.py` 的 fetch 封装仍不如 `d48dump.py` 稳定**——长窗口请用
> `d48dump.py` 读、`blindkey.py scan` 扫。

---

## 4. 安装

需要 **Python 3.9+**（建议 3.10–3.12），Windows / Linux / macOS 都可以。

```bash
python -m pip install -r requirements.txt
```

`requirements.txt`：

```
numpy>=1.24
pyusb>=1.2.1
libusb-package>=1.0.26.2
```

- Windows：`libusb-package` 自带 libusb DLL，一般不用手动装驱动。
- Linux：系统有 libusb 即可；如果权限不足，加 udev 规则或以 root 跑（不推荐）。
- macOS：`libusb-package` 通常够用。

> `run.bat` / `run.sh` 会优先使用工具目录下的 `.venv`；没有就退回
> `python` / `python3`。手动建虚拟环境：
>
> ```bash
> python -m venv .venv
> # Windows: .venv\Scripts\python -m pip install -r requirements.txt
> # Linux/macOS: .venv/bin/python -m pip install -r requirements.txt
> ```

装完先自检（**不连相机**）：

```bash
python blindkey.py selftest
```

应看到全部 `[OK]`（当前 9 项），最后两行是：

```
  [OK] blind scan finds the random embedded key
  [OK] full verification of the synthetic package
```

> 自检用的是**随机生成的钥匙**，不是任何真实机型密钥。

---

## 5. 进服务模式

### 5.1 S5M2X（已验证的按键序列）

1. 关机；
2. 模式拨盘 **P**，驱动模式 **单拍**；
3. 按住 **PLAY + AF-ON**；
4. 拨电源；
5. 亮屏 2–3 秒后松开；
6. 电脑设备管理器应出现 **`04DA:2370`**，product string `DC-S5M2X`。

### 5.2 S5M2

同平台，先按 S5M2X 的 **PLAY + AF-ON** 试；product string 改成 `DC-S5M2`
（或加 `--any-product`）。

### 5.3 GH7

**未验证。** 可先按 S5M2X 的按键试；product string 可能是 `DC-GH7`，
`--product DC-GH7 --any-product`。如果 `0x9B`/`0x48` 锚点不对，说明入口或
协议不同，停下来先做机型适配，不要硬跑。

### 5.4 GX9（外部公开研究，未在本工具验证）

P 档、插卡、**Playback + AF/AE LOCK + Right** 开机；Bulk IN 是 **`0x82`**
（不是 `0x81`）。本脚本的 `fetch` 没有为 GX9 适配入口/帧字段，不要直接跑。

### 5.5 G97（未验证）

G97 的服务模式入口**没有公开、可复现的按键序列**。不要直接把 GX9 的
Playback + AF/AE LOCK + Right 套上去——两者同族但入口/端点未验证。
G97 目前只建议做离线 `scan`；真机读取需要先确定入口/端点/主程序基址
（见 `doc/03-机型差异.md` §6.4）。

### 5.6 通用注意

- 服务模式约 **4 分钟无操作自动关机**；长任务每 ~90 秒点一下触屏/半按快门。
  工具每 90 秒会打印一次提醒。
- 进服务模式后**不要拔插 USB 线**，除非工具明确让你重进。
- 服务模式不是恢复通道；不要在这个模式里做任何写操作。

---

## 6. 分阶段跑：probe → fetch → scan → verify

> 先只读探针，再读窗口，最后离线扫描。**不要一上来就 `run`**。

### 第 0 步：自检

```bash
python blindkey.py selftest
```

### 第 1 步：`probe`（5–10 秒，只读）

```bash
python blindkey.py probe
```

它做四件事：

1. 检查 `0x9B` 锚点：`0x08200000` 应读到 `0x03E0`；
2. 检查 `0x48` 锚点：同地址应读到 `e0 03 1f aa`；
3. 用 `0x5C` 读 `0x0840C800` 的 2 KiB，解析镜像表，得到 RTOS 基址；
4. 用 `0x48` 读 RTOS 基址首 8 个字，确认首字是 `a0 00 38 d5`
   （`mrs x0, mpidr_el1`）；再读窗口起点（`RTOS+0xC0000`）4 个字，确认可读。

**只有第 4 步的首字正确，才继续。** 否则先解决基址问题：

```bash
# 镜像表解析失败 / 首字不对：手工给基址（S5M2X V2.7 是 0x4_0F926000）
python blindkey.py probe --rtos-base 0x4_0F926000
```

### 第 2 步：`fetch`（4 KiB 约 8 秒；16 KiB 约 26 秒）

**最快：只读 4 KiB（推荐）**

```bash
python blindkey.py fetch --window window.bin --window-len 4096
```

**完整窗口：16 KiB（要看运行态差异时才用）**

```bash
python blindkey.py fetch --window window.bin        # 默认 0x4000 = 16 KiB
```

> 建议把窗口放在独立目录（如 `out/window.bin`），不要和代码混在一起；
> `window.bin` 含明文钥匙，**不要提交到 git**（工具包自带 `.gitignore`）。

会话参数（默认值就是实测配方）：

| 参数 | 值 | 说明 |
|---|---|---|
| `--cap` | **260 字/会话** | 1,040 B/会话；190 字是更保守的备选，**不要超过 260** |
| `--pace` | **0.002 s（2 ms/帧）** | ★ 关键；**设成 0 会在 1 个会话内把 USB 栈读死** |
| `--session-seconds` | **1.9 s** | 每会话读取时间上限，**从锚点之后**算起 |
| `--max-sessions-entry` | `0` | 不设会话总数上限（0x48 的限制是单会话字数/时间） |

- **一个会话 = 一个新进程（新 fd）**，和 `d48dump.py` 相同；会话之间不做 USB reset；
- 每个会话开始都做 `0x9B` + `0x48` 双锚点；
- 重进后按 Enter，从断点继续，不会重读已保存的字节。

**实测（2026-12-03，S5M2X V2.7）**

| 工具 | 结果 | 会话 | 速率 |
|---|---|---:|---:|
| `d48dump.py` | 16,384 B，complete | 19 | 512.7 B/s |
| `blindkey.py fetch` | 7,004 B（42.75%），之后 wedge | 7 | 519.1 B/s |

> `blindkey.py` 的 fetch 封装仍不如 `d48dump.py` 稳：7 个会话后锚点/读超时。
> **4 KiB（4 会话）是已验证的稳妥点；16 KiB 建议用 `d48dump.py` 读，
> 再用 `blindkey.py scan` 扫**——两者窗口/manifest 格式相同。

**断点续跑：**

```bash
# 直接重跑同一条命令即可
python blindkey.py fetch --window window.bin

# 明确已经重进过，跳过询问
python blindkey.py fetch --window window.bin --reentered

# 从头来（会截断 window.bin，慎用）
python blindkey.py fetch --window window.bin --restart
```

### 第 3 步：`scan`（离线，1–2 秒）

> 窗口只要覆盖 `+0xB90`（≥2,960 B）就能扫；**4 KiB 窗口同样能过 58/58**——
> 组件复核用的是 UPD 包和钥匙，与窗口总长度无关。只有回退全扫时才需要更多窗口。

```bash
python blindkey.py scan --window window.bin --pkg S5m2XV27.bin
```

默认流程：

1. 先找“钥匙记录描述符”（16 B 锚点，S5M2/S5M2X 上位于钥匙后 16 B）；
2. 找到就试“锚点前 16 B / 后 16 B”两个候选；
3. 候选必须过 CBC 判据 + **全部组件 SHA-256** 才算命中；
4. 锚点没找到、或候选没过，就自动回退到 4093 个候选的全窗口扫描。

想强制纯盲扫（做对照实验/不信任锚点）：

```bash
python blindkey.py scan --window window.bin --pkg S5m2XV27.bin --no-anchor
```

### 第 4 步：`verify`（可选，复核已知钥匙）

```bash
python verify.py --pkg S5m2XV27.bin --key-file KEY.txt
# 或
python blindkey.py verify --pkg S5m2XV27.bin --key-hex <32 hex>
```

`KEY.txt` 里有一行 `key=<32 hex>` 即可。

---

## 7. 每一步会看到什么

### 7.1 `probe` 正常输出

```
[probe] target 04DA:2370 product='DC-S5M2X' ep_out=0x01 ep_in=0x81
[probe] anchor: 9B=0x03E0 48=e0031faa
[image-table] read 2048 B from 0x840c800, 1 entries
  [0] run=0x190 load=0x040f926000 entry=0x040f926000 start=1 count=0xD2D size=1726976 ...
[image-table] RTOS base = 0x40f926000, first word = a00038d5
[probe] RTOS first 8 words:
  0x040f926000: a0 00 38 d5 ...
```

判读：

- `anchor: 9B=0x03E0 48=e0031faa`：链路和 `0x48` handler 都活着；
- `RTOS base = ..., first word = a00038d5`：基址正确；
- 如果打印 `fallback RTOS base`，先别继续，手工 `--rtos-base` 再 `probe` 一次。

### 7.2 `fetch` 正常输出

4 KiB（最快路径，4 个会话）：

```
[fetch] base=0x40f926000 window=+0xc0000..+0xc1000 (4096 B), already 0 B (0.0%)
[fetch] cap=260 words/session, 1.9 s/session, no entry-session cap
[session] anchor: 9B=0x03E0 48=e0031faa
[read] +0xC0080  128/4096 B (3.1%)
[read] +0xC0100  256/4096 B (6.2%)
...
[session] 260 words (1040 B) in 1.84s = 565 B/s; total 1040/4096 (25.4%), entry session 1 (no entry cap)
...
[fetch] COMPLETE 4096/4096 B, sha256=cf36f4ab...
```

16 KiB（完整窗口，19 个会话）最后是：

```
[fetch] COMPLETE 16384/16384 B, sha256=b8242e38...
```

关键判据：

- 4 KiB 最后必须是 `COMPLETE 4096/4096 B`；16 KiB 是 `COMPLETE 16384/16384 B`；
- `window.bin.json` 里 `"written"` 等于窗口长度、`"status": "complete"`；
- 真机快照的 SHA-256（仅本次）：4 KiB = `cf36f4ab...`，16 KiB = `b8242e38...`；
  从静态镜像重建的参考窗口是 `9d7163cb...`——**两者不同是正常的**，因为运行态
  有 414 B 差异；不要拿静态 SHA 当 fetch 的固定校验值。

### 7.3 `scan` 命中输出（锚点快路径）

```
[pkg] S5m2XV27.bin: model=MC8223X version=2.7.4 enc_mode=3 records=58 encrypted=43
[pkg] duplicate-plaintext/different-IV pairs: 3
      eep_act_a / eep_act_b size=512 iv=201c1dad/a78e01e9
[anchor] 1 descriptor(s) at window+0x0BA0; testing 2 candidate(s)
[anchor] descriptor window+0x0BA0 -> candidate window+0x0B90 (before)
[anchor]   candidate passes quick test; full verify 58/58 components
[anchor] FAST PATH: all 58 components verified; full scan skipped
[verify] window+0x0B90 key=<KEY> fingerprint=1948cf9f9517602f  58/58 components

========================================================================
FOUND KEY  <KEY>
fingerprint SHA-256(key)[:16] = 1948cf9f9517602f
window offset = +0xB90  (PA = RTOS + 0xC0B90)
all 58 components verified
========================================================================
```

### 7.4 `scan --no-anchor` 命中输出

```
[anchor] disabled by --no-anchor; full scan
[scan] 4093 candidates, step=4, window=16384 B, filter=pair(eep_act_a/eep_act_b)
[hit] window+0x0B90  <KEY>
[scan] 512/4093 (13%) 0.1s ETA 0.9s
...
[scan] done: 4093 candidates in 1.1s (3700/s), 1 hit(s)
[verify] ... 58/58 components
```

### 7.5 输出怎么读

| 字段 | 含义 |
|---|---|
| `window offset` | 窗口内偏移；真实物理地址 = `RTOS base + window_off + offset` |
| `fingerprint` | `SHA-256(16 字节钥匙)[:16]`，只用于和已知记录比对 |
| `58/58 components` | 最终确认；不是全过就不要当真 |
| `PA = RTOS + 0xC0B90` | S5M2X V2.7 的绝对偏移（`window_off 0xC0000 + 0xB90`） |

---

## 8. 出错了怎么办

### 8.1 错误表

| 现象 | 含义 | 处理 |
|---|---|---|
| `04DA:2370 not found` | 没进服务模式 / 线 / 口 / 机型不同 | 重进；换线/换口；确认设备管理器里是 2370；其他机型加 `--vid/--pid` |
| `product string is ..., not ...` | 进错模式或别的机型 | 确认机型；GH7 用 `--product DC-GH7 --any-product` |
| `pyusb is missing` | 没装依赖 | `pip install pyusb libusb-package` |
| `0x9B anchor failed` | 链路卡住 / 相机睡了 | 点触屏、半按快门；重跑；仍不行重进服务模式 |
| `0x9B anchor=0x.... (want 0x03E0)` | 链路活着但锚点不对 | 可能不是 S5M2X 平台；停止盲扫，先确认协议 |
| `0x48 anchor=...` | `0x48` handler 失步 | 工具自动 close/reopen（**不 reset**）；仍不行重进服务模式 |
| `ANCHOR DEAD` / 提示重进 | 锚点连续失败 / 单会话超时 | 按提示重进，按 Enter；进度不丢 |
| 单次读超时 | 不要在原链路重试 | 工具已停本会话；重开会从最后一次 64 B 检查点继续 |
| `manifest missing/corrupt` | `window.bin` 在但 `.json` 没了 | **不要删 window.bin**；能补 manifest 就补，否则 `--restart` 重来 |
| `NO KEY FOUND` | 范围/基址/包不对，或判据不适用 | 见 8.2 |
| `candidates found but none verified` | 判据碰巧命中，但全组件不过 | 包/机型不匹配，或窗口里没有真钥匙 |

### 8.2 `NO KEY FOUND` 排查顺序

1. `window.bin` 是否至少 **2,960 B**（覆盖 `+0xB90`）？推荐 4,096 B，完整窗口 16,384 B；`window.bin.json` 的 `written` 要对应；
2. `probe` 的 RTOS 基址首字是不是 `a00038d5`？不是就用 `--rtos-base` 手工给；
3. `--pkg` 是不是**同机型、同版本**的 UPD？`enc_mode` 必须是 3；
4. 包里有几对“同明文不同 IV”？0 对时工具会退化为最小组件 SHA，仍应能扫；
5. 把 `--step` 设回 4；窗口太短就 `--window-len 4096`（找钥匙）或 `0x8000`（找差异）再读再扫；
6. 换 `--window-off`（例如 S1R2 试 `0xC1000` 起）再扫；
7. 以上都不行：保留 `window.bin`、`probe` 输出、`scan --report` JSON，再分析。

### 8.3 挂死 / 重进服务模式

真机最坏情况是 `0x48` handler 被读死：之后连 `0x9B` 都不回。工具的对策是
**不读到 timeout**：

- 每会话按“字数 + 墙钟”双上限提前停；
- 会话之间一进程一会话（新进程 = 新 fd）；
- `0x9B` 正常但 `0x48` 不正常 → close/reopen ×3 + 双锚点，**全路径不做 USB reset**（reset 会让相机 de-enumerate）；
- 还不行 → 提示重进服务模式（物理按键），进度保留；
- 失败一次就结束本会话，**不在原链路重试**。

### 8.4 收集证据（给别人看时）

- `window.bin`（4 KiB 或 16 KiB）+ `window.bin.json`；
- `scan --report scan.json`（**不含钥匙**，只含指纹/偏移）；
- `probe` 的控制台输出；
- 工具版本（`python blindkey.py --version`）；
- UPD 包的 SHA-256 和 `scan` 打印的 package summary。

> 不要上传 `window.bin`（里面有钥匙）和控制台里的 `<KEY>` 行。

---

## 9. 预期时间

| 阶段 | 时间 |
|---|---|
| 装依赖 + `selftest` | 1–2 分钟 |
| 进服务模式 | 1–2 分钟（含相机启动） |
| `probe` | 5–10 秒 |
| `fetch` **4 KiB（只找钥匙）** | **4 个会话 ≈ 8 秒** |
| `fetch` 16 KiB（完整窗口） | 19 个会话 ≈ 26 秒（建议 `d48dump.py`） |
| `scan`（含 58/58） | 1–3 秒（锚点快路径更快） |
| 合计（4 KiB 路径） | **2–3 分钟**，预留 5 分钟 |

相机 4 分钟自动关机可能切断长任务；工具只能提醒，不能替你点屏幕。

---

## 10. 参数与环境变量

### 10.1 常用参数

| 参数 | 默认 | 说明 |
|---|---|---|
| `--window` | `window.bin` | 窗口文件；同名 `.json` 是 manifest |
| `--pkg` | 无 | UPD 包，可重复；目录会展开为 `*.bin`（**目录里只放同机型/同版本的包**，每个包都会整包读入内存） |
| `--rtos-base` | 自动 | 镜像表解析失败时手工给 RTOS 基址 |
| `--window-off` | `0xC0000` | 窗口相对 RTOS 的偏移 |
| `--window-len` | `0x4000` | 窗口字节数；默认 16 KiB（完整窗口），找钥匙用 `4096` |
| `--step` | `4` | 候选步长；16 = 只试 16 B 对齐 |
| `--cap` | `260` | 每会话字数（1,040 B）；190 是更保守的备选，**不要超过 260** |
| `--pace` | `0.002` | 每帧 `0x48` 前 sleep 秒数；**★ 关键，0 会在约 1 个会话内挂死** |
| `--session-seconds` | `1.9` | 每会话读取时间上限（从锚点之后算起） |
| `--max-sessions-entry` | `0` | 每个服务模式 entry 的会话数上限；**0 = 不限**（默认）。0x48 的限制是单会话字数/时间，不是会话总数 |
| `--session-gap` | `0.8` | 会话间休息 |
| `--timeout` | `5000` | 单次 USB 超时（ms） |
| `--product` | `DC-S5M2X` | 期望的 USB product string |
| `--any-product` | 关 | 跳过 product string 检查 |
| `--vid` / `--pid` | `04DA` / `2370` | USB ID（其他机型可改） |
| `--ep-out` / `--ep-in` | `0x01` / `0x81` | Bulk 端点（GX9 是 `0x82`） |
| `--no-anchor` | 关 | 强制全窗口扫描 |
| `--anchor-hex` | 内置 | 覆盖钥匙描述符（其他平台） |
| `--key-out` | 无 | 把钥匙写到本地文件（**不要上传**） |
| `--report` | 无 | 写 JSON 报告（不含钥匙） |
| `--simulate` | 无 | 用本地镜像代替相机（dry-run） |
| `--restart` | 关 | 截断窗口重来 |
| `--reentered` | 关 | 已重进过，重置会话预算计数 |
| `--non-interactive` | 关 | 不交互；需要重进时 exit 5 |

### 10.2 环境变量（全部可选，前缀 `BLINDKEY_`）

| 变量 | 对应参数 |
|---|---|
| `BLINDKEY_WINDOW` | `--window` |
| `BLINDKEY_PKG` | `--pkg`（`os.pathsep` 分隔，Windows 是 `;`，Linux/macOS 是 `:`） |
| `BLINDKEY_RTOS_BASE` | `--rtos-base`（支持 `0x`） |
| `BLINDKEY_WINDOW_OFF` / `BLINDKEY_WINDOW_LEN` | 同参数 |
| `BLINDKEY_CAP` / `BLINDKEY_PACE` / `BLINDKEY_SESSION_SECONDS` / `BLINDKEY_MAX_SESSIONS_ENTRY` | 同参数 |
| `BLINDKEY_TIMEOUT` | `--timeout` |
| `BLINDKEY_PRODUCT` / `BLINDKEY_VID` / `BLINDKEY_PID` | 同参数 |
| `BLINDKEY_EP_IN` / `BLINDKEY_EP_OUT` | 同参数 |
| `BLINDKEY_ANY_PRODUCT` | 1/true/yes 打开 |
| `BLINDKEY_STEP` / `BLINDKEY_NO_ANCHOR` / `BLINDKEY_ANCHOR_HEX` | 同参数 |
| `BLINDKEY_KEY_OUT` / `BLINDKEY_REPORT` / `BLINDKEY_SIMULATE` | 同参数 |
| `BLINDKEY_NON_INTERACTIVE` / `BLINDKEY_RESTART` / `BLINDKEY_REENTERED` | 同参数 |
| `BLINDKEY_KEY_FILE` | `verify --key-file` |

示例：

```bash
# Windows PowerShell
$env:BLINDKEY_WINDOW="work/blindkey_local/window.bin"
$env:BLINDKEY_PKG="fw/S5m2XV27.bin"
python blindkey.py scan

# Linux/macOS
export BLINDKEY_WINDOW=./window.bin
export BLINDKEY_PKG=/path/S5m2XV27.bin
python blindkey.py scan
```

> **钥匙不从环境变量读。** 环境变量只放路径和读参数。

### 10.3 退出码

| 码 | 含义 |
|---|---|
| 0 | 完成 / 找到并复核通过 |
| 1 | 输入错误（文件/包/钥匙格式） |
| 2 | argparse 用法错误 |
| 3 | 没找到钥匙 |
| 4 | 链路错误 / 放弃 |
| 5 | 需要重进服务模式（`--non-interactive`） |
| 130 | Ctrl-C（进度已保存） |

---

## 11. 文件清单

```
blindkey.py        主脚本：probe / fetch / scan / run / verify / selftest
verify.py          独立复核（给已知钥匙）
lumix_aes5.py      5 轮 AES-128-CBC（numpy）
upd_format.py      UPD 包解析
requirements.txt   依赖
run.bat            Windows 启动器
run.sh             Linux/macOS 启动器
.gitignore         防止误提交 window.bin / key / 日志
README.md          本文件
QUICKSTART.md      一页纸清单
FOR-THE-COMMUNITY.md  给社区的说明
doc/
  01-原理.md       AES/CBC/UPD 基础
  02-方法论.md     8 个阶段
  03-机型差异.md   S5M2X vs GH7 vs G97/GX9
  04-故障排查.md   症状 → 原因 → 处理
```

---

## 12. 风险提示与合规

### 技术风险

- **只读**：本工具没有写 opcode；正常情况下不会改相机状态。
- 但 `0x48` 高位地址（`[12:14]`）被改成非零会把相机打出服务模式
  （2026-12-03 实测）；本工具只用低 48 位，不会碰高位。
- `0x5C` 只有 32 位地址，不能读 DRAM；本工具只用它读 loader SRAM。
- 服务模式约 4 分钟无操作自动关机；**不是恢复通道**。
- 如果相机在读取过程中挂死：断开 USB、关机、重进服务模式即可；
  没有证据表明只读会导致变砖，但**不构成保证**。
- 不同固件版本/机型的 RTOS 基址、钥匙槽可能不同；用 `--rtos-base`、
  `--window-off`、`--anchor-hex` 适配，不要假设 S5M2X 的地址通用。

### 合规

- 找到的密钥是**本机敏感数据**：只留在本地，不要写进公开报告、仓库、截图。
- 公开材料只写**指纹**（`SHA-256(key)[:16]`），不要写钥匙本体。
- 只分析你**合法拥有**的设备和固件；不要上传别人的密钥。
- 不要帮助规避版权/保修/地区限制；本项目是安全研究。
- 固件包、`window.bin`、`key.txt` 都不建议上传。

### 出处与致谢

- 5 轮 AES / UPD 格式 / 服务模式协议：`flickering-star/lumix-firmware-research`
  的公开文档（GM1/GM5/GX9/GH2 支线）。
- GX9 的入口/端点/密钥地址：同上（`docs/gx9-memory-reads.md`、
  `docs/gx9-firmware-decryption.md`）；本工具未在真机复现。
- G97：`HNGSeries/lumix-g97-reverse`（公开研究，key offset 未知）。
- S5M2X/S5M2/S1R2 的地址与预算：本仓库报告 237/239/240/241/244。
