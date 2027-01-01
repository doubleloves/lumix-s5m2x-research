
void F_8AE420(char *param_1,int2 *param_2)

{
  xunknown4 xVar1;
  int8 iVar2;
  int2 iVar3;
  int4 iVar4;
  int4 iVar5;
  uint4 uVar6;
  uint8 uVar7;
  int8 iVar8;
  int2 iStack_e4;
  int2 iStack_e2;
  int8 iStack_e0;
  xunknown4 xStack_d8;
  xunknown4 xStack_d4;
  xunknown1 axStack_d0 [208];
  
  iStack_e0 = 0;
  if (*param_1 == '\0') {
    uVar7 = func_0x00011cf1dd10();
    func_0x00011d283420(uVar7,0,axStack_d0);
    func_0x00011d283510(uVar7 & 0xffffffff,&iStack_e0);
  }
  else {
    func_0x00011d274cb0(*(xunknown8 *)(param_1 + 0x10),axStack_d0);
    func_0x00011d274c90(*(xunknown8 *)(param_1 + 0x10),&iStack_e0);
  }
  iVar2 = iStack_e0;
  iVar4 = *(int4 *)(param_1 + 4);
  *(uint4 *)(param_2 + 10) = (uint4)*(uint2 *)(iStack_e0 + 0x3e) * (uint4)*(uint2 *)(iStack_e0 + 0x24);
  *(uint4 *)(param_2 + 0xc) = (uint4)*(uint2 *)(iStack_e0 + 0x40) * (uint4)*(uint2 *)(iStack_e0 + 0x26);
  *(uint4 *)(param_2 + 0xe) = (uint4)*(uint2 *)(iStack_e0 + 0x24);
  *(uint4 *)(param_2 + 0x10) = (uint4)*(uint2 *)(iStack_e0 + 0x26);
  func_0x00011d3ae260(iStack_e0,axStack_d0,&xStack_d8);
  *(xunknown4 *)(param_2 + 6) = xStack_d8;
  *(xunknown4 *)(param_2 + 8) = xStack_d4;
  if (iVar4 != 0x1002) {
    func_0x00011d2bce60(*(xunknown2 *)(iVar2 + 0x24),*(xunknown2 *)(iVar2 + 0x26),&iStack_e4,&iStack_e2);
    *(int4 *)(param_2 + 6) = *(int4 *)(param_2 + 6) + (int4)iStack_e4;
    *(int4 *)(param_2 + 8) = *(int4 *)(param_2 + 8) + (int4)iStack_e2;
  }
  xVar1 = *(xunknown4 *)(param_1 + 8);
  iVar4 = func_0x00011d2735e0(xVar1);
  iVar5 = func_0x00011d273620(xVar1);
  if (iVar4 == 0) {
    iVar3 = (iVar5 == 1) + 1;
  }
  else if (iVar4 == 1) {
    iVar3 = (iVar5 == 2) + 1;
  }
  else {
    iVar3 = 1;
  }
  *param_2 = iVar3;
  iVar8 = *(int8 *)(param_1 + 0x18);
  param_2[1] = 0x30;
  param_2[3] = 0x24;
  param_2[2] = 0x40;
  param_2[4] = 0x40;
  iVar2 = iRam000000011d2e4688;
  if (*(uint2 *)(iRam000000011d2e4688 + 0x189c6) != 0) {
    param_2[1] = *(uint2 *)(iRam000000011d2e4688 + 0x189c6) >> 8;
    param_2[3] = (uint2)*(uint1 *)(iVar2 + 0x189c6);
    param_2[2] = (uint2)*(uint1 *)(iVar2 + 0x189c7);
    param_2[4] = (uint2)*(uint1 *)(iVar2 + 0x189c6);
  }
  uVar6 = *(uint4 *)(iVar8 + 8);
  if (uVar6 < 0x242) {
    iVar3 = (int2)(uVar6 / 0xc);
    if (0x8f < uVar6) {
      iVar3 = 0xc;
    }
  }
  else {
    if (0x91 < *(uint4 *)(iVar8 + 0xc)) goto code_r0x00011d2e45bc;
    iVar3 = 0xc;
  }
  param_2[1] = iVar3;
  iVar3 = (int2)(*(uint4 *)(iVar8 + 0xc) >> 2);
  if (0x2f < *(uint4 *)(iVar8 + 0xc)) {
    iVar3 = 0xc;
  }
  param_2[3] = iVar3;
  uVar6 = *(uint4 *)(iVar8 + 8);
code_r0x00011d2e45bc:
  if (uVar6 < 0x302) {
    iVar3 = (int2)(uVar6 / 0xc);
    if (0x8f < uVar6) {
      iVar3 = 0xc;
    }
  }
  else {
    iVar3 = 0xc;
    if (0x101 < *(uint4 *)(iVar8 + 0xc)) {
      return;
    }
  }
  param_2[2] = iVar3;
  iVar3 = (int2)(*(uint4 *)(iVar8 + 0xc) >> 2);
  if (0x2f < *(uint4 *)(iVar8 + 0xc)) {
    iVar3 = 0xc;
  }
  param_2[4] = iVar3;
  return;
}
