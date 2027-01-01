
void F_9832C0(xunknown8 param_1,uint4 *param_2,int4 param_3,xunknown2 *param_4)

{
  uint2 uVar1;
  uint2 uVar2;
  uint2 uVar3;
  int2 iVar4;
  uint4 uVar5;
  xunknown4 xVar6;
  uint4 uVar7;
  int8 iStack_8;
  
  uVar1 = (uint2)param_2[2];
  func_0x00011d3ae230(param_1,&iStack_8);
  uVar2 = *(uint2 *)(iStack_8 + 4);
  uVar5 = 0;
  uVar7 = (uint4)*(uint2 *)(iStack_8 + 0x46);
  if (uVar2 / 100 != 0) {
    uVar5 = uVar7 / (uVar2 / 100);
  }
  if ((uVar7 - uVar5 * (uVar2 / 100) & 0xffff) == 0) {
    iVar4 = 0;
    if (uVar2 != 0) {
      iVar4 = (int2)((uVar7 * 100) / (uint4)uVar2);
    }
    iVar4 = iVar4 + -2;
  }
  else {
    iVar4 = 0;
    if (uVar2 != 0) {
      iVar4 = (int2)((uVar7 * 100) / (uint4)uVar2);
    }
    iVar4 = iVar4 + -1;
  }
  *param_4 = (int2)param_2[1];
  param_4[1] = iVar4 + *(int2 *)((int8)param_2 + 6);
  uVar5 = *param_2;
  *(uint4 *)(param_4 + 2) = uVar5;
  uVar2 = *(uint2 *)(iStack_8 + 4);
  param_4[4] = uVar2;
  param_4[5] = *(int2 *)(iStack_8 + 6) * 100;
  *(xunknown4 *)(param_4 + 6) = 0;
  *(xunknown4 *)(param_4 + 8) = 0;
  *(xunknown4 *)(param_4 + 10) = 0;
  *(xunknown4 *)(param_4 + 0xc) = 0;
  param_4[0xe] = (int2)((int4)(*param_2 * -1000) / 1000000) + 1;
  *(xunknown4 *)(param_4 + 0x10) = 0;
  *(xunknown4 *)(param_4 + 0x14) = 0x336a8;
  xVar6 = 0;
  if ((uint8)*param_2 != 0) {
    xVar6 = (xunknown4)(((uint8)(uint2)param_2[5] * (uint8)uVar1 * 27000) / (uint8)*param_2);
  }
  *(xunknown4 *)(param_4 + 0x12) = xVar6;
  param_4[0x16] = (int2)((*param_2 * 0x15e) / 1000000) + 1;
  param_4[0x1a] = 2;
  param_4[0x1b] = uVar1;
  *(xunknown4 *)(param_4 + 0x18) = 1;
  param_4[0x1c] = *(xunknown2 *)((int8)param_2 + 10);
  uVar7 = param_2[3];
  *(uint4 *)(param_4 + 0x1e) = (uint4)(uint2)uVar7;
  *(uint4 *)(param_4 + 0x20) = (uint4)*(uint2 *)((int8)param_2 + 0xe);
  *(xunknown4 *)(param_4 + 0x22) = 0;
  *(xunknown4 *)(param_4 + 0x24) = 1;
  *(xunknown4 *)(param_4 + 0x26) = 0;
  *(uint4 *)(param_4 + 0x5c) = uVar5;
  *(uint4 *)(param_4 + 0x60) = (uint4)(uint2)uVar7;
  param_4[0x5e] = uVar1;
  uVar5 = param_2[5];
  param_4[100] = uVar2;
  *(uint4 *)(param_4 + 0x62) = (uint4)(uint2)uVar5;
  uVar3 = *(uint2 *)(iStack_8 + 0x40);
  *(xunknown4 *)(param_4 + 0x4e) = 1;
  *(int4 *)(param_4 + 0x66) = (int4)((uint4)uVar2 * (uint4)uVar1 * (uint4)uVar3) / 100;
  uVar5 = 0;
  if (*param_2 != 0) {
    uVar5 = ((((uint4)*(uint2 *)(iStack_8 + 4) * (uint4)uVar1) / 100) * param_3) / *param_2;
  }
  param_4[0x50] = (int2)((uVar5 & 0x3fff) << 2);
  iVar4 = 0;
  if (*(uint2 *)(iStack_8 + 4) != 0) {
    iVar4 = (int2)(((uint4)(uint2)param_2[3] * 100) / (uint4)*(uint2 *)(iStack_8 + 4));
  }
  param_4[0x51] = iVar4;
  param_4[0x52] = 1;
  param_4[0x56] = iVar4 + -2;
  *(xunknown4 *)(param_4 + 0x54) = 4;
  *(xunknown4 *)(param_4 + 0x58) = 0;
  uVar5 = 0;
  if (*param_2 != 0) {
    uVar5 = ((((uint4)*(uint2 *)((int8)param_2 + 10) * (uint4)*(uint2 *)(iStack_8 + 4)) / 100) * param_3) / *param_2;
  }
  param_4[0x5a] = (int2)((uVar5 & 0x3fff) << 2);
  return;
}
