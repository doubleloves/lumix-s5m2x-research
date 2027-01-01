#!/usr/bin/env python3
"""Render the four-layer v6 view (routing + L15 GND / L16 3V3 / L2 GND pours)."""
import json
from pathlib import Path

from PIL import Image, ImageDraw

from v6_pour_area import flatten

HERE = Path(__file__).resolve().parent
PROJECT = HERE.parents[1]
AUDIT = HERE.parent
g = json.loads((AUDIT / 'v6_geometry.json').read_text())
d = json.loads((AUDIT / 'v6_routed.json').read_text())
S = 0.8
W, H = int(d['board']['width'] * S), int(d['board']['height'] * S)
colors = {1: (230, 70, 70), 15: (60, 200, 110), 16: (240, 190, 60), 2: (80, 130, 240)}
fillcols = {15: (27, 71, 47), 16: (74, 61, 22), 2: (28, 42, 57)}
names = {1: 'Top L1', 15: 'Inner1 L15 · GND pour', 16: 'Inner2 L16 · 3V3 pour',
         2: 'Bottom L2 · GND pour + signals'}

# --- read pour fill polygons from the final EDA PCB (records occur POUR/POURED in order) ---
s = (PROJECT / '02_EDA工程_project' / 'nand_reader_v6' / 'pcb' / 'PCB1.epcb2').read_text()
pours, poured = [], []
for line in s.splitlines():
    if '||' not in line:
        continue
    try:
        head = json.loads(line.split('||', 1)[0])
        body = json.loads(line.split('||', 1)[1].strip().rstrip('|'))
    except Exception:
        continue
    if head.get('type') == 'POUR':
        pours.append(body)
    elif head.get('type') == 'POURED':
        poured.append(body)

fills_by_layer = {15: [], 16: [], 2: []}
for p, r in zip(pours, poured):
    ly = p['layerId']
    for f in r['pourFill']:
        fills_by_layer.setdefault(ly, []).append(f['path'])

pads = []
for f in g['footprints']:
    for p in f['pads']:
        x, y = p['boardAt']; w, h = p['width'], p['height']
        pads.append((x, y, w, h))

imgs = []
for ly in (1, 15, 16, 2):
    im = Image.new('RGB', (W, H), (16, 16, 16)); dr = ImageDraw.Draw(im)
    for rings in fills_by_layer.get(ly, []):
        outer = [(x * 10 * S, y * 10 * S) for x, y in flatten(rings[0])]
        dr.polygon(outer, fill=fillcols[ly])
        for ring in rings[1:]:
            hole = [(x * 10 * S, y * 10 * S) for x, y in flatten(ring)]
            dr.polygon(hole, fill=(16, 16, 16))
    for x, y, w, h in pads:
        dr.rectangle([(x - w / 2) * S, (y - h / 2) * S, (x + w / 2) * S, (y + h / 2) * S],
                     outline=(80, 80, 80), width=1)
    for t in d['pcb']['tracks']:
        if t['layer'] != ly:
            continue
        dr.line([(p[0] * S, p[1] * S) for p in t['points']], fill=colors[ly],
                width=max(2, round(t['width'] * S)), joint='curve')
    for v in d['pcb']['vias']:
        x, y = v['at'][0] * S, v['at'][1] * S; r = 7 * S
        dr.ellipse([x - r, y - r, x + r, y + r], fill=(230, 230, 230), outline=(0, 0, 0))
        dr.ellipse([x - r * .5, y - r * .5, x + r * .5, y + r * .5], fill=(40, 40, 40))
    dr.text((12, 8), names[ly], fill=(255, 255, 255)); imgs.append(im)

comp = Image.new('RGB', (W * 2 + 20, H * 2 + 20), (0, 0, 0))
for i, im in enumerate(imgs):
    comp.paste(im, ((i % 2) * (W + 20), (i // 2) * (H + 20)))
out = PROJECT / '03_预览图_preview' / 'layers_4up.png'
comp.save(out)
print('layers_4up', comp.size, out)
