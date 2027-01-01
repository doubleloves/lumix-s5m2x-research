
void F_8CBEF0(xunknown8 param_1,xunknown4 *param_2,int8 param_3,xunknown2 param_4,xunknown8 param_5,xunknown4 *param_6
             ,int8 param_7,xunknown8 param_8)

{
  xunknown4 *pxVar1;
  xunknown4 xVar2;
  
  pxVar1 = (xunknown4 *)func_0x00011ca3625c(param_8,0,0x80);
  *pxVar1 = *param_2;
  xVar2 = param_2[1];
  *(xunknown2 *)(pxVar1 + 2) = param_4;
  pxVar1[1] = xVar2;
  pxVar1[4] = *param_6;
  *(xunknown8 *)(pxVar1 + 6) = param_5;
  pxVar1[8] = *(xunknown4 *)(param_3 + 0xac);
  xVar2 = 0;
  if (param_6[2] - 1 < 4) {
    xVar2 = *(xunknown4 *)(iRam000000011d302048 + (uint8)(param_6[2] - 1) * 4);
  }
  pxVar1[0x10] = xVar2;
  *(xunknown8 *)(pxVar1 + 0x16) = *(xunknown8 *)(param_6 + 4);
  *(xunknown8 *)(pxVar1 + 0x18) = *(xunknown8 *)(param_6 + 6);
  xVar2 = 0;
  if ((uint4)param_6[8] < 3) {
    xVar2 = *(xunknown4 *)(iRam000000011d302050 + (uint8)(uint4)param_6[8] * 4);
  }
  pxVar1[0x1a] = xVar2;
  *(xunknown2 *)(pxVar1 + 0x1d) = *(xunknown2 *)(param_6 + 9);
  *(xunknown2 *)((int8)pxVar1 + 0x76) = *(xunknown2 *)((int8)param_6 + 0x26);
  *(xunknown2 *)(pxVar1 + 0x1e) = *(xunknown2 *)(param_6 + 10);
  *(xunknown2 *)((int8)pxVar1 + 0x7a) = *(xunknown2 *)((int8)param_6 + 0x2a);
  *(xunknown8 *)(pxVar1 + 0x12) = *(xunknown8 *)(param_6 + 0xc);
  *(xunknown8 *)(pxVar1 + 0x14) = *(xunknown8 *)(param_6 + 0xe);
  pxVar1[9] = *(xunknown4 *)(param_7 + 4);
  pxVar1[10] = *(xunknown4 *)(param_7 + 8);
  pxVar1[0xc] = *(xunknown4 *)(param_7 + 0xc);
  pxVar1[0xd] = *(xunknown4 *)(param_7 + 0x10);
  pxVar1[0xe] = *(xunknown4 *)(param_7 + 0x14);
  pxVar1[0xf] = *(xunknown4 *)(param_7 + 0x18);
  *(xunknown2 *)(pxVar1 + 0x1b) = *(xunknown2 *)(param_7 + 0x1c);
  *(xunknown2 *)((int8)pxVar1 + 0x6e) = *(xunknown2 *)(param_7 + 0x1e);
  *(xunknown2 *)(pxVar1 + 0x1c) = *(xunknown2 *)(param_7 + 0x20);
  *(xunknown2 *)((int8)pxVar1 + 0x72) = *(xunknown2 *)(param_7 + 0x22);
  *(xunknown1 *)(pxVar1 + 0x1f) = *(xunknown1 *)(param_7 + 0x24);
  return;
}
