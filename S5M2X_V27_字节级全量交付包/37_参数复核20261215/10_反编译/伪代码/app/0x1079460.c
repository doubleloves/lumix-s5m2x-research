
xunknown8 F_1079460(uint4 param_1,uint4 param_2)

{
  code *pcVar1;
  
  if ((param_1 & 0xff) < 3) {
    *(uint4 *)(iRam000000011daaf4e8 + (uint8)(param_1 & 0xff) * 0x2000 + 0x80c) = param_2 & 0xff;
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011daaf4d8 >> 3 & 1) == 0) {
    return 0xb000001;
  }
  pcVar1 = (code *)func_0x00011ca368dc();
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(xRam000000011daaf4e0);
  }
  return 0xb000001;
}
