
xunknown8 F_BD0380(uint4 param_1,xunknown8 *param_2)

{
  xunknown8 xVar1;
  xunknown8 *pxVar2;
  
  if (param_1 < 0x1c0 && param_2 != (xunknown8 *)0x0) {
    pxVar2 = (xunknown8 *)(iRam000000011d6063d0 + (uint8)param_1 * 0x38);
    xVar1 = pxVar2[1];
    *param_2 = *pxVar2;
    param_2[1] = xVar1;
    xVar1 = pxVar2[3];
    param_2[2] = pxVar2[2];
    param_2[3] = xVar1;
    xVar1 = pxVar2[5];
    param_2[4] = pxVar2[4];
    param_2[5] = xVar1;
    param_2[6] = pxVar2[6];
    return 0;
  }
  return 3;
}
