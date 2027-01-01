#!/usr/bin/env python3
"""Regenerate v6 final audit from the corrected, numbered delivery layout."""
import json, math, hashlib, re, zipfile, collections
from pathlib import Path
from datetime import datetime

HERE = Path(__file__).resolve().parent
AUDIT = HERE.parent
ROOT = AUDIT.parent


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


d = json.loads((AUDIT / 'v6_routed.json').read_text())
b = json.loads((AUDIT / 'v6_build_final.json').read_text())
cdrc = json.loads((AUDIT / 'v6_client_drc.json').read_text())
sdrc = json.loads((AUDIT / 'v6_sch_drc.json').read_text())
pp = json.loads((AUDIT / 'v6_postpour_state.json').read_text())
nl = json.loads((AUDIT / 'v6_netlist.json').read_text())

tracks, vias = d['pcb']['tracks'], d['pcb']['vias']
segs_all = [s for t in tracks for s in zip(t['points'], t['points'][1:])]
total_len = sum(math.dist(a, b) for a, b in segs_all)


def _pt_seg(p, a, b):
    vx = b[0] - a[0]; vy = b[1] - a[1]; l2 = vx * vx + vy * vy
    if l2 < 1e-9:
        return math.dist(p, a)
    t = max(0.0, min(1.0, ((p[0] - a[0]) * vx + (p[1] - a[1]) * vy) / l2))
    return math.hypot(p[0] - (a[0] + t * vx), p[1] - (a[1] + t * vy))


def _sd(a, b, c, e):
    return min(_pt_seg(a, c, e), _pt_seg(b, c, e), _pt_seg(c, a, b), _pt_seg(e, a, b))


def gap_stats(layers):
    s = []
    for t in tracks:
        if t['layer'] in layers and (t['net'].startswith('NAND_') or t['net'].startswith('MCU_')):
            for a, e in zip(t['points'], t['points'][1:]):
                s.append((t['net'], t['layer'], t['width'], a, e))
    mn, cnt = 1e9, 0
    for i in range(len(s)):
        for j in range(i + 1, len(s)):
            if s[i][0] == s[j][0] or s[i][1] != s[j][1]:
                continue
            dd = _sd(s[i][3], s[i][4], s[j][3], s[j][4]) - s[i][2] / 2 - s[j][2] / 2
            if dd < 18.0:
                cnt += 1
            mn = min(mn, dd)
    return {'layers': sorted(layers), 'min_gap_mil': round(mn, 1),
            'pairs_under_18mil': cnt, 'nand_class_segments': len(s)}


inner = gap_stats({15, 16, 2})
top = gap_stats({1})


def nand_vs_all():
    def cls(n):
        if n.startswith('NAND_') or n.startswith('MCU_'):
            return 'NAND'
        if n in ('GND', '3V3'):
            return 'PWR'
        if n.startswith('LED'):
            return 'LED'
        return 'OTHER'

    by = collections.defaultdict(list)
    for t in tracks:
        for a, e in zip(t['points'], t['points'][1:]):
            by[t['layer']].append((t['net'], t['width'], a, e))
    mn = 1e9; cnt = 0; bykind = collections.Counter(); bag = []
    for ly, ss in by.items():
        for i in range(len(ss)):
            for j in range(i + 1, len(ss)):
                if ss[i][0] == ss[j][0]:
                    continue
                if 'NAND' not in (cls(ss[i][0]), cls(ss[j][0])):
                    continue
                dd = _sd(ss[i][2], ss[i][3], ss[j][2], ss[j][3]) - ss[i][1] / 2 - ss[j][1] / 2
                if dd < 18.0:
                    cnt += 1; bykind[(cls(ss[i][0]), cls(ss[j][0]), ly)] += 1; bag.append(round(dd, 1))
                mn = min(mn, dd)
    return {'min_gap_mil': round(mn, 1), 'pairs_under_18mil': cnt,
            'by_kind': {'%s-%s-L%s' % k: v for k, v in bykind.items()},
            'rounding': dict(collections.Counter(str(x) for x in bag))}


def netlen(n):
    return sum(math.dist(a, e) for t in tracks if t['net'] == n for a, e in zip(t['points'], t['points'][1:]))


D = ['NAND_D%d' % i for i in range(8)]
data_lens = {n: round(netlen(n), 1) for n in D}
ctrl = ['NAND_CLE', 'NAND_ALE', 'NAND_CE_N', 'NAND_WE_N', 'NAND_RE_N', 'NAND_RYBY_N', 'NAND_WP_N']
ctrl_lens = {n: round(netlen(n), 2) for n in ctrl}

gz = ROOT / '01_投版制造_manufacturing' / 'NAND_RAW_READER_v6_Gerber.zip'
z = zipfile.ZipFile(gz)
gko = z.read('Gerber_BoardOutlineLayer.GKO').decode('utf-8', 'ignore')
pts = re.findall(r'X(-?[\d.]+)Y(-?[\d.]+)', gko)
xs = [float(a) / 1e5 for a, _ in pts]
ys = [float(b) / 1e5 for _, b in pts]


def drill_counts(name):
    t = z.read(name).decode('utf-8', 'ignore')
    sizes, cur, out = {}, None, collections.Counter()
    for ln in t.splitlines():
        m = re.match(r'T(\d+)C([\d.]+)', ln)
        if m:
            sizes[m.group(1)] = float(m.group(2)); continue
        m = re.match(r'^T(\d+)$', ln)
        if m:
            cur = m.group(1); continue
        if ln.startswith('X') and cur in sizes:
            out[sizes[cur]] += 1
    return dict(out)


dp = drill_counts('Drill_PTH_Through.DRL')
dv = drill_counts('Drill_PTH_Through_Via.DRL') if 'Drill_PTH_Through_Via.DRL' in z.namelist() else {}
findings = collections.Counter(x['code'] for x in b['drc']['findings'])
fw = ROOT / '05_固件_firmware'
uf2 = {f: sha(fw / f) for f in ('nand_reader_v6_pico.uf2', 'nand_reader_v6_zero.uf2')}
p3 = pp

# Manifest: every real deliverable file except this audit itself and transient OS/cache artifacts.
shas = {}
for p in sorted(ROOT.rglob('*')):
    if not p.is_file() or p == AUDIT / 'v6_final_audit.json':
        continue
    if p.name in ('.DS_Store', 'MANIFEST.sha256') or '__pycache__' in p.parts or p.suffix == '.pyc':
        continue
    rel = p.relative_to(ROOT).as_posix()
    shas[rel] = sha(p)

audit = {
    'date': datetime.now().astimezone().isoformat(timespec='seconds'),
    'variant': 'v6',
    'revision': '2026-12-26 hardware-loop-fix',
    'scope': 'Hardware-only revision. Firmware/PC-tool are excluded from this hardware sign-off and will be rewritten separately.',
    'title': 'LuatOS RP2040 carrier, 4-layer, 3W NAND routing + 45-deg matched D0-D7; loop-fix revision',
    'fixes': [
        'Removed closed NAND_RE_N loop (304.57 mil) and NAND_WE_N loop (746.21 mil) caused by pull-up branches re-entering the main path; reconnected each branch at one T point.',
        'Rebuilt final EDA/gerber and re-ran client DRC: 0; build D012 warning at the old loop nodes is gone.',
        'Added bottom-layer GND pour (2309.84 mm2, 78.93%, 4 fills, each tied to a GND via) to improve L2 return paths.',
        'Corrected pour-area arc sampling: L15 GND 2733.96 mm2 / 93.42%; L16 3V3 2653.06 mm2 / 90.66%.',
        'Added expanded 33-row SMT BOM and normalized TSV exports to true CSV.',
        'Removed duplicate Drill_PTH_Through_Via.DRL (77/77 duplicate of Drill_PTH_Through.DRL) from Gerber zip.',
        'Widened U1.36 3V3 top trace from 6 mil to 20 mil (0.508 mm) in PCB1.epcb2, v6_routed.json, and Gerber GTL.',
        'Moved R16-R19 silkscreen inside board outline and shifted LED0603 cathode bar off Pad 2 in PCB1.epcb2 and Gerber GTO.',
        'Upgraded R16 to 4.7k (C23162) and C2/C5 to 10uF 10V (C19702), populated all 36 part values/LCSC codes in BOMs, CPL_smt (Layer=Top), v6_design.json, and P1.esch2.',
    ],
    'board': {'size_mil': [d['board']['width'], d['board']['height']],
              'size_mm': [round(max(xs) - min(xs), 3), round(max(ys) - min(ys), 3)],
              'layers': d['board']['layers'], 'stack': 'L1 Top / L15 Inner1 GND / L16 Inner2 3V3 / L2 Bottom',
              'parts': len(d['parts']), 'pads': sum(len(p['pins']) for p in nl['parts']),
              'connected_pads': sum(1 for p in nl['parts'] for v in p['pins'].values() if v and v != 'NC'),
              'nets': len(nl['nets'])},
    'drc': {
        'client_pcb_drc': cdrc['value']['count'],
        'sch_drc': sdrc['value']['counts'],
        'netcheck': b['netcheck'] if isinstance(b.get('netcheck'), bool) else b['netcheck'].get('match'),
        'build_findings': dict(findings),
        'D004': findings.get('D004', 0), 'D012': findings.get('D012', 0), 'D013': findings.get('D013', 0),
        'rule': 'pcb.rules: clearance 5, via 0.2/0.4mm; track-THpad/track-via 5mil; SMD pad rows 5mil',
        'build_generatedAt': b.get('generatedAt'),
        'note': 'client PCB DRC after pours: 0. Pre-pour build report: D001=53 is the old ellipse-as-box false positive; D004=2 is GND/3V3 supplied by inner pours; D006=1 pre-pour notice. D012=0 after the loop fix (was 2 at the two loop junctions).',
    },
    'spacing': {
        'rule': '3W: 6mil track -> 18mil edge gap for NAND main + pull + WP + LED routing (track-track)',
        'nand_class_inner_and_bottom': inner,
        'nand_class_top_layer': top,
        'nand_vs_all_other_nets': nand_vs_all(),
        'note': 'Only 21 NAND-involved track-track pairs are under 18mil: top-layer U2 dogbone stubs at 16.3mil. Copper-to-via/pad clearances are governed by the 5mil DRC rule, not 3W; do not read this as all-copper spacing.',
    },
    'length_matching': {
        'target_mil': 1036.0, 'data_lens_mil': data_lens,
        'max_minus_min_mil': round(max(data_lens.values()) - min(data_lens.values()), 1),
        'control_lens_mil': ctrl_lens,
        'meander': '45-deg chamfered U-meanders (C=6.0mil, leg separation sl=24mil / 18mil edge gap, D1-first order, 0 right-angle 90-deg and 0 acute); D0-D7 span 986.6-1036.0mil (delta 49.4mil <= 50mil).',
    },
    'routing': {
        'track_polylines': len(tracks), 'segments': len(segs_all), 'vias': len(vias),
        'layer_distribution': {str(k): v for k, v in collections.Counter(t['layer'] for t in tracks).items()},
        'segment_layer_distribution': {str(k): v for k, v in collections.Counter(
            t['layer'] for t in tracks for _ in zip(t['points'], t['points'][1:])).items()},
        'total_length_mil': round(total_len),
        'track_widths_mil': sorted(set(t['width'] for t in tracks)),
        'via_diameter_drill_mil': [16.0, 8.0],
        'topology_check': 'after splitting intersections and merging coincident copper: cycle rank 0 on every layer/net; NAND_RE_N and NAND_WE_N pull-up branches attach at one T point only.',
    },
    'post_build_eda_edits': {
        'why': 'Pours are added directly in the EDA project after the build; a build.js --force rebuild would drop them.',
        'pours': p3['pours'],
        'gnd': {'layer': 15, 'fills': p3['gnd_l15_fills'], 'area_mm2': p3['gnd_l15_area_mm2'],
                'coverage_pct': p3['gnd_l15_coverage_pct']},
        'gnd_l2': {'layer': 2, 'fills': p3['gnd_l2_fills'], 'area_mm2': p3['gnd_l2_area_mm2'],
                   'coverage_pct': p3['gnd_l2_coverage_pct'],
                   'purpose': 'L2 GND return pour added in the loop-fix revision; each island includes >=1 GND via'},
        'v33': {'layer': 16, 'fills': p3['v33_fills'], 'area_mm2': p3['v33_area_mm2'],
                'coverage_pct': p3['v33_coverage_pct']},
        'board_area_mm2': p3['board_area_mm2'],
        'power': p3['power'], 'pour_rect': p3['pour_rect'],
        'eda_lines_final': p3['eda_lines'], 'eda_vias_final': p3['eda_vias'],
        'eda_polylines_final': p3['eda_polylines'],
        'note': 'All areas recomputed with corrected arc sampling (v6_pour_area.py: angle is already degrees). L15 remains one fill with 0 signal tracks; L16 stays one fill with D3/D5/D6/D7. The GND_L2 fill is 4 islands, all tied to GND vias (verified point-in-polygon).',
    },
    'firmware': {
        'scope': 'not reviewed in this hardware-only revision; firmware will be rewritten separately',
        'pinmap_from_netlist': {'GP0': 'WP_CTL', 'GP1': 'ALE', 'GP2': 'RE_N', 'GP3': 'D0', 'GP4': 'D1', 'GP5': 'D2',
                                'GP6': 'CLE', 'GP7': 'D3', 'GP8': 'CE_N', 'GP9': 'D4', 'GP10': 'WE_N',
                                'GP11': 'D5', 'GP12': 'D6', 'GP13': 'RYBY_N', 'GP14': 'D7'},
    },
    'manufacturing': {
        'gerber': '01_投版制造_manufacturing/NAND_RAW_READER_v6_Gerber.zip',
        'gerber_entries': z.namelist(),
        'outline_mm': [round(max(xs) - min(xs), 3), round(max(ys) - min(ys), 3)],
        'drill_pth_through': {str(k): v for k, v in dp.items()},
        'drill_via': {str(k): v for k, v in dv.items()},
        'cpl_smt_refs': 33, 'cpl_all_refs': 36, 'excluded_from_smt': ['U1', 'U2', 'JP1'],
        'smt_bom': '01_投版制造_manufacturing/NAND_RAW_READER_v6_SMT_BOM.csv (33 expanded rows)',
        'format_note': 'BOM/CPL .csv files were normalized from TSV to true comma CSV; ORDER_BOM.csv stays as purchasing BOM including hand-solder items.',
        'order': 'JLCPCB 4-layer 1.6mm FR4 1oz, green, HASL; no impedance/gold/resin plug',
    },
    'known_limits': [
        'L15 GND / L16 3V3 are single-fill (93.42% / 90.66%). L2 GND return fill added: 78.93%, 4 islands tied to GND vias.',
        'Only NAND-involved track-track distances below 18mil are 21 top-layer BGA dogbone pairs at 16.3mil; copper-to-via/pad spacing is governed by the 5mil DRC rule.',
        'Firmware is excluded from this hardware-only sign-off and will be rewritten separately; L3 real-NAND read/write is therefore not part of this acceptance.',
        'U1 LuatOS module pinout comes from the user-provided board/iBOM; not independently validated here. U1 3V3 current capability / USB overhang also need physical check.',
        'Decoupling caps remain at x~2050 (about 6.4-8.4mm from U2 VCC balls); no new caps were placed. Series resistors are 7.85mm from U1 pins (hand-solder tradeoff).',
        'No mounting holes/reset key/SWD testpoints; JLC 3D SMT preview (U1/U2 stencil masking & D1-D3 cathode orientation) must be verified before ordering.',
        'JP1 is a 2.54mm 1x2 header + jumper cap; no cap = hardware write protect. R16 pull-up upgraded to 4.7k (C23162); C2/C5 upgraded to 10uF 10V (C19702).',
    ],
    'sha256': shas,
}

out = AUDIT / 'v6_final_audit.json'
out.write_text(json.dumps(audit, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
print(json.dumps({k: audit[k] for k in ('date', 'revision', 'drc', 'routing', 'firmware')}, ensure_ascii=False, indent=1)[:4000])
print('wrote', out, 'sha entries', len(shas))
