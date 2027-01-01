
void F_82C9B0(xunknown8 *param_1,uint4 param_2,int2 param_3,int4 *param_4)

{
  int2 iVar1;
  uint4 uVar2;
  int4 iVar3;
  int8 iVar4;
  int4 iVar5;
  xunknown8 *pxVar6;
  
  param_2 = param_2 & 0xffff;
  iVar3 = (int4)param_3;
  func_0x00011d3c1440(2 < param_2,xRam000000011d262b40,0x3b);
  if (((int4)(param_2 - 2) < 1) || (iVar3 <= *(int2 *)param_1[2])) {
    pxVar6 = param_1 + 2;
    iVar5 = 0;
  }
  else {
    iVar4 = 1;
    pxVar6 = param_1 + 4;
    while (iVar4 != (uint8)(param_2 - 3) + 1) {
      if (iVar3 <= *(int2 *)*pxVar6) break;
      iVar4 = iVar4 + 1;
      pxVar6 = pxVar6 + 2;
    }
    iVar5 = (int4)iVar4;
    param_1 = param_1 + iVar4 * 2;
  }
  param_4[6] = iVar5;
  param_4[7] = param_2;
  *(xunknown8 *)(param_4 + 2) = param_1[1];
  *(xunknown8 *)(param_4 + 4) = pxVar6[1];
  func_0x00011d3c1440(*(int2 *)*param_1 <= *(int2 *)*pxVar6,xRam000000011d262b40,0x45);
  iVar1 = *(int2 *)*param_1;
  if (iVar3 <= iVar1) {
    *(xunknown8 *)param_4 = xRam000000011d262b48;
    return;
  }
  if (*(int2 *)*pxVar6 <= iVar3) {
    *(xunknown8 *)param_4 = xRam000000011d262b50;
    return;
  }
  uVar2 = (int4)*(int2 *)*pxVar6 - (int4)iVar1;
  if (uVar2 == 0) {
    *param_4 = -0x7fffffff;
    param_4[1] = -1;
  }
  else {
    iVar5 = 0;
    if ((uint8)uVar2 != 0) {
      iVar5 = (int4)(((uint8)(uVar2 >> 1) + (uint8)(uint4)(iVar3 - iVar1) * 0x80000000) / (uint8)uVar2);
    }
    *param_4 = -0x80000000 - iVar5;
    param_4[1] = iVar5;
  }
  return;
}
