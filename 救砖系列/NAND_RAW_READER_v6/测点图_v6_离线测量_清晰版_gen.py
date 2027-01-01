#!/usr/bin/env python3
"""Clean measurement-pair chart: one signal per row, probe A -> probe B."""
from PIL import Image, ImageDraw, ImageFont
import json

V6 = '<workdir>/pcb/NAND_RAW_READER_v6'
geo = json.load(open(V6 + '/04_设计源文件与审计_design_audit/v6_geometry.json'))
fp = {f['ref']: f for f in geo['footprints']}
im = Image.open(V6 + '/03_预览图_preview/pcb.png').convert('RGB')
W, H = im.size
OX, OY = 173.0, 20.0
SX = (1340.0 - 173.0) / 2160.0
SY = (1155.0 - 20.0) / 2100.0
def px(bx, by): return (OX + bx * SX, OY + by * SY)
def pad(ref, num):
    for p in fp[ref]['pads']:
        if str(p['num']) == str(num): return px(*p['boardAt'])
    raise KeyError((ref, num))

FONT = '/System/Library/Fonts/Hiragino Sans GB.ttc'
f12 = ImageFont.truetype(FONT, 12)
f14 = ImageFont.truetype(FONT, 14)
f16 = ImageFont.truetype(FONT, 16)
f20 = ImageFont.truetype(FONT, 20)

# signal rows: name, U2 ball, R ref, U1 phys pin
ROWS = [
 ('D0','G3','R1','5'), ('D1','H3','R2','6'), ('D2','J3','R3','7'), ('D3','J4','R4','10'),
 ('D4','J5','R5','12'), ('D5','H6','R6','15'), ('D6','J6','R7','16'), ('D7','H7','R8','19'),
 ('CLE','C4','R9','9'), ('ALE','B3','R10','2'), ('CE#','B5','R11','11'), ('WE#','B6','R12','14'),
 ('RE#','C3','R13','4'), ('RY/BY#','B7','R14','17'), ('WP#','B2','R15','1'),
]

# ---------- build a taller canvas: image on top, schematic rows below ----------
ROWH = 46
TOP = H + 8
ROWS_Y0 = TOP + 120
SCH_H = 70 + 15 * ROWH + 420   # room for pull / power / notes
out = Image.new('RGB', (W, H + 8 + 120 + 15*ROWH + 420), (10, 10, 14))
out.paste(im, (0, 0))
d = ImageDraw.Draw(out)

# ---------- markers on the real PCB preview ----------
# power points
for pt, lab, col in ((pad('U2','G7'), '3V3 G7', (255,60,60)), (pad('U2','B4'), 'GND B4', (120,120,255))):
    d.ellipse([pt[0]-7, pt[1]-7, pt[0]+7, pt[1]+7], outline=col, width=3)
    d.text((pt[0]+9, pt[1]-18 if lab.startswith('3V3') else pt[1]+4), lab, fill=(255,255,255), font=f14)
# mark U2 signal pads & labels (thin leaders to right margin)
for name, ball, ref, u1pin in ROWS:
    bx, by = pad('U2', ball)
    d.ellipse([bx-3, by-3, bx+3, by+3], outline=(255,220,0), width=1)
# R markers on image
for name, ball, ref, u1pin in ROWS:
    rx, ry = pad(ref, '2'); d.ellipse([rx-3, ry-3, rx+3, ry+3], fill=(255,220,0))
    rx, ry = pad(ref, '1'); d.ellipse([rx-3, ry-3, rx+3, ry+3], fill=(0,220,255))
# pull & power resistors on image
for ref, col in (('R16',(160,255,120)),('R17',(160,255,120)),('R18',(160,255,120)),('R19',(160,255,120)),('R20',(160,255,120)),('R21',(160,255,120)),('R22',(160,255,120))):
    x, y = pad(ref, '1'); d.ellipse([x-4,y-4,x+4,y+4], fill=col)
    x, y = pad(ref, '2'); d.ellipse([x-4,y-4,x+4,y+4], fill=col)
d.text((OX+20, H-24), '上图：PCB 预览（黄点=U2 焊盘，黄/青点=串阻两侧，绿点=上下拉电阻）', fill=(200,200,200), font=f14)

# ---------- schematic rows ----------
y = TOP
d.text((16, y), '一、15 条信号线（逐行量：左端 U2 球 - 中端串阻 pin2 通断；中端 pin1 - 右端 U1 脚 通断）', fill=(255,255,255), font=f16)
y += 26
# column headers
d.text((40, y), '信号', fill=(180,180,180), font=f14)
d.text((120, y), 'U2 球', fill=(180,180,180), font=f14)
d.text((300, y), '串阻(33Ω)', fill=(180,180,180), font=f14)
d.text((560, y), 'U1 脚号', fill=(180,180,180), font=f14)
d.text((700, y), '测量', fill=(180,180,180), font=f14)
y += 24
for i, (name, ball, ref, u1pin) in enumerate(ROWS):
    ry = y + i * ROWH
    d.text((40, ry), name, fill=(255,255,255), font=f16)
    d.text((120, ry), ball, fill=(255,220,0), font=f16)
    # wire from ball to resistor
    d.line([(170, ry+8), (270, ry+8)], fill=(255,220,0), width=2)
    d.ellipse([166, ry+4, 174, ry+12], fill=(255,220,0))
    d.rectangle([270, ry+1, 330, ry+17], fill=(255,220,0), outline=(0,0,0))
    d.text((274, ry-2), ref, fill=(20,20,20), font=f14)
    d.text((340, ry), 'pin2 通断', fill=(255,220,0), font=f14)
    # wire from resistor to U1
    d.line([(430, ry+8), (540, ry+8)], fill=(0,220,255), width=2)
    d.ellipse([536, ry+4, 544, ry+12], fill=(0,220,255))
    d.text((548, ry), 'U1.%s' % u1pin, fill=(0,220,255), font=f16)
    d.text((640, ry), 'pin1 - U1.%s 通断' % u1pin, fill=(0,220,255), font=f14)
    # right notes column: expected net
    d.text((880, ry), '- NAND_%s' % name.replace('#','').replace('/',''), fill=(150,150,150), font=f12)

y = y + 15 * ROWH + 14
d.text((16, y), '二、电源 & 上/下拉电阻（绿色点：电阻两端 pin1 - pin2，电阻档量阻值）', fill=(255,255,255), font=f16)
y += 26
pulls = [
 ('R17','10 kΩ','CE# - 3V3','上拉'), ('R18','10 kΩ','WE# - 3V3','上拉'), ('R19','10 kΩ','RE# - 3V3','上拉'),
 ('R16','4.7 kΩ','RY/BY# - 3V3','上拉'), ('R20','10 kΩ','CLE - GND','下拉'), ('R21','10 kΩ','ALE - GND','下拉'),
 ('R22','10 kΩ','WP# - GND','下拉'),
]
for i, (ref, val, desc, kind) in enumerate(pulls):
    cx = 30 + (i % 4) * 350
    cy = y + (i // 4) * 46
    col = (160,255,120) if kind=='上拉' else (255,150,80)
    d.rectangle([cx, cy+2, cx+26, cy+18], fill=col, outline=(0,0,0))
    d.text((cx+34, cy-2), '%s = %s' % (ref, val), fill=(255,255,255), font=f16)
    d.text((cx+160, cy), desc + '  ' + kind, fill=(200,200,200), font=f14)
y += 92

d.text((16, y), '三、电源（二极管档，黑红表笔任一方向均不应蜂鸣/短路）', fill=(255,255,255), font=f16)
y += 26
d.rectangle([30, y+2, 56, y+18], fill=(255,60,60))
d.text((66, y-2), 'U2.G7 (3V3) - U2.B4 (GND)   以及  U1.36 (3V3) - 任意 GND 脚；值应 >0.3V（二极管档读数）', fill=(255,255,255), font=f16)
y += 30
d.text((16, y), '四、电源通路（通断档）：U1.36 - U2.G7 / U2.H5 应通；U2.B4 / J2 / J7 - GND 应通', fill=(255,255,255), font=f16)
y += 30
d.text((16, y), '五、上拉/下拉端子（通断档）：R17/R18/R19/R16 pin2 - 3V3 应通；R20/R21/R22 pin2 - GND 应通', fill=(255,255,255), font=f16)
y += 30
d.text((16, y), '提示：JP1 不插跳线帽；R1–R15 两侧标注 pin1=MCU 侧、pin2=NAND 侧；表笔要细（0.8 mm 球距），滑到邻球会短路。', fill=(255,230,120), font=f14)

out.save(V6 + '/测点图_v6_离线测量_清晰版.png')
print('saved', out.size)
