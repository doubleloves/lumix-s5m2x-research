#!/usr/bin/env python3
"""Summarize the post-build EDA pours from the v6 PCB + re-exported Gerber.

Works from the numbered delivery layout:
  04_.../scripts/v6_postpour_state.py
  02_EDA工程_project/nand_reader_v6/pcb/PCB1.epcb2
  01_投版制造_manufacturing/NAND_RAW_READER_v6_Gerber.zip
"""
import json, re, zipfile
from pathlib import Path
from v6_pour_area import flatten, area

HERE = Path(__file__).resolve().parent
PROJECT = HERE.parents[1]
PCB = PROJECT / '02_EDA工程_project' / 'nand_reader_v6' / 'pcb' / 'PCB1.epcb2'
GERBER = PROJECT / '01_投版制造_manufacturing' / 'NAND_RAW_READER_v6_Gerber.zip'
BOARD_AREA = round(54.864 * 53.34, 1)


def read_records(path):
    rows = []
    for line in path.read_text(encoding='utf-8').splitlines():
        if '||' not in line:
            continue
        try:
            head = json.loads(line.split('||', 1)[0])
            body = json.loads(line.split('||', 1)[1].strip().rstrip('|'))
        except Exception:
            continue
        rows.append((head.get('type'), body))
    return rows


rows = read_records(PCB)
pours = [(d['name'], d['netName'], d['layerId'], d['keepIsland'],
          d.get('pourType')) for typ, d in rows if typ == 'POUR']
poured = [d for typ, d in rows if typ == 'POURED']
assert len(pours) == len(poured), (len(pours), len(poured))

out = {'pours': [], 'fills': []}
for (name, net, layer, keep, ptype), r in zip(pours, poured):
    out['pours'].append({'net': net, 'layer': layer, 'name': name,
                         'keepIsland': keep, 'pourType': ptype})
    vals = []
    ring_counts = []
    for f in r['pourFill']:
        ars = [area(flatten(ring)) for ring in f['path']]
        net_area = abs(ars[0]) - sum(abs(a) for a in ars[1:])
        vals.append(round(net_area * 0.254 * 0.254, 2))
        ring_counts.append(len(f['path']))
    total = round(sum(vals), 2)
    out['fills'].append({'net': net, 'layer': layer, 'name': name,
                         'islands': len(vals), 'rings_each': ring_counts,
                         'areas_mm2_each': vals, 'area_mm2': total,
                         'coverage_pct': round(total / BOARD_AREA * 100, 2)})

by_name = {f['name']: f for f in out['fills']}
gnd15 = by_name['GND_L15']
v33 = by_name['3V3_L16']
gnd2 = by_name['GND_L2']
out['board_area_mm2'] = BOARD_AREA
out['gnd_l15_fills'] = gnd15['islands']
out['gnd_l15_area_mm2'] = gnd15['area_mm2']
out['gnd_l15_coverage_pct'] = gnd15['coverage_pct']
out['v33_fills'] = v33['islands']
out['v33_area_mm2'] = v33['area_mm2']
out['v33_coverage_pct'] = v33['coverage_pct']
out['gnd_l2_fills'] = gnd2['islands']
out['gnd_l2_area_mm2'] = gnd2['area_mm2']
out['gnd_l2_coverage_pct'] = gnd2['coverage_pct']
out['gnd_fills_total'] = gnd15['islands'] + gnd2['islands']
out['gnd_area_mm2_total'] = round(gnd15['area_mm2'] + gnd2['area_mm2'], 2)
out['eda_lines'] = sum(1 for typ, _ in rows if typ == 'LINE')
out['eda_vias'] = sum(1 for typ, _ in rows if typ == 'VIA')
out['eda_polylines'] = len(json.loads(
    (HERE.parent / 'v6_routed.json').read_text())['pcb']['tracks'])
out['power'] = {
    '3V3': 'single L16 pour; 4 NAND data tracks (D3/D5/D6/D7) on L16; no 3V3 trace tree',
    'GND': 'single L15 pour (0 signal tracks); plus L2 GND return pour (4 islands, each connected to >=1 GND via) added in review fix',
}
out['pour_rect'] = 'inset 20 mil: x 20..2140, y 20..2080'

z = zipfile.ZipFile(GERBER)


def drill_counts(name):
    t = z.read(name).decode('utf-8', 'ignore')
    sizes, cur, cnt = {}, None, {}
    for ln in t.splitlines():
        m = re.match(r'T(\d+)C([\d.]+)', ln)
        if m:
            sizes[m.group(1)] = float(m.group(2)); continue
        m = re.match(r'^T(\d+)$', ln)
        if m:
            cur = m.group(1); continue
        if ln.startswith('X') and cur in sizes:
            cnt[str(sizes[cur])] = cnt.get(str(sizes[cur]), 0) + 1
    return cnt


out['drill_pth_through'] = drill_counts('Drill_PTH_Through.DRL')
out['drill_via'] = drill_counts('Drill_PTH_Through_Via.DRL') if 'Drill_PTH_Through_Via.DRL' in z.namelist() else {}
out['gerber_entries'] = z.namelist()
json.dump(out, open(HERE.parent / 'v6_postpour_state.json', 'w'), ensure_ascii=False, indent=2)
print(json.dumps(out, ensure_ascii=False, indent=1)[:3000])
