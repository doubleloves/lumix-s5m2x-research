
xunknown8 F_107F0C0(uint4 param_1,int4 *param_2)

{
  code *pcVar1;
  
  if (param_2 == (int4 *)0x0) {
    if ((*(uint2 *)*pxRam000000011dab5148 >> 3 & 1) != 0) {
      pcVar1 = (code *)func_0x00011ca368dc();
      if (pcVar1 != (code *)0x0) {
        (*pcVar1)(xRam000000011dab5150);
      }
      return 0xe000001;
    }
  }
  else if (param_1 < 3) {
    *(uint4 *)(iRam000000011dab5158 + (uint8)param_1 * 0x8000 + 0x200004) = (uint4)(*param_2 != 1);
    return 0;
  }
  return 0xe000001;
}
