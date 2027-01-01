
void F_999610(int8 *param_1,uint4 param_2,uint4 param_3,uint4 param_4,uint4 *param_5,int8 param_6,int8 param_7)

{
  uint4 uVar1;
  uint4 uVar2;
  int8 iVar3;
  xunknown1 *pxVar4;
  xunknown4 xStack_4;
  
  param_2 = param_2 & 0xffff;
  param_3 = param_3 & 0xffff;
  uVar2 = F_999580(param_3);
  uVar2 = (param_4 & 0xffff) * (uVar2 & 0xff) & 0xffff;
  if (4 < uVar2) {
    uVar2 = F_999580(param_3);
    uVar2 = (param_4 & 0xffff) * (uVar2 & 0xff) & 0xffff;
    uVar1 = *param_5;
    F_999520(param_1,param_2,param_3,param_4);
    if (uVar2 != 0) {
      iVar3 = 0;
      do {
        *(xunknown1 *)(param_6 + (uint8)uVar1 + iVar3) = *(xunknown1 *)(param_7 + iVar3);
        iVar3 = iVar3 + 1;
      } while (((uint8)(uVar2 - 1) & 0xffff) + 1 != iVar3);
    }
    *param_5 = *param_5 + uVar2;
    return;
  }
  xStack_4 = 0;
  if (uVar2 == 0) {
    xStack_4 = 0;
  }
  else {
    iVar3 = 0;
    do {
      *(xunknown1 *)((int8)&xStack_4 + iVar3) = *(xunknown1 *)(param_7 + iVar3);
      iVar3 = iVar3 + 1;
    } while ((uint8)(uVar2 - 1) + 1 != iVar3);
  }
  pxVar4 = (xunknown1 *)*param_1;
  *pxVar4 = (char)param_2;
  pxVar4[1] = (char)(param_2 >> 8);
  pxVar4[2] = (char)param_3;
  pxVar4[3] = (char)(param_3 >> 8);
  pxVar4[4] = (char)param_4;
  pxVar4[5] = 0;
  pxVar4[6] = 0;
  pxVar4[7] = 0;
  pxVar4[8] = (char)xStack_4;
  pxVar4[9] = (char)((uint4)xStack_4 >> 8);
  pxVar4[10] = (char)((uint4)xStack_4 >> 0x10);
  pxVar4[0xb] = (char)((uint4)xStack_4 >> 0x18);
  *param_1 = (int8)(pxVar4 + 0xc);
  return;
}
