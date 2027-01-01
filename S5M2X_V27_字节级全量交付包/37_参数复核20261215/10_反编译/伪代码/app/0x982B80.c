
uint4 F_982B80(xunknown4 param_1,xunknown2 param_2,int4 param_3,xunknown4 param_4,xunknown8 *param_5)

{
  int8 iVar1;
  int4 iVar2;
  int4 iVar3;
  uint2 uVar4;
  int2 iVar5;
  int2 iVar6;
  uint2 uVar7;
  uint2 uVar8;
  int2 iVar9;
  uint2 uVar10;
  int4 iVar11;
  int2 iVar12;
  int2 iVar13;
  int2 iVar14;
  uint2 uVar15;
  uint4 uVar16;
  uint4 uVar17;
  uint4 uVar18;
  int2 iVar19;
  int2 iVar20;
  uint8 uVar21;
  int2 iVar22;
  int2 extraout_w9;
  int8 iVar23;
  int2 iVar24;
  int2 iVar25;
  uint4 uVar26;
  uint4 uVar27;
  int2 iVar28;
  uint2 uStack_12;
  int8 iStack_10;
  int8 iStack_8;
  
  uStack_12 = 0;
  uVar16 = func_0x00011d3ae230(param_4,&iStack_8);
  uVar4 = *(uint2 *)(iStack_8 + 4);
  uVar18 = 0;
  uVar17 = (uint4)*(uint2 *)(iStack_8 + 0x46);
  if (uVar4 / 100 != 0) {
    uVar18 = uVar17 / (uVar4 / 100);
  }
  iVar12 = 0;
  if (uVar4 != 0) {
    iVar12 = (int2)((uVar17 * 100) / (uint4)uVar4);
  }
  if ((uVar17 - uVar18 * (uVar4 / 100) & 0xffff) == 0) {
    iVar12 = iVar12 + -2;
  }
  else {
    iVar12 = iVar12 + -1;
  }
  uVar17 = func_0x00011d3ae230(param_1,&iStack_10);
  uVar18 = func_0x00011d3b83d0(param_1,param_2,param_3,&uStack_12);
  uVar18 = uVar16 | uVar17 | uVar18;
  uVar21 = (uint8)uStack_12;
  iVar23 = *(int8 *)(iRam000000011d3b9058 + uVar21 * 0x10 + 8);
  iVar5 = *(int2 *)(iStack_8 + 0x38);
  uVar4 = *(uint2 *)(iStack_8 + 0x24);
  iVar6 = *(int2 *)(iStack_10 + 0x38);
  uVar7 = *(uint2 *)(iStack_10 + 0x24);
  iVar2 = *(int4 *)(iStack_10 + 0x78);
  if ((*(uint1 *)(iRam000000011d3b9060 + 0x4b96) & 1) == 0) {
    iVar25 = *(int2 *)(iStack_10 + 0x60);
    if (param_3 == 1) {
      iVar19 = *(int2 *)(*(int8 *)(iRam000000011d3b9068 + uVar21 * 0x18 + 8) + 0x20);
      goto code_r0x00011d3b8cb8;
    }
    iVar19 = *(int2 *)(iVar23 + 0x20);
    if (iVar2 == 1) goto code_r0x00011d3b8e54;
code_r0x00011d3b8cc0:
    iVar24 = iVar5;
    if (iVar2 == 2) {
      iVar14 = 0;
      iVar28 = iVar5;
    }
    else {
      iVar14 = 0;
      iVar28 = iVar5 + *(uint2 *)(iStack_8 + 0x3e);
    }
  }
  else {
    iVar25 = *(int2 *)(iRam000000011d3b9060 + 0x4b98);
    iVar19 = *(int2 *)(iRam000000011d3b9060 + 0x4b9c);
code_r0x00011d3b8cb8:
    if (iVar2 != 1) goto code_r0x00011d3b8cc0;
code_r0x00011d3b8e54:
    uVar27 = (uint4)uVar7;
    uVar16 = *(uint2 *)(iStack_10 + 0x3e) * uVar27;
    uVar26 = (uint4)uVar4;
    iVar3 = *(uint2 *)(iStack_8 + 0x3e) * uVar26 - uVar16;
    uVar17 = (uint4)(iVar3 - (iVar3 >> 0x1f)) >> 1;
    iVar14 = 0;
    if (uVar27 != 0) {
      iVar14 = (int2)((uVar17 & 0xffff) / uVar27);
    }
    iVar24 = iVar5 + (int2)uVar17;
    iVar28 = 0;
    if (uVar26 != 0) {
      iVar28 = (int2)(uVar16 / uVar26);
    }
    iVar28 = iVar24 + iVar28;
  }
  uVar15 = *(uint2 *)(iStack_8 + 0x40);
  uVar8 = *(uint2 *)(iStack_8 + 0x26);
  iVar9 = *(int2 *)(iStack_10 + 0x3c);
  uVar10 = *(uint2 *)(iStack_10 + 0x26);
  iVar3 = *(int4 *)(iStack_10 + 0x7c);
  if ((*(uint1 *)(iRam000000011d3b9060 + 0x4b96) & 1) == 0) {
    iVar22 = *(int2 *)(iStack_10 + 0x62);
    if (param_3 == 1) {
      iVar20 = *(int2 *)(*(int8 *)(iRam000000011d3b9068 + uVar21 * 0x18 + 8) + 0x22);
      goto code_r0x00011d3b8d28;
    }
    iVar20 = *(int2 *)(iVar23 + 0x22);
    if (iVar3 == 1) goto code_r0x00011d3b8eb8;
code_r0x00011d3b8d30:
    if (iVar3 == 2) {
      uVar15 = 0;
    }
    uVar17 = 0;
  }
  else {
    iVar22 = *(int2 *)(iRam000000011d3b9060 + 0x4b9a);
    iVar20 = *(int2 *)(iRam000000011d3b9060 + 0x4b9e);
code_r0x00011d3b8d28:
    if (iVar3 != 1) goto code_r0x00011d3b8d30;
code_r0x00011d3b8eb8:
    uVar16 = (uint4)*(uint2 *)(iStack_10 + 0x40) * (uint4)uVar10;
    iVar11 = (uint4)uVar15 * (uint4)uVar8 - uVar16;
    uVar17 = (uint4)(iVar11 - (iVar11 >> 0x1f)) >> 1 & 0xffff;
    uVar15 = 0;
    if (uVar8 != 0) {
      uVar15 = (uint2)(uVar16 / uVar8);
    }
    iVar13 = 0;
    if (uVar10 != 0) {
      iVar13 = (int2)(uVar17 / uVar10);
    }
    iVar20 = iVar20 - iVar13;
  }
  iVar12 = iVar12 + *(int2 *)(iStack_8 + 0x3c);
  iVar13 = (int2)uVar17 + iVar12;
  iVar23 = *(int8 *)(iStack_10 + 0x68);
  iVar1 = *(int8 *)(iStack_10 + 0x70);
  if (iVar2 == 0 || iVar23 != iRam000000011d3b9070) {
    if (iVar3 == 0 || iVar1 != iRam000000011d3b9070) {
      if (iVar2 != 0 || iVar23 != iRam000000011d3b9080) goto code_r0x00011d3b8d9c;
    }
    else {
code_r0x00011d3b8fb8:
      func_0x00011d3c1440(0,xRam000000011d3b9078,0x4ad);
      if (iVar2 != 0 || iVar23 != iRam000000011d3b9080) goto code_r0x00011d3b8dac;
    }
    func_0x00011d3c1440(0,xRam000000011d3b9078,0x4b2);
  }
  else {
    func_0x00011d3c1440(0,xRam000000011d3b9078,0x4a8);
    if (iVar3 != 0 && iVar1 == iRam000000011d3b9070) goto code_r0x00011d3b8fb8;
  }
code_r0x00011d3b8d9c:
  if (iVar3 == 0 && iVar1 == iRam000000011d3b9080) {
    func_0x00011d3c1440(0,xRam000000011d3b9078,0x4b7);
  }
code_r0x00011d3b8dac:
  *param_5 = CONCAT26(iVar20 + extraout_w9 + iVar9,
                      CONCAT24((iVar19 + iVar6) - iVar14,CONCAT22(iVar22 + iVar12,iVar25 + iVar5)));
  param_5[4] = iVar23;
  param_5[5] = iVar1;
  param_5[1] = CONCAT26(uVar15 + iVar13,CONCAT24(iVar13,CONCAT22(iVar28,iVar24)));
  param_5[2] = CONCAT26((int2)((uint4)iVar3 >> 0x10),CONCAT24((int2)iVar3,iVar2));
  param_5[3] = CONCAT26(uVar10,CONCAT24(uVar7,CONCAT22(uVar8,uVar4)));
  if (uVar18 != 0) {
    func_0x00011d3c1440(0,xRam000000011d3b9078,0x4bf);
  }
  return uVar18;
}
