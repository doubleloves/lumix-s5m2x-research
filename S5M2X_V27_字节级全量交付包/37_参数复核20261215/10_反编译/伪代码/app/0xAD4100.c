
xunknown8 F_AD4100(int8 param_1,xunknown8 param_2)

{
  code *pcVar1;
  
  if (param_1 != 0) {
    *piRam000000011d50a190 = param_1;
    *pxRam000000011d50a198 = param_2;
    return 0;
  }
  if ((*(uint2 *)*pxRam000000011d50a178 >> 2 & 1) == 0) {
    return 2;
  }
  pcVar1 = (code *)func_0x00011ca368dc();
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(xRam000000011d50a188,0x254c,xRam000000011d50a180);
  }
  return 2;
}
