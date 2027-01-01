
void F_8AE6B0(xunknown4 *param_1,xunknown8 param_2,int8 param_3)

{
  xunknown4 *pxVar1;
  xunknown2 *pxVar2;
  xunknown2 *pxVar3;
  
  pxVar1 = pxRam000000011d2e4748;
  *pxRam000000011d2e4748 = *param_1;
  pxVar1[1] = param_1[1];
  pxVar1[2] = param_1[2];
  pxVar1[3] = param_1[3];
  pxVar2 = pxRam000000011d2e4750;
  *pxRam000000011d2e4750 = *(xunknown2 *)(param_3 + 2);
  pxVar3 = pxRam000000011d2e4758;
  *pxRam000000011d2e4758 = *(xunknown2 *)(param_3 + 6);
  pxVar2[1] = *(xunknown2 *)(param_3 + 4);
  pxVar3[1] = *(xunknown2 *)(param_3 + 8);
  pxVar1 = pxRam000000011d2e4760;
  *pxRam000000011d2e4760 = *(xunknown4 *)(param_3 + 0xc);
  pxVar1[1] = *(xunknown4 *)(param_3 + 0x10);
  pxVar1[2] = *(xunknown4 *)(param_3 + 0x14);
  pxVar1[3] = *(xunknown4 *)(param_3 + 0x18);
  pxVar1[4] = *(xunknown4 *)(param_3 + 0x1c);
  pxVar1[5] = *(xunknown4 *)(param_3 + 0x20);
  return;
}
