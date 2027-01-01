
/* WARNING: Possible PIC construction at 0x00011d4540d0: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d4540d4) */
/* WARNING: Removing unreachable block (ram,0x00011d45418c) */
/* WARNING: Removing unreachable block (ram,0x00011d4540dc) */
/* WARNING: Removing unreachable block (ram,0x00011d4540ec) */
/* WARNING: Removing unreachable block (ram,0x00011d454108) */
/* WARNING: Removing unreachable block (ram,0x00011d454114) */
/* WARNING: Removing unreachable block (ram,0x00011d454100) */
/* WARNING: Type propagation algorithm not settling */

xunknown8 F_A1DE20(uint4 param_1,int4 param_2,int4 *param_3)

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
  char *pcVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  int4 *piVar16;
  int8 iVar17;
  int2 *piVar18;
  xunknown1 *pxVar20;
  xunknown1 *pxVar19;
  code *pcVar21;
  int2 iVar22;
  int4 iVar23;
  xunknown8 *pxVar25;
  xunknown8 *pxVar24;
  uint4 uVar26;
  int8 iVar27;
  char cVar28;
  uint4 uVar29;
  int4 iVar30;
  uint4 uVar31;
  int4 iVar32;
  int4 iVar33;
  uint4 uVar34;
  int4 iVar35;
  int4 iVar36;
  int8 iVar37;
  int4 iVar38;
  int4 iVar39;
  xunknown1 xVar40;
  int2 iVar41;
  int8 iVar42;
  int2 iVar43;
  int2 iVar44;
  int2 iVar45;
  int8 iVar46;
  int4 *unaff_x19;
  uint4 uVar47;
  uint4 uVar48;
  xunknown8 unaff_x20;
  xunknown8 xVar49;
  uint4 uVar50;
  uint8 unaff_x21;
  uint8 uVar51;
  uint4 uVar52;
  xunknown8 unaff_x22;
  xunknown8 unaff_x23;
  xunknown1 xVar53;
  xunknown8 unaff_x24;
  xunknown8 unaff_x25;
  xunknown8 unaff_x26;
  xunknown8 unaff_x27;
  int2 iVar54;
  xunknown8 unaff_x30;
  char acStack_2a [10];
  
  pcVar12 = acStack_2a + 10;
  if (param_3 == (int4 *)0x0) {
    return 2;
  }
  uVar51 = (uint8)(param_1 & 0xffff);
  if ((param_3[3] & 1U) == 0) {
    if (param_3[6] < 0x41 && param_3[6] != 0) {
      uVar34 = param_3[7];
      if (uVar34 == 0 || 0x203f < (int4)uVar34) {
        if ((*puRam000000011d454198 & 1) == 0) {
          return 1;
        }
        if ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) == 0) {
          return 1;
        }
        pcVar21 = (code *)func_0x00011ca368dc();
        if (pcVar21 == (code *)0x0) {
          return 1;
        }
        xVar49 = 1;
        (*pcVar21)(xRam000000011d4541c8,0x6e9,xRam000000011d4541b0,xRam000000011d4541a8,0x6e9,param_3[7]);
      }
      else {
        uVar50 = param_3[8];
        if ((int4)uVar50 < 0x2040) {
          if (uVar50 != 0 && uVar50 != uVar34) {
            if (((uVar34 | uVar50) & 1) == 0) {
              if ((int4)uVar34 < 0x103 && (int4)uVar50 < 0x103) goto code_r0x00011d454004;
              if ((*puRam000000011d454198 & 1) == 0) {
                return 1;
              }
              if ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) == 0) {
                return 1;
              }
              pcVar21 = (code *)func_0x00011ca368dc();
              if (pcVar21 == (code *)0x0) {
                return 1;
              }
              xVar49 = 0x6f9;
              iVar33 = param_3[7];
              iVar3 = param_3[8];
            }
            else {
              if ((*puRam000000011d454198 & 1) == 0) {
                return 1;
              }
              if ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) == 0) {
                return 1;
              }
              pcVar21 = (code *)func_0x00011ca368dc();
              if (pcVar21 == (code *)0x0) {
                return 1;
              }
              xVar49 = 0x6f3;
              iVar33 = param_3[7];
              iVar3 = param_3[8];
            }
            (*pcVar21)(xRam000000011d4541d8,xVar49,xRam000000011d4541b0,xRam000000011d4541a8,xVar49,iVar33,iVar3);
            return 1;
          }
code_r0x00011d454004:
          if (param_2 == 2) {
            param_2 = 0;
            unaff_x30 = 0x11d4540d4;
            unaff_x19 = param_3;
          }
          else {
            pcVar12 = (char *)register0x00000008;
            uVar51 = unaff_x21;
          }
          if (param_3 == (int4 *)0x0) {
            return 2;
          }
          *(int4 **)(pcVar12 + -0x60) = unaff_x19;
          *(xunknown8 *)(pcVar12 + -0x58) = unaff_x20;
          *(uint8 *)(pcVar12 + -0x50) = uVar51;
          *(xunknown8 *)(pcVar12 + -0x48) = unaff_x22;
          *(xunknown8 *)(pcVar12 + -0x40) = unaff_x23;
          *(xunknown8 *)(pcVar12 + -0x38) = unaff_x24;
          *(xunknown8 *)(pcVar12 + -0x30) = unaff_x25;
          *(xunknown8 *)(pcVar12 + -0x18) = unaff_x30;
          iVar33 = param_3[4];
          iVar3 = param_3[5];
          uVar34 = param_3[6];
          uVar50 = param_3[7];
          uVar52 = param_3[8];
          func_0x00011d4ec770(param_1 & 0xffff);
          piVar16 = (int4 *)func_0x00011d4ec7a0();
          iVar35 = *piVar16;
          if (1 < iVar35 - 0x16U) {
            iVar32 = 0;
            iVar30 = 0;
            iVar23 = 0;
            iVar39 = 1;
            do {
              if (iVar35 == 3) {
                if (piVar16[2] == param_2) {
                  if (uVar52 != 0) {
                    uVar47 = uVar52;
                  }
                  else {
                    uVar47 = uVar50;
                  }
                  bVar11 = uVar52 == 0;
                  bVar15 = uVar50 == uVar52;
                  bVar10 = bVar11 || bVar15;
                  bVar13 = iVar39 != 1;
                  bVar14 = iVar23 != 0;
                  if (bVar14 || bVar13) {
                    if (uVar34 != 2 && (uVar34 & 3) != 0) {
                      if ((*puRam000000011d44a090 & 1) == 0) {
                        return 1;
                      }
                      if ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0) {
                        return 1;
                      }
                      pcVar21 = (code *)func_0x00011ca368dc();
                      if (pcVar21 == (code *)0x0) {
                        return 1;
                      }
                      (*pcVar21)(xRam000000011d44a0b8,0x755,xRam000000011d44a0a8,xRam000000011d44a0a0,0x755,uVar34);
                      return 1;
                    }
                    if (iVar39 == 1) goto code_r0x00011d4498f8;
                    if (!bVar11 && !bVar15) {
                      if ((((*puRam000000011d44a090 & 1) == 0) || ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0))
                         || (pcVar21 = (code *)func_0x00011ca368dc(), pcVar21 == (code *)0x0)) {
                        return 1;
                      }
                      (*pcVar21)(xRam000000011d44a0c0,0x75d,xRam000000011d44a0a8,xRam000000011d44a0a0,0x75d,uVar50,
                                 uVar47);
                      return 1;
                    }
                    if ((uVar50 & 1) != 0) {
                      if ((*puRam000000011d44a090 & 1) == 0) {
                        return 1;
                      }
                      if ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0) {
                        return 1;
                      }
                      pcVar21 = (code *)func_0x00011ca368dc();
                      if (pcVar21 == (code *)0x0) {
                        return 1;
                      }
                      (*pcVar21)(xRam000000011d44a0c8,0x762,xRam000000011d44a0a8,xRam000000011d44a0a0,0x762,uVar50);
                      return 1;
                    }
                    if ((uVar50 & 3) == 0) goto code_r0x00011d4498f8;
                    if (0x102 < param_3[7]) {
                      if ((*puRam000000011d44a090 & 1) == 0) {
                        return 1;
                      }
                      if ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0) {
                        return 1;
                      }
                      pcVar21 = (code *)func_0x00011ca368dc();
                      if (pcVar21 == (code *)0x0) {
                        return 1;
                      }
                      (*pcVar21)(xRam000000011d44a0d0,0x76a,xRam000000011d44a0a8,xRam000000011d44a0a0,0x76a,param_3[7]
                                );
                      return 1;
                    }
                    *(xunknown8 *)(pcVar12 + -0x28) = unaff_x26;
                    *(xunknown8 *)(pcVar12 + -0x20) = unaff_x27;
                    bVar10 = false;
                  }
                  else {
code_r0x00011d4498f8:
                    *(xunknown8 *)(pcVar12 + -0x28) = unaff_x26;
                    *(xunknown8 *)(pcVar12 + -0x20) = unaff_x27;
                  }
                  if (iVar30 == 0) {
                    iVar30 = param_3[9];
                    iVar32 = param_3[10];
                  }
                  iVar2 = piVar16[0xc];
                  uVar52 = piVar16[0xd];
                  iVar22 = (int2)piVar16[0xe];
                  iVar35 = piVar16[0xf];
                  iVar23 = param_3[2];
                  iVar36 = param_3[3];
                  if ((iVar23 != 0) || (uVar29 = uVar52, iVar36 != 0)) {
                    iVar38 = *param_3 - iVar30;
                    uVar26 = param_3[1] - iVar32;
                    if (bVar14 || bVar13) {
                      iVar38 = iVar38 / 2;
                      iVar23 = iVar23 / 2;
                      if (iVar39 != 1) {
                        uVar26 = (int4)uVar26 / 2;
                        iVar36 = iVar36 / 2;
                      }
                    }
                    iVar22 = (int2)iVar23;
                    if (iVar38 < iVar2) {
                      iVar22 = (iVar22 + (int2)iVar38) - (int2)iVar2;
                      iVar38 = iVar2;
                    }
                    uVar29 = uVar26;
                    iVar35 = iVar36;
                    iVar2 = iVar38;
                    if ((int4)uVar26 < (int4)uVar52) {
                      uVar29 = uVar52;
                      iVar35 = (iVar36 + uVar26) - uVar52;
                    }
                  }
                  if ((uVar29 & 1) != 0) {
                    uVar52 = -(uVar29 & 1);
                    if (-1 < (int4)uVar29) {
                      uVar52 = uVar29 & 1;
                    }
                    iVar35 = iVar35 + uVar52;
                    uVar29 = uVar29 - uVar52;
                  }
                  if ((int4)uVar29 < 2) {
                    iVar35 = iVar35 - (2 - uVar29);
                    uVar29 = 2;
                  }
                  uVar52 = iVar33 - iVar30;
                  uVar26 = iVar3 - iVar32;
                  uVar51 = (uint8)uVar26;
                  uVar31 = uVar29;
                  if (bVar14 || bVar13) {
                    iVar33 = iVar2 * 2;
                    if (iVar39 != 1) {
                      uVar31 = uVar29 * 2;
                    }
                  }
                  else {
                    iVar33 = iVar2;
                  }
                  if ((int4)uVar52 < iVar33) {
                    if (uVar34 != 0) {
                      uVar48 = 0;
                      if (uVar34 != 0) {
                        uVar48 = ((iVar33 - uVar52) + (uVar34 - 1)) / uVar34;
                      }
                      uVar52 = uVar52 + uVar48 * uVar34;
                    }
                  }
                  else if ((iVar33 < (int4)uVar52) && (uVar34 != 0)) {
                    uVar48 = uVar52 - iVar33;
                    uVar1 = 0;
                    if (uVar34 != 0) {
                      uVar1 = uVar48 / uVar34;
                    }
                    uVar5 = uVar1 * uVar34;
                    if (uVar48 == uVar1 * uVar34) {
                      uVar5 = uVar48;
                    }
                    uVar52 = uVar52 - uVar5;
                  }
                  uVar48 = uVar47;
                  if (bVar11 || bVar15) {
                    if ((int4)uVar26 < (int4)uVar31) {
                      if (uVar50 != 0) {
                        uVar47 = 0;
                        if (uVar50 != 0) {
                          uVar47 = ((uVar50 - 1) + (uVar31 - uVar26)) / uVar50;
                        }
                        uVar51 = (uint8)(uVar26 + uVar47 * uVar50);
                      }
                    }
                    else if (((int4)uVar31 < (int4)uVar26) && (uVar50 != 0)) {
                      uVar31 = uVar26 - uVar31;
                      uVar47 = 0;
                      if (uVar50 != 0) {
                        uVar47 = uVar31 / uVar50;
                      }
                      uVar1 = uVar47 * uVar50;
                      if (uVar31 == uVar47 * uVar50) {
                        uVar1 = uVar31;
                      }
                      uVar51 = (uint8)(uVar26 - uVar1);
                    }
                  }
                  else {
                    if ((int4)uVar26 < (int4)uVar31) {
                      uVar1 = uVar50 + uVar47;
                      if (uVar1 != 0) {
                        uVar5 = 0;
                        if (uVar1 != 0) {
                          uVar5 = ((uVar1 - 1) + (uVar31 - uVar26)) / uVar1;
                        }
                        uVar51 = (uint8)(uVar26 + uVar5 * uVar1);
                      }
                    }
                    else if (((int4)uVar31 < (int4)uVar26) && (uVar1 = uVar50 + uVar47, uVar1 != 0)) {
                      uVar5 = uVar26 - uVar31;
                      uVar6 = 0;
                      if (uVar1 != 0) {
                        uVar6 = uVar5 / uVar1;
                      }
                      uVar7 = uVar6 * uVar1;
                      if (uVar5 == uVar6 * uVar1) {
                        uVar7 = uVar5;
                      }
                      uVar51 = (uint8)(uVar26 - uVar7);
                    }
                    if ((int4)(uVar31 + uVar47) < (int4)uVar51) {
                      uVar51 = (uint8)((int4)uVar51 - uVar47);
                      uVar48 = uVar50;
                      uVar50 = uVar47;
                    }
                  }
                  iVar46 = *(int8 *)(piVar16 + 10);
                  uVar47 = (uint4)uVar51;
                  if (bVar14 || bVar13) {
                    uVar26 = uVar52 + 3;
                    if (-1 < (int4)uVar52) {
                      uVar26 = uVar52;
                    }
                    uVar31 = -(uVar52 & 1);
                    if (-1 < (int4)uVar52) {
                      uVar31 = uVar52 & 1;
                    }
                    xVar40 = (xunknown1)(uVar34 - ((int4)uVar34 >> 0x1f) >> 1);
                    if (uVar34 == 2) {
                      xVar40 = 2;
                    }
                    iVar42 = 1L << ((uint8)((iVar2 - (uVar31 + ((int4)uVar26 >> 2) * 2)) + 0x3f) & 0x3f);
                    if (iVar39 == 1) {
                      iVar35 = iVar35 - ((uVar47 & 0xfffffffe) - uVar29);
                      uVar47 = uVar47 - (uVar47 & 0xfffffffe);
                      uVar34 = uVar47 & 1;
                      iVar33 = (int4)uVar47 / 2;
                      goto code_r0x00011d4499dc;
                    }
                    uVar34 = uVar47 + 3;
                    if (-1 < (int4)uVar47) {
                      uVar34 = uVar47;
                    }
                    uVar52 = -(uVar47 & 1);
                    if (-1 < (int4)uVar47) {
                      uVar52 = uVar47 & 1;
                    }
                    uVar52 = uVar52 + ((int4)uVar34 >> 2) * 2;
                    uVar51 = (uint8)uVar52;
                    iVar35 = iVar35 - ((uVar52 & 0xfffffffe) - uVar29);
                    uVar47 = uVar52 - (uVar52 & 0xfffffffe);
                    uVar34 = uVar47 & 1;
                    iVar33 = (int4)uVar47 / 2;
                    if ((uVar50 & 3) != 0) goto code_r0x00011d4499dc;
                    if (uVar50 != 2) {
                      uVar48 = (int4)uVar50 / 2;
                      uVar50 = uVar48;
                      goto code_r0x00011d4499dc;
                    }
                    iVar44 = 0;
                    iVar54 = 1;
                    uVar52 = 0;
                    iVar45 = 0;
                    iVar41 = 1;
                    xVar53 = 1;
                    iVar43 = 1;
                    uVar48 = 1;
                    uVar29 = 1;
                  }
                  else {
                    iVar35 = iVar35 - ((uVar47 & 0xfffffffe) - uVar29);
                    uVar47 = uVar47 - (uVar47 & 0xfffffffe);
                    iVar42 = 1L << ((uint8)((iVar2 - uVar52) + 0x3f) & 0x3f);
                    xVar40 = (xunknown1)uVar34;
                    uVar34 = uVar47 & 1;
                    iVar33 = (int4)uVar47 / 2;
code_r0x00011d4499dc:
                    uVar29 = (int4)uVar50 / 2;
                    if ((uVar50 & 1) != 0) {
                      pcVar12[-10] = 1;
                      pcVar12[-9] = 1;
                      iVar43 = (int2)uVar50;
                      xVar53 = (xunknown1)((int4)uVar50 % 0x41);
                      iVar41 = (int2)((int4)uVar50 % 0x41);
                      iVar45 = iVar43 - iVar41;
                      uVar52 = uVar29 & 0xff;
                      iVar54 = (int2)uVar52 + 1;
                      iVar44 = (iVar43 + -1) - (int2)uVar52;
                      uVar29 = uVar50;
                      if (uVar34 == 0) {
                        cVar28 = '\x01';
                        *(int4 *)(pcVar12 + -8) = iVar33;
                        *(int4 *)(pcVar12 + -4) = (int4)(uVar50 + uVar47) / 2;
                      }
                      else {
                        cVar28 = '\x01';
                        *(int4 *)(pcVar12 + -8) = (int4)(uVar50 + uVar47 + 1) / 2;
                        *(int4 *)(pcVar12 + -4) = iVar33;
                      }
                      goto code_r0x00011d449a58;
                    }
                    uVar48 = (int4)uVar48 / 2;
                    iVar43 = (int2)uVar29;
                    iVar3 = uVar29 + (((int4)uVar29 / 0x41 + ((int4)uVar29 >> 0x1f)) -
                                     ((int4)(uVar50 - ((int4)uVar50 >> 0x1f)) >> 0x1f)) * -0x41;
                    xVar53 = (xunknown1)iVar3;
                    iVar41 = (int2)iVar3;
                    iVar45 = iVar43 - iVar41;
                    uVar52 = uVar50 + 3;
                    if (-1 < (int4)uVar50) {
                      uVar52 = uVar50;
                    }
                    uVar52 = uVar52 >> 2 & 0xff;
                    iVar54 = (int2)uVar52 + 1;
                    iVar44 = (iVar43 + -1) - (int2)uVar52;
                  }
                  if (uVar34 == 0) {
                    pcVar12[-10] = 1;
                    pcVar12[-9] = 0;
                    cVar28 = '\x01';
                    *(int4 *)(pcVar12 + -8) = iVar33;
                    *(xunknown4 *)(pcVar12 + -4) = 0;
                  }
                  else {
                    pcVar12[-10] = 0;
                    pcVar12[-9] = 1;
                    cVar28 = '\0';
                    *(xunknown4 *)(pcVar12 + -8) = 0;
                    *(int4 *)(pcVar12 + -4) = iVar33;
                  }
code_r0x00011d449a58:
                  xVar8 = (xunknown2)((uint4)(iVar35 - (iVar35 >> 0x1f)) >> 1);
                  xVar9 = (xunknown2)(uVar51 >> 1);
                  iVar37 = 0;
                  iVar4 = (int2)uVar48 + -1;
                  iVar27 = iVar46;
                  while( true ) {
                    piVar18 = (int2 *)(iVar27 + 0x5c2);
                    pxVar24 = (xunknown8 *)(iVar27 + 0x520);
                    uVar51 = 0;
                    do {
                      if ((uVar51 & 0xffff) == 0 && cVar28 != '\0') {
                        *(int8 *)(iVar27 + 0x520) = iVar42;
                      }
                      else {
                        *pxVar24 = 0;
                      }
                      *(xunknown1 *)(iVar27 + uVar51 + 0x5b0) = xVar40;
                      *piVar18 = iVar22;
                      piVar18[0x12] = 0;
                      piVar18[0x24] = iVar22;
                      piVar18[0x36] = (int2)iVar2;
                      uVar51 = uVar51 + 1;
                      piVar18 = piVar18 + 1;
                      pxVar24 = pxVar24 + 1;
                    } while (uVar51 != 9);
                    iVar17 = 0;
                    do {
                      if ((cVar28 == '\0') || (*(int4 *)(pcVar12 + iVar37 * 4 + -8) != (int4)iVar17)) {
                        *(xunknown1 *)(iVar27 + iVar17 + 0x652) = 1;
                      }
                      else {
                        *(xunknown1 *)
                         (iVar46 + (int8)(int4)iVar37 * 0x1d0 + (int8)*(int4 *)(pcVar12 + iVar37 * 4 + -8) + 0x652) =
                             0;
                      }
                      iVar17 = iVar17 + 1;
                    } while (iVar17 != 0x40);
                    if (bVar10) {
                      *(xunknown1 *)(iVar27 + 0x6d2) = xVar53;
                      *(int2 *)(iVar27 + 0x6d4) = iVar41;
                      *(int2 *)(iVar27 + 0x6d8) = iVar45;
                    }
                    else if (iVar39 == 1) {
                      *(char *)(iVar27 + 0x6d2) = (char)uVar29;
                      *(int2 *)(iVar27 + 0x6d4) = iVar43 + 1;
                      *(int2 *)(iVar27 + 0x6d8) = iVar4;
                    }
                    else {
                      *(char *)(iVar27 + 0x6d2) = (char)uVar52;
                      *(int2 *)(iVar27 + 0x6d4) = iVar54;
                      *(int2 *)(iVar27 + 0x6d8) = iVar44;
                    }
                    *(xunknown2 *)(iVar27 + 0x6dc) = xVar8;
                    *(xunknown2 *)(iVar27 + 0x6e0) = xVar9;
                    piVar18 = (int2 *)(iVar27 + 0x5d4);
                    pxVar24 = (xunknown8 *)(iVar27 + 0x568);
                    pxVar20 = (xunknown1 *)(iVar27 + 0x5b9);
                    do {
                      pxVar25 = pxVar24 + 1;
                      *pxVar24 = 0;
                      *pxVar20 = xVar40;
                      *piVar18 = iVar22;
                      piVar18[0x12] = 0;
                      piVar18[0x24] = iVar22;
                      piVar18[0x36] = (int2)iVar2;
                      piVar18 = piVar18 + 1;
                      pxVar24 = pxVar25;
                      pxVar20 = pxVar20 + 1;
                    } while ((xunknown8 *)(iVar27 + 0x5b0) != pxVar25);
                    pxVar20 = (xunknown1 *)(iVar27 + 0x692);
                    do {
                      pxVar19 = pxVar20 + 1;
                      *pxVar20 = 1;
                      pxVar20 = pxVar19;
                    } while (pxVar19 != (xunknown1 *)(iVar27 + 0x6d2));
                    if (bVar10) {
                      *(xunknown1 *)(iVar27 + 0x6d3) = xVar53;
                      *(int2 *)(iVar27 + 0x6d6) = iVar41;
                      *(int2 *)(iVar27 + 0x6da) = iVar45;
                    }
                    else if (iVar39 == 1) {
                      *(char *)(iVar27 + 0x6d3) = (char)uVar29;
                      *(int2 *)(iVar27 + 0x6d6) = iVar43 + 1;
                      *(int2 *)(iVar27 + 0x6da) = iVar4;
                    }
                    else {
                      *(char *)(iVar27 + 0x6d3) = (char)uVar52;
                      *(int2 *)(iVar27 + 0x6d6) = iVar54;
                      *(int2 *)(iVar27 + 0x6da) = iVar44;
                    }
                    *(xunknown2 *)(iVar27 + 0x6de) = xVar8;
                    *(xunknown2 *)(iVar27 + 0x6e2) = xVar9;
                    iVar27 = iVar27 + 0x1d0;
                    if (iVar37 != 0) break;
                    cVar28 = pcVar12[-9];
                    iVar37 = 1;
                  }
                  return 0;
                }
              }
              else if (iVar35 == 2) {
                iVar30 = piVar16[0xc];
                iVar32 = piVar16[0xd];
                iVar39 = *(int4 *)(*(int8 *)(piVar16 + 10) + 0x2cc);
                iVar23 = *(int4 *)(*(int8 *)(piVar16 + 10) + 0x430);
              }
              piVar16 = piVar16 + 0xb4;
              iVar35 = *piVar16;
            } while (1 < iVar35 - 0x16U);
          }
          if ((((*puRam000000011d44a090 & 1) != 0) && ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) != 0)) &&
             (pcVar21 = (code *)func_0x00011ca368dc(), pcVar21 != (code *)0x0)) {
            (*pcVar21)(xRam000000011d44a0b0,0x735,xRam000000011d44a0a8,xRam000000011d44a0a0);
          }
          return 7;
        }
        if ((*puRam000000011d454198 & 1) == 0) {
          return 1;
        }
        if ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) == 0) {
          return 1;
        }
        pcVar21 = (code *)func_0x00011ca368dc();
        if (pcVar21 == (code *)0x0) {
          return 1;
        }
        xVar49 = 1;
        (*pcVar21)(xRam000000011d4541d0,0x6ed,xRam000000011d4541b0,xRam000000011d4541a8,0x6ed,param_3[8]);
      }
    }
    else {
      if ((((*puRam000000011d454198 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) == 0)) ||
         (pcVar21 = (code *)func_0x00011ca368dc(), pcVar21 == (code *)0x0)) {
        return 1;
      }
      xVar49 = 1;
      (*pcVar21)(xRam000000011d4541c0,0x6e5,xRam000000011d4541b0,xRam000000011d4541a8,0x6e5,param_3[6]);
    }
  }
  else {
    if ((((*puRam000000011d454198 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) != 0)) &&
       (pcVar21 = (code *)func_0x00011ca368dc(), pcVar21 != (code *)0x0)) {
      (*pcVar21)(xRam000000011d4541b8,0x6e1,xRam000000011d4541b0,xRam000000011d4541a8,0x6e1,param_3[3]);
    }
    xVar49 = 3;
  }
  return xVar49;
}
