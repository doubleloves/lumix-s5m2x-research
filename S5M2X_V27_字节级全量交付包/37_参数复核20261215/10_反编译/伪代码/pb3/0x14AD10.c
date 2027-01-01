
xunknown8 F_14AD10(uint4 param_1)

{
  xunknown8 xVar1;
  
  if (param_1 == 0x100) {
    return 0x3e800;
  }
  if (param_1 < 0x101) {
    if (param_1 == 0x60) {
      return 96000;
    }
    if (param_1 < 0x61) {
      if (param_1 == 0x38) {
        return 56000;
      }
      if (param_1 < 0x39) {
        xVar1 = 32000;
        if ((param_1 == 0x20) || (xVar1 = 48000, param_1 == 0x30)) {
          return xVar1;
        }
      }
      else {
        if (param_1 == 0x40) {
          return 64000;
        }
        if (param_1 == 0x50) {
          return 80000;
        }
      }
    }
    else {
      if (param_1 == 0xa0) {
        return 160000;
      }
      if (param_1 < 0xa1) {
        if (param_1 == 0x70) {
          return 0x1b580;
        }
        if (param_1 == 0x80) {
          return 0x1f400;
        }
      }
      else {
        if (param_1 == 0xc0) {
          return 0x2ee00;
        }
        if (param_1 == 0xe0) {
          return 0x36b00;
        }
      }
    }
  }
  else {
    if (param_1 == 0x900) {
      return 0x232800;
    }
    if (param_1 < 0x901) {
      if (param_1 == 0x1c0) {
        return 0x6d600;
      }
      if (param_1 < 0x1c1) {
        if (param_1 == 0x140) {
          return 320000;
        }
        if (param_1 == 0x180) {
          return 0x5dc00;
        }
      }
      else {
        if (param_1 == 0x300) {
          return 0xbb800;
        }
        if (param_1 == 0x600) {
          return 0x177000;
        }
      }
    }
    else {
      if (param_1 == 0x1800) {
        return 0x5dc000;
      }
      if (param_1 < 0x1801) {
        if (param_1 == 0xc00) {
          return 0x2ee000;
        }
        if (param_1 == 0x1200) {
          return 0x465000;
        }
      }
      else {
        if (param_1 == 0x2400) {
          return 0x8ca000;
        }
        if (param_1 == 0x3000) {
          return 0xbb8000;
        }
      }
    }
  }
  func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93b258,0x176);
  return 48000;
}
