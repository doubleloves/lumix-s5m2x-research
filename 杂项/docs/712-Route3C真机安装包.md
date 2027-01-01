# 712 · Route3-C 真机 EL3 安装包（v839；纯离线构建，未安装）

> **高风险：未验证、可能 1s fatal；未安装。** 纯离线构建，不连相机、不写 NAND、不自动重启；
> 失败回滚=拔电池/冷启动。源：`work/route3c/route3c_patch.json`、`out/route3c_writes.txt`、
> 702/709/710/711。产物 `work/s9port/probe/v839/`。

## 一、包

- 28 desc / 393B payload / 448B DESC；**有效差异 121B = 361 R1/R2 52B + Route3-C 69B**。
  - 361 组 5 desc：R1.0 192B/R1.1 1B/R1.2 4B/R1.3 44B/R1.4 4B（有效差异 52B）。
  - Route3-C 组 23 desc：D2/D3/D5/D6–D11b、C1、P1–P12（有效差异 69B；代码 13×4B）。
- 地址 VA→PA=VA+0x3_00000000；每 desc 带 stock old 门禁；EL3 **FLAGS=1**（末尾 `ic ialluis` +
  dsb/isb，已验证桩语义）。
- probe_hash `3e2843406ec194f6…`、new_sha `48f09ca6404d1e2d…`、desc_sha `cbdc30b5dcfa184a…`。

## 二、stage/read

- 默认不连接；`--apply`/`--revert`/`--no-wait-done`；JSON bytes→hex。
- 门禁两基线：COLD_READY（361组old+R3C组old+T0[46]=7，写全 28 desc）；INSTALLED_READY
  （361组new+R3C组old+T0[46]=10，只写 R3C 23 desc）；APPLIED 幂等；混合/未知拒绝。
- 写前/ARM 前回读；ARM 后默认 wait DONE 并回读 **121B 有效差异**；ARM 后人工按快门触发；
  不自动重启、不写 NAND。--revert 只回 Route3-C 组（保留 361）。
- read 输出 `R3C_APPLIED`/`R3C_STOCK`/`R3C_UNKNOWN`，逐项列 121B 差异。
- **回滚：拔电池/冷启动。**

## 三、离线验收

build 断言镜像 SHA、每 desc old==stock、121B=52+69、代码 13×4B、DESC 448B；stage
`--offline-final` 11 PASS；offline_test 13 PASS；read self-test 4 PASS；plan-only rc=0；
SELFTEST 无 traceback/[FAIL]。

## 四、风险与声明

**未验证、未安装；可能 1s fatal。** Route3-C 只改变录制行 resolved SDM 内容/身份；305/603/604/608
类 resolved-SDM 检查仍未解；不得与 361 R1/R2 之外补丁混投；代码写入依赖 EL3 FLAGS=1 的
`ic ialluis`；ARM 后若 fatal 立即拔电池/冷启动；不写 NAND、不自动重启；无真机结论。
