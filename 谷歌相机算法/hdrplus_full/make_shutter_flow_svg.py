#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""make_shutter_flow_svg.py — 生成“单拍快门 → 机内自动连拍合成 → 成片落盘”流程图 SVG

输出：shutter_flow.svg（与同目录 shutter_flow.mmd 内容一致，可直接嵌入 README）
依赖：仅 Python 标准库；PNG 由 rsvg-convert 转换（见文件末尾打印命令）。
"""
from pathlib import Path
from html import escape

W, H = 1480, 1900
BG = "#f7f9fc"
INK = "#1e293b"
MUTED = "#64748b"
BORDER = "#cbd5e1"
BLUE = "#2563eb"
BLUE_BG = "#eff6ff"
ORANGE = "#d97706"
ORANGE_BG = "#fffbeb"
GREEN = "#059669"
GREEN_BG = "#ecfdf5"
RED = "#dc2626"
RED_BG = "#fef2f2"
PURPLE = "#7c3aed"
PURPLE_BG = "#f5f3ff"
GRAY_BG = "#ffffff"
ARROW = "#475569"

out = []

def add(s):
    out.append(s)

def arrow_defs():
    add(f'''<defs>
  <marker id="arr" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
    <path d="M0,0 L10,5 L0,10 z" fill="{ARROW}"/>
  </marker>
  <marker id="arr-green" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
    <path d="M0,0 L10,5 L0,10 z" fill="{GREEN}"/>
  </marker>
  <marker id="arr-orange" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
    <path d="M0,0 L10,5 L0,10 z" fill="{ORANGE}"/>
  </marker>
  <marker id="arr-purple" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
    <path d="M0,0 L10,5 L0,10 z" fill="{PURPLE}"/>
  </marker>
  <filter id="shadow" x="-10%" y="-10%" width="120%" height="130%">
    <feDropShadow dx="0" dy="1.5" stdDeviation="2" flood-opacity="0.12"/>
  </filter>
</defs>''')

def rect(x, y, w, h, fill, stroke=BORDER, r=10, sw=1.5, shadow=True):
    f = ' filter="url(#shadow)"' if shadow else ''
    add(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="{fill}" stroke="{stroke}" stroke-width="{sw}"{f}/>')

def text(x, y, s, size=16, fill=INK, weight="normal", anchor="start", family="'PingFang SC','Hiragino Sans GB','Noto Sans SC','Microsoft YaHei',sans-serif"):
    add(f'<text x="{x}" y="{y}" font-size="{size}" fill="{fill}" font-weight="{weight}" text-anchor="{anchor}" font-family="{family}">{escape(s)}</text>')

def lines(x, y, arr, size=14, fill=INK, weight="normal", lh=None):
    lh = lh or size + 5
    for i, ln in enumerate(arr):
        if isinstance(ln, tuple):
            s, sz, col, wt = ln
            text(x, y + i * lh, s, sz, col, wt)
        else:
            text(x, y + i * lh, ln, size, fill, weight)

def box(x, y, w, h, fill, stroke, title, body, title_col=INK, body_col=INK, tsize=15, bsize=13.5, badge=None):
    rect(x, y, w, h, fill, stroke)
    if badge:
        rect(x + 10, y + 10, badge[1], 22, stroke, stroke, r=11, sw=0, shadow=False)
        text(x + 10 + badge[1] / 2, y + 25, badge[0], 12, "#ffffff", "bold", "middle")
    text(x + 14, y + 28, title, tsize, title_col, "bold")
    if body:
        lines(x + 14, y + 50, body, bsize, body_col, lh=bsize + 4.5)

def arrow(pts, color=ARROW, dashed=False, marker="arr", width=2.0):
    d = "M " + " L ".join(f"{x},{y}" for x, y in pts)
    da = ' stroke-dasharray="6,4"' if dashed else ''
    add(f'<path d="{d}" fill="none" stroke="{color}" stroke-width="{width}"{da} marker-end="url(#{marker})"/>')

def label(x, y, s, col=ARROW, size=12.5, anchor="middle", bg="#ffffff"):
    tw = len(s) * size * 0.72 + 10
    if anchor == "middle":
        bx = x - tw / 2
    elif anchor == "start":
        bx = x - 4
    else:
        bx = x - tw + 4
    add(f'<rect x="{bx}" y="{y-14}" width="{tw}" height="19" rx="4" fill="{bg}" opacity="0.92"/>')
    text(x, y, s, size, col, "bold", anchor)

def section(x, y, w, title, fill, stroke):
    rect(x, y, w, 34, fill, stroke, r=8, sw=1.2, shadow=False)
    text(x + 12, y + 23, title, 15, stroke, "bold")

add(f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}">')
arrow_defs()
add(f'<rect width="{W}" height="{H}" fill="{BG}"/>')

# Title
text(W / 2, 42, "S5M2X 谷歌 HDR+ 单拍快门 → 机内自动连拍合成 → 成片落盘 流程图", 24, INK, "bold", "middle")
text(W / 2, 68, "拍照拨盘留在单拍 (S)；Photo Style 选 GHDR Fast / GHDR Full → 按一次快门，机内静默连拍 4–6 帧并合成 1 张成片", 14, MUTED, "normal", "middle")

# ============ Section 1: 拍前初始化（左侧栏） ============
sec1x, sec1y = 30, 96
section(sec1x, sec1y, 290, "① 拍前预热（切模式 / 半按快门时）", PURPLE_BG, PURPLE)
p1 = (46, 142, 258, 128)
box(*p1, GRAY_BG, PURPLE, "切到 GHDR 风格时", [
    "preload_curves(): LTM/R2Y 写 SRAM",
    "h1_preheat(): PD26 上电+搬固件",
    "257×u16 曲线缓存，免重复写",
    "原厂曲线快照，退出可还原",
    "已预热，省 ~80–150ms 冷启动",
], MUTED, INK, 14, 12.5)
arrow([(sec1x + 145, 270), (sec1x + 145, 322)], PURPLE, dashed=True, marker="arr-purple")
label(sec1x + 145, 297, "预热完成", PURPLE, 12)

p2 = (46, 322, 258, 92)
box(*p2, GRAY_BG, BORDER, "当前 Photo Style 原始 code", [
    "位于请求/上下文 +0xE27",
    "GHDR Fast = 12 · GHDR Full = 10",
    "保留原厂全部 20 个风格不受影响",
], MUTED, INK, 14, 12.5)

# ============ Section 2: 快门 & 请求拦截（上方主干） ============
sec2x, sec2y = 350, 96
section(sec2x, sec2y, 1100, "② 按下快门（单拍模式 S）→ 请求拦截改写 capture_mode", BLUE_BG, BLUE)

# Start
b_start = (350, 142, 220, 76)
rect(*b_start, BLUE, BLUE)
text(b_start[0] + 15, b_start[1] + 30, "📸 按下快门", 18, "#ffffff", "bold")
text(b_start[0] + 15, b_start[1] + 54, "单拍模式 S · request 构造", 13, "#dbeafe")

# Capture mode initial
b_req = (640, 142, 250, 76)
box(*b_req, GRAY_BG, BLUE, "静照请求结构体 (req)", [
    "capture_mode [+0x124] = 0（单拍）",
    "target_frames [+0x10] = 1",
], INK, INK, 14, 12.5)
arrow([(570, 180), (638, 180)], BLUE)

# Hook box
b_hook = (640, 246, 280, 120)
box(*b_hook, ORANGE_BG, ORANGE, "s5m2x_single_shot_patch_request()", [
    "挂于 +0x84EE88 分发循环之前",
    "style_code = 12 (GHDR Fast)? → 7 / 4帧",
    "style_code = 10 (GHDR Full)? → 7 / 6帧",
    "其他风格原样放行 (capture_mode=0)",
    "写回 [+0x124]=7 与 [+0x10]=4/6",
], ORANGE, INK, 13.5, 12.5, badge=("钩子", 52))
arrow([(765, 218), (765, 244)], ORANGE, marker="arr-orange")

# Branch
D = (1040, 150, 190, 86)
add(f'<polygon points="{D[0]+D[2]/2},{D[1]} {D[0]+D[2]},{D[1]+D[3]/2} {D[0]+D[2]/2},{D[1]+D[3]} {D[0]},{D[1]+D[3]/2}" fill="{ORANGE_BG}" stroke="{ORANGE}" stroke-width="1.8" filter="url(#shadow)"/>')
text(D[0] + D[2] / 2, D[1] + 38, "Photo Style", 14, ORANGE, "bold", "middle")
text(D[0] + D[2] / 2, D[1] + 58, "是 GHDR？", 14, ORANGE, "bold", "middle")
arrow([(890, 180), (1038, 193)], ORANGE)

# No branch -> 原厂单拍
b_orig = (1280, 150, 166, 86)
box(*b_orig, GRAY_BG, BORDER, "否：原样放行", [
    "capture_mode 保持 0",
    "→ sfw_FrontStill_Main",
    "   +0x8C4240 · 单帧",
], INK, INK, 13.5, 12.5)
arrow([(1230, 193), (1278, 193)], GREY if False else MUTED)
label(1254, 182, "非 GHDR", MUTED, 11.5)

# Yes -> dispatch
b_disp = (480, 380, 520, 96)
box(*b_disp, BLUE_BG, BLUE, "静照前端分发循环 +0x84EE88", [
    "ldr w0, [x19, #0x124] → mode = 7 (HRS 自动多帧)",
    "→ +0x84EF34 → launcher +0x8C2840 → HRS 前端 +0x8C2080",
    "（原厂 mode 判据 +0x84EC70: 运行模式 0x501/0x502 → 7）",
], INK, INK, 14, 12.5)
arrow([(1135, 236), (1135, 300), (740, 300), (740, 378)], ORANGE, marker="arr-orange")
label(1240, 284, "是：capture_mode ← 7", ORANGE, 12, bg=BG)
arrow([(1110, 340), (1110, 378)], ARROW)

# Auto burst loop
b_loop = (480, 510, 520, 96)
box(*b_loop, GREEN_BG, GREEN, "HRS 自动多帧前端循环 +0x8C2080", [
    "当前帧 [x19,#0xB8] 从 0 到 总帧数-1 [x19,#0x10]",
    "自动高速连拍 4–6 帧 RAW → DRAM（电子快门优先）",
    "共用底层采帧：+0x8CA2C0 / +0x8A0D40 / +0x8C3F70",
], INK, INK, 14, 12.5)
arrow([(740, 476), (740, 508)], GREEN, marker="arr-green")

# ============ Section 3: 两条引擎路线 ============
sec3y = 632
section(30, sec3y, 700, "③A GHDR Fast（日常 / 逆光）— 流式异步 H2 双 Pipe（推荐）", GREEN_BG, GREEN)
section(750, sec3y, 700, "③B GHDR Full（暗夜 / 大光比）— XM6 CH1 24MP 轻量合成 H1", PURPLE_BG, PURPLE)

# Left path (H2)
lx, lw = 46, 668
h2_1 = (lx, 682, lw, 108)
box(*h2_1, GRAY_BG, GREEN, "stream_begin() 开启流式会话", [
    "tdnr_pipe=0 (Pipe0 IM_3DNR) · rawdev_pipe=1 (Pipe1 显影) · rawdev_async=1",
    "LTM_AUTO → 第 0 帧 16x 亮度统计自动选 L1/L2/L3；skip_redundant_curve_load=1",
    "gyro_shift_fn 可选：IBIS/GyroEIS 位移（零 RAW 读）",
], INK, INK, 14, 12.5)
h2_2 = (lx, 810, lw, 128)
box(*h2_2, GRAY_BG, GREEN, "每落 1 帧立即 stream_push_frame()", [
    "• 第 0 帧：锁定参考帧，仅 1 次 16x 下采样 + 亮度分类 + 缓存参考图",
    "• 第 k 帧：显式 ext_shift_opt → gyro_shift_fn → 否则 16x SAD 粗对齐",
    "• 位移或 SAD 超过阈值 → 剔除坏帧 (frames_rejected)",
    "• 异步提交 IM_3DNR（Pipe0，不阻塞等待）；dst/scratch 乒乓地址交替",
], INK, INK, 14, 12.5)
arrow([(lx + lw / 2, 790), (lx + lw / 2, 808)], GREEN, marker="arr-green")
arrow([(lx + lw / 2, 790), (lx + lw / 2, 808)], GREEN, marker="arr-green")

h2_3 = (lx, 958, lw, 92)
box(*h2_3, GRAY_BG, GREEN, "异步两相等待 & stream_finish()", [
    "若上一轮 IM_3DNR 仍在运行：push/finish 前 tdnr_wait_idle_pub()",
    "IM_3DNR_Get_Tdnrtrg → TDNRTRG==2 (IDLE)；确认 idle → 最终 24MP RAW 地址",
], INK, INK, 14, 12.5)
arrow([(lx + lw / 2, 938), (lx + lw / 2, 956)], GREEN, marker="arr-green")

# Right path (H1)
rx, rw = 766, 668
h1_1 = (rx, 682, rw, 108)
box(*h1_1, GRAY_BG, PURPLE, "HRS 多帧 RAW 全部落入 DRAM", [
    "已预热 PD26 (XM6 CH1) → 跳过冷启动重搬运 (h1_preheated=1)",
    "sfw_FrontHrs_ProcessRaw +0x8C0DC0 → +0x8A5760 / +0x8A4300 构造 ipu_in",
], INK, INK, 14, 12.5)
arrow([(766, 626), (1010, 626), (1010, 660)], PURPLE, marker="arr-purple")

h1_2 = (rx, 810, rw, 128)
box(*h1_2, GRAY_BG, PURPLE, "XM6 CH1（PD26）24MP 轻量合成 · 跳过 96MP 超分", [
    "ulInputRawAdr[0..N-1] = N 帧 RAW 地址 (4–6 帧)",
    "ulOutputRawAdr = 0 (关闭 96MP) · ulOutputSmallRawAdr = 24MP 输出",
    "ucHandHeldModeSW=1 (3 级块匹配+旋转+亚像素) · ucMoveCorrectionSW=1",
    "ucLightweightModeSW=1 · ucCompositeFrame=4/6 → hireso_shot_mid +0x6EEE30",
], INK, INK, 14, 12.5)
arrow([(rx + rw / 2, 790), (rx + rw / 2, 808)], PURPLE, marker="arr-purple")

h1_3 = (rx, 958, rw, 92)
box(*h1_3, GRAY_BG, PURPLE, "等待完成（h1_timeout_ms 默认 3000ms）", [
    "wait_fn 信号量/事件；AUTO 超时 → 自动降级 H2 → 再失败 → 单帧硬件显影",
    "AUTO 选档：L3 夜景→H1，L1/L2 日常→H2（16x 亮度统计）",
], INK, INK, 14, 12.5)
arrow([(rx + rw / 2, 938), (rx + rw / 2, 956)], PURPLE, marker="arr-purple")

# ============ Section 4: 共同后端 ============
sec4y = 1082
section(30, sec4y, 1420, "④ 共同后端：硬件曲线装载（带缓存/快照）→ 离线硬件 ISP rawdev 显影 → 落盘", BLUE_BG, BLUE)
be1 = (46, 1132, 1400, 106)
box(*be1, GRAY_BG, BLUE, "GS 硬件 LTM / R2Y 257×u16 曲线表装载（同 Pipe 同档位命中缓存跳过 SRAM 写入）", [
    "LTM_SET_DEKNEE(pipe, 0, deknee) +0x107AF00 → 0x16A48000    |    LTM_SET_KNEE(pipe, 0, knee) +0x107B170 → 0x16A49000",
    "R2Y_LOAD_CURVE(pipe, ch=0..2, r2y) +0x10AD4A0 → 0x16B6A000（R/G/B 三通道）",
    "退出/切回原厂：s5m2x_hw_hdr_restore_original_curves(pipe) 还原原厂 LTM/R2Y SRAM",
], INK, INK, 14, 12.5)
arrow([(380, 1050), (380, 1130)], GREEN, marker="arr-green")
arrow([(1010, 1050), (1010, 1130)], PURPLE, marker="arr-purple")

be2 = (46, 1268, 1400, 104)
box(*be2, GRAY_BG, BLUE, "rawdev_submit_get_yc +0x849C10（rawdev_async=1 提交即返回，双 Pipe 背靠背）", [
    "req: input_mode=2 (线性 16-bit DRAM Bayer), raw_buf_addr=最终 24MP RAW, stride=0x3200, 6000×4000, 回调对 cb(0x849C44)/ctx(0x849C4C)",
    "硬件离线 ISP (~0.1s): B2R → LTM(0x16240000) → R2Y(0x16300000) → CNR → 编码 → 24MP JPEG + EXIF 写 SD 卡",
], INK, INK, 14, 12.5)
arrow([(746, 1238), (746, 1266)], BLUE)

be3 = (46, 1402, 1400, 86)
add(f'<rect x="{be3[0]}" y="{be3[1]}" width="{be3[2]}" height="{be3[3]}" rx="10" fill="{GREEN_BG}" stroke="{GREEN}" stroke-width="1.5" filter="url(#shadow)"/>')
text(be3[0] + 14, be3[1] + 28, "OSD / 收尾 / 下一张", 14, GREEN, "bold")
lines(be3[0] + 14, be3[1] + 50, [
    "拍完立即显示「已拍完，可放下相机」→ 完成清除；s5m2x_hw_hdr_wait_rawdev() 结清异步显影；恢复取景器可立刻拍下一张；切回原厂风格自动还原 LTM/R2Y 曲线",
], 12.5, INK)
arrow([(746, 1372), (746, 1400)], BLUE)

# ============ Section 5: 分支保护摘要 ============
py = 1520
section(30, py, 1420, "⑤ 分支与保护摘要", GRAY_BG, BORDER)
rows = [
    ("非 GHDR 风格", "style_code 非 10/12", "patch_request 返回 0 原样放行 → 普通单拍 1 帧（100% 原厂）", MUTED),
    ("GHDR Fast", "style_code=12", "mode=7 自动连拍 4 帧 → 流式异步 IM_3DNR（Pipe0）+ 异步 rawdev（Pipe1）", GREEN),
    ("GHDR Full", "style_code=10", "mode=7 自动连拍 6 帧 → 预热 XM6 CH1（PD26）→ hireso_shot_mid 24MP SmallRaw", PURPLE),
    ("AUTO 选档", "job.mode=AUTO", "16x 亮度统计：L3 夜景→H1；L1/L2 日常逆光→H2；超时/失败自动互降，最终单帧保底", BLUE),
    ("H2 坏帧", "位移 > max_shift 或 SAD/px > max_sad", "跳过坏帧；全坏则直接以最锐参考帧送硬件显影（fallback_triggered=1）", ORANGE),
    ("异步显影", "rawdev_async=1", "stream_finish 提交后立返；wait_rawdev() 收尾；下一张连拍可背靠背开始", BLUE),
    ("曲线污染", "退出 GHDR / 切回原厂", "s5m2x_hw_hdr_restore_original_curves(pipe) 还原原厂 LTM/R2Y SRAM", RED),
]
y = py + 46
for name, cond, act, col in rows:
    text(52, y + 16, name, 13.5, col, "bold")
    text(190, y + 16, cond, 13, MUTED)
    text(470, y + 16, act, 13, INK)
    y += 30

# Footer
text(W / 2, H - 22, "状态：20/20 Mock 单测通过 · s5m2x_hw_hdr_rtos.bin 16 KB (AArch64 freestanding, +0x0 入口表 S5M2XHDR) · 待 QEMU/真机接线验证（+0x84EE88 前挂入 patch_request）", 12.5, MUTED, "normal", "middle")

add('</svg>')

svg_path = Path(__file__).resolve().with_name("shutter_flow.svg")
svg_path.write_text("\n".join(out), encoding="utf-8")
print(f"Wrote {svg_path} ({svg_path.stat().st_size} bytes, {W}x{H})")
print("Convert to PNG:")
print(f"  rsvg-convert -w {W*2} -h {H*2} -o {svg_path.with_suffix('.png')} {svg_path}")
