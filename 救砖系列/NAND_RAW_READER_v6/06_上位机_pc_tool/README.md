# nandtool.py — PC 端 dump / verify / restore 工具（v6）

配套 `05_固件_firmware/`（USB‑CDC）。零依赖（除真机串口需要 pyserial；`selftest` 不需要 pyserial）。

## v6 pinmap（按这张表，不是旧 v3/v5 的连续映射）

| GPIO | 信号 | GPIO | 信号 |
|---|---|---|---|
| GP0 | WP_CTL | GP8 | CE# |
| GP1 | ALE | GP9 | D4 |
| GP2 | RE# | GP10 | WE# |
| GP3 | D0 | GP11 | D5 |
| GP4 | D1 | GP12 | D6 |
| GP5 | D2 | GP13 | RY/BY# |
| GP6 | CLE | GP14 | D7 |
| GP7 | D3 | | |

**速查**：`GP0 WP_CTL / GP1 ALE / GP2 RE / GP3 D0 / GP4 D1 / GP5 D2 / GP6 CLE / GP7 D3 / GP8 CE / GP9 D4 / GP10 WE / GP11 D5 / GP12 D6 / GP13 RYBY / GP14 D7`。
**不是**旧 v3/v5 的 `D0..D7=GP0..GP7, CLE=GP8, ALE=GP9, CE#=GP10, WE#=GP11, RE#=GP12, RYBY#=GP13, WP_CTL=GP14`；旧映射只适用于 `-DNAND_PINMAP_V5` 编译的旧板。状态灯 v6 仍是 GP16 绿 / GP17 黄 / GP18 红。RP2040‑Zero 的板载 WS2812 数据脚是 **GP16**（不是 GP25）；标准 Pico 板载单色灯才是 GP25。详见 `protocol.md`。

## 安装

```bash
pip3 install pyserial        # 真机通信用
```

## 用法

```bash
python3 nandtool.py selftest                  # 无需硬件：协议 / dump / verify / 写前检查 / 坏块 / 写保护 全覆盖
python3 nandtool.py --port /dev/tty.usbmodemXXXX id
python3 nandtool.py --port ... info           # page_raw=2176 pages/block=64 blocks=2048
python3 nandtool.py --port ... status
python3 nandtool.py --port ... diag           # 15B 健康自检：flags/id/status/sample
python3 pinscan.py --port ...                 # 只读 pad 电平扫描（CMD_PINSCAN，U2 未焊也可跑）

python3 nandtool.py --port ... dump dump1.bin --double
python3 nandtool.py --port ... verify dump1.bin
python3 nandtool.py --port ... readpage 0 0 2048 128      # block0 page0 的 128B OOB

# 只处理前 4 块（block 0..3）：dump / verify / restore 必须用同一个 --blocks
python3 nandtool.py --port ... dump part.bin --blocks 4 --double
python3 nandtool.py --port ... verify part.bin --blocks 4
python3 nandtool.py --port ... restore part.bin --blocks 4 --dry-run   # 只打印预检摘要
python3 nandtool.py --port ... restore part.bin --blocks 4 --yes       # 真正写；写后自动 verify + wp off

python3 nandtool.py --port ... wp on          # 只接受字面 on / off
python3 nandtool.py --port ... erase 0 --yes
python3 nandtool.py --port ... verify part.bin --blocks 4 --skip-bad   # 跳过设备坏块比较好块
```

`--port` 默认 `/dev/tty.usbmodem*`（自动取 glob 的第一个）；`--port /dev/...` 建议放在命令前，放在后面也支持。`--blocks` 可放在命令前后。

## `--blocks` 语义（重要）

- `--blocks N` = **从 block 0 开始的连续前 N 块**（block `0..N-1`），`N` 必须是 `1..2048`；**不是**起始块号，也不是任意 start/end。
- 省略 `--blocks` = 全片 2048 块（`285,212,672` B = 2048×64×2176；N 块 = N×139,264 B，4 块 = 557,056 B）。
- 只用于 `dump` / `verify` / `restore`。三者用同一个范围：`dump --blocks N` 生成 N 块文件；`verify/restore --blocks N` 要求文件**恰好**是 `N×64×2176` 字节（少 1 B、多 1 B 都失败）。
- `--blocks 0`、`-1`、`2049`、非整数：argparse 在连串口前就报错（exit 2）；不会再出现 `0` 变全片、`-1` 变空文件成功的历史行为。

## 写操作安全（v6 变更）

- **写前强制验证芯片**：`erase()` / `restore()` 都会先调 `require_known_chip()`：
  `CMD_ID` 必须为 `98 DA 90 15 76`，`CMD_INFO` 必须为 `2176 / 64 / 2048`；否则拒绝，**不发任何擦/写命令**。
- **必须确认**：`erase` / `restore` 需要 `--yes`（否则 argparse error exit 2）；可先用 `--dry-run` 看预检摘要（不写、不需要 `--yes`）。
- **restore 在擦第一个块之前**依次校验：`--blocks` 范围 → 文件字节数精确等于 `N×64×2176` → 已知芯片 ID/INFO → 读设备坏块表 → 比对源文件坏块表（必须一致，否则拒绝 → 说明 dump 不是同一颗芯片/范围）→ 若范围内全是坏块则拒绝。
- restore 逐块读取：每块 64 页，**每页必须恰好 2176 B**；任何短读/空页立即抛错，且**该块尚未擦除**。好块才 `erase → 逐页 program`（每页 2176 B，`len=0` 不会被接受）；坏块原样跳过并计数。
- **写后自动 verify**：restore 写完自动比较所有写过的好块（`--no-verify` 可关闭，不建议）；`erase` 写后读回整块确认全 `0xFF`。
- **写后自动 `wp off`**：命令行 restore/erase 成功后默认把 WP 关掉（`--keep-wp` 保留写保护开启）。注意要先 `wp on` 且插上 JP1 跳线帽，写入才可能成功。
- 输出会报告 `written_blocks` / `skipped_bad` / `pages` / `verified`。

### `restore` / `erase` 的预检摘要

```
restore plan: file=part.bin size=557056 B (4 blocks x 64 pages x 2176 B)
  chip ID=98 DA 90 15 76 INFO=2176/64/2048; target blocks 0..3
  bad blocks skipped: [3] (1 block(s), 64 page(s)); good blocks to write: 3 (192 pages)
  post-verify=yes; wp off after=yes
```

`--dry-run` 到此为止；确认后去掉 `--dry-run` 加 `--yes`。

## 各命令行为

- `dump OUT [--blocks N] [--double]`
  - 按 block 顺序读 64 页/块，每页 2176 B（主区 2048 + OOB 128），**原样**写文件；每页响应长度必须恰好 `page_raw`，总写入字节数与文件大小还做精确校验；
  - 打印总 sha256、字节数、块数；`dump()` 返回 `DumpResult(str)`，带 `.sha256`、`.size`、`.blocks`、`.block_sha256`（每块一个 sha256）；
  - `--double` 每页读两遍并逐页比较，再比总 sha。
- `verify FILE [--blocks N] [--skip-bad]`
  - **先检查文件大小**：必须精确等于 `N×64×2176`，尾部多余字节也直接 `VERIFY FAIL`；
  - 重新读芯片、与 FILE 逐页比较，一致打印 `VERIFY OK sha` 并退出 0；比较范围是 block `0..N-1`（与 dump 相同）；
  - `--skip-bad` 跳过设备坏块（仍要求文件大小精确），用于只核对可写的好块；默认逐字节比较整个范围（含坏块）。
- `readpage BLOCK PAGE [COL] [LEN]`
  - 原样输出字节到 stdout（可 `> page.bin`）；`COL` 默认 0，`LEN` 默认 2176（整页；给 `COL` 时必须同时给 `LEN`，否则 `COL+LEN>2176` 报错）；
  - `LEN` 必须 `1..2176` 且 `COL+LEN ≤ 2176`；**`LEN=0` 现在报错**，不再静默变成整页；
  - `COL≥2048` 是 128 B OOB（spare）。
- `wp on|off`
  - 严格只接受 `on` / `off`（大小写敏感）；其它值（如 `ON`）是 argparse 错误，不会误把 WP 关掉。
- `erase BLOCK [--yes] [--dry-run] [--no-verify] [--keep-wp]`
  - 写前验证 ID/INFO；**拒绝擦除已有坏块**（OOB 第 0 列 `==0x00`）；先检查坏块表，坏块返回错误且不发 `CMD_ERASE`；
  - 需要 `wp on` + JP1 跳线（否则固件回 `4 PROTECTED`）；成功后默认读回验证全 `0xFF` 并 `wp off`（若接着要 restore 需重新 `wp on`，或这次加 `--keep-wp`）。
- `restore FILE [--blocks N] [--yes] [--dry-run] [--no-verify] [--keep-wp]`
  - 见上面「写操作安全」。**会跳过坏块**并打印 `skip bad block N`，结束时报告跳过数；坏块不会被擦除；
  - 若范围内所有块都是坏块 → 报错（不会再静默成功）；源文件坏块表与设备不一致 → 报错。
- `loopback`
  - **v6 已禁用**：固件的 `CMD_LOOP` 按旧 v3/v5 pinmap 硬编码驱动 GP0..6、读 GP8..14；在 v6 上这些是 NAND 总线（WP/ALE/RE/D0/D1/D2/CLE 与 CE/D4/WE/D5/D6/RYBY/D7），不能当回环，**不要飞线 GP0→GP8**。命令现在直接报错 exit 2。

## 坏块判据（按手册）

KIOXIA TC58NVG1S3HBAI6 手册 Application Note 13（p.60）：读每块 OOB 的某一列，**该列数据为 `0x00` 才是坏块**；坏块禁止擦除。

- 本工具以 **page0 的 OOB 第 0 列（绝对列 2048，spare 首字节）`== 0x00`** 为主判据，page1 同一列 `== 0x00` 作为补充（`get_bad_blocks()` / `bad_blocks()`）。
- **不再用旧的 `!=0xFF` 规则**：OOB 中合法的 ECC/FTL 元数据（如 `0x5A`）不会被误判为坏块。selftest 用全好块 `spare[0]=0x5A` 的假片证明 `bad_blocks()==[3]`。
- `erase` 拒绝坏块；`restore` 自动跳过并计数；源 dump 的坏块表必须与设备一致，否则 restore 拒绝。

> 注意：判据只看 OOB 第 0 列（page0 主判 + page1 补充），不是逐页全扫。若某颗真实芯片的 OOB 元数据在那个列恰好是 `0x00`，会被保守当坏块；拿不准时先用 `diag` / `readpage` 人工核对 OOB。

## 安全流程（写回前必须）

1. `id` 应为 `98 DA 90 15 76`，`info` 应为 `2176/64/2048`（`restore` / `erase` 内部也会强制再验一次）。
2. `dump dump1.bin --double` → 记录 sha256；`verify dump1.bin` → `VERIFY OK`。
3. **只回写到同一颗芯片**；换芯片/换坏块布局的 dump 会被工具拒绝（坏块表不一致）。工具做的是 raw 原样读写。
4. 若改了明文，必须按原机布局**重算 BCH8 ECC**（每 512 B 段）——这一步目前不在本工具内（原样 dump/restore 不需要）。
5. 插上 JP1 WP_EN 跳线 → `wp on` → 先 `restore dump1.bin --dry-run` 看摘要 → `restore dump1.bin --yes`。
   restore 会自动 verify 写过的块并在成功后 `wp off`；**不要断电**。
6. 需要整段复核时再 `verify dump1.bin`（含坏块字节；若坏块内容已变，用 `--skip-bad` 只比较好块）。
7. 确认后再把芯片装回相机。

## selftest 覆盖（`nandtool.py selftest`）

`FakeNAND` 默认按真实几何 `2176/64/2048`（按需懒生成，块 3 为坏块，所有好块 `spare[0]=0x5A`）+ `FakeSerial`（真实协议帧回环）；用 `--blocks 4` 在前 4 块上测，避免读全片 272 MiB：

- ID / INFO / DIAG；`bad_blocks()==[3]`（证明 `0x00` 规则，`0x5A` 非 FF 合法值没有误判）；
- `dump --double`、`verify`、返回长度与每块 sha256；`verify` 对尾部多 1 B / 少 1 B 都失败；
- `--blocks 0 / -1 / 2049` 在 dump / verify / restore 全部失败（且不会创建输出）；
- 截断 / 空 / 多余字节文件：`restore` 在 erase 前拒绝，`erase_count` 不变、假片内存指纹不变；
- 坏块 `erase 3` 拒绝（WP 已开也不动内存）；未知 ID 拒绝 restore（合法文件也不写）；INFO 不是 2176/64/2048 被 `require_known_chip` 拒绝；
- 好块 0 擦除 → `verify` 失败 → `--dry-run` 不写 → `restore`（跳过坏块 3，计数 3 好块/1 坏块，自动 verify）→ `verify` 恢复一致；写后自动 WP off；
- WP off 后 `erase` 被固件 `PROTECTED` 拒绝；
- 范围内全坏块时 restore 报错且不擦任何块；
- 串口：stale input 清理、垃圾前缀重同步、错误响应长度报错。

结果：`SELFTEST PASS  sha=…`。

## 限制 / 待真机确认

- **未上过真机**（本机无真 NAND/接板）；见 `../05_固件_firmware/README.md`。
- 工具不做 ECC 重算（原样 raw 读写不受影响）；改明文后不能直接 restore。
- 只支持 `--blocks` 前缀范围（block 0..N-1），不支持任意 start/end。
- 固件的 WP 状态回读读的是它自己驱动的 GP0，不等于真实 WP# 电平（存在假阳性）；因此**写后自动 verify 是必要的**：若实际没写进去，verify 会失败。JP1 必须插好。
- 串口请求有 5 s 总 deadline（不是每次读 5 s）；收到坏头会按 `5A cmd` 重同步，响应 len 不符合命令期望会直接报错。若真机串口持续异常，先重插 USB/重开端口。
- 串口速度：USB 全速 CDC，2176 B/页，272 MiB 约几分钟。
