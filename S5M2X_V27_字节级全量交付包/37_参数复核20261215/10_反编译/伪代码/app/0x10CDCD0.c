
xunknown8 F_10CDCD0(uint1 param_1)

{
  if (*piRam000000011db03d48 != 1) {
    return 0x1000001;
  }
  if (2 < param_1) {
    return 0x1000002;
  }
  if (param_1 == 0) {
    *puRam000000011db03d50 = *puRam000000011db03d50 | 1;
    return 0x1000000;
  }
  puRam000000011db03d50[1] = puRam000000011db03d50[1] | 1;
  return 0x1000000;
}
