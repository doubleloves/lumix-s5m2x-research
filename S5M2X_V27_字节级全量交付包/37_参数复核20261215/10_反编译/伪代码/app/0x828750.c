
int8 * F_828750(int8 *param_1,uint4 *param_2,char param_3,uint4 param_4,char param_5)

{
  uint1 uVar1;
  int4 iVar2;
  int4 iVar3;
  int4 iVar4;
  int4 iVar5;
  int4 iVar6;
  int4 iVar7;
  int8 iVar8;
  uint4 uVar9;
  uint4 uVar10;
  xunknown4 xVar11;
  int4 iVar12;
  int4 iVar13;
  int8 *piVar14;
  int4 iVar15;
  uint4 uVar16;
  int8 iVar17;
  xunknown8 *pxVar18;
  uint8 uVar19;
  int4 iVar20;
  uint4 uVar21;
  uint4 uVar22;
  uint8 uVar23;
  uint4 uVar24;
  uint8 uVar25;
  int4 iVar26;
  int4 iVar27;
  int4 iVar28;
  uint8 uVar29;
  uint8 uVar30;
  uint8 uVar31;
  uint8 uVar32;
  uint8 uVar33;
  uint4 uVar34;
  uint8 uVar35;
  int4 iVar36;
  int4 iVar37;
  uint4 uVar38;
  int8 *piVar39;
  int4 iVar40;
  int4 iVar41;
  int8 *piVar42;
  uint8 uVar43;
  int4 iVar44;
  int4 iVar45;
  uint8 uVar46;
  uint8 uVar47;
  int8 *piVar48;
  uint4 uVar49;
  int8 *piStack_80;
  int8 *piStack_78;
  int8 *piStack_68;
  int8 *piStack_60;
  int8 *piStack_58;
  int8 *piStack_48;
  int8 *piStack_40;
  int8 *piStack_38;
  uint4 *puStack_30;
  uint8 uStack_28;
  
  xVar11 = func_0x00011ca37a4c(0xb);
  iVar8 = iRam000000011d260a38;
  if (*(int8 *)(iRam000000011d260a38 + 0x18) == iRam000000011d260a38 + 0x18) {
    piStack_40 = (int8 *)func_0x00011d253430();
    if (piStack_40 == (int8 *)0x0) {
      func_0x00011ca36c9c(0xb,xVar11);
      return (int8 *)0x0;
    }
  }
  else {
    func_0x00011d3c1440(0 < *(int4 *)(iRam000000011d260a38 + 0x28),xRam000000011d260a40,0x970);
    piStack_40 = *(int8 **)(iVar8 + 0x18);
    piVar14 = (int8 *)piStack_40[1];
    iVar17 = *piStack_40;
    *(int8 **)(iVar17 + 8) = piVar14;
    *piVar14 = iVar17;
    *(int4 *)(iVar8 + 0x28) = *(int4 *)(iVar8 + 0x28) + -1;
    uVar16 = *(int4 *)(iVar8 + 0x2c) + 1;
    if (uVar16 < 0x10000) {
      *(uint4 *)(iVar8 + 0x2c) = uVar16;
    }
    else {
      uVar16 = 0;
      *(xunknown4 *)(iVar8 + 0x2c) = 0;
    }
    *(uint4 *)(piStack_40 + 3) = uVar16;
    *(xunknown4 *)((int8)piStack_40 + 0x1c) = 1;
  }
  iVar8 = iRam000000011d260a38;
  pxVar18 = *(xunknown8 **)(iRam000000011d260a38 + 8);
  *(int8 **)(iRam000000011d260a38 + 8) = piStack_40;
  *piStack_40 = iVar8;
  piStack_40[1] = (int8)pxVar18;
  *pxVar18 = piStack_40;
  *(int4 *)(iVar8 + 0x10) = *(int4 *)(iVar8 + 0x10) + 1;
  func_0x00011ca36c9c(0xb,xVar11);
  if ((*(uint2 *)(iRam000000011d260a48 + 0xc140) >> 3 & 1) == 0) {
    if (param_5 != '\0') goto code_r0x00011d25e904;
    if (param_4 < 0x23) {
                    /* WARNING: Could not recover jumptable at 0x00011d25e900. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      piVar14 = (int8 *)(*(code *)((int8)*(int2 *)(iRam000000011d260a50 + (uint8)param_4 * 2) * 4 + 0x11d25e904))();
      return piVar14;
    }
    func_0x00011d3c1460(0,(uint8)param_4,xRam000000011d260a40,0x953);
code_r0x00011d25e890:
    if (1 < param_4 - 10) {
      uVar16 = (uint4)*(uint2 *)(iRam000000011d260a48 + 0x17b22);
      uVar49 = (uint4)*(uint1 *)(iRam000000011d260a48 + 0x17b24);
      uVar46 = (uint8)*(uint2 *)(iRam000000011d260a48 + 0x17b26);
      piStack_40[4] = 0;
      piStack_40[5] = 0;
      goto joined_r0x00011d25e91c;
    }
    uVar16 = (uint4)*(uint2 *)(iRam000000011d260a48 + 0x17b2a);
    uVar49 = (uint4)*(uint1 *)(iRam000000011d260a48 + 0x17b2c);
    uVar46 = (uint8)*(uint2 *)(iRam000000011d260a48 + 0x17b2e);
  }
  else {
    if (param_5 == '\0') goto code_r0x00011d25e890;
code_r0x00011d25e904:
    uVar46 = 0x4000;
    uVar49 = 0x40;
    uVar16 = 0;
  }
  piStack_40[4] = 0;
  piStack_40[5] = 0;
joined_r0x00011d25e91c:
  if (param_3 == '\0') {
    return piStack_40;
  }
  iVar2 = uVar16 * 0x20;
  iVar8 = uVar46 * 0x20000;
  iVar44 = (int4)uVar46;
  uVar46 = (int8)(int4)(uVar16 * -0x20) * (int8)iVar44;
  piVar14 = piStack_40 + 6;
  piStack_68 = (int8 *)0x0;
  piStack_38 = param_1;
  puStack_30 = param_2;
  do {
    while( true ) {
      iVar17 = *piStack_38;
      if (iVar17 != 0) break;
code_r0x00011d25e964:
      piStack_38 = piStack_38 + 1;
      puStack_30 = puStack_30 + 1;
      if (param_1 + (uint8)(uint1)(param_3 - 1) + 1 == piStack_38) {
        return piStack_40;
      }
    }
    uVar34 = *puStack_30;
    if (uVar34 == 0) goto code_r0x00011d25e964;
    if (piStack_68 == (int8 *)0x0) {
      if (uVar34 < 0x10000) {
        uVar47 = (uint8)uVar34;
        uVar43 = (uint8)(0x10000 - uVar34);
        piStack_48 = piStack_40 + 0x9f;
        uStack_28 = uVar46;
        do {
          uVar23 = (int8)uStack_28 >> 0xe;
          piVar48 = (int8 *)((int8)piStack_48 + -0x484);
          piStack_58 = (int8 *)uVar46;
          do {
            piVar42 = (int8 *)((int8)piVar48 + -0x44);
            uVar19 = (int8)piStack_58 >> 0xe;
            uVar25 = uVar46;
            do {
              uVar32 = (int8)uVar25 >> 0xe;
              uVar35 = uVar32 & 0xffffffff;
              uVar1 = *(uint1 *)(iVar17 + 1);
              uVar34 = (uint4)uVar1;
              iVar37 = (uint4)uVar1 * (uint4)uVar1;
              uVar21 = (uint4)uVar1;
              iVar36 = uVar21 - 2;
              uVar9 = 0;
              if (uVar21 - 1 != 0) {
                uVar9 = 0x1fffe0 / (uVar21 - 1);
              }
              iVar40 = 0;
              if (uVar9 != 0) {
                iVar40 = (int4)uVar23 / (int4)uVar9;
              }
              iVar20 = (int4)uVar19;
              iVar13 = (int4)uVar32;
              if (iVar40 < 1) {
                uVar30 = uVar23 & 0xffffffff;
                iVar26 = 0;
                iVar40 = 1;
                iVar12 = 0;
                if (uVar9 != 0) {
                  iVar12 = iVar20 / (int4)uVar9;
                }
                if (0 < iVar12) goto code_r0x00011d25fd90;
code_r0x00011d2602b0:
                iVar12 = 0;
                iVar20 = 0;
                if (uVar9 != 0) {
                  iVar20 = iVar13 / (int4)uVar9;
                }
                uVar33 = uVar19 & 0xffffffff;
                iVar45 = iVar26;
                if (0 < iVar20) goto code_r0x00011d25fdb4;
code_r0x00011d2602c8:
                iVar20 = 0;
                uVar21 = uVar34;
                iVar36 = iVar45;
                if (uVar9 == 0) goto code_r0x00011d25fdd4;
code_r0x00011d2602d8:
                uVar31 = -(uVar30 >> 0x1f) & 0xffff000000000000 | uVar30 << 0x10;
                uVar29 = (uint8)(int4)uVar9;
                if ((int8)-(uVar30 >> 0x1f) < 0) {
                  iVar13 = 0;
                  if (uVar29 != 0) {
                    iVar13 = (int4)((int8)(uVar31 - (int8)(((int4)(uVar9 + 1) >> 1) + -1)) / (int8)uVar29);
                  }
                }
                else {
                  iVar13 = 0;
                  if (uVar29 != 0) {
                    iVar13 = (int4)(((uVar9 >> 1) + uVar31) / uVar29);
                  }
                }
                uVar30 = -(uVar33 >> 0x1f) & 0xffff000000000000 | uVar33 << 0x10;
                if ((int8)-(uVar33 >> 0x1f) < 0) {
                  iVar41 = 0;
                  if (uVar29 != 0) {
                    iVar41 = (int4)((int8)(uVar30 - (int8)(((int4)(uVar9 + 1) >> 1) + -1)) / (int8)uVar29);
                  }
                  uVar30 = -(uVar35 >> 0x1f);
                  uVar35 = uVar30 & 0xffff000000000000 | uVar35 << 0x10;
                }
                else {
                  iVar41 = 0;
                  if (uVar29 != 0) {
                    iVar41 = (int4)(((uVar9 >> 1) + uVar30) / uVar29);
                  }
                  uVar30 = -(uVar35 >> 0x1f);
                  uVar35 = uVar30 & 0xffff000000000000 | uVar35 << 0x10;
                }
                if ((int8)uVar30 < 0) {
                  iVar15 = 0;
                  if (uVar29 != 0) {
                    iVar15 = (int4)((int8)(uVar35 - (int8)(((int4)(uVar9 + 1) >> 1) + -1)) / (int8)uVar29);
                  }
                }
                else {
                  iVar15 = 0;
                  if (uVar29 != 0) {
                    iVar15 = (int4)(((uVar9 >> 1) + uVar35) / uVar29);
                  }
                }
              }
              else {
                iVar26 = iVar36;
                if (iVar40 < iVar36) {
                  iVar26 = iVar40;
                }
                iVar40 = iVar26 + 1;
                uVar30 = (uint8)((int4)uVar23 - uVar9 * iVar26);
                iVar12 = 0;
                if (uVar9 != 0) {
                  iVar12 = iVar20 / (int4)uVar9;
                }
                if (iVar12 < 1) goto code_r0x00011d2602b0;
code_r0x00011d25fd90:
                iVar45 = iVar36;
                if (iVar12 < iVar36) {
                  iVar45 = iVar12;
                }
                iVar12 = iVar45 * uVar21;
                uVar34 = uVar21 + iVar12;
                uVar33 = (uint8)(iVar20 - uVar9 * iVar45);
                iVar20 = 0;
                if (uVar9 != 0) {
                  iVar20 = iVar13 / (int4)uVar9;
                }
                iVar45 = iVar26 + iVar12;
                if (iVar20 < 1) goto code_r0x00011d2602c8;
code_r0x00011d25fdb4:
                if (iVar20 < iVar36) {
                  iVar36 = iVar20;
                }
                iVar20 = iVar36 * iVar37;
                iVar37 = iVar37 + iVar20;
                uVar35 = (uint8)(iVar13 - uVar9 * iVar36);
                uVar21 = uVar34 + iVar20;
                iVar36 = iVar45 + iVar20;
                if (uVar9 != 0) goto code_r0x00011d2602d8;
code_r0x00011d25fdd4:
                iVar13 = -0x80000000;
                if ((uint4)uVar30 < 0x80000000) {
                  iVar13 = 0x7fffffff;
                }
                iVar41 = 0x7fffffff;
                if ((int4)uVar33 < 0) {
                  iVar41 = -0x80000000;
                }
                iVar15 = 0x7fffffff;
                if ((int4)uVar35 < 0) {
                  iVar15 = -0x80000000;
                }
              }
              uVar9 = iVar36 * 3;
              iVar36 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar9 * 2 + 0x14) << 5;
              iVar27 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 1) * 2 + 0x14) << 5;
              iVar28 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 2) * 2 + 0x14) << 5;
              uVar24 = (iVar26 + uVar34 + iVar37 + 1) * 3;
              iVar3 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar24 * 2 + 0x14) << 5;
              iVar4 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 1) * 2 + 0x14) << 5;
              iVar5 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 2) * 2 + 0x14) << 5;
              if (iVar41 < iVar13) {
                if (iVar15 < iVar41) {
                  uVar34 = (iVar40 + uVar21) * 3;
                  iVar37 = 0x10000 - iVar13;
                  iVar13 = iVar13 - iVar41;
                  iVar41 = iVar41 - iVar15;
                  iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 3) * 2 + 0x14) << 5)
                                          * (int8)iVar13 + (int8)iVar37 * (int8)iVar36 +
                                          (int8)iVar41 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) +
                                          (int8)iVar15 * (int8)iVar3 + 0x8000) >> 0x10);
                  iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 4) * 2 + 0x14) << 5)
                                          * (int8)iVar13 + (int8)iVar37 * (int8)iVar27 +
                                          (int8)iVar41 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5
                                                      ) + (int8)iVar15 * (int8)iVar4 + 0x8000) >> 0x10);
                  iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 5) * 2 + 0x14) << 5)
                                          * (int8)iVar13 + (int8)iVar37 * (int8)iVar28 +
                                          (int8)iVar41 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5
                                                      ) + (int8)iVar15 * (int8)iVar5 + 0x8000) >> 0x10);
                }
                else if (iVar15 < iVar13) {
                  uVar34 = (iVar40 + iVar12 + iVar37) * 3;
                  iVar37 = 0x10000 - iVar13;
                  iVar13 = iVar13 - iVar15;
                  iVar15 = iVar15 - iVar41;
                  iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 3) * 2 + 0x14) << 5)
                                          * (int8)iVar13 + (int8)iVar37 * (int8)iVar36 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) +
                                          (int8)iVar41 * (int8)iVar3 + 0x8000) >> 0x10);
                  iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 4) * 2 + 0x14) << 5)
                                          * (int8)iVar13 + (int8)iVar37 * (int8)iVar27 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5
                                                      ) + (int8)iVar41 * (int8)iVar4 + 0x8000) >> 0x10);
                  iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 5) * 2 + 0x14) << 5)
                                          * (int8)iVar13 + (int8)iVar37 * (int8)iVar28 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5
                                                      ) + (int8)iVar41 * (int8)iVar5 + 0x8000) >> 0x10);
                }
                else {
                  uVar34 = (iVar45 + iVar37) * 3;
                  iVar37 = 0x10000 - iVar15;
                  iVar15 = iVar15 - iVar13;
                  iVar13 = iVar13 - iVar41;
                  iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) *
                                          (int8)iVar15 + (int8)iVar37 * (int8)iVar36 +
                                          (int8)iVar13 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 3) * 2 + 0x14) << 5
                                                      ) + (int8)iVar41 * (int8)iVar3 + 0x8000) >> 0x10);
                  iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5
                                                      ) * (int8)iVar15 + (int8)iVar37 * (int8)iVar27 +
                                          (int8)iVar13 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 4) * 2 + 0x14) << 5
                                                      ) + (int8)iVar41 * (int8)iVar4 + 0x8000) >> 0x10);
                  iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5
                                                      ) * (int8)iVar15 + (int8)iVar37 * (int8)iVar28 +
                                          (int8)iVar13 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 5) * 2 + 0x14) << 5
                                                      ) + (int8)iVar41 * (int8)iVar5 + 0x8000) >> 0x10);
                }
              }
              else if (iVar41 < iVar15) {
                uVar34 = (iVar45 + iVar37) * 3;
                iVar37 = 0x10000 - iVar15;
                iVar15 = iVar15 - iVar41;
                iVar41 = iVar41 - iVar13;
                iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) *
                                        (int8)iVar15 + (int8)iVar37 * (int8)iVar36 +
                                        (int8)iVar41 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 3) * 2 + 0x14) << 5)
                                        + (int8)iVar13 * (int8)iVar3 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5)
                                        * (int8)iVar15 + (int8)iVar37 * (int8)iVar27 +
                                        (int8)iVar41 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 2) * 2 + 0x14) << 5)
                                        + (int8)iVar13 * (int8)iVar4 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5)
                                        * (int8)iVar15 + (int8)iVar37 * (int8)iVar28 +
                                        (int8)iVar41 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 1) * 2 + 0x14) << 5)
                                        + (int8)iVar13 * (int8)iVar5 + 0x8000) >> 0x10);
              }
              else {
                uVar34 = (iVar26 + uVar34 + iVar20) * 3;
                iVar37 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5;
                iVar40 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5;
                iVar20 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5;
                iVar26 = 0x10000 - iVar41;
                if (iVar13 < iVar15) {
                  iVar41 = iVar41 - iVar15;
                  iVar15 = iVar15 - iVar13;
                  iVar36 = (int4)((uint8)((int8)iVar26 * (int8)iVar36 + (int8)iVar41 * (int8)iVar37 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 3) * 2 + 0x14) << 5
                                                      ) + (int8)iVar13 * (int8)iVar3 + 0x8000) >> 0x10);
                  iVar40 = (int4)((uint8)((int8)iVar26 * (int8)iVar27 + (int8)iVar41 * (int8)iVar40 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 2) * 2 + 0x14) << 5
                                                      ) + (int8)iVar13 * (int8)iVar4 + 0x8000) >> 0x10);
                  iVar37 = (int4)((uint8)((int8)iVar26 * (int8)iVar28 + (int8)iVar41 * (int8)iVar20 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 1) * 2 + 0x14) << 5
                                                      ) + (int8)iVar13 * (int8)iVar5 + 0x8000) >> 0x10);
                }
                else {
                  iVar41 = iVar41 - iVar13;
                  iVar13 = iVar13 - iVar15;
                  iVar36 = (int4)((uint8)((int8)iVar26 * (int8)iVar36 + (int8)iVar41 * (int8)iVar37 +
                                          (int8)iVar13 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 3) * 2 + 0x14) << 5
                                                      ) + (int8)iVar15 * (int8)iVar3 + 0x8000) >> 0x10);
                  iVar40 = (int4)((uint8)((int8)iVar26 * (int8)iVar27 + (int8)iVar41 * (int8)iVar40 +
                                          (int8)iVar13 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 4) * 2 + 0x14) << 5
                                                      ) + (int8)iVar15 * (int8)iVar4 + 0x8000) >> 0x10);
                  iVar37 = (int4)((uint8)((int8)iVar26 * (int8)iVar28 + (int8)iVar41 * (int8)iVar20 +
                                          (int8)iVar13 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 5) * 2 + 0x14) << 5
                                                      ) + (int8)iVar15 * (int8)iVar5 + 0x8000) >> 0x10);
                }
              }
              piStack_60._0_4_ = (int4)(uVar23 * uVar43 + 0x8000 >> 0x10);
              iVar36 = iVar2 + (int4)((int8)((int4)piStack_60 + (int4)((int8)iVar36 * uVar47 + 0x8000 >> 0x10)) *
                                      (int8)(int4)uVar49 >> 6);
              if (0x7fffff < iVar36) {
                iVar36 = 0x7fffff;
              }
              if (iVar36 < -0x800000) {
                iVar36 = -0x800000;
              }
              piStack_68._0_4_ = (int4)(uVar19 * uVar43 + 0x8000 >> 0x10);
              *(int4 *)piVar42 = iVar36;
              iVar36 = iVar2 + (int4)((int8)((int4)piStack_68 + (int4)((int8)iVar40 * uVar47 + 0x8000 >> 0x10)) *
                                      (int8)(int4)uVar49 >> 6);
              if (0x7fffff < iVar36) {
                iVar36 = 0x7fffff;
              }
              if (iVar36 < -0x800000) {
                iVar36 = -0x800000;
              }
              *(int4 *)((int8)piVar42 + 0x4cc4) = iVar36;
              iVar37 = iVar2 + (int4)((int8)((int4)((int8)iVar37 * uVar47 + 0x8000 >> 0x10) +
                                            (int4)(uVar32 * uVar43 + 0x8000 >> 0x10)) * (int8)(int4)uVar49 >> 6);
              if (0x7fffff < iVar37) {
                iVar37 = 0x7fffff;
              }
              if (iVar37 < -0x800000) {
                iVar37 = -0x800000;
              }
              *(int4 *)(piVar42 + 0x1331) = iVar37;
              piVar42 = (int8 *)((int8)piVar42 + 4);
              uVar25 = uVar25 + iVar8;
            } while (piVar48 != piVar42);
            piVar48 = (int8 *)((int8)piVar48 + 0x44);
            piStack_58 = (int8 *)((int8)piStack_58 + iVar8);
          } while (piStack_48 != piVar48);
          uStack_28 = uStack_28 + iVar8;
          piStack_48 = (int8 *)((int8)piStack_48 + 0x484);
        } while ((int8 *)((int8)piStack_40 + 0x51bc) != piStack_48);
      }
      else {
        piStack_78 = piStack_40 + 0x9f;
        piStack_68 = (int8 *)uVar46;
        do {
          uVar34 = (uint4)((uint8)piStack_68 >> 0xe);
          piVar48 = (int8 *)((int8)piStack_78 + -0x484);
          piStack_80 = (int8 *)uVar46;
          do {
            piVar42 = (int8 *)((int8)piVar48 + -0x44);
            uVar9 = (uint4)((uint8)piStack_80 >> 0xe);
            uVar43 = uVar46;
            do {
              uVar47 = (int8)uVar43 >> 0xe & 0xffffffff;
              uVar1 = *(uint1 *)(iVar17 + 1);
              uVar21 = (uint4)uVar1;
              iVar37 = (uint4)uVar1 * (uint4)uVar1;
              uVar22 = (uint4)uVar1;
              iVar36 = uVar22 - 2;
              uVar24 = 0;
              if (uVar22 - 1 != 0) {
                uVar24 = 0x1fffe0 / (uVar22 - 1);
              }
              iVar40 = 0;
              if (uVar24 != 0) {
                iVar40 = (int4)uVar34 / (int4)uVar24;
              }
              if (iVar40 < 1) {
                iVar40 = 1;
                iVar13 = 0;
                uVar10 = uVar34;
              }
              else {
                iVar13 = iVar36;
                if (iVar40 < iVar36) {
                  iVar13 = iVar40;
                }
                iVar40 = iVar13 + 1;
                uVar10 = uVar34 - uVar24 * iVar13;
              }
              iVar20 = 0;
              if (uVar24 != 0) {
                iVar20 = (int4)uVar9 / (int4)uVar24;
              }
              if (iVar20 < 1) {
                iVar20 = 0;
                iVar26 = iVar13;
                uVar22 = uVar9;
              }
              else {
                iVar12 = iVar36;
                if (iVar20 < iVar36) {
                  iVar12 = iVar20;
                }
                iVar20 = iVar12 * uVar22;
                uVar21 = uVar22 + iVar20;
                iVar26 = iVar13 + iVar20;
                uVar22 = uVar9 - uVar24 * iVar12;
              }
              iVar12 = 0;
              iVar45 = (int4)((int8)uVar43 >> 0xe);
              if (uVar24 != 0) {
                iVar12 = iVar45 / (int4)uVar24;
              }
              if (iVar12 < 1) {
                iVar12 = 0;
                iVar36 = iVar26;
                uVar38 = uVar21;
                if (uVar24 == 0) goto code_r0x00011d25fa84;
code_r0x00011d260234:
                uVar25 = -(uint8)(uVar10 >> 0x1f) & 0xffff000000000000 | (uint8)uVar10 << 0x10;
                uVar23 = (uint8)(int4)uVar24;
                if ((int8)-(uint8)(uVar10 >> 0x1f) < 0) {
                  iVar45 = 0;
                  if (uVar23 != 0) {
                    iVar45 = (int4)((int8)(uVar25 - (int8)(((int4)(uVar24 + 1) >> 1) + -1)) / (int8)uVar23);
                  }
                }
                else {
                  iVar45 = 0;
                  if (uVar23 != 0) {
                    iVar45 = (int4)(((uVar24 >> 1) + uVar25) / uVar23);
                  }
                }
                uVar25 = -(uint8)(uVar22 >> 0x1f) & 0xffff000000000000 | (uint8)uVar22 << 0x10;
                if ((int8)-(uint8)(uVar22 >> 0x1f) < 0) {
                  iVar41 = 0;
                  if (uVar23 != 0) {
                    iVar41 = (int4)((int8)(uVar25 - (int8)(((int4)(uVar24 + 1) >> 1) + -1)) / (int8)uVar23);
                  }
                  uVar25 = -(uVar47 >> 0x1f);
                  uVar47 = uVar25 & 0xffff000000000000 | uVar47 << 0x10;
                }
                else {
                  iVar41 = 0;
                  if (uVar23 != 0) {
                    iVar41 = (int4)(((uVar24 >> 1) + uVar25) / uVar23);
                  }
                  uVar25 = -(uVar47 >> 0x1f);
                  uVar47 = uVar25 & 0xffff000000000000 | uVar47 << 0x10;
                }
                if ((int8)uVar25 < 0) {
                  iVar15 = 0;
                  if (uVar23 != 0) {
                    iVar15 = (int4)((int8)(uVar47 - (int8)(((int4)(uVar24 + 1) >> 1) + -1)) / (int8)uVar23);
                  }
                }
                else {
                  iVar15 = 0;
                  if (uVar23 != 0) {
                    iVar15 = (int4)(((uVar24 >> 1) + uVar47) / uVar23);
                  }
                }
              }
              else {
                if (iVar12 < iVar36) {
                  iVar36 = iVar12;
                }
                iVar12 = iVar36 * iVar37;
                iVar37 = iVar37 + iVar12;
                uVar47 = (uint8)(iVar45 - uVar24 * iVar36);
                iVar36 = iVar26 + iVar12;
                uVar38 = uVar21 + iVar12;
                if (uVar24 != 0) goto code_r0x00011d260234;
code_r0x00011d25fa84:
                iVar45 = -0x80000000;
                if (uVar10 < 0x80000000) {
                  iVar45 = 0x7fffffff;
                }
                iVar41 = -0x80000000;
                if (uVar22 < 0x80000000) {
                  iVar41 = 0x7fffffff;
                }
                iVar15 = 0x7fffffff;
                if ((int4)uVar47 < 0) {
                  iVar15 = -0x80000000;
                }
              }
              uVar24 = iVar36 * 3;
              iVar36 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar24 * 2 + 0x14) << 5;
              iVar27 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 1) * 2 + 0x14) << 5;
              iVar28 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 2) * 2 + 0x14) << 5;
              uVar22 = (iVar13 + uVar21 + iVar37 + 1) * 3;
              iVar3 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar22 * 2 + 0x14) << 5;
              iVar4 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar22 + 1) * 2 + 0x14) << 5;
              iVar5 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar22 + 2) * 2 + 0x14) << 5;
              if (iVar41 < iVar45) {
                if (iVar15 < iVar41) {
                  uVar21 = (iVar40 + uVar38) * 3;
                  iVar37 = 0x10000 - iVar45;
                  iVar45 = iVar45 - iVar41;
                  iVar41 = iVar41 - iVar15;
                  iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 3) * 2 + 0x14) << 5
                                                      ) * (int8)iVar45 + (int8)iVar37 * (int8)iVar36 +
                                          (int8)iVar41 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar21 * 2 + 0x14) << 5) +
                                          (int8)iVar15 * (int8)iVar3 + 0x8000) >> 0x10);
                  iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 4) * 2 + 0x14) << 5
                                                      ) * (int8)iVar45 + (int8)iVar37 * (int8)iVar27 +
                                          (int8)iVar41 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 1) * 2 + 0x14) << 5
                                                      ) + (int8)iVar15 * (int8)iVar4 + 0x8000) >> 0x10);
                  iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 5) * 2 + 0x14) << 5
                                                      ) * (int8)iVar45 + (int8)iVar37 * (int8)iVar28 +
                                          (int8)iVar41 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 2) * 2 + 0x14) << 5
                                                      ) + (int8)iVar15 * (int8)iVar5 + 0x8000) >> 0x10);
                }
                else if (iVar15 < iVar45) {
                  uVar21 = (iVar40 + iVar20 + iVar37) * 3;
                  iVar37 = 0x10000 - iVar45;
                  iVar45 = iVar45 - iVar15;
                  iVar15 = iVar15 - iVar41;
                  iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 3) * 2 + 0x14) << 5
                                                      ) * (int8)iVar45 + (int8)iVar37 * (int8)iVar36 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar21 * 2 + 0x14) << 5) +
                                          (int8)iVar41 * (int8)iVar3 + 0x8000) >> 0x10);
                  iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 4) * 2 + 0x14) << 5
                                                      ) * (int8)iVar45 + (int8)iVar37 * (int8)iVar27 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 1) * 2 + 0x14) << 5
                                                      ) + (int8)iVar41 * (int8)iVar4 + 0x8000) >> 0x10);
                  iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 5) * 2 + 0x14) << 5
                                                      ) * (int8)iVar45 + (int8)iVar37 * (int8)iVar28 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 2) * 2 + 0x14) << 5
                                                      ) + (int8)iVar41 * (int8)iVar5 + 0x8000) >> 0x10);
                }
                else {
                  uVar21 = (iVar26 + iVar37) * 3;
                  iVar37 = 0x10000 - iVar15;
                  iVar15 = iVar15 - iVar45;
                  iVar45 = iVar45 - iVar41;
                  iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar21 * 2 + 0x14) << 5) *
                                          (int8)iVar15 + (int8)iVar37 * (int8)iVar36 +
                                          (int8)iVar45 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 3) * 2 + 0x14) << 5
                                                      ) + (int8)iVar41 * (int8)iVar3 + 0x8000) >> 0x10);
                  iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 1) * 2 + 0x14) << 5
                                                      ) * (int8)iVar15 + (int8)iVar37 * (int8)iVar27 +
                                          (int8)iVar45 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 4) * 2 + 0x14) << 5
                                                      ) + (int8)iVar41 * (int8)iVar4 + 0x8000) >> 0x10);
                  iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 2) * 2 + 0x14) << 5
                                                      ) * (int8)iVar15 + (int8)iVar37 * (int8)iVar28 +
                                          (int8)iVar45 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 5) * 2 + 0x14) << 5
                                                      ) + (int8)iVar41 * (int8)iVar5 + 0x8000) >> 0x10);
                }
              }
              else if (iVar41 < iVar15) {
                uVar21 = (iVar26 + iVar37) * 3;
                iVar37 = 0x10000 - iVar15;
                iVar15 = iVar15 - iVar41;
                iVar41 = iVar41 - iVar45;
                iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar21 * 2 + 0x14) << 5) *
                                        (int8)iVar15 + (int8)iVar37 * (int8)iVar36 +
                                        (int8)iVar41 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar22 - 3) * 2 + 0x14) << 5)
                                        + (int8)iVar45 * (int8)iVar3 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 1) * 2 + 0x14) << 5)
                                        * (int8)iVar15 + (int8)iVar37 * (int8)iVar27 +
                                        (int8)iVar41 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar22 - 2) * 2 + 0x14) << 5)
                                        + (int8)iVar45 * (int8)iVar4 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 2) * 2 + 0x14) << 5)
                                        * (int8)iVar15 + (int8)iVar37 * (int8)iVar28 +
                                        (int8)iVar41 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar22 - 1) * 2 + 0x14) << 5)
                                        + (int8)iVar45 * (int8)iVar5 + 0x8000) >> 0x10);
              }
              else {
                uVar21 = (iVar13 + uVar21 + iVar12) * 3;
                iVar37 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar21 * 2 + 0x14) << 5;
                iVar40 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 1) * 2 + 0x14) << 5;
                iVar13 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 2) * 2 + 0x14) << 5;
                iVar20 = 0x10000 - iVar41;
                if (iVar45 < iVar15) {
                  iVar41 = iVar41 - iVar15;
                  iVar15 = iVar15 - iVar45;
                  iVar36 = (int4)((uint8)((int8)iVar20 * (int8)iVar36 + (int8)iVar41 * (int8)iVar37 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar22 - 3) * 2 + 0x14) << 5
                                                      ) + (int8)iVar45 * (int8)iVar3 + 0x8000) >> 0x10);
                  iVar40 = (int4)((uint8)((int8)iVar20 * (int8)iVar27 + (int8)iVar41 * (int8)iVar40 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar22 - 2) * 2 + 0x14) << 5
                                                      ) + (int8)iVar45 * (int8)iVar4 + 0x8000) >> 0x10);
                  iVar37 = (int4)((uint8)((int8)iVar20 * (int8)iVar28 + (int8)iVar41 * (int8)iVar13 +
                                          (int8)iVar15 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar22 - 1) * 2 + 0x14) << 5
                                                      ) + (int8)iVar45 * (int8)iVar5 + 0x8000) >> 0x10);
                }
                else {
                  iVar41 = iVar41 - iVar45;
                  iVar45 = iVar45 - iVar15;
                  iVar36 = (int4)((uint8)((int8)iVar20 * (int8)iVar36 + (int8)iVar41 * (int8)iVar37 +
                                          (int8)iVar45 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 3) * 2 + 0x14) << 5
                                                      ) + (int8)iVar15 * (int8)iVar3 + 0x8000) >> 0x10);
                  iVar40 = (int4)((uint8)((int8)iVar20 * (int8)iVar27 + (int8)iVar41 * (int8)iVar40 +
                                          (int8)iVar45 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 4) * 2 + 0x14) << 5
                                                      ) + (int8)iVar15 * (int8)iVar4 + 0x8000) >> 0x10);
                  iVar37 = (int4)((uint8)((int8)iVar20 * (int8)iVar28 + (int8)iVar41 * (int8)iVar13 +
                                          (int8)iVar45 *
                                          (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 5) * 2 + 0x14) << 5
                                                      ) + (int8)iVar15 * (int8)iVar5 + 0x8000) >> 0x10);
                }
              }
              iVar36 = iVar2 + (int4)((int8)(int4)uVar49 * (int8)iVar36 >> 6);
              if (0x7fffff < iVar36) {
                iVar36 = 0x7fffff;
              }
              if (iVar36 < -0x800000) {
                iVar36 = -0x800000;
              }
              iVar37 = iVar2 + (int4)((int8)(int4)uVar49 * (int8)iVar37 >> 6);
              uVar43 = uVar43 + iVar8;
              *(int4 *)piVar42 = iVar36;
              iVar36 = iVar2 + (int4)((int8)(int4)uVar49 * (int8)iVar40 >> 6);
              if (0x7fffff < iVar36) {
                iVar36 = 0x7fffff;
              }
              if (iVar36 < -0x800000) {
                iVar36 = -0x800000;
              }
              *(int4 *)((int8)piVar42 + 0x4cc4) = iVar36;
              if (0x7fffff < iVar37) {
                iVar37 = 0x7fffff;
              }
              if (iVar37 < -0x800000) {
                iVar37 = -0x800000;
              }
              *(int4 *)(piVar42 + 0x1331) = iVar37;
              piVar42 = (int8 *)((int8)piVar42 + 4);
            } while (piVar48 != piVar42);
            piVar48 = (int8 *)((int8)piVar48 + 0x44);
            piStack_80 = (int8 *)((int8)piStack_80 + iVar8);
          } while (piStack_78 != piVar48);
          piStack_68 = (int8 *)((int8)piStack_68 + iVar8);
          piStack_78 = (int8 *)((int8)piStack_78 + 0x484);
        } while ((int8 *)((int8)piStack_40 + 0x51bc) != piStack_78);
      }
    }
    else if (uVar34 < 0x10000) {
      func_0x00011d3c1440(1,xRam000000011d260a40,0x8c8);
      uVar47 = (uint8)uVar34;
      uVar43 = (uint8)(0x10000 - uVar34);
      piStack_60 = piStack_40 + 0x9f;
      piStack_58 = piStack_68;
      do {
        piStack_78 = (int8 *)((int8)piStack_60 + -0x484);
        piStack_68 = piStack_58;
        do {
          piVar42 = (int8 *)((int8)piStack_78 + -0x44);
          piVar48 = piStack_68;
          do {
            uVar23 = (int8)(int4)(*(int4 *)((int8)piVar48 + 0x4cc4) + uVar16 * -0x20) * (int8)iVar44 >> 0xe;
            uVar25 = (int8)(int4)((int4)piVar48[0x1331] + uVar16 * -0x20) * (int8)iVar44 >> 0xe;
            uVar1 = *(uint1 *)(iVar17 + 1);
            uVar34 = (uint4)uVar1;
            iVar37 = (uint4)uVar1 * (uint4)uVar1;
            uVar21 = (uint4)uVar1;
            iVar36 = uVar21 - 2;
            uVar9 = 0;
            if (uVar21 - 1 != 0) {
              uVar9 = 0x1fffe0 / (uVar21 - 1);
            }
            uVar19 = (int8)(int4)((int4)*piVar48 + uVar16 * -0x20) * (int8)iVar44 >> 0xe;
            iVar40 = 0;
            iVar13 = (int4)uVar19;
            if (uVar9 != 0) {
              iVar40 = iVar13 / (int4)uVar9;
            }
            iVar20 = (int4)uVar23;
            uVar24 = (uint4)uVar25;
            if (iVar40 < 1) {
              uVar19 = uVar19 & 0xffffffff;
              iVar40 = 1;
              iVar26 = 0;
              iVar12 = 0;
              if (uVar9 != 0) {
                iVar12 = iVar20 / (int4)uVar9;
              }
              if (0 < iVar12) goto code_r0x00011d25ea88;
code_r0x00011d25eeac:
              uVar23 = uVar23 & 0xffffffff;
              iVar12 = 0;
              iVar45 = 0;
              if (uVar9 != 0) {
                iVar45 = (int4)uVar24 / (int4)uVar9;
              }
              iVar41 = iVar26;
              if (0 < iVar45) goto code_r0x00011d25eaac;
code_r0x00011d25eec4:
              uVar25 = uVar25 & 0xffffffff;
              iVar45 = 0;
              iVar36 = iVar41;
              uVar21 = uVar24;
              uVar22 = uVar34;
              if (uVar9 == 0) goto code_r0x00011d25ead0;
code_r0x00011d25eed8:
              uVar32 = -(uVar19 >> 0x1f) & 0xffff000000000000 | uVar19 << 0x10;
              uVar35 = (uint8)(int4)uVar9;
              if ((int8)-(uVar19 >> 0x1f) < 0) {
                iVar15 = 0;
                if (uVar35 != 0) {
                  iVar15 = (int4)((int8)(uVar32 - (int8)(((int4)(uVar9 + 1) >> 1) + -1)) / (int8)uVar35);
                }
              }
              else {
                iVar15 = 0;
                if (uVar35 != 0) {
                  iVar15 = (int4)(((uVar9 >> 1) + uVar32) / uVar35);
                }
              }
              uVar19 = -(uVar23 >> 0x1f) & 0xffff000000000000 | uVar23 << 0x10;
              if ((int8)-(uVar23 >> 0x1f) < 0) {
                iVar27 = 0;
                if (uVar35 != 0) {
                  iVar27 = (int4)((int8)(uVar19 - (int8)(((int4)(uVar9 + 1) >> 1) + -1)) / (int8)uVar35);
                }
              }
              else {
                iVar27 = 0;
                if (uVar35 != 0) {
                  iVar27 = (int4)(((uVar9 >> 1) + uVar19) / uVar35);
                }
              }
              uVar23 = -(uVar25 >> 0x1f) & 0xffff000000000000 | uVar25 << 0x10;
              if ((int8)-(uVar25 >> 0x1f) < 0) {
                iVar28 = 0;
                if (uVar35 != 0) {
                  iVar28 = (int4)((int8)(uVar23 - (int8)(((int4)(uVar9 + 1) >> 1) + -1)) / (int8)uVar35);
                }
              }
              else {
                iVar28 = 0;
                if (uVar35 != 0) {
                  iVar28 = (int4)(((uVar9 >> 1) + uVar23) / uVar35);
                }
              }
            }
            else {
              iVar26 = iVar36;
              if (iVar40 < iVar36) {
                iVar26 = iVar40;
              }
              uVar19 = (uint8)(iVar13 - uVar9 * iVar26);
              iVar40 = iVar26 + 1;
              iVar12 = 0;
              if (uVar9 != 0) {
                iVar12 = iVar20 / (int4)uVar9;
              }
              if (iVar12 < 1) goto code_r0x00011d25eeac;
code_r0x00011d25ea88:
              iVar45 = iVar36;
              if (iVar12 < iVar36) {
                iVar45 = iVar12;
              }
              iVar12 = iVar45 * uVar21;
              uVar34 = uVar21 + iVar12;
              uVar23 = (uint8)(iVar20 - uVar9 * iVar45);
              iVar45 = 0;
              if (uVar9 != 0) {
                iVar45 = (int4)uVar24 / (int4)uVar9;
              }
              iVar41 = iVar26 + iVar12;
              if (iVar45 < 1) goto code_r0x00011d25eec4;
code_r0x00011d25eaac:
              if (iVar45 < iVar36) {
                iVar36 = iVar45;
              }
              iVar45 = iVar36 * iVar37;
              iVar37 = iVar37 + iVar45;
              uVar21 = uVar24 - uVar9 * iVar36;
              uVar25 = (uint8)uVar21;
              iVar36 = iVar41 + iVar45;
              uVar22 = uVar34 + iVar45;
              if (uVar9 != 0) goto code_r0x00011d25eed8;
code_r0x00011d25ead0:
              iVar15 = -0x80000000;
              if ((uint4)uVar19 < 0x80000000) {
                iVar15 = 0x7fffffff;
              }
              iVar27 = -0x80000000;
              if ((uint4)uVar23 < 0x80000000) {
                iVar27 = 0x7fffffff;
              }
              iVar28 = 0x7fffffff;
              if ((int4)uVar21 < 0) {
                iVar28 = -0x80000000;
              }
            }
            uVar9 = iVar36 * 3;
            iVar36 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar9 * 2 + 0x14) << 5;
            iVar3 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 1) * 2 + 0x14) << 5;
            iVar4 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 2) * 2 + 0x14) << 5;
            uVar21 = (iVar26 + uVar34 + iVar37 + 1) * 3;
            iVar5 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar21 * 2 + 0x14) << 5;
            iVar6 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 1) * 2 + 0x14) << 5;
            iVar7 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 + 2) * 2 + 0x14) << 5;
            if (iVar27 < iVar15) {
              if (iVar28 < iVar27) {
                uVar34 = (iVar40 + uVar22) * 3;
                iVar37 = 0x10000 - iVar15;
                iVar15 = iVar15 - iVar27;
                iVar27 = iVar27 - iVar28;
                iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 3) * 2 + 0x14) << 5) *
                                        (int8)iVar15 + (int8)iVar37 * (int8)iVar36 +
                                        (int8)iVar27 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) +
                                        (int8)iVar28 * (int8)iVar5 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 4) * 2 + 0x14) << 5) *
                                        (int8)iVar15 + (int8)iVar37 * (int8)iVar3 +
                                        (int8)iVar27 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5)
                                        + (int8)iVar28 * (int8)iVar6 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 5) * 2 + 0x14) << 5) *
                                        (int8)iVar15 + (int8)iVar37 * (int8)iVar4 +
                                        (int8)iVar27 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5)
                                        + (int8)iVar28 * (int8)iVar7 + 0x8000) >> 0x10);
              }
              else if (iVar28 < iVar15) {
                uVar34 = (iVar40 + iVar12 + iVar37) * 3;
                iVar37 = 0x10000 - iVar15;
                iVar15 = iVar15 - iVar28;
                iVar28 = iVar28 - iVar27;
                iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 3) * 2 + 0x14) << 5) *
                                        (int8)iVar15 + (int8)iVar37 * (int8)iVar36 +
                                        (int8)iVar28 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) +
                                        (int8)iVar27 * (int8)iVar5 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 4) * 2 + 0x14) << 5) *
                                        (int8)iVar15 + (int8)iVar37 * (int8)iVar3 +
                                        (int8)iVar28 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5)
                                        + (int8)iVar27 * (int8)iVar6 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 5) * 2 + 0x14) << 5) *
                                        (int8)iVar15 + (int8)iVar37 * (int8)iVar4 +
                                        (int8)iVar28 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5)
                                        + (int8)iVar27 * (int8)iVar7 + 0x8000) >> 0x10);
              }
              else {
                uVar34 = (iVar41 + iVar37) * 3;
                iVar37 = 0x10000 - iVar28;
                iVar28 = iVar28 - iVar15;
                iVar15 = iVar15 - iVar27;
                iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) *
                                        (int8)iVar28 + (int8)iVar37 * (int8)iVar36 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 3) * 2 + 0x14) << 5)
                                        + (int8)iVar27 * (int8)iVar5 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5)
                                        * (int8)iVar28 + (int8)iVar37 * (int8)iVar3 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 4) * 2 + 0x14) << 5)
                                        + (int8)iVar27 * (int8)iVar6 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5)
                                        * (int8)iVar28 + (int8)iVar37 * (int8)iVar4 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 5) * 2 + 0x14) << 5)
                                        + (int8)iVar27 * (int8)iVar7 + 0x8000) >> 0x10);
              }
            }
            else if (iVar27 < iVar28) {
              uVar34 = (iVar41 + iVar37) * 3;
              iVar37 = 0x10000 - iVar28;
              iVar28 = iVar28 - iVar27;
              iVar27 = iVar27 - iVar15;
              iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) *
                                      (int8)iVar28 + (int8)iVar37 * (int8)iVar36 +
                                      (int8)iVar27 *
                                      (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 - 3) * 2 + 0x14) << 5) +
                                      (int8)iVar15 * (int8)iVar5 + 0x8000) >> 0x10);
              iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5) *
                                      (int8)iVar28 + (int8)iVar37 * (int8)iVar3 +
                                      (int8)iVar27 *
                                      (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 - 2) * 2 + 0x14) << 5) +
                                      (int8)iVar15 * (int8)iVar6 + 0x8000) >> 0x10);
              iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5) *
                                      (int8)iVar28 + (int8)iVar37 * (int8)iVar4 +
                                      (int8)iVar27 *
                                      (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 - 1) * 2 + 0x14) << 5) +
                                      (int8)iVar15 * (int8)iVar7 + 0x8000) >> 0x10);
            }
            else {
              uVar34 = (iVar26 + uVar34 + iVar45) * 3;
              iVar37 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5;
              iVar40 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5;
              iVar26 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5;
              iVar12 = 0x10000 - iVar27;
              if (iVar15 < iVar28) {
                iVar27 = iVar27 - iVar28;
                iVar28 = iVar28 - iVar15;
                iVar36 = (int4)((uint8)((int8)iVar12 * (int8)iVar36 + (int8)iVar27 * (int8)iVar37 +
                                        (int8)iVar28 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 - 3) * 2 + 0x14) << 5)
                                        + (int8)iVar15 * (int8)iVar5 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)iVar12 * (int8)iVar3 + (int8)iVar27 * (int8)iVar40 +
                                        (int8)iVar28 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 - 2) * 2 + 0x14) << 5)
                                        + (int8)iVar15 * (int8)iVar6 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)iVar12 * (int8)iVar4 + (int8)iVar27 * (int8)iVar26 +
                                        (int8)iVar28 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar21 - 1) * 2 + 0x14) << 5)
                                        + (int8)iVar15 * (int8)iVar7 + 0x8000) >> 0x10);
              }
              else {
                iVar27 = iVar27 - iVar15;
                iVar15 = iVar15 - iVar28;
                iVar36 = (int4)((uint8)((int8)iVar12 * (int8)iVar36 + (int8)iVar27 * (int8)iVar37 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 3) * 2 + 0x14) << 5)
                                        + (int8)iVar28 * (int8)iVar5 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)iVar12 * (int8)iVar3 + (int8)iVar27 * (int8)iVar40 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 4) * 2 + 0x14) << 5)
                                        + (int8)iVar28 * (int8)iVar6 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)iVar12 * (int8)iVar4 + (int8)iVar27 * (int8)iVar26 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 5) * 2 + 0x14) << 5)
                                        + (int8)iVar28 * (int8)iVar7 + 0x8000) >> 0x10);
              }
            }
            iVar36 = iVar2 + (int4)((int8)((int4)((int8)iVar36 * uVar47 + 0x8000 >> 0x10) +
                                          (int4)((int8)iVar13 * uVar43 + 0x8000 >> 0x10)) * (int8)(int4)uVar49 >> 6);
            if (0x7fffff < iVar36) {
              iVar36 = 0x7fffff;
            }
            if (iVar36 < -0x800000) {
              iVar36 = -0x800000;
            }
            iVar37 = iVar2 + (int4)((int8)((int4)((int8)iVar37 * uVar47 + 0x8000 >> 0x10) +
                                          (int4)((int8)(int4)uVar24 * uVar43 + 0x8000 >> 0x10)) * (int8)(int4)uVar49
                                   >> 6);
            piVar48 = (int8 *)((int8)piVar48 + 4);
            *(int4 *)piVar42 = iVar36;
            iVar36 = iVar2 + (int4)((int8)((int4)((int8)iVar40 * uVar47 + 0x8000 >> 0x10) +
                                          (int4)((int8)iVar20 * uVar43 + 0x8000 >> 0x10)) * (int8)(int4)uVar49 >> 6);
            if (0x7fffff < iVar36) {
              iVar36 = 0x7fffff;
            }
            if (iVar36 < -0x800000) {
              iVar36 = -0x800000;
            }
            *(int4 *)((int8)piVar42 + 0x4cc4) = iVar36;
            if (0x7fffff < iVar37) {
              iVar37 = 0x7fffff;
            }
            if (iVar37 < -0x800000) {
              iVar37 = -0x800000;
            }
            *(int4 *)(piVar42 + 0x1331) = iVar37;
            piVar42 = (int8 *)((int8)piVar42 + 4);
          } while (piStack_78 != piVar42);
          piStack_78 = (int8 *)((int8)piStack_78 + 0x44);
          piStack_68 = (int8 *)((int8)piStack_68 + 0x44);
        } while (piStack_60 != piStack_78);
        piStack_60 = (int8 *)((int8)piStack_60 + 0x484);
        piStack_58 = (int8 *)((int8)piStack_58 + 0x484);
      } while ((int8 *)((int8)piStack_40 + 0x51bc) != piStack_60);
    }
    else {
      piStack_78 = piStack_40 + 0x9f;
      do {
        piVar48 = (int8 *)((int8)piStack_78 + -0x484);
        piStack_80 = piStack_68;
        do {
          piVar39 = (int8 *)((int8)piVar48 + -0x44);
          piVar42 = piStack_80;
          do {
            uVar23 = (int8)(int4)(*(int4 *)((int8)piVar42 + 0x4cc4) + uVar16 * -0x20) * (int8)iVar44 >> 0xe;
            uVar47 = uVar23 & 0xffffffff;
            uVar43 = (int8)(int4)((int4)piVar42[0x1331] + uVar16 * -0x20) * (int8)iVar44 >> 0xe;
            uVar25 = uVar43 & 0xffffffff;
            uVar1 = *(uint1 *)(iVar17 + 1);
            uVar34 = (uint4)uVar1;
            iVar37 = (uint4)uVar1 * (uint4)uVar1;
            uVar21 = (uint4)uVar1;
            iVar36 = uVar21 - 2;
            uVar9 = 0;
            if (uVar21 - 1 != 0) {
              uVar9 = 0x1fffe0 / (uVar21 - 1);
            }
            uVar19 = (int8)(int4)((int4)*piVar42 + uVar16 * -0x20) * (int8)iVar44 >> 0xe;
            uVar32 = uVar19 & 0xffffffff;
            iVar40 = 0;
            iVar13 = (int4)uVar19;
            if (uVar9 != 0) {
              iVar40 = iVar13 / (int4)uVar9;
            }
            if (iVar40 < 1) {
              iVar40 = 1;
              iVar20 = 0;
            }
            else {
              iVar20 = iVar36;
              if (iVar40 < iVar36) {
                iVar20 = iVar40;
              }
              iVar40 = iVar20 + 1;
              uVar32 = (uint8)(iVar13 - uVar9 * iVar20);
            }
            iVar13 = 0;
            iVar26 = (int4)uVar23;
            if (uVar9 != 0) {
              iVar13 = iVar26 / (int4)uVar9;
            }
            if (iVar13 < 1) {
              iVar13 = 0;
              iVar26 = iVar20;
            }
            else {
              iVar12 = iVar36;
              if (iVar13 < iVar36) {
                iVar12 = iVar13;
              }
              iVar13 = iVar12 * uVar21;
              uVar34 = uVar21 + iVar13;
              uVar47 = (uint8)(iVar26 - uVar9 * iVar12);
              iVar26 = iVar20 + iVar13;
            }
            iVar12 = 0;
            iVar45 = (int4)uVar43;
            if (uVar9 != 0) {
              iVar12 = iVar45 / (int4)uVar9;
            }
            if (iVar12 < 1) {
              iVar12 = 0;
              iVar36 = iVar26;
              uVar21 = uVar34;
              if (uVar9 == 0) goto code_r0x00011d25f338;
code_r0x00011d25f63c:
              uVar23 = -(uVar32 >> 0x1f) & 0xffff000000000000 | uVar32 << 0x10;
              uVar43 = (uint8)(int4)uVar9;
              if ((int8)-(uVar32 >> 0x1f) < 0) {
                iVar45 = 0;
                if (uVar43 != 0) {
                  iVar45 = (int4)((int8)(uVar23 - (int8)(((int4)(uVar9 + 1) >> 1) + -1)) / (int8)uVar43);
                }
              }
              else {
                iVar45 = 0;
                if (uVar43 != 0) {
                  iVar45 = (int4)(((uVar9 >> 1) + uVar23) / uVar43);
                }
              }
              uVar23 = -(uVar47 >> 0x1f) & 0xffff000000000000 | uVar47 << 0x10;
              if ((int8)-(uVar47 >> 0x1f) < 0) {
                iVar41 = 0;
                if (uVar43 != 0) {
                  iVar41 = (int4)((int8)(uVar23 - (int8)(((int4)(uVar9 + 1) >> 1) + -1)) / (int8)uVar43);
                }
              }
              else {
                iVar41 = 0;
                if (uVar43 != 0) {
                  iVar41 = (int4)(((uVar9 >> 1) + uVar23) / uVar43);
                }
              }
              uVar47 = -(uVar25 >> 0x1f) & 0xffff000000000000 | uVar25 << 0x10;
              if ((int8)-(uVar25 >> 0x1f) < 0) {
                iVar15 = 0;
                if (uVar43 != 0) {
                  iVar15 = (int4)((int8)(uVar47 - (int8)(((int4)(uVar9 + 1) >> 1) + -1)) / (int8)uVar43);
                }
              }
              else {
                iVar15 = 0;
                if (uVar43 != 0) {
                  iVar15 = (int4)(((uVar9 >> 1) + uVar47) / uVar43);
                }
              }
            }
            else {
              if (iVar12 < iVar36) {
                iVar36 = iVar12;
              }
              iVar12 = iVar36 * iVar37;
              iVar37 = iVar37 + iVar12;
              uVar25 = (uint8)(iVar45 - uVar9 * iVar36);
              iVar36 = iVar26 + iVar12;
              uVar21 = uVar34 + iVar12;
              if (uVar9 != 0) goto code_r0x00011d25f63c;
code_r0x00011d25f338:
              iVar45 = -0x80000000;
              if ((uint4)uVar32 < 0x80000000) {
                iVar45 = 0x7fffffff;
              }
              iVar41 = -0x80000000;
              if ((uint4)uVar47 < 0x80000000) {
                iVar41 = 0x7fffffff;
              }
              iVar15 = 0x7fffffff;
              if ((int4)uVar25 < 0) {
                iVar15 = -0x80000000;
              }
            }
            uVar9 = iVar36 * 3;
            iVar36 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar9 * 2 + 0x14) << 5;
            iVar27 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 1) * 2 + 0x14) << 5;
            iVar28 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 2) * 2 + 0x14) << 5;
            uVar24 = (iVar20 + uVar34 + iVar37 + 1) * 3;
            iVar3 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar24 * 2 + 0x14) << 5;
            iVar4 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 1) * 2 + 0x14) << 5;
            iVar5 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 + 2) * 2 + 0x14) << 5;
            if (iVar41 < iVar45) {
              if (iVar15 < iVar41) {
                uVar34 = (iVar40 + uVar21) * 3;
                iVar37 = 0x10000 - iVar45;
                iVar45 = iVar45 - iVar41;
                iVar41 = iVar41 - iVar15;
                iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 3) * 2 + 0x14) << 5) *
                                        (int8)iVar45 + (int8)iVar37 * (int8)iVar36 +
                                        (int8)iVar41 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) +
                                        (int8)iVar15 * (int8)iVar3 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 4) * 2 + 0x14) << 5) *
                                        (int8)iVar45 + (int8)iVar37 * (int8)iVar27 +
                                        (int8)iVar41 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5)
                                        + (int8)iVar15 * (int8)iVar4 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 5) * 2 + 0x14) << 5) *
                                        (int8)iVar45 + (int8)iVar37 * (int8)iVar28 +
                                        (int8)iVar41 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5)
                                        + (int8)iVar15 * (int8)iVar5 + 0x8000) >> 0x10);
              }
              else if (iVar15 < iVar45) {
                uVar34 = (iVar40 + iVar13 + iVar37) * 3;
                iVar37 = 0x10000 - iVar45;
                iVar45 = iVar45 - iVar15;
                iVar15 = iVar15 - iVar41;
                iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 3) * 2 + 0x14) << 5) *
                                        (int8)iVar45 + (int8)iVar37 * (int8)iVar36 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) +
                                        (int8)iVar41 * (int8)iVar3 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 4) * 2 + 0x14) << 5) *
                                        (int8)iVar45 + (int8)iVar37 * (int8)iVar27 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5)
                                        + (int8)iVar41 * (int8)iVar4 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar9 + 5) * 2 + 0x14) << 5) *
                                        (int8)iVar45 + (int8)iVar37 * (int8)iVar28 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5)
                                        + (int8)iVar41 * (int8)iVar5 + 0x8000) >> 0x10);
              }
              else {
                uVar34 = (iVar26 + iVar37) * 3;
                iVar37 = 0x10000 - iVar15;
                iVar15 = iVar15 - iVar45;
                iVar45 = iVar45 - iVar41;
                iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) *
                                        (int8)iVar15 + (int8)iVar37 * (int8)iVar36 +
                                        (int8)iVar45 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 3) * 2 + 0x14) << 5)
                                        + (int8)iVar41 * (int8)iVar3 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5)
                                        * (int8)iVar15 + (int8)iVar37 * (int8)iVar27 +
                                        (int8)iVar45 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 4) * 2 + 0x14) << 5)
                                        + (int8)iVar41 * (int8)iVar4 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5)
                                        * (int8)iVar15 + (int8)iVar37 * (int8)iVar28 +
                                        (int8)iVar45 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 5) * 2 + 0x14) << 5)
                                        + (int8)iVar41 * (int8)iVar5 + 0x8000) >> 0x10);
              }
            }
            else if (iVar41 < iVar15) {
              uVar34 = (iVar26 + iVar37) * 3;
              iVar37 = 0x10000 - iVar15;
              iVar15 = iVar15 - iVar41;
              iVar41 = iVar41 - iVar45;
              iVar36 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5) *
                                      (int8)iVar15 + (int8)iVar37 * (int8)iVar36 +
                                      (int8)iVar41 *
                                      (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 3) * 2 + 0x14) << 5) +
                                      (int8)iVar45 * (int8)iVar3 + 0x8000) >> 0x10);
              iVar40 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5) *
                                      (int8)iVar15 + (int8)iVar37 * (int8)iVar27 +
                                      (int8)iVar41 *
                                      (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 2) * 2 + 0x14) << 5) +
                                      (int8)iVar45 * (int8)iVar4 + 0x8000) >> 0x10);
              iVar37 = (int4)((uint8)((int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5) *
                                      (int8)iVar15 + (int8)iVar37 * (int8)iVar28 +
                                      (int8)iVar41 *
                                      (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 1) * 2 + 0x14) << 5) +
                                      (int8)iVar45 * (int8)iVar5 + 0x8000) >> 0x10);
            }
            else {
              uVar34 = (iVar20 + uVar34 + iVar12) * 3;
              iVar37 = (uint4)*(uint2 *)(iVar17 + (uint8)uVar34 * 2 + 0x14) << 5;
              iVar40 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 1) * 2 + 0x14) << 5;
              iVar13 = (uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 2) * 2 + 0x14) << 5;
              iVar20 = 0x10000 - iVar41;
              if (iVar45 < iVar15) {
                iVar41 = iVar41 - iVar15;
                iVar15 = iVar15 - iVar45;
                iVar36 = (int4)((uint8)((int8)iVar20 * (int8)iVar36 + (int8)iVar41 * (int8)iVar37 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 3) * 2 + 0x14) << 5)
                                        + (int8)iVar45 * (int8)iVar3 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)iVar20 * (int8)iVar27 + (int8)iVar41 * (int8)iVar40 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 2) * 2 + 0x14) << 5)
                                        + (int8)iVar45 * (int8)iVar4 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)iVar20 * (int8)iVar28 + (int8)iVar41 * (int8)iVar13 +
                                        (int8)iVar15 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar24 - 1) * 2 + 0x14) << 5)
                                        + (int8)iVar45 * (int8)iVar5 + 0x8000) >> 0x10);
              }
              else {
                iVar41 = iVar41 - iVar45;
                iVar45 = iVar45 - iVar15;
                iVar36 = (int4)((uint8)((int8)iVar20 * (int8)iVar36 + (int8)iVar41 * (int8)iVar37 +
                                        (int8)iVar45 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 3) * 2 + 0x14) << 5)
                                        + (int8)iVar15 * (int8)iVar3 + 0x8000) >> 0x10);
                iVar40 = (int4)((uint8)((int8)iVar20 * (int8)iVar27 + (int8)iVar41 * (int8)iVar40 +
                                        (int8)iVar45 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 4) * 2 + 0x14) << 5)
                                        + (int8)iVar15 * (int8)iVar4 + 0x8000) >> 0x10);
                iVar37 = (int4)((uint8)((int8)iVar20 * (int8)iVar28 + (int8)iVar41 * (int8)iVar13 +
                                        (int8)iVar45 *
                                        (int8)(int4)((uint4)*(uint2 *)(iVar17 + (uint8)(uVar34 + 5) * 2 + 0x14) << 5)
                                        + (int8)iVar15 * (int8)iVar5 + 0x8000) >> 0x10);
              }
            }
            iVar36 = iVar2 + (int4)((int8)(int4)uVar49 * (int8)iVar36 >> 6);
            if (0x7fffff < iVar36) {
              iVar36 = 0x7fffff;
            }
            if (iVar36 < -0x800000) {
              iVar36 = -0x800000;
            }
            iVar40 = iVar2 + (int4)((int8)(int4)uVar49 * (int8)iVar40 >> 6);
            if (0x7fffff < iVar40) {
              iVar40 = 0x7fffff;
            }
            if (iVar40 < -0x800000) {
              iVar40 = -0x800000;
            }
            iVar37 = iVar2 + (int4)((int8)(int4)uVar49 * (int8)iVar37 >> 6);
            if (0x7fffff < iVar37) {
              iVar37 = 0x7fffff;
            }
            if (iVar37 < -0x800000) {
              iVar37 = -0x800000;
            }
            piVar42 = (int8 *)((int8)piVar42 + 4);
            *(int4 *)piVar39 = iVar36;
            *(int4 *)((int8)piVar39 + 0x4cc4) = iVar40;
            *(int4 *)(piVar39 + 0x1331) = iVar37;
            piVar39 = (int8 *)((int8)piVar39 + 4);
          } while (piVar48 != piVar39);
          piVar48 = (int8 *)((int8)piVar48 + 0x44);
          piStack_80 = (int8 *)((int8)piStack_80 + 0x44);
        } while (piStack_78 != piVar48);
        piStack_78 = (int8 *)((int8)piStack_78 + 0x484);
        piStack_68 = (int8 *)((int8)piStack_68 + 0x484);
      } while ((int8 *)((int8)piStack_40 + 0x51bc) != piStack_78);
    }
    piStack_68 = piVar14;
    if (param_5 == '\0') {
      piStack_40[4] = (int8)piVar14;
      goto code_r0x00011d25e964;
    }
    piStack_40[5] = (int8)piVar14;
    piStack_38 = piStack_38 + 1;
    puStack_30 = puStack_30 + 1;
    if (param_1 + (uint8)(uint1)(param_3 - 1) + 1 == piStack_38) {
      return piStack_40;
    }
  } while( true );
}
