
void F_379AE0(uint2 *param_1,xunknown4 *param_2,int8 param_3)

{
  int4 iVar1;
  char *pcVar2;
  uint4 uVar3;
  bool bVar4;
  xunknown4 xVar5;
  uint1 uVar6;
  uint1 uVar7;
  char cVar8;
  uint2 uVar9;
  int2 iVar10;
  int4 iVar11;
  uint1 uVar12;
  int2 iVar13;
  float8 fVar14;
  float8 fVar15;
  float8 fVar16;
  xunknown1 xVar17;
  xunknown2 xVar18;
  uint4 uVar19;
  int4 iVar20;
  int4 iVar21;
  uint1 *puVar22;
  uint8 uVar23;
  uint8 uVar24;
  int2 *piVar26;
  int2 *piVar25;
  int8 iVar27;
  uint4 uVar28;
  uint4 uVar29;
  uint4 uVar30;
  int4 iVar31;
  xunknown2 *pxVar32;
  uint8 uVar33;
  uint4 uVar34;
  xunknown4 *pxVar35;
  int2 *piVar36;
  char cVar37;
  int2 iVar38;
  uint4 uVar39;
  uint4 uVar40;
  char *pcVar41;
  uint2 uVar42;
  uint2 uVar43;
  uint4 *puVar44;
  uint4 uVar45;
  int4 *piVar46;
  float8 *pfVar47;
  uint2 *puVar48;
  int8 iVar49;
  int2 *piVar50;
  int4 iVar51;
  uint2 *puVar52;
  char cVar53;
  int8 iVar54;
  char cVar55;
  uint2 uVar56;
  uint4 uVar57;
  int2 iVar58;
  float8 fVar59;
  xunknown2 *pxStack_120;
  xunknown4 *pxStack_118;
  uint4 uStack_104;
  uint2 *puStack_100;
  int4 *piStack_f8;
  char *pcStack_d0;
  uint1 *puStack_c8;
  uint1 uStack_c0;
  uint4 uStack_ac;
  xunknown2 xStack_76;
  uint1 auStack_74 [4];
  xunknown8 xStack_70;
  xunknown8 xStack_68;
  xunknown8 xStack_60;
  xunknown8 xStack_58;
  xunknown8 xStack_50;
  uint4 auStack_48 [2];
  xunknown8 xStack_40;
  float8 fStack_38;
  float8 afStack_30 [2];
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  piVar46 = (int4 *)(param_3 + 0xaea4);
  puVar52 = (uint2 *)(param_3 + 0xae90);
  puVar48 = (uint2 *)(param_3 + 0xc);
  iVar54 = 0;
  xStack_68 = 0;
  pcVar2 = (char *)(param_3 + 0xade0);
  pcVar41 = pcVar2;
  while( true ) {
    if (*pcVar41 != '\0') {
      iVar20 = *(int4 *)(pcVar41 + 4);
      *piVar46 = iVar20;
      cVar8 = (char)puVar48[2] + -2;
      if (puVar48[2] < 3) {
        cVar8 = '\0';
      }
      *(char *)((int8)piVar46 + 5) = cVar8;
      xVar17 = (xunknown1)(puVar48[3] >> 2);
      if (puVar48[3] == 0) {
        xVar17 = 0;
      }
      *(xunknown1 *)((int8)piVar46 + 6) = xVar17;
      uVar56 = *puVar48;
      if (0x29 < uVar56) {
        uVar56 = 0x29;
      }
      *(char *)((int8)piVar46 + 7) = (char)uVar56;
      uVar19 = puVar48[1] >> 2 & 0xff;
      if (0x4c < puVar48[1]) {
        uVar19 = 0x13;
      }
      *(char *)(piVar46 + 2) = (char)uVar19;
      uVar56 = *puVar52;
      iVar20 = iVar20 + 1;
      uVar9 = puVar52[4];
      iVar21 = (uint4)puVar52[6] - (uint4)uVar9;
      uVar28 = 0;
      if (uVar9 != 0) {
        uVar28 = (int4)((iVar20 + (uint4)uVar56 * iVar20) -
                       (iVar21 + (uint4)*(uint1 *)(param_3 + iVar54 + 0xaea0) * iVar21)) / (int4)(uint4)uVar9;
      }
      if (((uint4)(0 < (int4)uVar28) & (uVar28 ^ 0xffffffff)) != 0) {
        uVar28 = uVar28 - 1;
      }
      auStack_48[iVar54 + -8] = uVar28;
      uVar29 = (uint4)uVar56 * iVar20;
      uVar28 = uVar9 * uVar28;
      xVar18 = 0;
      if (uVar28 < uVar29) {
        uVar40 = 0;
        if (uVar29 != 0) {
          uVar40 = ((uVar29 - uVar28) * 10000) / uVar29;
        }
        xVar18 = (xunknown2)(uVar40 >> 1);
      }
      *(xunknown2 *)((int8)piVar46 + 10) = xVar18;
      xVar18 = 0;
      if (uVar19 * 0x10 < (uint4)puVar52[2]) {
        uVar29 = (uint4)puVar52[2];
        uVar28 = 0;
        if (uVar29 != 0) {
          uVar28 = ((uVar29 + uVar19 * -0x10) * 10000) / uVar29;
        }
        xVar18 = (xunknown2)(uVar28 >> 1);
      }
      *(xunknown2 *)(piVar46 + 3) = xVar18;
    }
    pcVar41 = pcVar41 + 8;
    piVar46 = piVar46 + 0x61b;
    puVar52 = puVar52 + 1;
    puVar48 = puVar48 + 0x281c;
    if (iVar54 != 0) break;
    iVar54 = 1;
  }
  xStack_20 = 0;
  xStack_18 = 0;
  xStack_10 = 0;
  xStack_8 = 0;
  xStack_76 = 0;
  iVar20 = 0;
  xStack_60 = 0;
  xStack_58 = 0;
  xStack_50 = 0;
  if ((*(int4 *)(iRam000000011cdb0ed0 + 0x14f8) == 0x101) && (0x401f < *(uint2 *)(iRam000000011cdb0ed0 + 0xba4))) {
    iVar20 = (int4)*(int2 *)(iRam000000011cdb0ed8 + 0x5c6e);
  }
  puVar44 = (uint4 *)(param_3 + 0xade4);
  iVar54 = 0;
  iVar21 = *(int4 *)(param_3 + 0xadf8);
  auStack_48[0] = *(uint4 *)(param_3 + 0xae54);
  xStack_70 = CONCAT44((int4)*(xunknown8 *)(param_3 + 0xae5c),(int4)*(xunknown8 *)(param_3 + 0xae4c));
  auStack_48[1] = *(xunknown4 *)(param_3 + 0xae64);
  while( true ) {
    uVar28 = auStack_48[iVar54 + -10];
    uVar19 = *puVar44;
    auStack_74[iVar54 + -2] = (uint1)uVar19;
    iVar1 = (uVar19 & 0xff) + 1;
    iVar11 = 0;
    if (iVar1 != 0) {
      iVar11 = iVar20 / iVar1;
    }
    uVar28 = auStack_48[iVar54] - uVar28;
    uVar19 = uVar28 * 0x40;
    iVar31 = iVar1 * iVar21;
    iVar51 = 0;
    if (iVar31 != 0) {
      iVar51 = (int4)uVar19 / iVar31;
    }
    auStack_48[iVar54 + -6] = (iVar11 + 0x400) - iVar51;
    if (iVar31 == 0) {
      iVar51 = 0x7fffffff;
      if ((int4)uVar19 < 0) {
        iVar51 = -0x80000000;
      }
    }
    else if (iVar31 < 1) {
      uVar23 = -(uint8)(uVar28 * -0x40 >> 0x1f);
      uVar24 = uVar23 & 0xffff000000000000 | (uint8)(uVar28 * -0x40) << 0x10;
      iVar49 = (int8)-iVar31;
      if ((int8)uVar23 < 0) {
        iVar51 = 0;
        if (iVar49 != 0) {
          iVar51 = (int4)((int8)(uVar24 - (int8)(int4)((1U - iVar31 >> 1) - 1)) / iVar49);
        }
      }
      else {
        iVar51 = 0;
        if (iVar49 != 0) {
          iVar51 = (int4)((int8)(((uint4)-iVar31 >> 1) + uVar24) / iVar49);
        }
      }
    }
    else {
      uVar23 = -(uint8)((uVar28 & 0x3ffffff) >> 0x19);
      uVar24 = uVar23 & 0xffff000000000000 | (uint8)uVar19 << 0x10;
      uVar33 = (uint8)iVar31;
      if ((int8)uVar23 < 0) {
        iVar51 = 0;
        if (uVar33 != 0) {
          iVar51 = (int4)((int8)(uVar24 - (int8)(int4)((iVar31 + 1U >> 1) - 1)) / (int8)uVar33);
        }
      }
      else {
        iVar51 = 0;
        if (uVar33 != 0) {
          iVar51 = (int4)((uVar24 + (int8)(iVar31 >> 1)) / uVar33);
        }
      }
    }
    auStack_48[iVar54 + -4] = (iVar11 + 0x400) * 0x10000 - iVar51 >> 6;
    auStack_48[iVar54 + -2] = iVar1 * 0x17c290;
    puVar44 = puVar44 + 2;
    if (iVar54 != 0) break;
    iVar54 = 1;
  }
  uVar29 = 0;
  uVar19 = 0xffff;
  uVar28 = 0;
  uVar40 = 0xffff;
  uVar56 = *param_1;
  puStack_c8 = (uint1 *)(param_3 + 0xaea9);
  puVar22 = puStack_c8;
  pcVar41 = pcVar2;
  do {
    if (*pcVar41 != '\0') {
      uVar6 = *puVar22;
      uVar7 = puVar22[1];
      uVar30 = (uint4)uVar6;
      if (uVar40 <= uVar6) {
        uVar30 = uVar40;
      }
      uVar57 = ((uint4)puVar22[2] + (uint4)uVar6) - 1;
      uVar40 = uVar57 & 0xffff;
      if ((int4)uVar57 <= (int4)uVar28) {
        uVar40 = uVar28;
      }
      uVar57 = (uint4)uVar7;
      if (uVar19 <= uVar7) {
        uVar57 = uVar19;
      }
      uVar19 = ((uint4)puVar22[3] + (uint4)uVar7) - 1;
      uVar34 = uVar19 & 0xffff;
      if ((int4)uVar19 <= (int4)uVar29) {
        uVar34 = uVar29;
      }
      uVar28 = uVar40;
      uVar19 = uVar57;
      uVar29 = uVar34;
      uVar40 = uVar30;
    }
    pcVar41 = pcVar41 + 8;
    puVar22 = puVar22 + 0x186c;
  } while (puVar22 != (uint1 *)(param_3 + 0xdf81));
  xVar5 = *param_2;
  iVar20 = func_0x00011d1c6db0();
  iVar21 = func_0x00011d1c6dc0();
  func_0x00011d1c6420(xVar5,iVar20 / 2,iVar21 / 2,afStack_30,0);
  fVar14 = fRam000000011cdb0ef0;
  uVar9 = *(uint2 *)(iRam000000011cdb0ed8 + 0x5c60);
  uVar30 = (uint4)(64.0 / afStack_30[0]);
  if (uVar30 < uVar9) {
    uVar57 = (uint4)*(uint2 *)(iRam000000011cdb0ed8 + 0x5c66);
  }
  else {
    uVar42 = *(uint2 *)(iRam000000011cdb0ed8 + 0x5c62);
    if (uVar30 < uVar42) {
      uVar57 = (uint4)uVar42 - (uint4)uVar9;
      uVar34 = 0;
      if (uVar57 != 0) {
        uVar34 = (((uint4)*(uint2 *)(iRam000000011cdb0ed8 + 0x5c68) - (uint4)*(uint2 *)(iRam000000011cdb0ed8 + 0x5c66)
                  ) * (uVar30 - uVar9)) / uVar57;
      }
      uVar57 = *(uint2 *)(iRam000000011cdb0ed8 + 0x5c66) + uVar34 & 0xffff;
    }
    else {
      uVar57 = (uint4)*(uint2 *)(iRam000000011cdb0ed8 + 0x5c6a);
      if (uVar30 < *(uint2 *)(iRam000000011cdb0ed8 + 0x5c64)) {
        uVar34 = (uint4)*(uint2 *)(iRam000000011cdb0ed8 + 0x5c64) - (uint4)uVar42;
        uVar45 = 0;
        if (uVar34 != 0) {
          uVar45 = ((uVar30 - uVar42) * (uVar57 - *(uint2 *)(iRam000000011cdb0ed8 + 0x5c68))) / uVar34;
        }
        uVar57 = *(uint2 *)(iRam000000011cdb0ed8 + 0x5c68) + uVar45 & 0xffff;
      }
    }
  }
  if (uVar19 < 10) {
    iVar20 = uVar19 * 0x29;
    pxStack_120 = (xunknown2 *)((uint8)uVar19 * 0x52 + 0x2a + iRam000000011cdb0ee0);
    pxStack_118 = (xunknown4 *)(iRam000000011cdb0ee0 + (uint8)uVar19 * 0xa4 + 0x66c);
    do {
      fVar16 = fRam000000011cdb0f00;
      fVar15 = fRam000000011cdb0ef8;
      uVar34 = uVar19 + 1;
      if (uVar40 < 0x15) {
        iVar21 = uVar40 + 2;
        pxVar32 = pxStack_120 + ((uint8)uVar40 - 0x15);
        piVar46 = pxStack_118 + ((uint8)uVar40 - 0x15);
        do {
          func_0x00011d1c6420(*param_2,iVar21,uVar34,&xStack_40,&fStack_38);
          xStack_40 = afStack_30[0] + fVar14 * (xStack_40 - afStack_30[0]);
          *pxVar32 = (int2)(int4)(fVar15 / xStack_40);
          fVar59 = 1.0 / xStack_40;
          if (0.0 <= fVar59) {
            fVar59 = fVar16 * fVar59 + 0.5;
          }
          else {
            fVar59 = fVar16 * fVar59 + -0.5;
          }
          *piVar46 = (int4)fVar59;
          xVar18 = func_0x00011d1c56e0(0,iVar21,uVar34);
          pxVar32[0x922] = xVar18;
          *(bool *)(param_3 + (uint8)(uint4)(iVar20 + -2 + iVar21) + 0xdf7e) = fStack_38 < 8.0 && 0.125 < fStack_38;
          iVar21 = iVar21 + 1;
          pxVar32 = pxVar32 + 1;
          piVar46 = piVar46 + 1;
        } while (iVar21 != 0x17);
      }
      iVar54 = iRam000000011cdb0ee0;
      if (0x15 < uVar28 + 1) {
        uVar23 = 0x13;
        pxVar32 = pxStack_120;
        pxVar35 = pxStack_118;
        do {
          iVar49 = (uint8)uVar19 * 0x29 + uVar23;
          *pxVar32 = *(xunknown2 *)(iVar54 + iVar49 * 2);
          *pxVar35 = *(xunknown4 *)(iVar54 + iVar49 * 4 + 0x618);
          pxVar32[0x922] = *(xunknown2 *)(iVar54 + iVar49 * 2 + 0x1244);
          iVar21 = (int4)uVar23;
          *(xunknown1 *)(param_3 + (uint8)(uint4)((iVar20 + 0x28) - iVar21) + 0xdf7e) =
               *(xunknown1 *)(param_3 + (uint8)(uint4)(iVar21 + iVar20) + 0xdf7e);
          uVar23 = (uint8)(iVar21 - 1U);
          pxVar32 = pxVar32 + 1;
          pxVar35 = pxVar35 + 1;
        } while (iVar21 - 1U != 0x27 - uVar28);
      }
      iVar20 = iVar20 + 0x29;
      pxStack_120 = pxStack_120 + 0x29;
      pxStack_118 = pxStack_118 + 0x29;
      uVar19 = uVar34;
    } while (uVar34 != 10);
  }
  if (10 < uVar29 + 1) {
    iVar49 = 0x668;
    iVar54 = 0x334;
    uVar23 = 8;
    uVar19 = uVar40 + 0x148;
    do {
      if (uVar40 < uVar28 + 1) {
        pxVar32 = (xunknown2 *)(iRam000000011cdb0ee0 + ((uint8)uVar40 + uVar23 * 0x29) * 2);
        pxVar35 = (xunknown4 *)(iRam000000011cdb0ee0 + ((uint8)uVar40 + 0x186 + uVar23 * 0x29) * 4);
        uVar34 = uVar19;
        do {
          *(xunknown2 *)((int8)pxVar32 + iVar54 + uVar23 * -0x52) = *pxVar32;
          *(xunknown4 *)((int8)pxVar35 + iVar49 + uVar23 * -0xa4) = *pxVar35;
          *(xunknown2 *)((int8)pxVar32 + iVar54 + uVar23 * -0x52 + 0x1244) = pxVar32[0x922];
          *(xunknown1 *)(param_3 + (uint8)((int4)iVar54 + -0x2e2 + uVar34) + 0xdf7e) =
               *(xunknown1 *)(param_3 + (uint8)uVar34 + 0xdf7e);
          pxVar32 = pxVar32 + 1;
          pxVar35 = pxVar35 + 1;
          uVar34 = uVar34 + 1;
        } while (uVar34 != (uVar19 - uVar40) + uVar28 + 1);
      }
      uVar19 = uVar19 - 0x29;
      uVar23 = (uint8)((int4)uVar23 - 1);
      iVar54 = iVar54 + 0x52;
      iVar49 = iVar49 + 0xa4;
    } while (uVar19 != uVar40 + 0x2b9 + uVar29 * -0x29);
  }
  iVar54 = 0;
  iVar20 = *(int4 *)(iRam000000011cdb0ed0 + 0x14f8);
  uVar9 = *(uint2 *)(iRam000000011cdb0ed0 + 0xba4);
  cVar8 = *pcVar2;
  uStack_ac = 0;
  pcStack_d0 = pcVar2;
  if (cVar8 != '\0') goto code_r0x00011cdb03fc;
  do {
    do {
      pcStack_d0 = pcStack_d0 + 8;
      puStack_c8 = puStack_c8 + 0x186c;
      if (iVar54 != 0) {
        iVar54 = param_3 + 0xc0f8;
        uVar19 = 0;
        cVar8 = *pcVar2;
        while( true ) {
          if (cVar8 != '\0') {
            func_0x00011ca3625c(iVar54,0,0x30b);
            uVar6 = *(uint1 *)(iVar54 + -0x124f);
            uVar7 = *(uint1 *)(iVar54 + -0x124e);
            uVar28 = (uint4)*(uint1 *)(iVar54 + -0x124c) + (uint4)uVar7;
            if (uVar7 < uVar28) {
              uVar40 = (uint4)*(uint1 *)(iVar54 + -0x124d) + (uint4)uVar6;
              uVar29 = uVar40 + (uint4)uVar7 * 0x29;
              iVar20 = (uint4)uVar7 * 0x8b;
              iVar49 = param_3 + (uint8)uVar19 * 0x186c;
              do {
                if (uVar6 < uVar40) {
                  uVar30 = (uVar6 - uVar40) + uVar29;
                  do {
                    uVar34 = iVar20 + 2 + uVar30;
                    uVar57 = 0;
                    uVar7 = *(uint1 *)(iVar49 + (uint8)uVar30 + 0xc0f8);
                    do {
                      uVar12 = uVar7 | (uint1)(1 << (uint8)(uVar57 & 0x1f));
                      if (*(int2 *)(param_3 + ((uint8)uVar19 * 0x281c + (uint8)uVar34 + 0x1ac0) * 2 + 4) == 0) {
                        uVar12 = uVar7;
                      }
                      uVar57 = uVar57 + 1;
                      uVar34 = uVar34 + 0x2d;
                      uVar7 = uVar12;
                    } while (uVar57 != 4);
                    *(uint1 *)(iVar49 + (uint8)uVar30 + 0xc0f8) = uVar12;
                    uVar30 = uVar30 + 1;
                  } while (uVar30 != uVar29);
                }
                uVar29 = uVar29 + 0x29;
                iVar20 = iVar20 + 0x8b;
              } while (iVar20 != uVar28 * 0x8b);
            }
          }
          pcVar2 = pcVar2 + 8;
          iVar54 = iVar54 + 0x186c;
          if (uVar19 != 0) break;
          uVar19 = 1;
          cVar8 = *pcVar2;
        }
        if ((((*(char *)(param_3 + 0xa074) != '\0') &&
             ((*(uint1 *)(*(int8 *)(iRam000000011cdb0ee8 + 0x818) + 1) & 1) != 0)) &&
            (func_0x00011ca3625c(param_3 + 0xc403,0,0x30b), *(char *)(param_3 + 0xade0) != '\0')) &&
           ((*(uint4 *)(param_3 + 0xade4) & 0xff) == 0)) {
          uVar6 = *(uint1 *)(param_3 + 0xaea9);
          uVar7 = *(uint1 *)(param_3 + 0xaeaa);
          uVar28 = (uint4)*(uint1 *)(param_3 + 0xaeac) + (uint4)uVar7;
          uVar29 = (uint4)uVar7;
          if (uVar28 != uVar29 && uVar7 <= uVar28) {
            uVar30 = (uint4)*(uint1 *)(param_3 + 0xaeab) + (uint4)uVar6;
            uVar40 = uVar30 + uVar29 * 0xb4 + 2;
            iVar20 = uVar29 * -0x8b;
            do {
              if (uVar6 < uVar30) {
                uVar29 = (uVar6 - uVar30) + uVar40;
                do {
                  if (2 < (uint4)*(uint1 *)(param_3 + (uint8)(uVar29 + 0x2d) + 0xa07e) +
                          (uint4)*(uint1 *)(param_3 + (uint8)uVar29 + 0xa07e) +
                          (uint4)*(uint1 *)(param_3 + (uint8)(uVar29 + 0x5a) + 0xa07e) +
                          (uint4)*(uint1 *)(param_3 + (uint8)(uVar29 + 0x87) + 0xa07e)) {
                    uVar23 = (uint8)(iVar20 + -2 + uVar29);
                    *(xunknown2 *)(param_3 + (uVar23 + 0x5758) * 2 + 4) = 0x7fff;
                    *(xunknown4 *)(param_3 + (uVar23 + 0x2d30) * 4 + 0xc) = 3;
                    *(char *)(param_3 + uVar23 + 0xc403) = (char)uVar19;
                  }
                  uVar29 = uVar29 + 1;
                } while (uVar40 != uVar29);
              }
              uVar40 = uVar40 + 0xb4;
              iVar20 = iVar20 + -0x8b;
            } while (iVar20 != uVar28 * -0x8b);
          }
        }
        *(uint2 *)(param_3 + 0xdf7c) = *param_1;
        *(xunknown1 *)(param_3 + 0xaea8) = 0;
        *(xunknown1 *)(param_3 + 0xc714) = 0;
        return;
      }
      iVar54 = 1;
      cVar8 = *pcStack_d0;
      uStack_ac = 1;
    } while (cVar8 == '\0');
code_r0x00011cdb03fc:
    uStack_c0 = *puStack_c8;
    uVar6 = puStack_c8[1];
    uVar7 = puStack_c8[2];
    uVar28 = auStack_48[iVar54 + -8];
    uVar19 = (uint4)uVar7;
    iVar21 = (int4)(int2)(((uint8)((uVar28 - uVar19) - ((int4)(uVar28 - uVar19) >> 0x1f)) << 0x2f) >> 0x30);
    if ((int4)uVar28 <= (int4)(uint4)uVar7) {
      iVar21 = 0;
    }
    uVar29 = (uint4)puStack_c8[3] + (uint4)uVar6;
    uVar40 = (uint4)uStack_c0;
    iVar13 = (int2)(((uint8)((uVar19 - uVar28) - ((int4)(uVar19 - uVar28) >> 0x1f)) << 0x2f) >> 0x30);
    if ((int4)(uint4)uVar7 <= (int4)uVar28) {
      iVar13 = 0;
    }
    uVar34 = (uint4)uVar6;
    if (uVar6 < uVar29) {
      uVar19 = uVar19 + uVar40;
      uStack_104 = uVar34 * 0x29 + (uint4)uStack_c0;
      puStack_100 = (uint2 *)(iRam000000011cdb0ee0 + ((uint8)uStack_c0 + 0x922 + (uint8)uVar34 * 0x29) * 2);
      piStack_f8 = (int4 *)(iRam000000011cdb0ee0 + ((uint8)uStack_c0 + 0x186 + (uint8)uVar34 * 0x29) * 4);
      iVar1 = uVar34 * 0x8b;
      iVar11 = uVar29 * 0x29;
      do {
        if (uVar40 < uVar19) {
          puVar48 = puStack_100;
          piVar46 = piStack_f8;
          uVar28 = uStack_104;
          do {
            uVar29 = iVar1 + 2 + uVar28;
            iVar49 = 0;
            cVar53 = '\0';
            cVar37 = '\0';
            do {
              iVar27 = param_3 + (iVar54 * 0x281c + (uint8)uVar29) * 2;
              iVar38 = *(int2 *)(iVar27 + 0x14);
              *(int2 *)((int8)auStack_48 + iVar49 + 8) = iVar38;
              uVar42 = *(uint2 *)(iVar27 + 0x1acc);
              *(uint2 *)((int8)afStack_30 + iVar49 + -8) = uVar42;
              cVar55 = cVar37;
              if (iVar38 != 0x7fff) {
                cVar53 = cVar53 + '\x01';
                cVar55 = cVar37 + '\x01';
                if (uVar42 < 200) {
                  cVar55 = cVar37;
                }
              }
              uVar29 = uVar29 + 0x2d;
              iVar49 = iVar49 + 2;
              cVar37 = cVar55;
            } while (iVar49 != 8);
            iVar49 = 0;
            uVar23 = 1;
            cVar37 = '\x03';
            do {
              uVar24 = uVar23;
              do {
                uVar42 = *(uint2 *)((int8)auStack_48 + iVar49 + 8);
                uVar33 = -(uVar24 >> 0x1f) & 0xfffffffe00000000 | uVar24 << 1;
                uVar43 = *(uint2 *)((int8)auStack_48 + uVar33 + 8);
                if (uVar43 < uVar42) {
                  *(uint2 *)((int8)auStack_48 + iVar49 + 8) = uVar43;
                  *(uint2 *)((int8)auStack_48 + uVar33 + 8) = uVar42;
                  xVar18 = *(xunknown2 *)((int8)afStack_30 + iVar49 + -8);
                  *(xunknown2 *)((int8)afStack_30 + iVar49 + -8) = *(xunknown2 *)((int8)afStack_30 + (uVar33 - 8));
                  *(xunknown2 *)((int8)afStack_30 + (uVar33 - 8)) = xVar18;
                }
                uVar29 = (int4)uVar24 + 1;
                uVar24 = (uint8)uVar29;
              } while ((uVar29 & 0xff) != 4);
              cVar37 = cVar37 + -1;
              uVar23 = (uint8)((int4)uVar23 + 1);
              iVar49 = iVar49 + 2;
            } while (cVar37 != '\0');
            uVar23 = 0;
            uVar24 = 0;
            piVar50 = (int2 *)&xStack_20;
            iVar38 = (int2)xStack_40;
code_r0x00011cdb068c:
            if (iVar38 == 0x7fff) {
              *piVar50 = 0x7fff;
            }
            else {
              *piVar50 = 0;
            }
            do {
              uVar29 = (int4)uVar23 + 1;
              do {
                iVar10 = *(int2 *)((int8)auStack_48 + (int8)(int4)uVar29 * 2 + 8);
                iVar58 = iVar10 - iVar38;
                if (iVar38 == 0x7fff || iVar10 == 0x7fff) {
                  iVar58 = 0x7fff;
                }
                *(int2 *)((int8)&xStack_20 +
                         ((-(uVar24 >> 0x1f) & 0xfffffffc00000000 | uVar24 << 2) + (int8)(int4)uVar29) * 2) = iVar58;
                uVar29 = uVar29 + 1;
              } while ((uVar29 & 0xff) != 4);
              uVar23 = uVar23 + 1;
              piVar50 = piVar50 + 5;
              uVar24 = uVar23 & 0xffffffff;
              iVar38 = *(int2 *)((int8)auStack_48 + uVar23 * 2 + 8);
              if (uVar23 == 0) goto code_r0x00011cdb068c;
              piVar25 = (int2 *)((int8)&xStack_20 + uVar23 * 2);
              piVar36 = (int2 *)((int8)&xStack_20 + uVar23 * 4 * 2);
              do {
                piVar26 = piVar25 + 4;
                *piVar36 = *piVar25;
                piVar25 = piVar26;
                piVar36 = piVar36 + 1;
              } while (piVar26 != (int2 *)((int8)&xStack_18 + (uVar23 + (uint8)(uint1)((char)uVar23 - 1) * 4) * 2));
              iVar58 = iVar38;
              if (iVar38 != 0x7fff) {
                iVar58 = 0;
              }
              *piVar50 = iVar58;
            } while (((uint4)uVar23 & 0xff) != 3);
            if ((iVar20 == 0x101) && (0x401f < uVar9)) {
              bVar4 = false;
              if ((*(char *)(param_3 + 0xae88) != '\0') &&
                 (bVar4 = cVar53 != '\0' && *(uint2 *)(iRam000000011cdb0ed8 + 0x5c9c) < uVar30, bVar4)) {
                iVar49 = 0;
                do {
                  uVar42 = *(uint2 *)((int8)auStack_48 + iVar49 * 2 + 8);
                  if (uVar42 != 0x7fff) {
                    if ((uint4)uVar42 < auStack_48[iVar54 + -6] - 0x28) {
                      bVar4 = false;
                    }
                    else if (auStack_48[iVar54 + -6] + 0x28 < (uint4)uVar42) {
                      bVar4 = false;
                    }
                  }
                  iVar49 = iVar49 + 1;
                } while (iVar49 != 4);
              }
            }
            else {
              bVar4 = cVar53 != '\0' && *(uint2 *)(iRam000000011cdb0ed8 + 0x5c9c) < uVar30;
              if (bVar4) {
                iVar49 = 0;
                do {
                  uVar42 = *(uint2 *)((int8)auStack_48 + iVar49 * 2 + 8);
                  if (uVar42 != 0x7fff) {
                    if ((uint4)uVar42 < auStack_48[iVar54 + -6] - 0x28) {
                      bVar4 = false;
                    }
                    else if (auStack_48[iVar54 + -6] + 0x28 < (uint4)uVar42) {
                      bVar4 = false;
                    }
                  }
                  iVar49 = iVar49 + 1;
                } while (iVar49 != 4);
              }
            }
            pfVar47 = afStack_30;
            iVar49 = 0;
            uVar23 = 0;
            piVar50 = (int2 *)&xStack_20;
            piVar25 = (int2 *)&xStack_18;
            while( true ) {
              auStack_74[iVar49] = 0;
              iVar27 = 0;
              uVar29 = 0;
              do {
                cVar37 = '\0';
                if ((uint2)piVar50[iVar27] <= uVar57) {
                  uVar45 = uVar29 + 1;
                  uVar29 = uVar45 & 0xff;
                  auStack_74[iVar49] = (uint1)uVar45;
                  cVar37 = cVar8;
                }
                *(char *)((int8)pfVar47 + iVar27) = cVar37;
                iVar27 = iVar27 + 1;
              } while (iVar27 != 4);
              uVar45 = (uint4)uVar23;
              if ((uint4)uVar23 <= uVar29) {
                uVar45 = uVar29;
              }
              uVar23 = (uint8)uVar45;
              iVar49 = iVar49 + 1;
              pfVar47 = (float8 *)((int8)pfVar47 + 4);
              if (iVar49 == 4) break;
              piVar50 = piVar25;
              piVar25 = piVar25 + 4;
            }
            if (bVar4) {
              iVar49 = 0;
              uVar42 = 0;
              uVar29 = 0;
              uVar45 = 0xffff;
              do {
                uVar43 = *(uint2 *)((int8)auStack_48 + iVar49 + 8);
                if (uVar43 != 0x7fff) {
                  uVar3 = auStack_48[iVar54 + -6] & 0xffff;
                  uVar39 = (uint4)uVar43;
                  if ((uint4)uVar43 < auStack_48[iVar54 + -6]) {
                    uVar3 = uVar3 - uVar39;
                  }
                  else {
                    uVar3 = uVar39 - uVar3;
                  }
                  if ((uVar3 & 0xffff) < uVar45) {
                    uVar42 = *(uint2 *)((int8)afStack_30 + iVar49 + -8);
                    uVar45 = uVar3 & 0xffff;
                    uVar29 = uVar39;
                  }
                }
                iVar49 = iVar49 + 2;
              } while (iVar49 != 8);
              uVar23 = 1;
            }
            else {
              if (auStack_74[3] == uVar45) {
                iVar49 = 3;
              }
              else if (auStack_74[2] == uVar45) {
                iVar49 = 2;
              }
              else if (auStack_74[1] == uVar45) {
                iVar49 = 1;
              }
              else {
                if (auStack_74[0] != uVar45) {
                  uVar42 = 0;
                  uVar29 = 0;
                  goto code_r0x00011cdb07ac;
                }
                iVar49 = 0;
              }
              iVar27 = 0;
              uVar29 = 0;
              uVar43 = 0;
              do {
                uVar42 = uVar43;
                if (*(char *)((int8)afStack_30 + iVar27 + iVar49 * 4) != '\0') {
                  uVar29 = uVar29 + *(uint2 *)((int8)auStack_48 + iVar27 * 2 + 8) & 0xffff;
                  uVar42 = *(uint2 *)((int8)afStack_30 + iVar27 * 2 + -8);
                  if (uVar42 < uVar43) {
                    uVar42 = uVar43;
                  }
                }
                iVar27 = iVar27 + 1;
                uVar43 = uVar42;
              } while (iVar27 != 4);
            }
code_r0x00011cdb07ac:
            if ((((cVar55 == '\0') && (2 < auStack_74[iVar54 + -2])) ||
                ((cVar53 == '\x01' && (auStack_74[iVar54 + -2] != 0)))) || (cVar53 == '\0' || (int4)uVar23 == 0)) {
              *(xunknown2 *)(param_3 + (iVar54 * 0xc36 + (uint8)uVar28 + 0x5758) * 2 + 4) = 0x7fff;
              *(xunknown4 *)(param_3 + (iVar54 * 0x61b + (uint8)uVar28 + 0x2d30) * 4 + 0xc) = 3;
            }
            else {
              iVar31 = 0;
              if (uVar23 != 0) {
                iVar31 = (int4)(((uint8)(uVar29 << 0x10) + (uVar23 >> 1)) / uVar23);
              }
              iVar49 = (int8)(int4)((uint8)((int8)(int4)((uint8)((int8)(int4)((iVar31 >> 6) - auStack_48[iVar54 + -4])
                                                                 * (int8)(int4)auStack_48[iVar54 + -2] + 0x8000) >>
                                                        0x10) * (int8)*piVar46 + 0x8000) >> 0x10) * 10;
              iVar31 = (int4)((int8)(int4)(-(uint4)(*puVar48 >> 0xf) & 0xff800000 | (uint4)*puVar48 << 7) *
                              (((int8)(int4)((uint4)uVar56 * 10) * 0x10000 + 0x32U) / 100) + 0x8000 >> 0x10);
              iVar27 = (int8)iVar31;
              if (iVar49 < 0) {
                xVar18 = 0;
                if (iVar27 != 0) {
                  xVar18 = (xunknown2)((iVar49 - ((iVar31 + 1) / 2 + -1)) / iVar27);
                }
              }
              else {
                xVar18 = 0;
                if (iVar27 != 0) {
                  xVar18 = (xunknown2)((iVar49 + iVar31 / 2) / iVar27);
                }
              }
              *(xunknown2 *)(param_3 + (iVar54 * 0xc36 + (uint8)uVar28 + 0x5758) * 2 + 4) = xVar18;
              iVar49 = param_3 + (iVar54 * 0x61b + (uint8)uVar28 + 0x2d30) * 4;
              if (uVar42 < 200) {
                if (uVar42 < 0xa0) {
                  *(xunknown4 *)(iVar49 + 0xc) = 2;
                }
                else {
                  *(xunknown4 *)(iVar49 + 0xc) = 1;
                }
              }
              else {
                *(xunknown4 *)(iVar49 + 0xc) = 0;
              }
            }
            uVar28 = uVar28 + 1;
            puVar48 = puVar48 + 1;
            piVar46 = piVar46 + 1;
            if (uVar28 == (uVar19 - uVar40) + uStack_104) break;
          } while( true );
        }
        uStack_104 = uStack_104 + 0x29;
        puStack_100 = puStack_100 + 0x29;
        piStack_f8 = piStack_f8 + 0x29;
        iVar1 = iVar1 + 0x8b;
      } while (uStack_104 != (uint4)uStack_c0 + iVar11);
      if (0 < iVar21) {
        iVar1 = uVar40 - 1;
        iVar27 = (uint8)uStack_ac * 0xc36;
        iVar49 = (uint8)uStack_ac * 0x61b;
        uVar28 = uVar19 + uVar34 * 0x29;
        do {
          if (iVar1 - iVar21 < iVar1) {
            uVar29 = iVar1 + (uVar28 - uVar19);
            uVar23 = (uint8)((uVar40 - uVar19) + uVar28);
            do {
              uVar24 = (uint8)uVar29;
              *(xunknown2 *)(param_3 + (iVar27 + uVar24 + 0x5758) * 2 + 4) =
                   *(xunknown2 *)(param_3 + (iVar27 + uVar23 + 0x5758) * 2 + 4);
              uVar29 = uVar29 - 1;
              *(xunknown4 *)(param_3 + (iVar49 + uVar24 + 0x2d30) * 4 + 0xc) =
                   *(xunknown4 *)(param_3 + (iVar49 + uVar23 + 0x2d30) * 4 + 0xc);
            } while (uVar29 != ((iVar1 - iVar21) - uVar19) + uVar28);
          }
          if ((int4)uVar19 < (int4)(iVar21 + uVar19)) {
            uVar23 = (uint8)(~uVar19 + uVar19 + uVar28);
            uVar29 = uVar28;
            do {
              uVar24 = (uint8)uVar29;
              *(xunknown2 *)(param_3 + (iVar27 + uVar24 + 0x5758) * 2 + 4) =
                   *(xunknown2 *)(param_3 + (iVar27 + uVar23 + 0x5758) * 2 + 4);
              uVar29 = uVar29 + 1;
              *(xunknown4 *)(param_3 + (iVar49 + uVar24 + 0x2d30) * 4 + 0xc) =
                   *(xunknown4 *)(param_3 + (iVar49 + uVar23 + 0x2d30) * 4 + 0xc);
            } while (uVar29 != ((iVar21 + uVar19) - uVar19) + uVar28);
          }
          uVar28 = uVar28 + 0x29;
        } while (uVar28 != uVar19 + iVar11);
        uStack_c0 = *puStack_c8;
        uVar28 = auStack_48[iVar54 + -8];
        goto code_r0x00011cdb09a0;
      }
    }
    else if (0 < iVar21) {
code_r0x00011cdb09a0:
      *puStack_c8 = uStack_c0 - (char)iVar21;
      puStack_c8[2] = (uint1)uVar28;
    }
    if (0 < iVar13) {
      *puStack_c8 = (char)iVar13 + *puStack_c8;
      puStack_c8[2] = (uint1)auStack_48[iVar54 + -8];
    }
  } while( true );
}
