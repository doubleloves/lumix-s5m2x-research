
xunknown8 F_14B180(uint4 param_1)

{
  xunknown8 xVar1;
  
  if (param_1 == 0xc00) {
    xVar1 = 0x2000;
  }
  else if (param_1 < 0xc01) {
    xVar1 = 0x2a3;
    if (param_1 != 0x100) {
      if (param_1 < 0x101) {
        xVar1 = 0x14f;
        if (param_1 != 0x80) goto code_r0x00011f5611ec;
      }
      else {
        xVar1 = 0x1000;
        if ((param_1 != 0x600) && (xVar1 = 0x1800, param_1 != 0x900)) goto code_r0x00011f5611ec;
      }
    }
  }
  else {
    xVar1 = 0x4000;
    if (param_1 != 0x1800) {
      if (param_1 < 0x1801) {
        xVar1 = 0x3000;
        if (param_1 != 0x1200) goto code_r0x00011f5611ec;
      }
      else {
        xVar1 = 0x6000;
        if ((param_1 != 0x2400) && (xVar1 = 0x8000, param_1 != 0x3000)) {
code_r0x00011f5611ec:
          func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93b378,0x1d8);
          return 0x1000;
        }
      }
    }
  }
  return xVar1;
}
