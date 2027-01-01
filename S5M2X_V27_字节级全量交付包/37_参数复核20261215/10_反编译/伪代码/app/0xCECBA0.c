
void F_CECBA0(int4 param_1,char param_2,char *param_3,xunknown4 *param_4,xunknown4 *param_5,uint2 param_6,
             xunknown1 param_7,int8 param_8,int4 param_9,int4 *param_10,char param_11)

{
  int4 *piVar1;
  uint4 uVar2;
  int4 iVar3;
  xunknown2 xVar4;
  int2 iVar5;
  int4 iVar6;
  char cVar7;
  char cVar8;
  int2 iVar9;
  xunknown2 xVar10;
  xunknown2 xVar11;
  int2 iVar12;
  uint4 uVar13;
  xunknown1 *pxVar14;
  xunknown1 *pxVar15;
  xunknown2 *pxVar16;
  int8 iVar17;
  int8 iVar18;
  xunknown4 *pxVar19;
  xunknown8 *pxVar20;
  int4 *piVar21;
  int8 iVar22;
  xunknown4 *pxVar23;
  int4 *piVar24;
  int4 *piVar25;
  int4 iVar26;
  int4 *piVar27;
  int4 *piVar28;
  int4 *piVar29;
  int2 iStack_3f4;
  uint4 uStack_3f0;
  uint4 uStack_3ec;
  char acStack_3e0 [64];
  xunknown4 axStack_3a0 [78];
  char acStack_266 [64];
  char acStack_226 [86];
  xunknown1 axStack_1d0 [464];
  
  uVar2 = (uint4)param_6;
  func_0x00011ca3625c(axStack_3a0,0,0x3a0);
  acStack_3e0[0] = '\0';
  acStack_3e0[1] = '\0';
  acStack_3e0[2] = '\0';
  acStack_3e0[3] = '\0';
  acStack_3e0[4] = '\0';
  acStack_3e0[5] = '\0';
  acStack_3e0[6] = '\0';
  acStack_3e0[7] = '\0';
  acStack_3e0[8] = '\0';
  acStack_3e0[9] = '\0';
  acStack_3e0[10] = '\0';
  acStack_3e0[0xb] = '\0';
  acStack_3e0[0xc] = '\0';
  acStack_3e0[0xd] = '\0';
  acStack_3e0[0xe] = '\0';
  acStack_3e0[0xf] = '\0';
  acStack_3e0[0x10] = '\0';
  acStack_3e0[0x11] = '\0';
  acStack_3e0[0x12] = '\0';
  acStack_3e0[0x13] = '\0';
  acStack_3e0[0x14] = '\0';
  acStack_3e0[0x15] = '\0';
  acStack_3e0[0x16] = '\0';
  acStack_3e0[0x17] = '\0';
  acStack_3e0[0x18] = '\0';
  acStack_3e0[0x19] = '\0';
  acStack_3e0[0x1a] = '\0';
  acStack_3e0[0x1b] = '\0';
  acStack_3e0[0x1c] = '\0';
  acStack_3e0[0x1d] = '\0';
  acStack_3e0[0x1e] = '\0';
  acStack_3e0[0x1f] = '\0';
  acStack_3e0[0x20] = '\0';
  acStack_3e0[0x21] = '\0';
  acStack_3e0[0x22] = '\0';
  acStack_3e0[0x23] = '\0';
  acStack_3e0[0x24] = '\0';
  acStack_3e0[0x25] = '\0';
  acStack_3e0[0x26] = '\0';
  acStack_3e0[0x27] = '\0';
  acStack_3e0[0x28] = '\0';
  acStack_3e0[0x29] = '\0';
  acStack_3e0[0x2a] = '\0';
  acStack_3e0[0x2b] = '\0';
  acStack_3e0[0x2c] = '\0';
  acStack_3e0[0x2d] = '\0';
  acStack_3e0[0x2e] = '\0';
  acStack_3e0[0x2f] = '\0';
  acStack_3e0[0x30] = '\0';
  acStack_3e0[0x31] = '\0';
  acStack_3e0[0x32] = '\0';
  acStack_3e0[0x33] = '\0';
  acStack_3e0[0x34] = '\0';
  acStack_3e0[0x35] = '\0';
  acStack_3e0[0x36] = '\0';
  acStack_3e0[0x37] = '\0';
  acStack_3e0[0x38] = '\0';
  acStack_3e0[0x39] = '\0';
  acStack_3e0[0x3a] = '\0';
  acStack_3e0[0x3b] = '\0';
  acStack_3e0[0x3c] = '\0';
  acStack_3e0[0x3d] = '\0';
  acStack_3e0[0x3e] = '\0';
  acStack_3e0[0x3f] = '\0';
  if ((*param_3 == '\0') || (param_3[1] == '\0')) {
    uStack_3f0 = 0;
    uStack_3ec = 0;
  }
  else {
    uStack_3ec = (uint4)(param_10[9] < param_10[6]);
    uStack_3f0 = (uint4)(param_10[3] < *param_10);
  }
  piVar29 = param_10 + 6;
  xVar4 = *(xunknown2 *)(param_5 + 2);
  iVar12 = (int2)param_9;
  pxVar23 = axStack_3a0;
  iVar6 = uVar2 - 1;
  iVar22 = 0;
  iStack_3f4 = (int2)param_9 + -0x40;
  iVar9 = (int2)param_9 + -1;
  xVar10 = (xunknown2)((uint4)param_5[3] >> 1);
  iVar5 = (int2)*param_5 - (int2)*param_4;
  piVar1 = param_10 + (uint8)(uint2)iVar6 + 7;
  xVar11 = (xunknown2)((uint4)((param_5[1] - param_4[1]) - ((int4)(param_5[1] - param_4[1]) >> 0x1f)) >> 1);
  iVar26 = 0;
  piVar27 = piVar29;
  piVar28 = piVar1;
  if (param_2 == '\0') goto code_r0x00011d722f78;
code_r0x00011d722ca8:
  *pxVar23 = 1;
  do {
    pxVar16 = (xunknown2 *)((int8)pxVar23 + 0xaa);
    iVar17 = 1;
    uVar13 = 0;
    do {
      iVar18 = iVar17;
      if (uVar13 == 0) {
        iVar18 = iVar17 + 1;
        *(xunknown8 *)(pxVar23 + 2) = 0;
        *(xunknown1 *)((int8)pxVar23 + iVar17 + 0x97) = param_7;
        *pxVar16 = xVar4;
        pxVar16[0x12] = 0;
        pxVar16[0x24] = xVar4;
        pxVar16[0x36] = iVar5;
        pxVar16 = pxVar16 + 1;
        uVar13 = 1;
      }
      if ((param_2 == '\0') || ((uVar13 <= uVar2 & param_3[iVar22]) == 0)) {
        *(xunknown8 *)(pxVar23 + iVar18 * 2) = 0;
      }
      else {
        *(xunknown8 *)(pxVar23 + iVar18 * 2) = *(xunknown8 *)(param_8 + iVar18 * 8 + 8);
      }
      *(xunknown1 *)((int8)pxVar23 + iVar18 + 0x97) = param_7;
      *pxVar16 = xVar4;
      pxVar16[0x12] = 0;
      pxVar16[0x24] = xVar4;
      pxVar16[0x36] = iVar5;
      uVar13 = uVar13 + 1 & 0xffff;
      iVar17 = iVar18 + 1;
      pxVar16 = pxVar16 + 1;
    } while (uVar13 != 9);
    pxVar15 = (xunknown1 *)((int8)pxVar23 + 0x13a);
    do {
      pxVar14 = pxVar15 + 1;
      *pxVar15 = 0;
      pxVar15 = pxVar14;
    } while (pxVar14 != (xunknown1 *)((int8)pxVar23 + 0x17a));
    cVar8 = (char)param_6;
    if ((param_2 == '\0') || (param_3[iVar22] == '\0')) goto code_r0x00011d722d88;
    if (param_3[1 - iVar22] == '\0') {
      if (param_11 != '\0') {
        if (param_6 != 0) {
          uVar13 = 0;
          piVar21 = piVar29;
          do {
            piVar24 = piVar21 + 1;
            cVar7 = '\0';
            if (param_6 != 0) {
              cVar7 = (char)(uVar13 / uVar2);
            }
            acStack_266[*piVar21] = ((char)uVar13 - cVar7 * cVar8) + '\x01';
            uVar13 = uVar13 + 2;
            piVar21 = piVar24;
          } while (piVar1 != piVar24);
          uVar13 = 1;
          piVar21 = piVar29;
          do {
            piVar25 = piVar21 + 1;
            cVar7 = '\0';
            if (param_6 != 0) {
              cVar7 = (char)(uVar13 / uVar2);
            }
            acStack_3e0[*piVar21] = ((char)uVar13 - cVar7 * cVar8) + '\x01';
            uVar13 = uVar13 + 2;
            piVar21 = piVar25;
          } while (piVar24 != piVar25);
          goto code_r0x00011d722d88;
        }
        goto code_r0x00011d722f80;
      }
      if ((param_6 == 0) || (acStack_266[(int8)*piVar27 + (int8)iVar26 * 0x1d0] = '\x01', uVar2 < 2))
      goto code_r0x00011d722f80;
      acStack_266[(int8)piVar27[1] + (int8)iVar26 * 0x1d0] = '\x02';
      if (uVar2 != 2) {
        acStack_266[(int8)piVar27[2] + (int8)iVar26 * 0x1d0] = '\x03';
      }
code_r0x00011d722d90:
      iVar3 = piVar27[iVar6];
      *(char *)((int8)pxVar23 + 0x1ba) = (char)(iVar3 + 1);
      *(int2 *)(pxVar23 + 0x6f) = (int2)(iVar3 + 1);
      *(int2 *)(pxVar23 + 0x70) = iVar9 - (int2)*piVar27;
    }
    else {
      if (uStack_3ec == (uint4)iVar22) {
        if (param_6 != 0) {
          uVar13 = 0;
          piVar21 = piVar27;
          do {
            piVar24 = piVar21 + 1;
            cVar7 = '\0';
            if (param_6 != 0) {
              cVar7 = (char)(uVar13 / uVar2);
            }
            acStack_266[(int8)*piVar21 + (int8)iVar26 * 0x1d0] = ((char)uVar13 - cVar7 * cVar8) + '\x01';
            uVar13 = uVar13 + 2;
            piVar21 = piVar24;
          } while (piVar28 != piVar24);
          goto code_r0x00011d722d88;
        }
      }
      else if (param_6 != 0) {
        uVar13 = 1;
        piVar21 = piVar27;
        do {
          piVar24 = piVar21 + 1;
          cVar7 = '\0';
          if (param_6 != 0) {
            cVar7 = (char)(uVar13 / uVar2);
          }
          acStack_266[(int8)*piVar21 + (int8)iVar26 * 0x1d0] = ((char)uVar13 - cVar7 * cVar8) + '\x01';
          uVar13 = uVar13 + 2;
          piVar21 = piVar24;
        } while (piVar28 != piVar24);
code_r0x00011d722d88:
        if (1 < uVar2) goto code_r0x00011d722d90;
      }
code_r0x00011d722f80:
      if (param_9 < 0x41) {
        *(xunknown1 *)((int8)pxVar23 + 0x1ba) = (xunknown1)param_9;
        *(int2 *)(pxVar23 + 0x6f) = iVar12;
        *(xunknown2 *)(pxVar23 + 0x70) = 0;
      }
      else {
        *(xunknown1 *)((int8)pxVar23 + 0x1ba) = 0x40;
        *(xunknown2 *)(pxVar23 + 0x6f) = 0x40;
        *(int2 *)(pxVar23 + 0x70) = iStack_3f4;
      }
    }
    *(xunknown2 *)(pxVar23 + 0x71) = xVar10;
    *(xunknown2 *)(pxVar23 + 0x72) = xVar11;
    pxVar19 = pxVar23 + 0x2f;
    pxVar20 = (xunknown8 *)(pxVar23 + 0x14);
    iVar17 = 0;
    do {
      if (iVar17 == 0) {
        *(xunknown8 *)(pxVar23 + 0x14) = 0;
      }
      else if ((param_2 == '\0') || ((((uint4)iVar17 & 0xffff) <= uVar2 & param_3[iVar22]) == 0)) {
        *pxVar20 = 0;
      }
      else {
        *pxVar20 = *(xunknown8 *)(param_8 + iVar17 * 8 + -8);
      }
      *(xunknown1 *)((int8)pxVar23 + iVar17 + 0xa1) = param_7;
      *(xunknown2 *)pxVar19 = xVar4;
      *(xunknown2 *)(pxVar19 + 9) = 0;
      *(xunknown2 *)(pxVar19 + 0x12) = xVar4;
      *(int2 *)(pxVar19 + 0x1b) = iVar5;
      iVar17 = iVar17 + 1;
      pxVar19 = (xunknown4 *)((int8)pxVar19 + 2);
      pxVar20 = pxVar20 + 1;
    } while (iVar17 != 9);
    do {
      pxVar15 = pxVar14 + 1;
      *pxVar14 = 0;
      pxVar14 = pxVar15;
    } while ((xunknown1 *)((int8)pxVar23 + 0x1ba) != pxVar15);
    if ((param_2 == '\0') || (param_3[iVar22] == '\0')) goto code_r0x00011d722e90;
    if (param_3[1 - iVar22] == '\0') {
      if ((param_6 == 0) || (acStack_226[(int8)piVar27[-6] + (int8)iVar26 * 0x1d0] = '\x01', uVar2 < 2))
      goto code_r0x00011d722fa0;
      acStack_226[(int8)piVar27[-5] + (int8)iVar26 * 0x1d0] = '\x02';
      if (uVar2 != 2) {
        acStack_226[(int8)piVar27[-4] + (int8)iVar26 * 0x1d0] = '\x03';
      }
code_r0x00011d722e98:
      iVar26 = piVar27[(int8)iVar6 + -6];
      *(char *)((int8)pxVar23 + 0x1bb) = (char)(iVar26 + 1);
      *(int2 *)((int8)pxVar23 + 0x1be) = (int2)(iVar26 + 1);
      *(int2 *)((int8)pxVar23 + 0x1c2) = iVar9 - (int2)piVar27[-6];
    }
    else {
      if (uStack_3f0 == (uint4)iVar22) {
        if (param_6 != 0) {
          iVar17 = 0;
          do {
            uVar13 = (int4)iVar17 * 2;
            cVar7 = '\0';
            if (param_6 != 0) {
              cVar7 = (char)(uVar13 / uVar2);
            }
            acStack_226[(int8)param_10[iVar22 * 3 + iVar17] + (int8)iVar26 * 0x1d0] =
                 ((char)uVar13 - cVar7 * cVar8) + '\x01';
            iVar17 = iVar17 + 1;
          } while (((uint4)iVar17 & 0xffff) < uVar2);
          goto code_r0x00011d722e90;
        }
      }
      else if (param_6 != 0) {
        uVar13 = 1;
        piVar21 = piVar27 + -6;
        do {
          piVar24 = piVar21 + 1;
          cVar7 = '\0';
          if (param_6 != 0) {
            cVar7 = (char)(uVar13 / uVar2);
          }
          acStack_226[(int8)*piVar21 + (int8)iVar26 * 0x1d0] = ((char)uVar13 - cVar7 * cVar8) + '\x01';
          uVar13 = uVar13 + 2;
          piVar21 = piVar24;
        } while (piVar28 + -6 != piVar24);
code_r0x00011d722e90:
        if (1 < uVar2) goto code_r0x00011d722e98;
      }
code_r0x00011d722fa0:
      if (param_9 < 0x41) {
        *(xunknown1 *)((int8)pxVar23 + 0x1bb) = (xunknown1)param_9;
        *(int2 *)((int8)pxVar23 + 0x1be) = iVar12;
        *(xunknown2 *)((int8)pxVar23 + 0x1c2) = 0;
      }
      else {
        *(xunknown1 *)((int8)pxVar23 + 0x1bb) = 0x40;
        *(xunknown2 *)((int8)pxVar23 + 0x1be) = 0x40;
        *(int2 *)((int8)pxVar23 + 0x1c2) = iStack_3f4;
      }
    }
    *(xunknown2 *)((int8)pxVar23 + 0x1c6) = xVar10;
    *(xunknown2 *)((int8)pxVar23 + 0x1ca) = xVar11;
    pxVar23 = pxVar23 + 0x74;
    piVar27 = piVar27 + 3;
    piVar28 = piVar28 + 3;
    if (iVar22 != 0) {
      func_0x00011dacafd0(param_1,axStack_3a0);
      func_0x00011dacafd0(param_1 + 1,axStack_1d0);
      if (param_11 != '\0') {
        if (param_6 != 0) {
          do {
            piVar27 = piVar29 + 1;
            acStack_266[*piVar29] = acStack_3e0[*piVar29];
            piVar29 = piVar27;
          } while (piVar27 != piVar1);
        }
        func_0x00011dacafd0(param_1 + 2,axStack_1d0);
        func_0x00011dacafd0(param_1 + 3,axStack_3a0);
      }
      return;
    }
    iVar22 = 1;
    iVar26 = 1;
    if (param_2 != '\0') goto code_r0x00011d722ca8;
code_r0x00011d722f78:
    *pxVar23 = 0;
  } while( true );
}
