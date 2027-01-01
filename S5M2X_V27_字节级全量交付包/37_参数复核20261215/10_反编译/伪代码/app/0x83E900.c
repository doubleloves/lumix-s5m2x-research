
void F_83E900(xunknown4 param_1)

{
  xunknown8 xVar1;
  xunknown8 *pxVar2;
  xunknown8 *pxVar3;
  
  pxVar3 = pxRam000000011d274938;
  pxVar2 = pxRam000000011d274930;
  *pxRam000000011d274930 = *pxRam000000011d274938;
  xVar1 = pxVar3[2];
  pxVar2[1] = pxVar3[1];
  pxVar2[2] = xVar1;
  *pxRam000000011d274940 = param_1;
  return;
}
