#!/usr/bin/env python3
"""v4 router (LuatOS RP2040 carrier, 1960x2100 mil).
Adapts the v3 A* router. Signal path:
  U1 pin --direct top track--> R pin1 ; R pin2 --> via C --> A* (16/15/2/1) --> BGA via
Power: 3V3 and GND vias connected by nearest-neighbour A* trees.
WP:  R15.2 -> JP1.1 ; JP1.2 -> R22/U2.B2
LEDs: U1 GP16/17/18 -> via -> A* -> via -> Rx.1 -> direct -> LED anode ; LED cathode -> GND via.
"""
import json, math, random, time, sys
from pathlib import Path
import route_astar as R

HERE = Path(__file__).resolve().parent
R.W = 1960.0; R.H = 2100.0
R.NX = int(R.W / R.STEP) + 1; R.NY = int(R.H / R.STEP) + 1
import numpy as np
R.XS = np.arange(R.NX, dtype=np.float32) * R.STEP
R.YS = np.arange(R.NY, dtype=np.float32) * R.STEP
R.X, R.Y = np.meshgrid(R.XS, R.YS)
R.CLEAR = 6.0
R.EDGE = 15.0

def _th_v4(geom, layer, w, clearance):
    out = []
    for f in geom['footprints']:
        for p in f['pads']:
            if p.get('layer') == 12 or p.get('hole'):
                out.append((p['net'], p['boardAt'][0], p['boardAt'][1], p['width'], p['height']))
    return out
R.through_holes = _th_v4

_orig_blocks = R.blocks_for
def _blocks_v4(net, layer, design, geom, width, clearance, exclude_vias=()):
    m = _orig_blocks(net, layer, design, geom, width, clearance, exclude_vias)
    hw = width / 2.0
    for f in geom['footprints']:
        for p in f['pads']:
            pl = p.get('layer')
            if pl == 12 or p.get('hole'):
                continue
            if pl != layer:
                continue
            if p['net'] == net:
                continue
            cx, cy = p['boardAt']
            ex = p['width'] / 2.0 + hw + clearance
            ey = p['height'] / 2.0 + hw + clearance
            m |= (np.abs(R.X - cx) < ex) & (np.abs(R.Y - cy) < ey)
    return m
R.blocks_for = _blocks_v4

GEOM = json.loads((HERE / 'v6_geometry.json').read_text())
BV = json.loads((HERE / 'v6_bga_vias.json').read_text())
FP = {f['ref']: f for f in GEOM['footprints']}

def pad(ref, num):
    for p in FP[ref]['pads']:
        if str(p['num']) == str(num):
            return p
    raise KeyError((ref, num))
def pat(ref, num):
    return tuple(pad(ref, num)['boardAt'])

SIGW = 6.0; POWW = 10.0; VD = 16.0; VH = 8.0

def base():
    d = json.loads((HERE / 'v6_design.json').read_text())
    d['pcb']['mode'] = 'routed'
    d['pcb']['tracks'] = []; d['pcb']['vias'] = []
    d['pcb']['rules'] = {'clearance': 5, 'trackWidth': 6, 'edgeClearance': 10,
                         'minDrill': 8, 'minRing': 4, 'minAngle': 45}
    return d

def via(d, net, x, y):
    d['pcb']['vias'].append({'net': net, 'at': [x, y], 'diameter': VD, 'drill': VH})
    return (x, y)
def stub(d, net, a, b, w=SIGW, layer=1):
    R.add_track(d, net, layer, w, [a, b])

# ---- net tables from geometry ----
U1_BY_NET = {}
for p in FP['U1']['pads']:
    n = p['net']
    if n and n != 'NC':
        U1_BY_NET.setdefault(n, []).append(tuple(p['boardAt']))
MCU_NETS = ['MCU_D0','MCU_D1','MCU_D2','MCU_D3','MCU_D4','MCU_D5','MCU_D6','MCU_D7',
            'MCU_CLE','MCU_ALE','MCU_CE_N','MCU_WE_N','MCU_RE_N','MCU_RYBY_N','MCU_WP_CTL']
NAND_NETS = ['NAND_D0','NAND_D1','NAND_D2','NAND_D3','NAND_D4','NAND_D5','NAND_D6','NAND_D7',
             'NAND_CLE','NAND_ALE','NAND_CE_N','NAND_WE_N','NAND_RE_N','NAND_RYBY_N']
NET_R = {}
for i in range(1, 16):
    NET_R[pad(f'R{i}', 1)['net']] = i
    NET_R[pad(f'R{i}', 2)['net']] = i
BALL = {p['net']: p['num'] for p in FP['U2']['pads'] if p['net'].startswith('NAND_')}

def build_stubs(d):
    # BGA dogbones (15 NAND incl WP)
    for net, ball in BALL.items():
        bp = pat('U2', ball); vp = tuple(BV[ball])
        via(d, net, *vp); stub(d, net, bp, vp)
    # 5 power balls
    for ball in ['G7', 'H5', 'B4', 'J2', 'J7']:
        net = pad('U2', ball)['net']; bp = pat('U2', ball); vp = tuple(BV[ball])
        via(d, net, *vp); stub(d, net, bp, vp)

    # --- MCU side: series resistor sits on same y as its Pico pin (after 180deg rotation) -> direct top track
    for net in MCU_NETS:
        i = NET_R[net]; up = U1_BY_NET[net][0]; r1 = pat(f'R{i}', 1)
        if abs(up[1] - r1[1]) > 0.1:
            raise RuntimeError(('MCU link y mismatch', net, up, r1))
        R.add_track(d, net, 1, SIGW, [up, r1])

    # --- U1 GND / 3V3 pin vias
    P3 = []; PG = []
    for p in FP['U1']['pads']:
        if p['net'] == 'GND':
            x, y = p['boardAt']
            if x > 480: v = (940.0, y)      # right column -> via just outside pad
            else:       v = (200.0, y)      # left column -> via under the body side
            via(d, 'GND', *v); stub(d, 'GND', (x, y), v); PG.append(v)
    x, y = U1_BY_NET['3V3'][0]
    v = (210.0, y); via(d, '3V3', *v); stub(d, '3V3', (x, y), v); P3.append(v)
    # optional extra 3V3 via near GP16? no

    # --- top pull resistors R16-19 (pin1 = signal, pin2 = 3V3), bottom R20-22 (pin1=signal, pin2=GND)
    PULL = {}
    for i in (16, 17, 18, 19):
        net = pad(f'R{i}', 1)['net']; p1 = pat(f'R{i}', 1); p2 = pat(f'R{i}', 2)
        v1 = (p1[0], p1[1] - 45.0); via(d, net, *v1); stub(d, net, p1, v1); PULL[net] = v1
        v2 = (p2[0], p2[1] - 45.0); via(d, '3V3', *v2); stub(d, '3V3', p2, v2); P3.append(v2)
    for i in (20, 21, 22):
        net = pad(f'R{i}', 1)['net']; p1 = pat(f'R{i}', 1); p2 = pat(f'R{i}', 2)
        v1 = (p1[0], p1[1] + 45.0); via(d, net, *v1); stub(d, net, p1, v1); PULL[net] = v1
        v2 = (p2[0], p2[1] + 45.0); via(d, 'GND', *v2); stub(d, 'GND', p2, v2); PG.append(v2)

    # --- caps C1..C5 (pin1=3V3 at left pad, pin2=GND at right pad). vias column left/right.
    for i in range(1, 6):
        y = pat(f'C{i}', 1)[1]
        p1 = pat(f'C{i}', 1); p2 = pat(f'C{i}', 2)
        v1 = (1780.0, y); via(d, '3V3', *v1); stub(d, '3V3', p1, v1); P3.append(v1)
        v2 = (1920.0, y); via(d, 'GND', *v2); stub(d, 'GND', p2, v2); PG.append(v2)

    # --- power via nodes from BGA
    P3 += [tuple(BV['G7']), tuple(BV['H5'])]
    PG += [tuple(BV['B4']), tuple(BV['J2']), tuple(BV['J7'])]

    # --- NAND side resistor pin2 -> C via (then A* to BGA via)
    C = {}
    for net in NAND_NETS:
        i = NET_R[net]; r2 = pat(f'R{i}', 2)
        c = (1065.0, r2[1]); via(d, net, *c); stub(d, net, r2, c); C[net] = c
    # WP_SW: R15.2 -> via (then route to JP1.1)
    r2 = pat('R15', 2); c = (1065.0, r2[1]); via(d, 'WP_SW', *c); stub(d, 'WP_SW', r2, c); C['WP_SW'] = c

    return C, PULL, P3, PG

def route(d, net, a, b, layers, w=SIGW):
    err = None
    for L in layers:
        try:
            R.route_pair(d, GEOM, net, L, w, a, b, log=lambda *x: None)
            return L
        except Exception as e:
            err = e
    raise RuntimeError(f'route fail {net} {a}->{b}: {err}')

def tree(d, net, nodes, layers, w=POWW):
    cur = [nodes[0]]; rem = set(nodes[1:])
    cur = list(dict.fromkeys(cur)); rem = set(dict.fromkeys(rem)) - set(cur)
    while rem:
        r = min(rem, key=lambda p: min(math.dist(p, q) for q in cur))
        ok = False
        for t in sorted(cur, key=lambda q: math.dist(r, q)):
            for L in layers:
                try:
                    R.route_pair(d, GEOM, net, L, w, t, r, log=lambda *x: None); ok = True; break
                except Exception:
                    continue
            if ok: break
        if not ok: raise RuntimeError('tree fail %s %s' % (net, r))
        cur.append(r); rem.remove(r)

def led_stubs_and_routes(d, PG):
    """GPIO16->R23->D1(green), GPIO17->R24->D2(yellow), GPIO18->R25->D3(red)."""
    LED_SPEC = [('LED_G_CTL', 'R23', 'D1'), ('LED_Y_CTL', 'R24', 'D2'), ('LED_R_CTL', 'R25', 'D3')]
    led_routes = []
    for net, rref, dref in LED_SPEC:
        up = U1_BY_NET[net][0]
        vu = (210.0, up[1]); via(d, net, *vu); stub(d, net, up, vu)
        rp1 = pat(rref, 1)
        vr = (rp1[0] - 40.0, rp1[1]); via(d, net, *vr); stub(d, net, vr, rp1)
        led_routes.append((net, vu, vr))
        # R pin2 -> LED anode (direct top link)
        rp2 = pat(rref, 2); dp1 = pat(dref, 1)
        R.add_track(d, pad(rref, 2)['net'], 1, SIGW, [rp2, dp1])
        # LED cathode -> GND via
        dp2 = pat(dref, 2)
        gv = (1900.0, dp2[1]); via(d, 'GND', *gv); stub(d, 'GND', dp2, gv); PG.append(gv)
    return led_routes

def attempt(seed=0, variant='default'):
    d = base()
    C, PULL, P3, PG = build_stubs(d)
    t0 = time.time()
    # LED routes (3)
    led_routes = led_stubs_and_routes(d, PG)
    for net, vu, vr in led_routes:
        route(d, net, vu, vr, [16, 15, 2, 1])
    print(' LEDs routed %.1fs' % (time.time() - t0), flush=True)
    # NAND routes
    order = NAND_NETS[:]
    if variant == 'rev': order = order[::-1]
    elif variant == 'dist':
        order = sorted(NAND_NETS, key=lambda n: math.dist(C[n], BV[BALL[n]]))
    elif variant == 'far':
        order = sorted(NAND_NETS, key=lambda n: -math.dist(C[n], BV[BALL[n]]))
    elif variant != 'default':
        rng = random.Random(seed); rng.shuffle(order)
    R.CLEAR = 18.0   # v6 textbook: 3W (6mil line -> 18mil gap)
    for net in order:
        route(d, net, C[net], tuple(BV[BALL[net]]), [16, 15, 2, 1])
    print(' NAND routed %.1fs' % (time.time() - t0), flush=True)
    # pulls (keep 18mil clearance for the whole NAND class)
    for net, pv in PULL.items():
        if net == 'NAND_WP_N': continue
        route(d, net, pv, C[net], [16, 15, 2, 1])
    print(' pulls routed %.1fs' % (time.time() - t0), flush=True)
    # WP chain
    route(d, 'WP_SW', C['WP_SW'], pat('JP1', 1), [2, 16, 15, 1])
    route(d, 'NAND_WP_N', PULL['NAND_WP_N'], pat('JP1', 2), [2, 16, 15, 1])
    route(d, 'NAND_WP_N', pat('JP1', 2), tuple(BV['B2']), [16, 15, 2, 1])
    print(' WP routed %.1fs' % (time.time() - t0), flush=True)
    # keep CLEAR=18 for power trees too: NAND must stay >=18mil from ALL nets
    # power trees
    tree(d, '3V3', P3, [1, 15, 16, 2])
    print(' 3V3 tree %.1fs' % (time.time() - t0), flush=True)
    tree(d, 'GND', PG, [2, 16, 15, 1])
    print(' GND tree %.1fs' % (time.time() - t0), flush=True)
    return d

def main():
    variant = sys.argv[1] if len(sys.argv) > 1 else 'default'
    seed = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    d = attempt(seed, variant)
    (HERE / 'v6_routed.json').write_text(json.dumps(d, ensure_ascii=False, indent=2) + '\n')
    (HERE / 'v6_route_meta.json').write_text(json.dumps({'variant': variant, 'seed': seed}, indent=1))
    print('SUCCESS tracks', len(d['pcb']['tracks']), 'vias', len(d['pcb']['vias']), flush=True)

if __name__ == '__main__':
    main()
