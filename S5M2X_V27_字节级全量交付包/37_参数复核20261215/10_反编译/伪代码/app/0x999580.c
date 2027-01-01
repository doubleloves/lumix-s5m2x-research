
xunknown8 F_999580(uint2 param_1)

{
  if (param_1 == 6) {
    return 1;
  }
  if (param_1 < 7) {
    if (param_1 == 3) {
      return 2;
    }
    if (param_1 != 4) {
      if (param_1 == 1) {
        return 1;
      }
      goto code_r0x00011d3cf5dc;
    }
  }
  else if (param_1 != 9) {
    if (param_1 < 10) {
      if (param_1 == 8) {
        return 2;
      }
    }
    else {
      if (param_1 == 0x101) {
        return 1;
      }
      if (param_1 == 0x102) {
        return 4;
      }
    }
code_r0x00011d3cf5dc:
    F_98B440(0,xRam000000011d3cf608,0x324);
    return 4;
  }
  return 4;
}
