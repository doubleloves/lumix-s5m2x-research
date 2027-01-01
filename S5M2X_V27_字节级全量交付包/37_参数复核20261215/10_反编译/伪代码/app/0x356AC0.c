
xunknown2 F_356AC0(int2 param_1)

{
  uint4 uVar1;
  
  uVar1 = (int4)param_1 + 0x2a;
  if ((int4)uVar1 < 0) {
    return *pxRam000000011cd8cb28;
  }
  if ((int4)uVar1 < 0x901) {
    return pxRam000000011cd8cb28[(int4)((uVar1 & 0xff) / 0x55 + ((int4)uVar1 >> 8) * 3)];
  }
  return pxRam000000011cd8cb28[0x1b];
}
