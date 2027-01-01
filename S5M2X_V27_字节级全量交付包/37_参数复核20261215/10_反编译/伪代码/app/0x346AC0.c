
void F_346AC0(int4 *param_1)

{
  uint4 uVar1;
  uint2 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  int8 *piVar5;
  uint4 uVar6;
  xunknown4 xVar7;
  int8 iVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  xunknown1 xStack_10;
  xunknown1 xStack_f;
  xunknown8 xStack_c;
  
  piVar5 = piRam000000011cd7cdc0;
  if (*piRam000000011cd7cdc0 == 0) {
    iVar8 = 0;
  }
  else if (piRam000000011cd7cdc0[4] == 0) {
    iVar8 = 1;
  }
  else {
    if (piRam000000011cd7cdc0[8] != 0) goto code_r0x00011cd7caf4;
    iVar8 = 2;
  }
  piRam000000011cd7cdc0[iVar8 * 4] = *(int8 *)(param_1 + 4);
  piVar5[iVar8 * 4 + 1] = *(int8 *)(param_1 + 6);
  piVar5[iVar8 * 4 + 2] = *(int8 *)(param_1 + 8);
  *(xunknown1 *)(piVar5 + iVar8 * 4 + 3) = 1;
code_r0x00011cd7caf4:
  iVar8 = iRam000000011cd7cdc8;
  *(xunknown2 *)(iRam000000011cd7cdc8 + 8) = 0xb;
  *(xunknown1 *)(iVar8 + 10) = 1;
  *(xunknown1 *)(iVar8 + 0xd) = 0;
  *(xunknown1 *)(iVar8 + 0xd8) = 0;
  *(xunknown4 *)(iVar8 + 0x40) = 0x40002;
  *(xunknown4 *)(iVar8 + 0xf8) = 2;
  uVar1 = *param_1 + (uint4)*(uint1 *)(iRam000000011cd7cdd0 + 0x559f);
  *(int2 *)(iVar8 + 0x30) = (int2)uVar1;
  uVar1 = (uVar1 & 0xffff) + param_1[2];
  *(int2 *)(iVar8 + 0x32) = (int2)uVar1;
  uVar2 = *(uint2 *)(param_1 + 1);
  *(uint2 *)(iVar8 + 0x34) = uVar2;
  uVar3 = (uVar1 & 0xffff) >> 1;
  uVar1 = (uint4)uVar2 + param_1[3];
  uVar10 = uVar1 & 0xffff;
  *(int2 *)(iVar8 + 0x36) = (int2)uVar1;
  if (uVar3 < 0x200) {
    *(xunknown4 *)(iVar8 + 0x38) = 0;
  }
  else if (uVar3 < 0x400) {
    *(xunknown4 *)(iVar8 + 0x38) = 1;
  }
  else if (uVar3 < 0x800) {
    *(xunknown4 *)(iVar8 + 0x38) = 2;
  }
  else {
    xVar7 = 3;
    if (0xfff < uVar3) {
      xVar7 = 4;
    }
    *(xunknown4 *)(iVar8 + 0x38) = xVar7;
  }
  if (uVar10 >> 2 < 0x400) {
    *(xunknown4 *)(iRam000000011cd7cdc8 + 0x3c) = 0;
  }
  else {
    uVar10 = uVar10 >> 2;
    if (uVar10 < 0x800) {
      *(xunknown4 *)(iRam000000011cd7cdc8 + 0x3c) = 1;
    }
    else if (uVar10 < 0x1000) {
      *(xunknown4 *)(iRam000000011cd7cdc8 + 0x3c) = 2;
    }
    else if (uVar10 < 0x2000) {
      *(xunknown4 *)(iRam000000011cd7cdc8 + 0x3c) = 3;
    }
    else {
      *(xunknown4 *)(iRam000000011cd7cdc8 + 0x3c) = 4;
    }
  }
  func_0x00011cd8d2e0();
  uVar2 = *(uint2 *)(iRam000000011cd7cdc8 + 0x40);
  uVar1 = 0;
  if (uVar2 != 0) {
    uVar1 = ((int4)(uint4)*(uint2 *)(iRam000000011cd7cdc8 + 0x30) >> (*(uint4 *)(iRam000000011cd7cdc8 + 0x38) & 0x1f)
            & 0xffffU) / (uint4)uVar2;
  }
  uVar10 = 0;
  if (uVar2 != 0) {
    uVar10 = ((int4)(uint4)*(uint2 *)(iRam000000011cd7cdc8 + 0x32) >> (*(uint4 *)(iRam000000011cd7cdc8 + 0x38) & 0x1f)
             & 0xffffU) / (uint4)uVar2;
  }
  uVar2 = *(uint2 *)(iRam000000011cd7cdc8 + 0x42);
  uVar3 = 0;
  if (uVar2 != 0) {
    uVar3 = ((int4)(uint4)*(uint2 *)(iRam000000011cd7cdc8 + 0x34) >> (*(uint4 *)(iRam000000011cd7cdc8 + 0x3c) & 0x1f)
            & 0xffffU) / (uint4)uVar2;
  }
  uVar4 = 0;
  if (uVar2 != 0) {
    uVar4 = ((int4)(uint4)*(uint2 *)(iRam000000011cd7cdc8 + 0x36) >> (*(uint4 *)(iRam000000011cd7cdc8 + 0x3c) & 0x1f)
            & 0xffffU) / (uint4)uVar2;
  }
  uVar6 = func_0x00011cd8cc20(0,1);
  iVar8 = iRam000000011cd7cdd8;
  uVar9 = (uint4)*(uint2 *)(iRam000000011cd7cdd0 + 0x56a0);
  if (100 < *(uint2 *)(iRam000000011cd7cdd0 + 0x56a0)) {
    uVar9 = 100;
  }
  if (uVar9 < 10) {
    uVar9 = 10;
  }
  uVar11 = ((uVar10 - uVar1 & 0xffff) * (100 - uVar9)) / 200 & 0x7fff;
  uVar2 = (uint2)(((uVar4 - uVar3 & 0xffff) * (100 - uVar9)) / 200) & 0x7fff;
  uVar1 = uVar1 + uVar11;
  *(int2 *)(iRam000000011cd7cdd8 + 0x340) = (int2)uVar1;
  *(int2 *)(iVar8 + 0x342) = (int2)uVar10 - (int2)uVar11;
  *(uint2 *)(iVar8 + 0x344) = (int2)uVar3 + uVar2;
  *(uint2 *)(iVar8 + 0x346) = (int2)uVar4 - uVar2;
  *(xunknown1 *)(iRam000000011cd7cde0 + 0x8e) = 0;
  *(xunknown4 *)(iVar8 + 0x368) = 0;
  if ((uVar1 & 0xffff) < (uVar6 & 0xffff)) {
    *(int2 *)(iVar8 + 0x340) = (int2)uVar6;
  }
  *(xunknown2 *)(iRam000000011cd7cde0 + 0x79a) = 3;
  func_0x00011cd80990();
  xStack_10 = 1;
  xStack_f = 1;
  xStack_c = *(xunknown8 *)(param_1 + 10);
  func_0x00011cd80520(&xStack_10);
  return;
}
