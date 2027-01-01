
xunknown8 F_107C080(uint4 param_1,uint4 param_2)

{
  code *pcVar1;
  
  if ((param_1 & 0xff) < 3) {
    *(uint4 *)(iRam000000011dab2110 + (uint8)(param_1 & 0xff) * 0x2000 + 0x40c) = param_2 & 1;
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011dab2100 >> 3 & 1) == 0) {
    return 0xb000001;
  }
  pcVar1 = (code *)func_0x00011ca368dc();
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(xRam000000011dab2108);
  }
  return 0xb000001;
}
