# 372 · HJ Shell 能力全图（185 条命令）与"文件式调试台"方案

> 日期：2026-12-04
> 性质：模拟器实测 + 静态解析（子代理 hj-shell-emu 交付；**未在真机执行任何命令**）
> 环境：209 上的 S5M2X 全栈 QEMU（`app_hj_comp.bin`，shell 自启补丁）
> 合规：无密钥、无序列号、无公网地址

---

## ① 一句话结论

```
★★★ HJ Shell 不是"35 条命令的小工具"，而是 185 条：
    15 条内置（表 file 0x1D61940 = VA 0x11E797940，{name,handler,usage} 15×0x18）
    + 170 条外部注册（表 VA 0x11FD25D18 = PA 0x4_1FD25D18，170×0x18；计数 PA 0x4_1FD26D08 = 170）
★★★ 模拟器里 shell 初始化确实执行了（名环 PA 0x416CBAEB0 建好，8 条内置名对得上），
    唯一没打通的是 console 后端（对象 0x416BB8778、vtable 0x11E797798，I/O 环全 0）。
★★★ 170 条里包含【任意内存/寄存器读写】【VOU/平面/AVIO 调试】【EEPROM 写】【文件 wr/rd】
    ——这是一套完整调试器，只差一个执行入口。
```

---

## ② 外部命令表（关键地址）

```
名环 32 槽       PA 0x416CBAEB0   32×0x18 = {char* name, u32 len, u32 0xff, u64 0}
字符串池          PA 0x416CBB1B0   32×0x100（record0..7 = write_ow…dbgprint）
外部命令表        VA 0x11FD25D18 / PA 0x4_1FD25D18   170×0x18
计数              PA 0x4_1FD26D08 = 0xAA (170)
外部 handler      VA 0x11FC00000 模块：
  write_ow 0x11FC22A50 / read_ow 0x11FC229D0 / write_fix 0x11FC22930
  write_adj 0x11FC22810 / write_exp 0x11FC226F0 / write_temp 0x11FC225D0
  write_rom 0x11FC22000
usage 串          VA 0x11FD27010 起
```

---

## ③ 命令分类（按"对调试取景/视频管线"的价值）

| 类别 | 命令 | 说明 |
|---|---|---|
| 内存读 | `db/dw/dd/dq addr [end]` | 1/2/4/8 字节读，任意地址 |
| 内存写 | `eb/ew/ed/eq` | 1/2/4/8 字节写 |
| GPIO/EXTIO | `eg/dg`、`extio_read/write` | 引脚/外部 IO |
| **VOU 输出** | `voul/voue/vout/vouw` | dump 视频输出寄存器——**直接看输出是否被裁半** |
| **平面/OSD** | `planel/planee/planet/planew/planesw` | LCD/EVF plane 位、强关平面——分离 plane 合成与面板 |
| AVIO | `avio_print / vfmt_print / vfmt_vfr / monw_rate / dump_mem_log / od / pek / night / osd_ygain / zebra / ovexp / wfm / hilight / pic_corr / pic_print / va / level / level_hdmi / back / trans / mono / rev / rev_print / input_yc / gfx_const / ove / npal_test / ncinema_test / g711` | 当前 VFmt、显示参数、彩条/辅助曝光 |
| 视频时序 | `evf_rate_change`、`hdmi_raw`、`dumpreg_isp`、`codecic_write` | EVF/HDMI/ISP |
| 文件/传输 | `wr`（mem→file）、`rd`（file→mem）、`ls/view`、`rx/sx`、`script/wait` | **内存 dump 到 SD**、从 SD 加载 |
| EEPROM | `write_ow/fix/adj/exp/temp`、`write_rom` | usage 明写 `write_ow address value`——**真机绝对禁碰** |
| 调试 | `dbgon/dbgprint/dbgoff`、`brklst/brkrsm` | 调试打印、断点项 |

> 风险分级：`write_*`/`write_rom`（EEPROM）= 最高；`eb/ew/ed/eq`（任意内存）= 高；
> `wr/rd` = 中；dump/print 类 = 低。以上均只在模拟器读内存验证，未执行写操作。

---

## ④ 另两套独立控制台（不在 170 条内）

- `TEST CONSOLE`（file 0x6FF040）：R/S/L/Q，suite 表运行时传入，清单未解出。
- `mov` 电影控制台（file 0x1E880F0 起，独立 parser）：
  ```
  mov play start/stop/pointchange/pause/restart/trick/step/single
  mov sview start/suspend/stop/picchange/poschange
  mov rec start [qfhd30|qfhd60mov|qfhd60mp4|qfhd] / stop / yc / audio
  ```

---

## ⑤ "文件式调试台"方案（不需要 console）

```
思路：让 shell 开机自动执行 SD 卡上的脚本，用 wr 把内存/寄存器 dump 到 SD。
步骤（先在模拟器验证）：
  1) 在 app 里加一小段桩：shell 入口（0x6FDD50）先调用 script 解析器，参数 "A:\AUTO.TXT"，
     执行完再进正常 console 循环；
  2) SD 根目录放 AUTO.TXT，内容形如：
        dd 0x41EAD48C8 0x41EAD48D0
        wr A:\DUMP.BIN 0x41EAD4800 0x100
  3) 开机 → 脚本执行 → 拔卡读 DUMP.BIN。
价值：不需要 UART、不需要 XMODEM、不需要敲命令；每次开机执行一个脚本。
对 1080p 取景：脚本可以先 dump VOU/plane/AVIO 寄存器，直接分层定位。
风险：桩是代码补丁（DRAM-only，可回滚）；脚本命令需要先确认 wr/rd 的参数格式。
```

---

## ⑥ 下一步

```
1) 真机只读验证：0x48 读 PA 0x4_1FD26D08（应为 170）与 0x4_1FD25D18 前几项 —— 零风险。
2) 模拟器原型：改 app 让 shell 启动时执行固定脚本；在模拟 SD 卡放 AUTO.TXT；
   确认 wr/rd 能把内存写到文件、脚本能跑完。
3) 如果原型通：把"dump VOU/plane/AVIO"的脚本上真机，定位 1080p 取景左半。
```

---

*372 完。本地留存；不含密钥、序列号、公网地址。*
