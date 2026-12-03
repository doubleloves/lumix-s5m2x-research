# -*- coding: utf-8 -*-
"""Recompute the S5M2X centre-crop consumer's arithmetic for r=80 vs r=65.

Consumer: 0x1_1CD7CC64
  r = clamp(eep[0x56A0], 10, 100)
  margin_x = (right-left) * (100-r) / 200
  margin_y = (bottom-top) * (100-r) / 200
  left += margin_x; right -= margin_x; top += margin_y; bottom -= margin_y
"""


def clamp(v):
    return 100 if v > 100 else (10 if v < 10 else v)


def crop(w, h, r):
    r = clamp(r)
    mx = (w * (100 - r)) // 200
    my = (h * (100 - r)) // 200
    return mx, my, w - 2 * mx, h - 2 * my


print("r  area        mx   my   kept_w kept_h  kept_pct")
for r in (80, 65):
    for (w, h) in ((960, 640), (1000, 1000), (41, 19)):
        mx, my, kw, kh = crop(w, h, r)
        print("%3d %4dx%-4d  %4d %4d  %5d %5d  %6.2f%%"
              % (r, w, h, mx, my, kw, kh, 100.0 * kw * kh / (w * h)))
print()
print("grid 41x19: r=80 -> kept 33x17 (72.0%); r=65 -> kept 27x13 (45.1%)")
print("continuous area ratio 0.65^2 / 0.80^2 = %.4f" % (0.65 * 0.65 / (0.80 * 0.80)))
print("zero-value trap: r=0 clamps to", clamp(0), "-> kept 10%")
