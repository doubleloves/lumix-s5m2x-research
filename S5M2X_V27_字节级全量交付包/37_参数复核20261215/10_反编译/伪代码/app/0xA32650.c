
xunknown8 F_A32650(int2 param_1,xunknown1 param_2)

{
  code *pcVar1;
  
  if (((*puRam000000011d4686e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4686f0 >> 3 & 1) != 0)) {
    pcVar1 = (code *)func_0x00011ca368dc();
    if (pcVar1 != (code *)0x0) {
      (*pcVar1)(xRam000000011d468710,xRam000000011d468708,0xa36,xRam000000011d468700,
                (int8)*(int2 *)(iRam000000011d4686f8 + (int8)param_1 * 0x2d0 + 4),param_2);
      return 0;
    }
  }
  return 0;
}
