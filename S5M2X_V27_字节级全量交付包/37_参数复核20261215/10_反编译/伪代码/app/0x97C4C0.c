
void F_97C4C0(int4 *param_1,int4 param_2,int4 param_3,xunknown1 param_4,xunknown1 param_5,xunknown1 param_6,
             xunknown1 param_7,xunknown2 param_8,xunknown1 param_9,xunknown4 param_10)

{
  int4 iVar1;
  int4 iVar2;
  int4 iVar3;
  int4 iVar4;
  xunknown4 xVar5;
  xunknown1 xVar6;
  xunknown2 xVar7;
  xunknown2 xVar8;
  xunknown2 xVar9;
  xunknown2 xVar10;
  uint2 uVar11;
  xunknown2 xVar12;
  int4 iVar13;
  xunknown8 xVar14;
  xunknown8 *pxVar15;
  int4 *piVar16;
  int4 *piVar17;
  int8 iVar18;
  int8 iVar19;
  int8 extraout_x8;
  int8 extraout_x12;
  uint4 uVar20;
  uint8 extraout_x13;
  xunknown2 xVar21;
  xunknown2 xVar22;
  xunknown4 xVar23;
  xunknown2 xVar24;
  int4 iVar25;
  uint4 uStack_1dc;
  xunknown1 xStack_1d8;
  int4 iStack_1d4;
  int4 iStack_1cc;
  int4 iStack_1c8;
  xunknown4 xStack_1ac;
  xunknown4 *pxStack_1a8;
  xunknown1 axStack_19c [12];
  xunknown2 xStack_190;
  xunknown2 xStack_18c;
  int4 iStack_170;
  uint4 uStack_16c;
  xunknown4 xStack_168;
  int4 iStack_164;
  xunknown4 xStack_160;
  int4 iStack_15c;
  xunknown2 xStack_158;
  int4 iStack_154;
  xunknown8 xStack_150;
  xunknown8 xStack_148;
  xunknown8 xStack_140;
  xunknown2 xStack_138;
  xunknown2 xStack_136;
  xunknown4 xStack_134;
  xunknown4 xStack_130;
  xunknown2 xStack_12c;
  xunknown2 xStack_12a;
  xunknown2 xStack_128;
  xunknown4 xStack_124;
  uint4 uStack_120;
  xunknown4 xStack_11c;
  xunknown2 xStack_118;
  xunknown4 xStack_114;
  int4 iStack_110;
  int4 iStack_10c;
  int4 iStack_108;
  int4 iStack_104;
  int4 iStack_100;
  xunknown1 xStack_fc;
  xunknown2 xStack_fa;
  xunknown1 xStack_f8;
  int4 iStack_f4;
  xunknown1 xStack_e2;
  xunknown2 xStack_e0;
  xunknown1 axStack_d0 [4];
  xunknown4 xStack_cc;
  xunknown2 xStack_9a;
  xunknown4 xStack_94;
  
  func_0x00011ca370a4(&iStack_170,xRam000000011d3b2b58,0x98);
  func_0x00011d3b1040(&xStack_1ac);
  xVar14 = F_97C220(param_2,param_3,param_4,param_5);
  xVar6 = *(xunknown1 *)(iRam000000011d3b2b60 + 0x74);
  *(xunknown1 *)(iRam000000011d3b2b60 + 0x74) = param_7;
  iVar13 = func_0x00011d3b2100(xVar14,param_2);
  if (iVar13 == 0) {
    pxVar15 = *(xunknown8 **)(param_1 + 4);
    xStack_150 = *pxVar15;
    xVar7 = *(xunknown2 *)pxVar15;
    xVar8 = *(xunknown2 *)((int8)pxVar15 + 4);
    xStack_1d8 = *(xunknown1 *)((int8)pxVar15 + 6);
  }
  else {
    xVar7 = *(xunknown2 *)(extraout_x8 + 0x20);
    xVar8 = *(xunknown2 *)(extraout_x8 + 0x24);
    xStack_150 = *(xunknown8 *)(extraout_x8 + 0x20);
    xStack_1d8 = *(xunknown1 *)(extraout_x8 + 0x26);
    pxVar15 = *(xunknown8 **)(param_1 + 4);
  }
  iVar18 = *(int8 *)(extraout_x12 + 0xb60);
  *(xunknown2 *)(iVar18 + 0x20) = *(xunknown2 *)pxVar15;
  *(xunknown2 *)(iVar18 + 0x22) = *(xunknown2 *)((int8)pxVar15 + 2);
  *(xunknown2 *)(iVar18 + 0x24) = *(xunknown2 *)((int8)pxVar15 + 4);
  *(xunknown2 *)(iVar18 + 0x26) = *(xunknown2 *)((int8)pxVar15 + 6);
  uVar20 = (uint4)extraout_x13;
  if (*pcRam000000011d3b2b68 == '\0') {
    if (uVar20 < 0x1c) {
      uVar11 = *(uint2 *)(iRam000000011d3b2b70 + 0x4a6a);
      if ((uVar11 & 1) == 0) {
        if (*(int4 *)(iRam000000011d3b2b78 + (extraout_x13 & 0xffffffff) * 0x1c) == 0) goto code_r0x00011d3b25c4;
      }
      else if (uVar20 == 0x1b) {
        xVar22 = (xunknown2)param_1[3];
        xVar24 = (xunknown2)param_1[6];
        *(xunknown2 *)(iVar18 + 0x28) = xVar22;
        *(xunknown2 *)(iVar18 + 0x2a) = xVar24;
        if (*pcRam000000011d3b2b80 != '\0') goto code_r0x00011d3b25f4;
        goto code_r0x00011d3b2a04;
      }
      iVar18 = *(int8 *)(extraout_x12 + 0xb60);
      xVar22 = *(xunknown2 *)(iVar18 + 0x28);
      xVar24 = *(xunknown2 *)(iVar18 + 0x2a);
      *(int2 *)(iVar18 + 0x28) = (int2)param_1[3];
      *(int2 *)(iVar18 + 0x2a) = (int2)param_1[6];
      if (*pcRam000000011d3b2b80 == '\0') goto code_r0x00011d3b2a14;
    }
    else {
      xVar22 = (xunknown2)param_1[3];
      xVar24 = (xunknown2)param_1[6];
      *(xunknown2 *)(iVar18 + 0x28) = xVar22;
      *(xunknown2 *)(iVar18 + 0x2a) = xVar24;
      if (*pcRam000000011d3b2b80 == '\0') goto code_r0x00011d3b27ac;
    }
code_r0x00011d3b25f4:
    *pcRam000000011d3b2b80 = '\0';
code_r0x00011d3b25fc:
    xVar21 = (xunknown2)param_1[1];
    iVar13 = *param_1;
    iVar25 = param_1[2];
    piVar17 = *(int4 **)(param_1 + 10);
    iStack_10c = *piVar17;
    iStack_108 = piVar17[1];
    iStack_104 = piVar17[2];
    iStack_100 = piVar17[3];
    iVar1 = param_1[9];
    iVar4 = iVar25;
    iVar3 = iVar13;
    xVar9 = xVar21;
    uStack_1dc = uVar20;
    iStack_1d4 = param_2;
    iStack_1cc = iVar1;
    iStack_1c8 = param_3;
    xVar12 = param_8;
  }
  else {
    *pcRam000000011d3b2b68 = '\0';
code_r0x00011d3b25c4:
    xVar22 = (xunknown2)param_1[3];
    xVar24 = (xunknown2)param_1[6];
    iVar18 = *(int8 *)(extraout_x12 + 0xb60);
    *(xunknown2 *)(iVar18 + 0x28) = xVar22;
    *(xunknown2 *)(iVar18 + 0x2a) = xVar24;
    if (*pcRam000000011d3b2b80 != '\0') goto code_r0x00011d3b25f4;
    if (uVar20 < 0x1c) {
code_r0x00011d3b2a04:
      uVar11 = *(uint2 *)(iRam000000011d3b2b70 + 0x4a6a);
code_r0x00011d3b2a14:
      if ((uVar11 & 1) == 0) {
        if ((param_2 + 0xeffffffdU < 3) ||
           (*(int4 *)(iRam000000011d3b2b78 + (extraout_x13 & 0xffffffff) * 0x1c + 8) == 0)) goto code_r0x00011d3b25fc;
        goto code_r0x00011d3b27b4;
      }
      if (2 < param_2 + 0xeffffffdU) goto code_r0x00011d3b27b4;
      goto code_r0x00011d3b25fc;
    }
code_r0x00011d3b27ac:
    if (param_2 + 0xeffffffdU < 3) goto code_r0x00011d3b25fc;
code_r0x00011d3b27b4:
    piVar17 = *(int4 **)(extraout_x12 + 0xb60);
    xVar9 = (xunknown2)piVar17[6];
    xVar21 = (xunknown2)param_1[1];
    iStack_1d4 = *piVar17;
    iVar3 = piVar17[5];
    iVar25 = piVar17[7];
    iStack_10c = piVar17[0x19];
    iVar13 = *param_1;
    iVar1 = param_1[9];
    uStack_1dc = piVar17[1];
    iStack_108 = piVar17[0x1a];
    iStack_1c8 = piVar17[0x18];
    iStack_104 = piVar17[0x1b];
    xVar12 = *(xunknown2 *)((int8)piVar17 + 0x76);
    iVar4 = param_1[2];
    iStack_100 = piVar17[0x1c];
    iStack_1cc = piVar17[0x1f];
    piVar17 = *(int4 **)(param_1 + 10);
  }
  piVar16 = *(int4 **)(extraout_x12 + 0xb60);
  *(xunknown2 *)(piVar16 + 6) = xVar21;
  *(xunknown2 *)((int8)piVar16 + 0x76) = param_8;
  iVar2 = *piVar17;
  *piVar16 = param_2;
  piVar16[1] = uVar20;
  piVar16[5] = iVar13;
  piVar16[7] = iVar4;
  piVar16[0x18] = param_3;
  piVar16[0x19] = iVar2;
  piVar16[0x1f] = iVar1;
  piVar16[0x1a] = piVar17[1];
  iVar13 = piVar17[3];
  piVar16[0x1b] = piVar17[2];
  piVar16[0x1c] = iVar13;
  xVar23 = param_10;
  if (*pcRam000000011d3b2b88 == '\0') {
    if ((uVar20 < 0x1c) && ((*(uint2 *)(iRam000000011d3b2b70 + 0x4a6a) & 1) == 0)) {
      if ((param_2 + 0xeffffffdU < 3) || (*(int4 *)(iRam000000011d3b2b78 + extraout_x13 * 0x1c + 0xc) == 0))
      goto code_r0x00011d3b269c;
    }
    else if (param_2 + 0xeffffffdU < 3) goto code_r0x00011d3b269c;
    xVar23 = *(xunknown4 *)(*(int8 *)(extraout_x12 + 0xb60) + 0x10);
  }
  else {
    *pcRam000000011d3b2b88 = '\0';
  }
code_r0x00011d3b269c:
  *(xunknown4 *)(*(int8 *)(extraout_x12 + 0xb60) + 0x10) = param_10;
  func_0x00011d3ae230(iVar3,&pxStack_1a8);
  func_0x00011d3ae200(iVar3,xVar9,iVar25,0,axStack_d0);
  func_0x00011d3ae240(iVar3,xVar9,iVar25,axStack_19c);
  xVar14 = xStack_150;
  iVar18 = iRam000000011d3b2b90;
  xVar21 = *(xunknown2 *)(pxStack_1a8 + 5);
  xVar10 = *(xunknown2 *)((int8)pxStack_1a8 + 0x16);
  xStack_140 = *(xunknown8 *)(pxStack_1a8 + 6);
  xStack_138 = *(xunknown2 *)(pxStack_1a8 + 8);
  xStack_136 = *(xunknown2 *)((int8)pxStack_1a8 + 0x22);
  uVar11 = *(uint2 *)((int8)pxStack_1a8 + 0x82);
  xStack_12c = *(xunknown2 *)((int8)pxStack_1a8 + 0x4a);
  xStack_134 = pxStack_1a8[4];
  if (uStack_1dc < 0x1c) {
    if (iStack_1d4 + 0xeffffffdU < 3) {
      xStack_114 = 1;
    }
    else {
      xStack_114 = *(xunknown4 *)(iRam000000011d3b2b78 + (uint8)uStack_1dc * 0x1c + 0x18);
    }
    iVar19 = iRam000000011d3b2b78 + (uint8)uStack_1dc * 0x1c;
    xStack_11c = *(xunknown4 *)(iVar19 + 0x10);
    xStack_118 = *(xunknown2 *)(iVar19 + 0x14);
  }
  else {
    xStack_114 = 0;
    xStack_118 = 0x200;
    xStack_11c = 0;
  }
  iStack_164 = param_1[7];
  *(char *)(iRam000000011d3b2b90 + 0x540) = (char)iVar3;
  *(char *)(iVar18 + 0x541) = (char)((uint4)iVar3 >> 8);
  *(char *)(iVar18 + 0x542) = (char)xVar7;
  *(char *)(iVar18 + 0x543) = (char)((uint2)xVar7 >> 8);
  *(char *)(iVar18 + 0x544) = (char)xVar8;
  *(char *)(iVar18 + 0x545) = (char)((uint2)xVar8 >> 8);
  *(xunknown1 *)(iVar18 + 0x546) = xStack_1d8;
  *(xunknown1 *)(iVar18 + 0x547) = 0;
  *(char *)(iVar18 + 0x548) = (char)xVar22;
  *(char *)(iVar18 + 0x549) = (char)((uint2)xVar22 >> 8);
  *(char *)(iVar18 + 0x54a) = (char)xVar24;
  *(char *)(iVar18 + 0x54b) = (char)((uint2)xVar24 >> 8);
  *(char *)(iVar18 + 0x54c) = (char)xVar9;
  *(char *)(iVar18 + 0x54d) = (char)((uint2)xVar9 >> 8);
  *(char *)(iVar18 + 0x550) = (char)xStack_94;
  *(char *)(iVar18 + 0x551) = (char)((uint4)xStack_94 >> 8);
  *(char *)(iVar18 + 0x54e) = (char)xStack_9a;
  *(char *)(iVar18 + 0x54f) = (char)((uint2)xStack_9a >> 8);
  xVar5 = *pxStack_1a8;
  *(xunknown1 *)(iVar18 + 0x55a) = *(xunknown1 *)(iVar18 + 0x55a);
  *(char *)(iVar18 + 0x55b) = (char)xVar5;
  iStack_170 = iStack_1d4;
  xStack_168 = xStack_1ac;
  uStack_16c = uStack_1dc;
  xStack_130 = xStack_94;
  xStack_124 = xStack_cc;
  uStack_120 = (uint4)uVar11;
  xStack_150 = CONCAT62(xStack_150._2_6_,xVar7);
  xStack_150._7_1_ = SUB81(xVar14,7);
  xStack_150._0_7_ = CONCAT16(xStack_1d8,CONCAT24(xVar8,(xunknown4)xStack_150));
  xStack_148 = CONCAT26(xVar10,CONCAT24(xVar21,CONCAT22(xVar24,xVar22)));
  xStack_12a = xStack_190;
  xStack_128 = xStack_9a;
  iStack_110 = iStack_1c8;
  xStack_f8 = param_9;
  iStack_f4 = iStack_1cc;
  xStack_e0 = xStack_18c;
  xStack_160 = xVar23;
  iStack_15c = iVar3;
  xStack_158 = xVar9;
  iStack_154 = iVar25;
  xStack_fc = xVar6;
  xStack_fa = xVar12;
  xStack_e2 = param_6;
  func_0x00011ca370a4(xRam000000011d3b2b98,&iStack_170,0x98);
  return;
}
