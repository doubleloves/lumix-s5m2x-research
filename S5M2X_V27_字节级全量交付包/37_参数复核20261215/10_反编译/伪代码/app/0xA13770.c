
xunknown8 F_A13770(xunknown2 param_1,int4 param_2,int4 *param_3)

{
  uint4 uVar1;
  int4 iVar2;
  int4 iVar3;
  int2 iVar4;
  uint4 uVar5;
  uint4 uVar6;
  uint4 uVar7;
  xunknown2 xVar8;
  xunknown2 xVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  bool bVar14;
  int4 *piVar15;
  int8 iVar16;
  int2 *piVar17;
  xunknown1 *pxVar19;
  xunknown1 *pxVar18;
  code *pcVar20;
  int2 iVar21;
  int4 iVar22;
  xunknown8 *pxVar24;
  xunknown8 *pxVar23;
  uint4 uVar25;
  int8 iVar26;
  uint4 uVar27;
  int4 iVar28;
  uint4 uVar29;
  int4 iVar30;
  int4 iVar31;
  uint4 uVar32;
  int4 iVar33;
  int4 iVar34;
  int8 iVar35;
  uint8 uVar36;
  int4 iVar37;
  int4 iVar38;
  xunknown1 xVar39;
  int2 iVar40;
  int8 iVar41;
  int2 iVar42;
  int2 iVar43;
  int2 iVar44;
  int8 iVar45;
  uint4 uVar46;
  uint4 uVar47;
  uint4 uVar48;
  uint4 uVar49;
  xunknown1 xVar50;
  int2 iVar51;
  int4 aiStack_8 [2];
  
  if (param_3 == (int4 *)0x0) {
    return 2;
  }
  iVar31 = param_3[4];
  iVar3 = param_3[5];
  uVar32 = param_3[6];
  uVar48 = param_3[7];
  uVar49 = param_3[8];
  func_0x00011d4ec770(param_1);
  piVar15 = (int4 *)func_0x00011d4ec7a0();
  iVar33 = *piVar15;
  if (1 < iVar33 - 0x16U) {
    iVar30 = 0;
    iVar28 = 0;
    iVar22 = 0;
    iVar38 = 1;
    do {
      if (iVar33 == 3) {
        if (piVar15[2] == param_2) {
          if (uVar49 != 0) {
            uVar46 = uVar49;
          }
          else {
            uVar46 = uVar48;
          }
          bVar10 = uVar49 == 0;
          bVar14 = uVar48 == uVar49;
          bVar11 = bVar10 || bVar14;
          bVar12 = iVar38 != 1;
          bVar13 = iVar22 != 0;
          if (bVar13 || bVar12) {
            if (uVar32 != 2 && (uVar32 & 3) != 0) {
              if ((*puRam000000011d44a090 & 1) == 0) {
                return 1;
              }
              if ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0) {
                return 1;
              }
              pcVar20 = (code *)func_0x00011ca368dc();
              if (pcVar20 == (code *)0x0) {
                return 1;
              }
              (*pcVar20)(xRam000000011d44a0b8,0x755,xRam000000011d44a0a8,xRam000000011d44a0a0,0x755,uVar32);
              return 1;
            }
            if (iVar38 != 1) {
              if (!bVar10 && !bVar14) {
                if ((((*puRam000000011d44a090 & 1) == 0) || ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0)) ||
                   (pcVar20 = (code *)func_0x00011ca368dc(), pcVar20 == (code *)0x0)) {
                  return 1;
                }
                (*pcVar20)(xRam000000011d44a0c0,0x75d,xRam000000011d44a0a8,xRam000000011d44a0a0,0x75d,uVar48,uVar46);
                return 1;
              }
              if ((uVar48 & 1) != 0) {
                if ((*puRam000000011d44a090 & 1) == 0) {
                  return 1;
                }
                if ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0) {
                  return 1;
                }
                pcVar20 = (code *)func_0x00011ca368dc();
                if (pcVar20 == (code *)0x0) {
                  return 1;
                }
                (*pcVar20)(xRam000000011d44a0c8,0x762,xRam000000011d44a0a8,xRam000000011d44a0a0,0x762,uVar48);
                return 1;
              }
              if ((uVar48 & 3) != 0) {
                if (0x102 < param_3[7]) {
                  if ((*puRam000000011d44a090 & 1) == 0) {
                    return 1;
                  }
                  if ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0) {
                    return 1;
                  }
                  pcVar20 = (code *)func_0x00011ca368dc();
                  if (pcVar20 == (code *)0x0) {
                    return 1;
                  }
                  (*pcVar20)(xRam000000011d44a0d0,0x76a,xRam000000011d44a0a8,xRam000000011d44a0a0,0x76a,param_3[7]);
                  return 1;
                }
                bVar11 = false;
              }
            }
          }
          if (iVar28 == 0) {
            iVar28 = param_3[9];
            iVar30 = param_3[10];
          }
          iVar2 = piVar15[0xc];
          uVar49 = piVar15[0xd];
          iVar21 = (int2)piVar15[0xe];
          iVar33 = piVar15[0xf];
          iVar22 = param_3[2];
          iVar34 = param_3[3];
          if ((iVar22 != 0) || (uVar27 = uVar49, iVar34 != 0)) {
            iVar37 = *param_3 - iVar28;
            uVar25 = param_3[1] - iVar30;
            if (bVar13 || bVar12) {
              iVar37 = iVar37 / 2;
              iVar22 = iVar22 / 2;
              if (iVar38 != 1) {
                uVar25 = (int4)uVar25 / 2;
                iVar34 = iVar34 / 2;
              }
            }
            iVar21 = (int2)iVar22;
            if (iVar37 < iVar2) {
              iVar21 = (iVar21 + (int2)iVar37) - (int2)iVar2;
              iVar37 = iVar2;
            }
            uVar27 = uVar25;
            iVar33 = iVar34;
            iVar2 = iVar37;
            if ((int4)uVar25 < (int4)uVar49) {
              uVar27 = uVar49;
              iVar33 = (iVar34 + uVar25) - uVar49;
            }
          }
          if ((uVar27 & 1) != 0) {
            uVar49 = -(uVar27 & 1);
            if (-1 < (int4)uVar27) {
              uVar49 = uVar27 & 1;
            }
            iVar33 = iVar33 + uVar49;
            uVar27 = uVar27 - uVar49;
          }
          if ((int4)uVar27 < 2) {
            iVar33 = iVar33 - (2 - uVar27);
            uVar27 = 2;
          }
          uVar49 = iVar31 - iVar28;
          uVar25 = iVar3 - iVar30;
          uVar36 = (uint8)uVar25;
          uVar29 = uVar27;
          if (bVar13 || bVar12) {
            iVar31 = iVar2 * 2;
            if (iVar38 != 1) {
              uVar29 = uVar27 * 2;
            }
          }
          else {
            iVar31 = iVar2;
          }
          if ((int4)uVar49 < iVar31) {
            if (uVar32 != 0) {
              uVar47 = 0;
              if (uVar32 != 0) {
                uVar47 = ((iVar31 - uVar49) + (uVar32 - 1)) / uVar32;
              }
              uVar49 = uVar49 + uVar47 * uVar32;
            }
          }
          else if ((iVar31 < (int4)uVar49) && (uVar32 != 0)) {
            uVar47 = uVar49 - iVar31;
            uVar1 = 0;
            if (uVar32 != 0) {
              uVar1 = uVar47 / uVar32;
            }
            uVar5 = uVar1 * uVar32;
            if (uVar47 == uVar1 * uVar32) {
              uVar5 = uVar47;
            }
            uVar49 = uVar49 - uVar5;
          }
          uVar47 = uVar46;
          if (bVar10 || bVar14) {
            if ((int4)uVar25 < (int4)uVar29) {
              if (uVar48 != 0) {
                uVar46 = 0;
                if (uVar48 != 0) {
                  uVar46 = ((uVar48 - 1) + (uVar29 - uVar25)) / uVar48;
                }
                uVar36 = (uint8)(uVar25 + uVar46 * uVar48);
              }
            }
            else if (((int4)uVar29 < (int4)uVar25) && (uVar48 != 0)) {
              uVar29 = uVar25 - uVar29;
              uVar46 = 0;
              if (uVar48 != 0) {
                uVar46 = uVar29 / uVar48;
              }
              uVar1 = uVar46 * uVar48;
              if (uVar29 == uVar46 * uVar48) {
                uVar1 = uVar29;
              }
              uVar36 = (uint8)(uVar25 - uVar1);
            }
          }
          else {
            if ((int4)uVar25 < (int4)uVar29) {
              uVar1 = uVar48 + uVar46;
              if (uVar1 != 0) {
                uVar5 = 0;
                if (uVar1 != 0) {
                  uVar5 = ((uVar1 - 1) + (uVar29 - uVar25)) / uVar1;
                }
                uVar36 = (uint8)(uVar25 + uVar5 * uVar1);
              }
            }
            else if (((int4)uVar29 < (int4)uVar25) && (uVar1 = uVar48 + uVar46, uVar1 != 0)) {
              uVar5 = uVar25 - uVar29;
              uVar6 = 0;
              if (uVar1 != 0) {
                uVar6 = uVar5 / uVar1;
              }
              uVar7 = uVar6 * uVar1;
              if (uVar5 == uVar6 * uVar1) {
                uVar7 = uVar5;
              }
              uVar36 = (uint8)(uVar25 - uVar7);
            }
            if ((int4)(uVar29 + uVar46) < (int4)uVar36) {
              uVar36 = (uint8)((int4)uVar36 - uVar46);
              uVar47 = uVar48;
              uVar48 = uVar46;
            }
          }
          iVar45 = *(int8 *)(piVar15 + 10);
          uVar46 = (uint4)uVar36;
          if (bVar13 || bVar12) {
            uVar25 = uVar49 + 3;
            if (-1 < (int4)uVar49) {
              uVar25 = uVar49;
            }
            uVar29 = -(uVar49 & 1);
            if (-1 < (int4)uVar49) {
              uVar29 = uVar49 & 1;
            }
            xVar39 = (xunknown1)(uVar32 - ((int4)uVar32 >> 0x1f) >> 1);
            if (uVar32 == 2) {
              xVar39 = 2;
            }
            iVar41 = 1L << ((uint8)((iVar2 - (uVar29 + ((int4)uVar25 >> 2) * 2)) + 0x3f) & 0x3f);
            if (iVar38 == 1) {
              iVar33 = iVar33 - ((uVar46 & 0xfffffffe) - uVar27);
              uVar46 = uVar46 - (uVar46 & 0xfffffffe);
              uVar32 = uVar46 & 1;
              aiStack_8[1] = (int4)uVar46 / 2;
              goto code_r0x00011d4499dc;
            }
            uVar32 = uVar46 + 3;
            if (-1 < (int4)uVar46) {
              uVar32 = uVar46;
            }
            uVar49 = -(uVar46 & 1);
            if (-1 < (int4)uVar46) {
              uVar49 = uVar46 & 1;
            }
            uVar49 = uVar49 + ((int4)uVar32 >> 2) * 2;
            uVar36 = (uint8)uVar49;
            iVar33 = iVar33 - ((uVar49 & 0xfffffffe) - uVar27);
            uVar46 = uVar49 - (uVar49 & 0xfffffffe);
            uVar32 = uVar46 & 1;
            aiStack_8[1] = (int4)uVar46 / 2;
            if ((uVar48 & 3) != 0) goto code_r0x00011d4499dc;
            if (uVar48 != 2) {
              uVar47 = (int4)uVar48 / 2;
              uVar48 = uVar47;
              goto code_r0x00011d4499dc;
            }
            iVar43 = 0;
            iVar51 = 1;
            uVar49 = 0;
            iVar44 = 0;
            iVar40 = 1;
            xVar50 = 1;
            iVar42 = 1;
            uVar47 = 1;
            uVar27 = 1;
          }
          else {
            iVar33 = iVar33 - ((uVar46 & 0xfffffffe) - uVar27);
            uVar46 = uVar46 - (uVar46 & 0xfffffffe);
            iVar41 = 1L << ((uint8)((iVar2 - uVar49) + 0x3f) & 0x3f);
            xVar39 = (xunknown1)uVar32;
            uVar32 = uVar46 & 1;
            aiStack_8[1] = (int4)uVar46 / 2;
code_r0x00011d4499dc:
            uVar27 = (int4)uVar48 / 2;
            if ((uVar48 & 1) != 0) {
              bVar10 = true;
              iVar42 = (int2)uVar48;
              xVar50 = (xunknown1)((int4)uVar48 % 0x41);
              iVar40 = (int2)((int4)uVar48 % 0x41);
              iVar44 = iVar42 - iVar40;
              uVar49 = uVar27 & 0xff;
              iVar51 = (int2)uVar49 + 1;
              iVar43 = (iVar42 + -1) - (int2)uVar49;
              uVar27 = uVar48;
              if (uVar32 == 0) {
                bVar12 = true;
                aiStack_8[0] = aiStack_8[1];
                aiStack_8[1] = (int4)(uVar48 + uVar46) / 2;
              }
              else {
                bVar12 = true;
                aiStack_8[0] = (int4)(uVar48 + uVar46 + 1) / 2;
              }
              goto code_r0x00011d449a58;
            }
            uVar47 = (int4)uVar47 / 2;
            iVar42 = (int2)uVar27;
            iVar31 = uVar27 + (((int4)uVar27 / 0x41 + ((int4)uVar27 >> 0x1f)) -
                              ((int4)(uVar48 - ((int4)uVar48 >> 0x1f)) >> 0x1f)) * -0x41;
            xVar50 = (xunknown1)iVar31;
            iVar40 = (int2)iVar31;
            iVar44 = iVar42 - iVar40;
            uVar49 = uVar48 + 3;
            if (-1 < (int4)uVar48) {
              uVar49 = uVar48;
            }
            uVar49 = uVar49 >> 2 & 0xff;
            iVar51 = (int2)uVar49 + 1;
            iVar43 = (iVar42 + -1) - (int2)uVar49;
          }
          if (uVar32 == 0) {
            bVar10 = false;
            bVar12 = true;
            aiStack_8[0] = aiStack_8[1];
            aiStack_8[1] = 0;
          }
          else {
            bVar10 = true;
            bVar12 = false;
            aiStack_8[0] = 0;
          }
code_r0x00011d449a58:
          xVar8 = (xunknown2)((uint4)(iVar33 - (iVar33 >> 0x1f)) >> 1);
          xVar9 = (xunknown2)(uVar36 >> 1);
          iVar35 = 0;
          iVar4 = (int2)uVar47 + -1;
          iVar26 = iVar45;
          while( true ) {
            piVar17 = (int2 *)(iVar26 + 0x5c2);
            pxVar23 = (xunknown8 *)(iVar26 + 0x520);
            uVar36 = 0;
            do {
              if ((uVar36 & 0xffff) == 0 && bVar12) {
                *(int8 *)(iVar26 + 0x520) = iVar41;
              }
              else {
                *pxVar23 = 0;
              }
              *(xunknown1 *)(iVar26 + uVar36 + 0x5b0) = xVar39;
              *piVar17 = iVar21;
              piVar17[0x12] = 0;
              piVar17[0x24] = iVar21;
              piVar17[0x36] = (int2)iVar2;
              uVar36 = uVar36 + 1;
              piVar17 = piVar17 + 1;
              pxVar23 = pxVar23 + 1;
            } while (uVar36 != 9);
            iVar16 = 0;
            do {
              if ((!bVar12) || (aiStack_8[iVar35] != (int4)iVar16)) {
                *(xunknown1 *)(iVar26 + iVar16 + 0x652) = 1;
              }
              else {
                *(xunknown1 *)(iVar45 + (int8)(int4)iVar35 * 0x1d0 + (int8)aiStack_8[iVar35] + 0x652) = 0;
              }
              iVar16 = iVar16 + 1;
            } while (iVar16 != 0x40);
            if (bVar11) {
              *(xunknown1 *)(iVar26 + 0x6d2) = xVar50;
              *(int2 *)(iVar26 + 0x6d4) = iVar40;
              *(int2 *)(iVar26 + 0x6d8) = iVar44;
            }
            else if (iVar38 == 1) {
              *(char *)(iVar26 + 0x6d2) = (char)uVar27;
              *(int2 *)(iVar26 + 0x6d4) = iVar42 + 1;
              *(int2 *)(iVar26 + 0x6d8) = iVar4;
            }
            else {
              *(char *)(iVar26 + 0x6d2) = (char)uVar49;
              *(int2 *)(iVar26 + 0x6d4) = iVar51;
              *(int2 *)(iVar26 + 0x6d8) = iVar43;
            }
            *(xunknown2 *)(iVar26 + 0x6dc) = xVar8;
            *(xunknown2 *)(iVar26 + 0x6e0) = xVar9;
            piVar17 = (int2 *)(iVar26 + 0x5d4);
            pxVar23 = (xunknown8 *)(iVar26 + 0x568);
            pxVar19 = (xunknown1 *)(iVar26 + 0x5b9);
            do {
              pxVar24 = pxVar23 + 1;
              *pxVar23 = 0;
              *pxVar19 = xVar39;
              *piVar17 = iVar21;
              piVar17[0x12] = 0;
              piVar17[0x24] = iVar21;
              piVar17[0x36] = (int2)iVar2;
              piVar17 = piVar17 + 1;
              pxVar23 = pxVar24;
              pxVar19 = pxVar19 + 1;
            } while ((xunknown8 *)(iVar26 + 0x5b0) != pxVar24);
            pxVar19 = (xunknown1 *)(iVar26 + 0x692);
            do {
              pxVar18 = pxVar19 + 1;
              *pxVar19 = 1;
              pxVar19 = pxVar18;
            } while (pxVar18 != (xunknown1 *)(iVar26 + 0x6d2));
            if (bVar11) {
              *(xunknown1 *)(iVar26 + 0x6d3) = xVar50;
              *(int2 *)(iVar26 + 0x6d6) = iVar40;
              *(int2 *)(iVar26 + 0x6da) = iVar44;
            }
            else if (iVar38 == 1) {
              *(char *)(iVar26 + 0x6d3) = (char)uVar27;
              *(int2 *)(iVar26 + 0x6d6) = iVar42 + 1;
              *(int2 *)(iVar26 + 0x6da) = iVar4;
            }
            else {
              *(char *)(iVar26 + 0x6d3) = (char)uVar49;
              *(int2 *)(iVar26 + 0x6d6) = iVar51;
              *(int2 *)(iVar26 + 0x6da) = iVar43;
            }
            *(xunknown2 *)(iVar26 + 0x6de) = xVar8;
            *(xunknown2 *)(iVar26 + 0x6e2) = xVar9;
            iVar26 = iVar26 + 0x1d0;
            if (iVar35 != 0) break;
            iVar35 = 1;
            bVar12 = bVar10;
          }
          return 0;
        }
      }
      else if (iVar33 == 2) {
        iVar28 = piVar15[0xc];
        iVar30 = piVar15[0xd];
        iVar38 = *(int4 *)(*(int8 *)(piVar15 + 10) + 0x2cc);
        iVar22 = *(int4 *)(*(int8 *)(piVar15 + 10) + 0x430);
      }
      piVar15 = piVar15 + 0xb4;
      iVar33 = *piVar15;
    } while (1 < iVar33 - 0x16U);
  }
  if ((((*puRam000000011d44a090 & 1) != 0) && ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) != 0)) &&
     (pcVar20 = (code *)func_0x00011ca368dc(), pcVar20 != (code *)0x0)) {
    (*pcVar20)(xRam000000011d44a0b0,0x735,xRam000000011d44a0a8,xRam000000011d44a0a0);
  }
  return 7;
}
