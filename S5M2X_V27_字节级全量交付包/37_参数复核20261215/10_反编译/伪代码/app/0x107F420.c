
xunknown8 F_107F420(uint4 param_1,uint4 *param_2)

{
  code *pcVar1;
  
  if (param_2 == (uint4 *)0x0) {
    if ((*(uint2 *)*pxRam000000011dab54a8 >> 3 & 1) != 0) {
      pcVar1 = (code *)func_0x00011ca368dc();
      if (pcVar1 != (code *)0x0) {
        (*pcVar1)(xRam000000011dab54b0);
      }
      return 0xe000001;
    }
  }
  else if (param_1 < 3) {
    *(uint4 *)(iRam000000011dab54b8 + (uint8)param_1 * 0x8000 + 0x200010) =
         *param_2 & 0x7fff | (param_2[1] & 1) << 0x1c;
    return 0;
  }
  return 0xe000001;
}
