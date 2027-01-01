
xunknown8 F_14B500(int4 param_1)

{
  xunknown8 xVar1;
  
  if (param_1 == 0x18) {
    xVar1 = 0x18;
  }
  else {
    xVar1 = 0x20;
    if ((param_1 != 0x20) && (xVar1 = 0x10, param_1 != 0x10)) {
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93b548,0x264);
      return 0xff;
    }
  }
  return xVar1;
}
