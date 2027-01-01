
xunknown8 F_14B070(int4 param_1,uint4 param_2)

{
  xunknown8 xVar1;
  
  if (param_1 == 0) {
    xVar1 = 0x1800;
  }
  else {
    xVar1 = 0x1000;
    if (param_1 != 6) {
      if (param_1 == 4) {
        if (param_2 == 0x1200) {
          xVar1 = 0x3000;
        }
        else {
          if (param_2 < 0x1201) {
            if (param_2 == 0x900) {
              return 0x1800;
            }
            if (param_2 == 0xc00) {
              return 0x2000;
            }
            if (param_2 == 0x600) {
              return 0x1000;
            }
          }
          else {
            if (param_2 == 0x2400) {
              return 0x6000;
            }
            if (param_2 == 0x3000) {
              return 0x8000;
            }
            if (param_2 == 0x1800) {
              return 0x4000;
            }
          }
          func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93b320,0x1bd);
          xVar1 = 0x1000;
        }
      }
      else {
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93b320,0x1c1);
        xVar1 = 0x1800;
      }
      return xVar1;
    }
  }
  return xVar1;
}
