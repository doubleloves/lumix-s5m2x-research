
xunknown8 F_CF2310(xunknown8 *param_1)

{
  xunknown8 xVar1;
  xunknown8 *pxVar2;
  
  pxVar2 = pxRam000000011d728340;
  if (param_1 == (xunknown8 *)0x0) {
    return 4;
  }
  xVar1 = param_1[1];
  *pxRam000000011d728340 = *param_1;
  pxVar2[1] = xVar1;
  xVar1 = param_1[3];
  pxVar2[2] = param_1[2];
  pxVar2[3] = xVar1;
  return 0;
}
