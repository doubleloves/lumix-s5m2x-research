
xunknown8 F_1080140(uint4 param_1,uint4 param_2)

{
  if (param_1 < 3) {
    if (iRam000000011dab6188 + (uint8)param_1 * 0x8000 + 0x200800 != 0) {
      *(uint4 *)(iRam000000011dab6188 + (uint8)param_1 * 0x8000 + 0x20081c) = param_2 & 0xff;
      return 0;
    }
  }
  return 0xe000001;
}
