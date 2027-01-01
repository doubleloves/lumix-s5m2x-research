
/* WARNING: Type propagation algorithm not settling */

uint8 F_A1E1F0(xunknown2 param_1,uint4 param_2,int4 *param_3)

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
  int4 iVar23;
  uint4 uVar24;
  int4 *piVar25;
  uint4 uVar26;
  int4 iVar27;
  int4 iVar28;
  int4 iVar29;
  int4 iVar30;
  int4 *piVar31;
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
  int4 aiStack_60 [24];
  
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
  aiStack_60[0xc] = 0;
  aiStack_60[0xd] = 0;
  aiStack_60[0xe] = 0;
  aiStack_60[0xf] = 0;
  aiStack_60[0x10] = 0;
  aiStack_60[0x11] = 0;
  aiStack_60[0x12] = 0;
  aiStack_60[0x13] = 0;
  aiStack_60[0x14] = 0;
  aiStack_60[0x15] = 0;
  aiStack_60[0x16] = 0;
  aiStack_60[0x17] = 0;
  iVar23 = param_3[10];
  if (param_3 == (int4 *)0x0) {
    if ((((*puRam000000011d454e98 & 1) != 0) && ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d454eb8,0x8d6,xRam000000011d454eb0,xRam000000011d454ea8);
    }
    return 2;
  }
  uVar8 = param_3[3];
  if ((uVar8 & 1) != 0) {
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
    (*pcVar9)(xRam000000011d454ec0,0x8de,xRam000000011d454eb0,xRam000000011d454ea8,0x8de,uVar8);
    return 3;
  }
  uVar24 = param_3[7];
  if (uVar24 == 0) {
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
  iVar30 = param_3[6];
  if (iVar30 == 0) {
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
  if (iVar23 == 0) {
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
  if ((uVar24 & 1) != 0) {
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
    (*pcVar9)(xRam000000011d454ec8,0x8ee,xRam000000011d454eb0,xRam000000011d454ea8,0x8ee,uVar24);
    return 3;
  }
  iVar15 = 0;
  if (iVar30 != 0) {
    iVar15 = iVar23 / iVar30;
  }
  if (iVar23 - iVar15 * iVar30 != 1) {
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
    (*pcVar9)(xRam000000011d454ee0,0x8f2,xRam000000011d454eb0,xRam000000011d454ea8,0x8f2,iVar23,iVar30);
    return 1;
  }
  iVar29 = *param_3;
  uVar26 = param_3[1];
  iVar27 = param_3[2];
  iVar15 = param_3[4];
  iVar28 = param_3[5];
  func_0x00011d4ec770(param_1);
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
    piVar31 = piVar10 + 0x29;
    iVar6 = piVar10[0xc];
    uStack_f0 = (uint8)*(uint1 *)((int8)piVar10 + 0x139);
code_r0x00011d45482c:
    iVar20 = 1;
    iVar3 = param_3[8];
    iVar4 = param_3[9];
    iVar14 = 0;
  }
  else {
    piVar12 = (int4 *)0x0;
    do {
      piVar25 = piVar10;
      if (iVar6 == 2) {
        piVar12 = piVar25;
      }
      piVar10 = piVar25 + 0xb4;
      iVar6 = *piVar10;
      if (iVar6 - 0x16U < 2) goto code_r0x00011d454608;
    } while (iVar6 != 3);
    piVar31 = piVar25 + 0xdd;
    iVar6 = piVar25[0xc0];
    uStack_f0 = (uint8)*(uint1 *)((int8)piVar25 + 0x409);
    if (piVar12 == (int4 *)0x0) goto code_r0x00011d45482c;
    iVar3 = piVar12[0xc];
    iVar20 = *(int4 *)(*(int8 *)(piVar12 + 10) + 0x2cc);
    iVar14 = *(int4 *)(*(int8 *)(piVar12 + 10) + 0x430);
    iVar4 = piVar12[0xd];
  }
  uVar21 = iVar28 - iVar4;
  if ((uVar21 & 1) == 0) {
    if ((((*puRam000000011d454e98 & 1) == 0) || ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      return 1;
    }
    (*pcVar9)(xRam000000011d454ef0,0x918,xRam000000011d454eb0,xRam000000011d454ea8,0x918,iVar28);
    return 1;
  }
  if (iVar14 != 0 || iVar20 != 1) {
    uVar19 = iVar15 - iVar3;
    if ((int4)uVar19 < 0) {
      iVar15 = 0;
      if (iVar30 != 0) {
        iVar15 = (int4)((iVar30 + -1) - uVar19) / iVar30;
      }
      uVar19 = uVar19 + iVar15 * iVar30;
    }
    uVar1 = -(uVar19 & 1);
    if (-1 < (int4)uVar19) {
      uVar1 = uVar19 & 1;
    }
    iVar15 = iVar3 + ((int4)uVar19 / 4) * 2 + uVar1;
    if (iVar30 != 2) {
      iVar30 = iVar30 / 4 << 1;
    }
    if (iVar23 != 1) {
      iVar23 = ((iVar23 + 1) / 4) * 2 + -1;
    }
    if (iVar20 != 1) {
      if ((int4)uVar21 < 0) {
        iVar28 = 0;
        if (uVar24 != 0) {
          iVar28 = (int4)((uVar24 - 1) - uVar21) / (int4)uVar24;
        }
        uVar21 = uVar21 + iVar28 * uVar24;
      }
      uVar19 = -(uVar21 & 1);
      if (-1 < (int4)uVar21) {
        uVar19 = uVar21 & 1;
      }
      iVar28 = iVar4 + ((int4)uVar21 / 4) * 2 + uVar19;
      if ((uVar24 != 2) && ((uVar24 & 3) == 0)) {
        uVar24 = (int4)uVar24 / 4 << 1;
      }
    }
  }
  if (uVar8 == 0 && iVar27 == 0) {
    if ((piVar10[0xd] & 1U) != 0) {
      if ((((*puRam000000011d454e98 & 1) == 0) || ((*(uint2 *)*pxRam000000011d454ea0 >> 2 & 1) == 0)) ||
         (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
        return 3;
      }
      xVar16 = 0x94a;
      xVar13 = 0x94a;
      uVar8 = piVar10[0xd];
      xVar17 = xRam000000011d454ef8;
code_r0x00011d454800:
      (*pcVar9)(xVar17,xVar13,xRam000000011d454eb0,xRam000000011d454ea8,xVar16,uVar8);
      return 3;
    }
    iVar27 = piVar10[0xe];
    uVar8 = piVar10[0xf];
    if ((uVar8 & 1) != 0) {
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
    iVar29 = iVar3 + iVar6;
    uVar26 = iVar4 + piVar10[0xd];
  }
  else if ((uVar26 - iVar4 & 1) != 0) {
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
    uVar8 = uVar26;
    goto code_r0x00011d454800;
  }
  iVar5 = iVar30 + -1;
  iVar20 = iVar5 + iVar23;
  iVar14 = 0;
  if (iVar30 != 0) {
    iVar14 = iVar15 / iVar30;
  }
  iVar15 = iVar15 - iVar14 * iVar30;
  iVar30 = 0;
  if (uVar24 != 0) {
    iVar30 = iVar28 / (int4)uVar24;
  }
  iVar28 = iVar28 - iVar30 * uVar24;
  piVar12 = aiStack_60;
  iVar18 = 0;
  iVar4 = uVar26 - iVar4;
  do {
    uVar21 = (uint4)*(uint2 *)((int8)piVar31 + iVar18 + 4);
    if (uVar21 != 0) {
      uVar19 = (uint4)*(uint2 *)((int8)piVar31 + iVar18 + 8);
      iVar30 = uVar19 + iVar6;
      if (iVar29 - iVar3 < iVar30) {
        iVar7 = (iVar29 + iVar27) - (iVar3 + iVar30);
        iVar14 = iVar3 + iVar30;
      }
      else {
        iVar7 = iVar27;
        iVar14 = iVar29;
      }
      iVar30 = iVar30 + uVar21;
      iVar2 = (iVar3 + iVar30) - iVar14;
      if ((iVar7 + iVar14) - iVar3 < iVar30) {
        iVar2 = (iVar29 + iVar27) - iVar14;
      }
      iVar30 = (iVar14 - iVar3) - uVar19;
      *(int4 *)((int8)auStack_d8 + iVar18 + -8) = iVar30;
      *(int4 *)((int8)auStack_a0 + iVar18) = iVar30;
      *(int4 *)((int8)auStack_d8 + iVar18 + -4) = iVar4;
      *(int4 *)((int8)auStack_d8 + iVar18) = iVar2;
      *(int4 *)((int8)auStack_a0 + iVar18 + 4) = iVar4;
      *(int4 *)((int8)auStack_a0 + iVar18 + 8) = iVar2;
      *(uint4 *)((int8)auStack_a0 + iVar18 + 0xc) = uVar8;
      *(int4 *)((int8)auStack_d8 + iVar18 + 4) = (piVar10[0xd] + piVar10[0xf]) - iVar4;
      iVar30 = 0;
      if (uVar24 != 0) {
        iVar30 = (int4)((uVar26 - iVar28) + (uVar24 - 1)) / (int4)uVar24;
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
        piVar12[2] = iVar23;
      }
      piVar12[1] = (iVar28 + iVar30 * uVar24) - uVar26;
      piVar12[3] = iVar23;
      piVar12[4] = iVar5;
      piVar12[5] = uVar24 - 1;
    }
    piVar12 = piVar12 + 6;
    iVar18 = iVar18 + 0x10;
  } while (iVar18 != 0x40);
  if (param_2 < 2) {
    uVar8 = func_0x00011daf5680(param_2,auStack_d8 + uStack_f0 * 4 + -2);
    uVar11 = (uint8)uVar8;
    if (uVar8 == 0) {
      uVar8 = func_0x00011daf57a0(param_2,auStack_a0 + uStack_f0 * 4);
      uVar11 = (uint8)uVar8;
      if (uVar8 == 0) {
        piVar10 = aiStack_60 + uStack_f0 * 6;
code_r0x00011d454cb0:
        uVar11 = func_0x00011daf58c0(param_2,piVar10);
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
      uVar24 = auStack_a0[uStack_f0 * 4 + 3];
      uVar26 = auStack_a0[uStack_f0 * 4 + 2];
      uVar21 = auStack_a0[uStack_f0 * 4 + 1];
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
      uVar24 = auStack_d8[uStack_f0 * 4 + 1];
      uVar26 = auStack_d8[uStack_f0 * 4];
      uVar21 = auStack_d8[uStack_f0 * 4 + -1];
      uVar19 = auStack_d8[uStack_f0 * 4 + -2];
      xVar13 = 0x997;
      xVar17 = xRam000000011d454f10;
    }
    (*pcVar9)(xVar17,xVar13,xRam000000011d454eb0,xRam000000011d454ea8,xVar16,param_2,uStack_f0,uVar19,uVar21,uVar26,
              uVar24,uVar8);
    return uVar11;
  }
  if (param_2 != 2) {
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
        uVar21 = (uint4)xStack_c8;
        uVar19 = xStack_c8._4_4_;
        uVar26 = xStack_d0._4_4_;
        goto code_r0x00011d454bac;
      }
      uVar8 = func_0x00011daf57a0(1,&xStack_90);
      uVar22 = (uint8)uVar8;
      if (uVar8 == 0) {
        piVar10 = aiStack_60 + 6;
        param_2 = 1;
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
      uVar24 = (uint4)xStack_90;
      uVar26 = xStack_90._4_4_;
      uVar21 = (uint4)xStack_88;
      uVar19 = xStack_88._4_4_;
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
      uVar24 = auStack_a0[0];
      uVar26 = auStack_a0[1];
      uVar21 = auStack_a0[2];
      uVar19 = auStack_a0[3];
    }
    uVar11 = (uint8)uVar24;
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
    uVar21 = auStack_d8[0];
    uVar19 = auStack_d8[1];
    uVar26 = xStack_e0._4_4_;
  }
code_r0x00011d454bac:
  (*pcVar9)(xVar16,xVar17,xRam000000011d454eb0,xRam000000011d454ea8,xVar17,xVar13,uVar11,uVar26,uVar21,uVar19,uVar8);
  return uVar22;
}
