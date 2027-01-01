
xunknown8 F_14AFE0(uint4 param_1)

{
  if (param_1 == 6) {
    return 48000;
  }
  if (param_1 == 2) {
    return 32000;
  }
  if (param_1 < 3) {
    if (param_1 == 0) {
      return 48000;
    }
    if (param_1 == 1) {
      return 0xac44;
    }
  }
  else {
    if (param_1 == 5) {
      return 0x2ee00;
    }
    if (param_1 == 6) {
      return 24000;
    }
    if (param_1 == 4) {
      return 96000;
    }
  }
  func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f93b298,0x195);
  return 32000;
}
