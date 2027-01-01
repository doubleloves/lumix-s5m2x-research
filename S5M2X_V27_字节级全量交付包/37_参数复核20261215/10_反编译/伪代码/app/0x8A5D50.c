
/* WARNING: Type propagation algorithm not settling */

uint8 F_8A5D50(uint8 param_1,uint4 param_2,char param_3,char *param_4)

{
  uint4 uVar1;
  int4 iVar2;
  int4 iVar3;
  int4 iVar4;
  int4 iVar5;
  int4 iVar6;
  int4 iVar7;
  uint4 uVar8;
  code *pcVar9;
  int4 *piVar10;
  uint8 uVar11;
  int4 *piVar12;
  xunknown8 xVar13;
  int4 iVar14;
  int4 iVar15;
  xunknown8 xVar16;
  xunknown8 xVar17;
  int8 iVar18;
  uint4 uVar19;
  int4 iVar20;
  uint4 uVar21;
  uint8 uVar22;
  uint4 uVar23;
  int4 iVar24;
  uint4 uVar25;
  int4 *piVar26;
  uint4 uVar27;
  int4 iVar28;
  int4 iVar29;
  int4 iVar30;
  int4 iVar31;
  int4 *piVar32;
  uint8 uStack_f0;
  xunknown8 xStack_e0;
  uint4 auStack_d8 [2];
  xunknown8 xStack_d0;
  xunknown8 xStack_c8;
  xunknown8 xStack_c0;
  xunknown8 xStack_b8;
  xunknown8 xStack_b0;
  xunknown8 xStack_a8;
  uint4 auStack_a0 [4];
  xunknown8 xStack_90;
  xunknown8 xStack_88;
  xunknown8 xStack_80;
  xunknown8 xStack_78;
  xunknown8 xStack_70;
  xunknown8 xStack_68;
  int4 aiStack_60 [12];
  
  if (param_4 == (char *)0x0) {
    return param_1;
  }
  uVar8 = (uint4)param_1 & 0xffff;
  if (*param_4 == '\0') {
    return 0;
  }
  uVar23 = 2;
  if (param_2 < 3) {
    uVar23 = *(uint4 *)(iRam000000011d2dbef8 + (uint8)param_2 * 4);
    if (param_3 != '\0') goto code_r0x00011d2dbdd4;
code_r0x00011d2dbd94:
    func_0x00011ca370a4(piRam000000011d2dbf10,param_4 + 4,0x2c);
    *puRam000000011d2dbf00 = (uint2)param_1;
    *puRam000000011d2dbf08 = uVar23;
  }
  else {
    if (param_3 == '\0') goto code_r0x00011d2dbd94;
code_r0x00011d2dbdd4:
    if ((((((*puRam000000011d2dbf00 != uVar8) || (*puRam000000011d2dbf08 != uVar23)) ||
          (*piRam000000011d2dbf10 != *(int4 *)(param_4 + 4))) ||
         ((piRam000000011d2dbf10[1] != *(int4 *)(param_4 + 8) ||
          (piRam000000011d2dbf10[2] != *(int4 *)(param_4 + 0xc))))) ||
        (piRam000000011d2dbf10[3] != *(int4 *)(param_4 + 0x10))) ||
       (((piRam000000011d2dbf10[4] != *(int4 *)(param_4 + 0x14) ||
         (piRam000000011d2dbf10[5] != *(int4 *)(param_4 + 0x18))) ||
        ((piRam000000011d2dbf10[6] != *(int4 *)(param_4 + 0x1c) ||
         (((piRam000000011d2dbf10[7] != *(int4 *)(param_4 + 0x20) ||
           (piRam000000011d2dbf10[8] != *(int4 *)(param_4 + 0x24))) ||
          (piRam000000011d2dbf10[9] != *(int4 *)(param_4 + 0x28))))))))) goto code_r0x00011d2dbd94;
    iVar24 = piRam000000011d2dbf10[10];
    iVar31 = *(int4 *)(param_4 + 0x2c);
    uVar11 = func_0x00011ca370a4(piRam000000011d2dbf10,param_4 + 4,0x2c);
    if (iVar24 == iVar31) {
      return uVar11;
    }
  }
  xStack_e0 = 0;
  auStack_d8[0] = 0;
  auStack_d8[1] = 0;
  xStack_d0 = 0;
  xStack_c8 = 0;
  xStack_c0 = 0;
  xStack_b8 = 0;
  xStack_b0 = 0;
  xStack_a8 = 0;
  auStack_a0[0] = 0;
  auStack_a0[1] = 0;
  auStack_a0[2] = 0;
  auStack_a0[3] = 0;
  xStack_90 = 0;
  xStack_88 = 0;
  xStack_80 = 0;
  xStack_78 = 0;
  xStack_70 = 0;
  xStack_68 = 0;
  aiStack_60[0] = 0;
  aiStack_60[1] = 0;
  aiStack_60[2] = 0;
  aiStack_60[3] = 0;
  aiStack_60[4] = 0;
  aiStack_60[5] = 0;
  aiStack_60[6] = 0;
  aiStack_60[7] = 0;
  aiStack_60[8] = 0;
  aiStack_60[9] = 0;
  aiStack_60[10] = 0;
  aiStack_60[0xb] = 0;
  iVar24 = *(int4 *)(param_4 + 0x2c);
  if ((int4 *)(param_4 + 4) == (int4 *)0x0) {
    if ((((*puRam000000011d454e98 & 1) != 0) && ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d454eb8,0x8d6,xRam000000011d454eb0,xRam000000011d454ea8);
    }
    return 2;
  }
  uVar21 = *(uint4 *)(param_4 + 0x10);
  if ((uVar21 & 1) != 0) {
    if ((*puRam000000011d454e98 & 1) == 0) {
      return 3;
    }
    if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
      return 3;
    }
    pcVar9 = (code *)func_0x00011ca368dc();
    if (pcVar9 == (code *)0x0) {
      return 3;
    }
    (*pcVar9)(xRam000000011d454ec0,0x8de,xRam000000011d454eb0,xRam000000011d454ea8,0x8de,uVar21);
    return 3;
  }
  uVar25 = *(uint4 *)(param_4 + 0x20);
  if (uVar25 == 0) {
    if ((*puRam000000011d454e98 & 1) == 0) {
      return 1;
    }
    if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
      return 1;
    }
    pcVar9 = (code *)func_0x00011ca368dc();
    if (pcVar9 == (code *)0x0) {
      return 1;
    }
    (*pcVar9)(xRam000000011d454ec8,0x8e2,xRam000000011d454eb0,xRam000000011d454ea8,0x8e2,0);
    return 1;
  }
  iVar31 = *(int4 *)(param_4 + 0x1c);
  if (iVar31 == 0) {
    if ((*puRam000000011d454e98 & 1) == 0) {
      return 1;
    }
    if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
      return 1;
    }
    pcVar9 = (code *)func_0x00011ca368dc();
    if (pcVar9 == (code *)0x0) {
      return 1;
    }
    (*pcVar9)(xRam000000011d454ed0,0x8e6,xRam000000011d454eb0,xRam000000011d454ea8,0x8e6,0);
    return 1;
  }
  if (iVar24 == 0) {
    if ((*puRam000000011d454e98 & 1) == 0) {
      return 1;
    }
    if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
      return 1;
    }
    pcVar9 = (code *)func_0x00011ca368dc();
    if (pcVar9 == (code *)0x0) {
      return 1;
    }
    (*pcVar9)(xRam000000011d454ed8,0x8ea,xRam000000011d454eb0,xRam000000011d454ea8,0x8ea,0);
    return 1;
  }
  if ((uVar25 & 1) != 0) {
    if ((*puRam000000011d454e98 & 1) == 0) {
      return 3;
    }
    if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
      return 3;
    }
    pcVar9 = (code *)func_0x00011ca368dc();
    if (pcVar9 == (code *)0x0) {
      return 3;
    }
    (*pcVar9)(xRam000000011d454ec8,0x8ee,xRam000000011d454eb0,xRam000000011d454ea8,0x8ee,uVar25);
    return 3;
  }
  iVar15 = 0;
  if (iVar31 != 0) {
    iVar15 = iVar24 / iVar31;
  }
  if (iVar24 - iVar15 * iVar31 != 1) {
    if ((*puRam000000011d454e98 & 1) == 0) {
      return 1;
    }
    if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
      return 1;
    }
    pcVar9 = (code *)func_0x00011ca368dc();
    if (pcVar9 == (code *)0x0) {
      return 1;
    }
    (*pcVar9)(xRam000000011d454ee0,0x8f2,xRam000000011d454eb0,xRam000000011d454ea8,0x8f2,iVar24,iVar31);
    return 1;
  }
  iVar30 = *(int4 *)(param_4 + 4);
  uVar27 = *(uint4 *)(param_4 + 8);
  iVar28 = *(int4 *)(param_4 + 0xc);
  iVar15 = *(int4 *)(param_4 + 0x14);
  iVar29 = *(int4 *)(param_4 + 0x18);
  func_0x00011d4ec770(uVar8);
  piVar10 = (int4 *)func_0x00011d4ec7a0();
  iVar6 = *piVar10;
  if (iVar6 - 0x16U < 2) {
code_r0x00011d454608:
    if ((((*puRam000000011d454e98 & 1) != 0) && ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d454ee8,0x8fb,xRam000000011d454eb0,xRam000000011d454ea8);
    }
    return 7;
  }
  if (iVar6 == 3) {
    piVar32 = piVar10 + 0x29;
    iVar6 = piVar10[0xc];
    uStack_f0 = (uint8)*(uint1 *)((int8)piVar10 + 0x139);
code_r0x00011d45482c:
    iVar20 = 1;
    iVar3 = *(int4 *)(param_4 + 0x24);
    iVar4 = *(int4 *)(param_4 + 0x28);
    iVar14 = 0;
  }
  else {
    piVar12 = (int4 *)0x0;
    do {
      piVar26 = piVar10;
      if (iVar6 == 2) {
        piVar12 = piVar26;
      }
      piVar10 = piVar26 + 0xb4;
      iVar6 = *piVar10;
      if (iVar6 - 0x16U < 2) goto code_r0x00011d454608;
    } while (iVar6 != 3);
    piVar32 = piVar26 + 0xdd;
    iVar6 = piVar26[0xc0];
    uStack_f0 = (uint8)*(uint1 *)((int8)piVar26 + 0x409);
    if (piVar12 == (int4 *)0x0) goto code_r0x00011d45482c;
    iVar3 = piVar12[0xc];
    iVar20 = *(int4 *)(*(int8 *)(piVar12 + 10) + 0x2cc);
    iVar14 = *(int4 *)(*(int8 *)(piVar12 + 10) + 0x430);
    iVar4 = piVar12[0xd];
  }
  uVar8 = iVar29 - iVar4;
  if ((uVar8 & 1) == 0) {
    if ((((*puRam000000011d454e98 & 1) == 0) || ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      return 1;
    }
    (*pcVar9)(xRam000000011d454ef0,0x918,xRam000000011d454eb0,xRam000000011d454ea8,0x918,iVar29);
    return 1;
  }
  if (iVar14 != 0 || iVar20 != 1) {
    uVar19 = iVar15 - iVar3;
    if ((int4)uVar19 < 0) {
      iVar15 = 0;
      if (iVar31 != 0) {
        iVar15 = (int4)((iVar31 + -1) - uVar19) / iVar31;
      }
      uVar19 = uVar19 + iVar15 * iVar31;
    }
    uVar1 = -(uVar19 & 1);
    if (-1 < (int4)uVar19) {
      uVar1 = uVar19 & 1;
    }
    iVar15 = iVar3 + ((int4)uVar19 / 4) * 2 + uVar1;
    if (iVar31 != 2) {
      iVar31 = iVar31 / 4 << 1;
    }
    if (iVar24 != 1) {
      iVar24 = ((iVar24 + 1) / 4) * 2 + -1;
    }
    if (iVar20 != 1) {
      if ((int4)uVar8 < 0) {
        iVar29 = 0;
        if (uVar25 != 0) {
          iVar29 = (int4)((uVar25 - 1) - uVar8) / (int4)uVar25;
        }
        uVar8 = uVar8 + iVar29 * uVar25;
      }
      uVar19 = -(uVar8 & 1);
      if (-1 < (int4)uVar8) {
        uVar19 = uVar8 & 1;
      }
      iVar29 = iVar4 + ((int4)uVar8 / 4) * 2 + uVar19;
      if ((uVar25 != 2) && ((uVar25 & 3) == 0)) {
        uVar25 = (int4)uVar25 / 4 << 1;
      }
    }
  }
  if (uVar21 == 0 && iVar28 == 0) {
    if ((piVar10[0xd] & 1U) != 0) {
      if ((((*puRam000000011d454e98 & 1) == 0) || ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0)) ||
         (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
        return 3;
      }
      xVar16 = 0x94a;
      xVar13 = 0x94a;
      uVar21 = piVar10[0xd];
      xVar17 = xRam000000011d454ef8;
code_r0x00011d454800:
      (*pcVar9)(xVar17,xVar13,xRam000000011d454eb0,xRam000000011d454ea8,xVar16,uVar21);
      return 3;
    }
    iVar28 = piVar10[0xe];
    uVar21 = piVar10[0xf];
    if ((uVar21 & 1) != 0) {
      if ((*puRam000000011d454e98 & 1) == 0) {
        return 3;
      }
      if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
        return 3;
      }
      pcVar9 = (code *)func_0x00011ca368dc();
      if (pcVar9 == (code *)0x0) {
        return 3;
      }
      xVar16 = 0x94e;
      xVar13 = 0x94e;
      xVar17 = xRam000000011d454f00;
      goto code_r0x00011d454800;
    }
    iVar30 = iVar3 + iVar6;
    uVar27 = iVar4 + piVar10[0xd];
  }
  else if ((uVar27 - iVar4 & 1) != 0) {
    if ((*puRam000000011d454e98 & 1) == 0) {
      return 3;
    }
    if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
      return 3;
    }
    pcVar9 = (code *)func_0x00011ca368dc();
    if (pcVar9 == (code *)0x0) {
      return 3;
    }
    xVar16 = 0x953;
    xVar13 = 0x953;
    xVar17 = xRam000000011d454f08;
    uVar21 = uVar27;
    goto code_r0x00011d454800;
  }
  iVar5 = iVar31 + -1;
  iVar20 = iVar5 + iVar24;
  iVar14 = 0;
  if (iVar31 != 0) {
    iVar14 = iVar15 / iVar31;
  }
  iVar15 = iVar15 - iVar14 * iVar31;
  iVar31 = 0;
  if (uVar25 != 0) {
    iVar31 = iVar29 / (int4)uVar25;
  }
  iVar29 = iVar29 - iVar31 * uVar25;
  piVar12 = aiStack_60;
  iVar18 = 0;
  iVar4 = uVar27 - iVar4;
  do {
    uVar8 = (uint4)*(uint2 *)((int8)piVar32 + iVar18 + 4);
    if (uVar8 != 0) {
      uVar19 = (uint4)*(uint2 *)((int8)piVar32 + iVar18 + 8);
      iVar31 = uVar19 + iVar6;
      if (iVar30 - iVar3 < iVar31) {
        iVar7 = (iVar30 + iVar28) - (iVar3 + iVar31);
        iVar14 = iVar3 + iVar31;
      }
      else {
        iVar7 = iVar28;
        iVar14 = iVar30;
      }
      iVar31 = iVar31 + uVar8;
      iVar2 = (iVar3 + iVar31) - iVar14;
      if ((iVar7 + iVar14) - iVar3 < iVar31) {
        iVar2 = (iVar30 + iVar28) - iVar14;
      }
      iVar31 = (iVar14 - iVar3) - uVar19;
      *(int4 *)((int8)auStack_d8 + iVar18 + -8) = iVar31;
      *(int4 *)((int8)auStack_a0 + iVar18) = iVar31;
      *(int4 *)((int8)auStack_d8 + iVar18 + -4) = iVar4;
      *(int4 *)((int8)auStack_d8 + iVar18) = iVar2;
      *(int4 *)((int8)auStack_a0 + iVar18 + 4) = iVar4;
      *(int4 *)((int8)auStack_a0 + iVar18 + 8) = iVar2;
      *(uint4 *)((int8)auStack_a0 + iVar18 + 0xc) = uVar21;
      *(int4 *)((int8)auStack_d8 + iVar18 + 4) = (piVar10[0xd] + piVar10[0xf]) - iVar4;
      iVar31 = 0;
      if (uVar25 != 0) {
        iVar31 = (int4)((uVar27 - iVar29) + (uVar25 - 1)) / (int4)uVar25;
      }
      iVar7 = 0;
      if (iVar20 != 0) {
        iVar7 = ((iVar14 - iVar15) + iVar20 + -1) / iVar20;
      }
      iVar14 = (iVar15 + iVar7 * iVar20) - iVar14;
      if (iVar5 < iVar14) {
        *piVar12 = 0;
        piVar12[2] = iVar14 - iVar5;
      }
      else {
        *piVar12 = iVar14;
        piVar12[2] = iVar24;
      }
      piVar12[1] = (iVar29 + iVar31 * uVar25) - uVar27;
      piVar12[3] = iVar24;
      piVar12[4] = iVar5;
      piVar12[5] = uVar25 - 1;
    }
    piVar12 = piVar12 + 6;
    iVar18 = iVar18 + 0x10;
  } while (iVar18 != 0x40);
  if (uVar23 < 2) {
    uVar8 = func_0x00011daf5680(uVar23,auStack_d8 + uStack_f0 * 4 + -2);
    uVar11 = (uint8)uVar8;
    if (uVar8 == 0) {
      uVar8 = func_0x00011daf57a0(uVar23,auStack_a0 + uStack_f0 * 4);
      uVar11 = (uint8)uVar8;
      if (uVar8 == 0) {
        piVar10 = aiStack_60 + uStack_f0 * 6;
code_r0x00011d454cb0:
        uVar11 = func_0x00011daf58c0(uVar23,piVar10);
        return uVar11 & 0xffffffff;
      }
      if ((*puRam000000011d454e98 & 1) == 0) {
        return uVar11;
      }
      if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
        return uVar11;
      }
      pcVar9 = (code *)func_0x00011ca368dc();
      if (pcVar9 == (code *)0x0) {
        return uVar11;
      }
      xVar16 = 0x9a5;
      uVar21 = auStack_a0[uStack_f0 * 4 + 3];
      uVar25 = auStack_a0[uStack_f0 * 4 + 2];
      uVar27 = auStack_a0[uStack_f0 * 4 + 1];
      uVar19 = auStack_a0[uStack_f0 * 4];
      xVar13 = 0x9a5;
      xVar17 = xRam000000011d454f18;
    }
    else {
      if ((*puRam000000011d454e98 & 1) == 0) {
        return uVar11;
      }
      if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
        return uVar11;
      }
      pcVar9 = (code *)func_0x00011ca368dc();
      if (pcVar9 == (code *)0x0) {
        return uVar11;
      }
      xVar16 = 0x997;
      uVar21 = auStack_d8[uStack_f0 * 4 + 1];
      uVar25 = auStack_d8[uStack_f0 * 4];
      uVar27 = auStack_d8[uStack_f0 * 4 + -1];
      uVar19 = auStack_d8[uStack_f0 * 4 + -2];
      xVar13 = 0x997;
      xVar17 = xRam000000011d454f10;
    }
    (*pcVar9)(xVar17,xVar13,xRam000000011d454eb0,xRam000000011d454ea8,xVar16,uVar23,uStack_f0,uVar19,uVar27,uVar25,
              uVar21,uVar8);
    return uVar11;
  }
  if (uVar23 != 2) {
    return 0;
  }
  uVar11 = func_0x00011daf5680(0,&xStack_e0);
  uVar22 = uVar11 & 0xffffffff;
  uVar8 = (uint4)uVar11;
  if (uVar8 == 0) {
    uVar11 = func_0x00011daf57a0(uVar11,auStack_a0);
    uVar22 = uVar11 & 0xffffffff;
    uVar8 = (uint4)uVar11;
    if (uVar8 == 0) {
      uVar8 = func_0x00011daf58c0(uVar11,aiStack_60);
      if (uVar8 != 0) {
        return (uint8)uVar8;
      }
      uVar8 = func_0x00011daf5680(1,&xStack_d0);
      uVar22 = (uint8)uVar8;
      if (uVar8 != 0) {
        if ((*puRam000000011d454e98 & 1) == 0) {
          return uVar22;
        }
        if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
          return uVar22;
        }
        pcVar9 = (code *)func_0x00011ca368dc();
        if (pcVar9 == (code *)0x0) {
          return uVar22;
        }
        xVar13 = 1;
        xVar17 = 0xa13;
        uVar11 = xStack_d0 & 0xffffffff;
        xVar16 = xRam000000011d454f20;
        uVar25 = (uint4)xStack_c8;
        uVar27 = xStack_c8._4_4_;
        uVar21 = xStack_d0._4_4_;
        goto code_r0x00011d454bac;
      }
      uVar8 = func_0x00011daf57a0(1,&xStack_90);
      uVar22 = (uint8)uVar8;
      if (uVar8 == 0) {
        piVar10 = aiStack_60 + 6;
        uVar23 = 1;
        goto code_r0x00011d454cb0;
      }
      if ((*puRam000000011d454e98 & 1) == 0) {
        return uVar22;
      }
      if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
        return uVar22;
      }
      pcVar9 = (code *)func_0x00011ca368dc();
      if (pcVar9 == (code *)0x0) {
        return uVar22;
      }
      xVar13 = 1;
      xVar17 = 0xa22;
      uVar23 = (uint4)xStack_90;
      uVar21 = xStack_90._4_4_;
      uVar25 = (uint4)xStack_88;
      uVar27 = xStack_88._4_4_;
    }
    else {
      if ((*puRam000000011d454e98 & 1) == 0) {
        return uVar22;
      }
      if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
        return uVar22;
      }
      pcVar9 = (code *)func_0x00011ca368dc();
      if (pcVar9 == (code *)0x0) {
        return uVar22;
      }
      xVar13 = 0;
      xVar17 = 0x9f5;
      uVar23 = auStack_a0[0];
      uVar21 = auStack_a0[1];
      uVar25 = auStack_a0[2];
      uVar27 = auStack_a0[3];
    }
    uVar11 = (uint8)uVar23;
    xVar16 = xRam000000011d454f28;
  }
  else {
    if ((*puRam000000011d454e98 & 1) == 0) {
      return uVar22;
    }
    if ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0) {
      return uVar22;
    }
    pcVar9 = (code *)func_0x00011ca368dc();
    if (pcVar9 == (code *)0x0) {
      return uVar22;
    }
    xVar13 = 0;
    xVar17 = 0x9e7;
    uVar11 = xStack_e0 & 0xffffffff;
    xVar16 = xRam000000011d454f20;
    uVar25 = auStack_d8[0];
    uVar27 = auStack_d8[1];
    uVar21 = xStack_e0._4_4_;
  }
code_r0x00011d454bac:
  (*pcVar9)(xVar16,xVar17,xRam000000011d454eb0,xRam000000011d454ea8,xVar17,xVar13,uVar11,uVar21,uVar25,uVar27,uVar8);
  return uVar22;
}
