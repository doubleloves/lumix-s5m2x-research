
void F_83E950(int4 param_1)

{
  xunknown8 xVar1;
  xunknown8 *pxVar2;
  xunknown8 *pxVar3;
  
  pxVar3 = pxRam000000011d2749a0;
  pxVar2 = pxRam000000011d274998;
  *pxRam000000011d274998 = *pxRam000000011d2749a0;
  xVar1 = pxVar3[2];
  pxVar2[1] = pxVar3[1];
  pxVar2[2] = xVar1;
  if (*piRam000000011d2749a8 != param_1) {
    *piRam000000011d2749a8 = param_1;
  }
  *piRam000000011d2749b0 = param_1;
  return;
}
