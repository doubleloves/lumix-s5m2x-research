
int8 F_37F4E0(int4 param_1,int8 param_2,uint1 *param_3,int8 param_4,xunknown1 *param_5)

{
  int8 iVar1;
  int8 iVar2;
  uint1 uVar3;
  uint1 uVar4;
  uint1 uVar5;
  uint1 uVar6;
  uint1 uVar7;
  uint1 uVar8;
  uint2 uVar9;
  int2 iVar10;
  int2 iVar11;
  xunknown8 xVar12;
  uint2 uVar13;
  uint1 *puVar14;
  uint4 uVar15;
  uint8 uVar16;
  uint8 *puVar17;
  uint4 uVar18;
  uint8 *puVar19;
  int8 iVar20;
  int8 iVar21;
  uint8 *puVar22;
  int8 iVar23;
  
  *param_5 = 0;
  uVar3 = *(uint1 *)(param_2 + 0x7a0);
  if (uVar3 == 0) {
    iVar23 = 0;
  }
  else {
    uVar15 = (uint4)uVar3;
    iVar23 = param_2;
    if ((1 < uVar3) && (param_1 != 1)) {
      if (param_1 == 0) {
        return param_2 + (-(uint8)(uVar15 - 1 >> 0x1f) & 0xffffffe000000000 | (uint8)(uVar15 - 1) << 5);
      }
      if (param_1 == 3) {
        uVar16 = (uint8)(uVar15 - 1);
        param_2 = param_2 + (-(uint8)(uVar15 - 1 >> 0x1f) & 0xffffffe000000000 | uVar16 << 5);
        iVar23 = 0;
        uVar13 = 0;
        do {
          uVar9 = *(uint2 *)(param_2 + 0x18);
          if (uVar13 < uVar9) {
            iVar23 = param_2;
          }
          else {
            uVar9 = uVar13;
          }
          uVar15 = (int4)uVar16 - 1;
          uVar16 = (uint8)uVar15;
          param_2 = param_2 + -0x20;
          uVar13 = uVar9;
        } while (uVar15 != 0xffffffff);
        return iVar23;
      }
      if (((*(uint1 *)(*(int8 *)(iRam000000011cdb5a98 + 0x818) + 1) >> 6 & 1) == 0) &&
         (*(char *)(param_2 + 0x7a1) == '\0')) {
        uVar16 = (uint8)(uVar15 - 1);
        param_2 = param_2 + (-(uint8)(uVar15 - 1 >> 0x1f) & 0xffffffe000000000 | uVar16 << 5);
        iVar23 = 0;
        uVar13 = 0;
        do {
          if (uVar13 < *(uint2 *)(param_2 + 0x18)) {
            iVar23 = param_2;
            uVar13 = *(uint2 *)(param_2 + 0x18);
          }
          else {
          }
          uVar15 = (int4)uVar16 - 1;
          uVar16 = (uint8)uVar15;
          param_2 = param_2 + -0x20;
        } while (uVar15 != 0xffffffff);
      }
      else {
        iVar23 = func_0x00011cdb5420(param_2);
        xVar12 = xRam000000011cdb5aa0;
        if ((param_3 != (uint1 *)0x0) && ((param_3[2] != 0 && (param_3[3] != 0)))) {
          uVar3 = *(uint1 *)(param_2 + 0x7a0);
          uVar15 = uVar3 - 1;
          if ((uVar3 != 0) &&
             (iVar21 = param_2 + (-(uint8)(uVar15 >> 0x1f) & 0xffffffe000000000 | (uint8)uVar15 << 5),
             iVar23 != iVar21)) {
            iVar20 = (int8)(int4)(uVar3 - 2) << 5;
            do {
              func_0x00011d3c1440(1,xVar12,0x3f9);
              func_0x00011d3c1440(param_3[2] != 0,xVar12,0x3fa);
              func_0x00011d3c1440(param_3[3] != 0,xVar12,0x3fb);
              puVar17 = *(uint8 **)(iVar21 + 8);
              puVar22 = puVar17;
              do {
                uVar4 = *param_3;
                uVar5 = param_3[1];
                uVar6 = param_3[2];
                uVar7 = param_3[3];
                for (puVar19 = (uint8 *)*puVar22; puVar19 != puVar22; puVar19 = (uint8 *)*puVar19) {
                  puVar14 = (uint1 *)puVar19[2];
                  if ((*puVar14 <= (uint1)((uVar4 + uVar6) - 1) && uVar4 <= *puVar14) &&
                     (uVar5 <= puVar14[1] && puVar14[1] <= (uint1)((uVar5 + uVar7) - 1))) {
                    uVar18 = (uint4)*(uint2 *)(puVar14 + 2);
                    func_0x00011d3c1440(*(int2 *)(puVar14 + 0xc) != 0xff,xRam000000011cdb5aa0,0x18e);
                    uVar16 = (uint8)uVar18;
                    uVar8 = puVar14[1];
                    iVar10 = *(int2 *)(puVar14 + 0xc);
                    if (*puVar14 == 0) {
                      if (uVar8 == 0) {
                        iVar1 = param_4 + (uVar16 + 1) * 0x10;
                        if ((*(int2 *)(iVar1 + 0xc) != iVar10) && (*(int2 *)(iVar1 + 0x28c) != iVar10)) {
                          iVar11 = *(int2 *)(param_4 + (uint8)(uVar18 + 1) * 0x10 + 0x29c);
                          goto joined_r0x00011cdb593c;
                        }
                      }
                      else {
                        iVar2 = param_4 + uVar16 * 0x10;
                        if (uVar8 < 0x12) {
                          if ((*(int2 *)(iVar2 + -0x284) != iVar10) &&
                             (iVar1 = param_4 + (uint8)(uVar18 + 1) * 0x10, *(int2 *)(iVar1 + -0x284) != iVar10)) {
                            iVar11 = *(int2 *)(iVar2 + 0x1c);
joined_r0x00011cdb5a0c:
                            if ((iVar11 != iVar10) && (*(int2 *)(iVar2 + 0x29c) != iVar10)) {
                              iVar11 = *(int2 *)(iVar1 + 0x29c);
                              goto joined_r0x00011cdb593c;
                            }
                          }
                        }
                        else if (*(int2 *)(iVar2 + -0x284) != iVar10) {
                          iVar11 = *(int2 *)(param_4 + (int8)(int4)(uVar18 + 1) * 0x10 + -0x284);
joined_r0x00011cdb59dc:
                          if (iVar11 != iVar10) {
                            iVar11 = *(int2 *)(iVar2 + 0x1c);
                            goto joined_r0x00011cdb593c;
                          }
                        }
                      }
                    }
                    else if (*puVar14 < 0x28) {
                      if (uVar8 == 0) {
                        iVar1 = param_4 + uVar16 * 0x10;
                        if ((((*(int2 *)(iVar1 + -4) != iVar10) && (*(int2 *)(iVar1 + 0x1c) != iVar10)) &&
                            (iVar2 = param_4 + (int8)(int4)(uVar18 - 1) * 0x10, *(int2 *)(iVar2 + 0x29c) != iVar10))
                           && (*(int2 *)(iVar1 + 0x29c) != iVar10)) {
                          iVar11 = *(int2 *)(iVar2 + 700);
                          goto joined_r0x00011cdb593c;
                        }
                      }
                      else {
                        iVar1 = param_4 + (int8)(int4)(uVar18 - 1) * 0x10;
                        if (uVar8 < 0x12) {
                          if (((((iVar10 != *(int2 *)(iVar1 + -0x284)) &&
                                (iVar2 = param_4 + uVar16 * 0x10, *(int2 *)(iVar2 + -0x284) != iVar10)) &&
                               (*(int2 *)(iVar1 + -0x264) != iVar10)) &&
                              ((*(int2 *)(iVar2 + -4) != iVar10 && (*(int2 *)(iVar2 + 0x1c) != iVar10)))) &&
                             ((*(int2 *)(iVar1 + 0x29c) != iVar10 && (*(int2 *)(iVar2 + 0x29c) != iVar10)))) {
                            iVar11 = *(int2 *)(iVar1 + 700);
                            goto joined_r0x00011cdb593c;
                          }
                        }
                        else if (((iVar10 != *(int2 *)(iVar1 + -0x284)) &&
                                 (iVar2 = param_4 + uVar16 * 0x10, *(int2 *)(iVar2 + -0x284) != iVar10)) &&
                                (*(int2 *)(iVar1 + -0x264) != iVar10)) {
                          iVar11 = *(int2 *)(iVar2 + -4);
                          goto joined_r0x00011cdb59dc;
                        }
                      }
                    }
                    else if (uVar8 == 0) {
                      iVar1 = param_4 + uVar16 * 0x10;
                      if ((*(int2 *)(iVar1 + -4) != iVar10) &&
                         (*(int2 *)(param_4 + (int8)(int4)(uVar18 - 1) * 0x10 + 0x29c) != iVar10)) {
                        iVar11 = *(int2 *)(iVar1 + 0x29c);
joined_r0x00011cdb593c:
                        if (iVar11 != iVar10) goto code_r0x00011cdb56e8;
                      }
                    }
                    else {
                      iVar2 = param_4 + (int8)(int4)(uVar18 - 1) * 0x10;
                      if (uVar8 < 0x12) {
                        if ((iVar10 != *(int2 *)(iVar2 + -0x284)) &&
                           (iVar1 = param_4 + uVar16 * 0x10, *(int2 *)(iVar1 + -0x284) != iVar10)) {
                          iVar11 = *(int2 *)(iVar1 + -4);
                          goto joined_r0x00011cdb5a0c;
                        }
                      }
                      else if ((iVar10 != *(int2 *)(iVar2 + -0x284)) &&
                              (iVar1 = param_4 + uVar16 * 0x10, *(int2 *)(iVar1 + -0x284) != iVar10)) {
                        iVar11 = *(int2 *)(iVar1 + -4);
                        goto joined_r0x00011cdb593c;
                      }
                    }
                    *param_5 = 1;
                    goto code_r0x00011cdb57bc;
                  }
code_r0x00011cdb56e8:
                }
                puVar22 = puVar22 + 3;
              } while (puVar22 <= puVar17);
              if (iVar20 == ((int8)(int4)(uVar3 - 2) - (uint8)uVar15) * 0x20) {
                return iVar23;
              }
              iVar21 = param_2 + iVar20;
              iVar20 = iVar20 + -0x20;
            } while (iVar23 != param_2 + 0x20 + iVar20);
code_r0x00011cdb57bc:
            iVar23 = iVar21;
          }
        }
      }
    }
  }
  return iVar23;
}
