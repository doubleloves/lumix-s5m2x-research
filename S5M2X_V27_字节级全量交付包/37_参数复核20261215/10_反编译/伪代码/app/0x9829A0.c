
uint4 F_9829A0(uint8 param_1,xunknown2 param_2,int4 param_3,xunknown2 *param_4)

{
  xunknown2 *pxVar1;
  xunknown4 xVar2;
  xunknown2 xVar3;
  int2 iVar4;
  int2 iVar5;
  int2 iVar6;
  xunknown2 xVar7;
  int2 iVar8;
  int2 iVar9;
  int2 iVar10;
  xunknown2 xVar11;
  uint2 uVar12;
  uint2 uVar13;
  int2 iVar14;
  int2 iVar15;
  xunknown2 xVar16;
  xunknown2 xVar17;
  uint4 uVar18;
  int8 iVar19;
  uint4 uVar20;
  xunknown4 *pxVar21;
  int2 iVar22;
  uint4 extraout_w9;
  uint4 uVar23;
  xunknown4 xVar24;
  xunknown2 xVar25;
  xunknown2 xVar26;
  uint2 uStack_a;
  int8 iStack_8;
  
  uStack_a = 0;
  func_0x00011d3ae230(param_1,&iStack_8);
  uVar18 = func_0x00011d3b83d0(param_1 & 0xffffffff,param_2,param_3,&uStack_a);
  if (param_3 == 1) {
    iVar19 = iRam000000011d3b8b70 + (uint8)uStack_a * 0x18;
    pxVar21 = *(xunknown4 **)(iVar19 + 8);
    pxVar1 = *(xunknown2 **)(iVar19 + 0x10);
    xVar26 = *pxVar1;
    xVar25 = pxVar1[1];
    uVar23 = (uint4)(uint2)pxVar1[4];
    iVar22 = pxVar1[2];
    xVar24 = *pxVar21;
    if (1 < *(uint2 *)(iStack_8 + 6)) {
      iVar22 = *(int2 *)((int8)pxVar21 + 0xe) + iVar22 * (*(uint2 *)(iStack_8 + 6) - 1);
    }
  }
  else {
    pxVar21 = *(xunknown4 **)(iRam000000011d3b8b68 + (uint8)uStack_a * 0x10 + 8);
    xVar26 = *(xunknown2 *)(pxVar21 + 2);
    xVar25 = *(xunknown2 *)((int8)pxVar21 + 10);
    uVar23 = (uint4)*(uint2 *)(pxVar21 + 5);
    iVar22 = *(int2 *)(pxVar21 + 3);
    if (1 < *(uint2 *)(iStack_8 + 6)) {
      iVar22 = *(int2 *)((int8)pxVar21 + 0xe) + iVar22 * (*(uint2 *)(iStack_8 + 6) - 1);
    }
    xVar24 = *pxVar21;
  }
  xVar3 = *(xunknown2 *)(iStack_8 + 0x44);
  iVar4 = *(int2 *)(iStack_8 + 0x4c);
  iVar5 = *(int2 *)(iStack_8 + 0x4a);
  iVar6 = *(int2 *)(iStack_8 + 0x48);
  xVar16 = *(xunknown2 *)(iStack_8 + 0x50);
  xVar7 = *(xunknown2 *)(iStack_8 + 0x52);
  iVar8 = *(int2 *)(iStack_8 + 0x58);
  iVar9 = *(int2 *)(iStack_8 + 0x56);
  iVar10 = *(int2 *)(iStack_8 + 0x54);
  xVar17 = *(xunknown2 *)(iStack_8 + 0x5c);
  xVar11 = *(xunknown2 *)(iStack_8 + 0x5e);
  uVar12 = *(uint2 *)(iStack_8 + 4);
  uVar13 = *(uint2 *)(iStack_8 + 0x40);
  uVar20 = ((*(uint2 *)(iStack_8 + 0x46) + uVar23 + (uint4)*(uint2 *)(iStack_8 + 0x3c)) * (uint4)uVar12) / 100;
  iVar14 = *(int2 *)(iStack_8 + 0x4e);
  iVar15 = *(int2 *)(iStack_8 + 0x5a);
  xVar2 = *(xunknown4 *)(iStack_8 + 0x84);
  *param_4 = xVar26;
  param_4[1] = xVar25;
  param_4[2] = iVar22;
  param_4[3] = (int2)uVar23;
  param_4[4] = xVar3;
  param_4[5] = iVar6 + iVar4 * iVar5;
  param_4[6] = iVar22 - iVar4 * iVar14;
  param_4[7] = xVar16;
  param_4[8] = xVar7;
  param_4[9] = iVar10 + iVar8 * iVar9;
  param_4[10] = iVar22 - iVar8 * iVar15;
  param_4[0xb] = xVar17;
  param_4[0xc] = xVar11;
  *(xunknown4 *)(param_4 + 0xe) = xVar24;
  param_4[0x10] = (int2)uVar20;
  param_4[0x11] = (int2)((int4)(((uint4)uVar13 + (uVar20 & 0xffff) + -1) * (uint4)uVar12) / 100);
  *(xunknown1 *)(param_4 + 0x14) = 0;
  *(xunknown4 *)(param_4 + 0x12) = xVar2;
  return extraout_w9 | uVar18;
}
