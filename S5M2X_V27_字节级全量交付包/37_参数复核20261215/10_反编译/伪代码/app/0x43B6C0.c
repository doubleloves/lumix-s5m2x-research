
void F_43B6C0(int8 param_1,uint4 *param_2,uint2 *param_3,uint2 *param_4)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  xunknown4 *pxVar6;
  int4 iVar7;
  int4 iStack_8;
  xunknown4 xStack_4;
  
  iVar7 = *(int4 *)(param_1 + 4);
  if (iVar7 == 10) {
    iVar7 = pxRam000000011ce71868[0x12];
  }
  else {
    pxRam000000011ce71868[0x12] = iVar7;
  }
  if (iVar7 != 0xb) {
    if (iVar7 == 0xc) {
      uVar4 = *(uint2 *)(iRam000000011ce71870 + 0x8ec);
      uVar1 = (uint4)uVar4;
      uVar5 = *(uint2 *)(iRam000000011ce71870 + 0x8c8);
      goto joined_r0x00011ce71814;
    }
    func_0x00011d3c1440(0,xRam000000011ce71878,0x125);
  }
  uVar4 = *(uint2 *)(iRam000000011ce71870 + 0x8e4);
  uVar5 = *(uint2 *)(iRam000000011ce71870 + 0x8c4);
  uVar1 = 0;
joined_r0x00011ce71814:
  if (uVar4 == 0) {
    iStack_8 = uVar1 << 6;
  }
  else {
    iStack_8 = func_0x00011ce715e0();
  }
  xStack_4 = 0;
  if (uVar5 != 0) {
    xStack_4 = func_0x00011ce715e0((uint4)uVar5 << 6);
  }
  pxVar6 = pxRam000000011ce71868;
  func_0x00011ce7bca0(&iStack_8,param_2,pxRam000000011ce71868 + 0xb);
  *param_3 = (uint2)((uint4)(pxVar6[0xd] + 0x8000) >> 0x10);
  param_3[1] = (uint2)((uint4)(pxVar6[0xe] + 0x8000) >> 0x10);
  uVar1 = *param_2;
  pxVar6[0xf] = uVar1;
  uVar2 = param_2[1];
  *pxVar6 = pxVar6[0xb];
  pxVar6[0x10] = uVar2;
  uVar3 = param_2[2];
  pxVar6[1] = pxVar6[0xc];
  pxVar6[2] = pxVar6[0xb];
  pxVar6[3] = pxVar6[0xc];
  pxVar6[6] = uVar1;
  pxVar6[7] = uVar2;
  pxVar6[8] = uVar3;
  pxVar6[0x11] = uVar3;
  pxVar6[4] = pxVar6[0xd];
  pxVar6[5] = pxVar6[0xe];
  if ((*param_2 == (uint4)*param_3) && (param_2[1] == (uint4)param_3[1])) {
    return;
  }
  uVar4 = *param_4 | 0x20;
  if (*(int4 *)(param_1 + 4) != 0xc) {
    uVar4 = *param_4 | 0x80;
  }
  *param_4 = uVar4;
  return;
}
