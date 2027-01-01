#!/usr/bin/env python3
"""Fix schematic net-label silkscreen overlap (v5).

The client places a wire's NET label at the wire MIDPOINT with a default
alignment that extends the text back toward the component pin.  On dense
symbols (U1 QFN-56, U2 BGA-67) the long label text then overlaps the pin
number / pin name column.

Fix: move every visible wire NET label to the stub's OUTER endpoint (the LINE
end; the LINE start is the pin side, as authored by gen_design_v5.py) and set
its alignment so the text grows AWAY from the symbol:
    stub points left  -> RIGHT_MIDDLE   (text extends left)
    stub points right -> LEFT_MIDDLE    (text extends right)
    stub points up    -> CENTER_BOTTOM  (text extends up)
    stub points down  -> CENTER_TOP     (text extends down)
Vertical stubs keep their stored rotation.

Idempotent: re-running recomputes the same positions.  Run after every
build.js rebuild (the client regenerates the default label placement).

Usage: python3 v5_fix_sch_labels.py [project_dir]
"""
import json
import sys
from pathlib import Path


def align_for(dx, dy):
    if abs(dx) >= abs(dy):
        return 'RIGHT_MIDDLE' if dx < 0 else 'LEFT_MIDDLE'
    return 'CENTER_BOTTOM' if dy > 0 else 'CENTER_TOP'


def fix(path: Path) -> int:
    lines = path.read_text().splitlines()
    # index LINE segments by their wire group id
    lines_by_group = {}
    parsed = []
    for i, l in enumerate(lines):
        if '||' not in l:
            parsed.append(None)
            continue
        h, b = l.split('||', 1)
        try:
            hh = json.loads(h)
            bb = json.loads(b.rstrip('|'))
        except Exception:
            parsed.append(None)
            continue
        parsed.append((hh, bb))
        if hh.get('type') == 'LINE' and bb.get('lineGroup'):
            lines_by_group.setdefault(bb['lineGroup'], []).append(bb)
    changed = 0
    for i, p in enumerate(parsed):
        if not p:
            continue
        hh, bb = p
        if hh.get('type') != 'ATTR' or bb.get('key') != 'NET':
            continue
        if not bb.get('valueVisible'):
            continue
        segs = lines_by_group.get(bb.get('parentId'))
        if not segs:
            continue
        # stub = single segment; use the last segment's end as the outer tip
        seg = segs[-1]
        sx, sy = seg['startX'], seg['startY']
        ex, ey = seg['endX'], seg['endY']
        dx, dy = ex - sx, ey - sy
        if abs(dx) < 1e-6 and abs(dy) < 1e-6:
            continue
        bb['x'], bb['y'] = ex, ey
        bb['align'] = align_for(dx, dy)
        head = json.dumps(hh, ensure_ascii=False, separators=(',', ':'))
        body = json.dumps(bb, ensure_ascii=False, separators=(',', ':'))
        lines[i] = head + '||' + body + '|'
        changed += 1
    if changed:
        path.write_text('\n'.join(lines) + '\n')
    return changed


def main() -> int:
    proj = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parent / 'nand_reader_v5'
    f = proj / 'sch' / 'Schematic1' / 'P1.esch2'
    if not f.exists():
        print('missing', f)
        return 1
    n = fix(f)
    print(f'{proj}: net labels repositioned/aligned: {n}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
