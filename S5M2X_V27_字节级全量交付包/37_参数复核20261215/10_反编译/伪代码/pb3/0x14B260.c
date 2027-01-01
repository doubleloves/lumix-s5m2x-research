
xunknown8 F_14B260(int4 param_1)

{
  xunknown8 xVar1;
  
  if ((param_1 == 4) || (param_1 == 6)) {
    xVar1 = 0x780;
  }
  else {
    xVar1 = 0x20;
    if (param_1 != 0) {
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93b3c0,0x1e7);
      return 0x780;
    }
  }
  return xVar1;
}
