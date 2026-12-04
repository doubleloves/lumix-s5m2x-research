# 376 · Console tee 补丁定案（模拟器未验证）+ 读桩状态

> 日期：2026-12-04 晚
> 性质：模拟器静态定位 + 补丁打包；真机未执行
> 依据：work\tee_patch.md、vout-regs、read-stub

---

## ① 根因（已定死）

`vout` 的打印全部走 printf VA `0x11D12F490`（file `0x6F9490`），printf 入口两道门：
1. console 对象 `0x116BB8778` 的 `+0x90` enable 字节 = 0 → 直接 return -6；
2. `*(0x116BB8810) == 0` → 直接 return -6。

两道门任一命中就**不做 vsnprintf**，文本被丢弃 → ring（VA `0x17CAF6A80`，1 MiB）恒 0，但命令返回 0。

最内层输出点：vsnprintf 后走对象 vtable[2] = write VA `0x11D12FB90`（file `0x6F9B90`），入参 `x0=object、x1=文本、w2=len`。

---

## ② 补丁（36,160,000 B 明文镜像）

| # | 位置 | 原 → 新 | 作用 |
|---|---|---|---|
| 1 | file `0x6F9B90` | `F3 53 BB A9` → `5C 20 E4 17`（b `0x11CA37D00`） | write 入口跳 tee 桩 |
| 2 | file `0x6F94D0..0x6F94F4`（36 B） | 见 tee_patch.md | 强制 printf 对象，vtable 空时仍 -6 退出 |
| 3 | file `0x1D00`（192 B） | 桩 A/B 二选一 | tee 到缓冲区 |

缓冲区布局：`+0x00 "JTUO"`、`+0x04 len`、`+0x08 arm`、`+0x10 文本`。

- 桩 A：缓冲区 VA `0x12D200000`（PA `0x4_2D200000`）——模拟器里该 PA 是已加载代码，`eb` 写不进，**不适用**；
- 桩 B：缓冲区 VA `0x17D2F6A80`（ring + 0x80000）——ring 内可写，模拟器最后因 QEMU BrokenPipe 未取到结果。

---

## ③ 真机可行路线（下一步）

不用改 flash。用 EL3 写桩把 3 处补丁打进 **DRAM**（file→PA = +0x4_1CA36000）：

```
PA 0x4_1D12FB90  4 B   F3 53 BB A9 → 5C 20 E4 17
PA 0x4_1D12F4D0  36 B  按 tee_patch.md
PA 0x4_1CA37D00  192 B 桩 B（ring 偏移版）
```

配合已有的：
- 自动脚本钩子 `0x4_1D2D1644`（`0x89B644` → 桩）；
- 重试桩 `0x4_1CA37C00`（108/128 B）；
- 哨兵 `0x4_1CA38300`。

AUTO.TXT：
```
eb 41CA37E00 5A
eb 47D2F6A88 01
vout
wr A:\OUT.BIN 47D2F6A80 1000
```
- `vout` 前先 `eb` 置 arm=1；
- `wr` 把 ring 偏移处的 tee 缓冲写 SD；
- 读 OUT.BIN 前 16 B 应是 `4A 54 55 4F` + len，文本从 +0x10 开始。

**注意**：`eb 47D2F6A88 01` 是 arm；若 arm 未置，tee 桩不写。文本长度超过 0xFF0 会截断。

---

## ④ 读桩状态（未完成）

- 472 B @ SRAM `0x0820C600`，switch `0xFE75/0x97FF`，生成器与 hex 在 `work/readstub/`；
- 模拟器已执行到 `DONE=5A5AA5A5`、`STATUS=0`、`SEQ=1`，但 `OUT` 仍是预填 `0xEE`、`COUNT=0`（循环计数矛盾待查）；
- **边界**：SRAM 桩熬不过 warm boot，只能在装桩的服务模式会话里抓 CE/DRAM，抓不到普通模式 VOU。普通模式必须靠 console tee 或 RTOS loader。

---

## ⑤ 下一步优先级

1. 真机打 tee 三补丁（服务模式一次快门）→ 正常开机跑 AUTO.TXT → 读 OUT.BIN 里的 `voul`（DISP1 LCD）文本，直接看 `LISIZE/HSTART/Y_PITCH`；
2. 若 tee 不生效（arm/缓冲被覆盖），退回读桩抓服务模式 CE 快照；
3. 拿到 `LISIZE/HSTART` 后，判断左半是 DISP 输入端裁的、还是上游 CE 裁的，再决定改哪。

---

*376 完。本地留存；无密钥、无序列号。*
