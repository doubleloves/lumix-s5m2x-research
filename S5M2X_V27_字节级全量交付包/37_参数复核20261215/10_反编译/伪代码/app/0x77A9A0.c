
void F_77A9A0(xunknown4 param_1,uint4 param_2,xunknown8 param_3)

{
  xunknown4 *pxVar1;
  
  pxVar1 = pxRam000000011d1b09c0;
  *pxRam000000011d1b09c0 = param_1;
  pxVar1[1] = param_2 & 0xffff;
  *(xunknown8 *)(pxVar1 + 2) = 0;
  *(xunknown8 *)(pxVar1 + 4) = param_3;
  return;
}
