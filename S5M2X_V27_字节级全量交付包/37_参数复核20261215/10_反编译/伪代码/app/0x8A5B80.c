
/* WARNING: Possible PIC construction at 0x00011d4540d0: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d4540d4) */
/* WARNING: Removing unreachable block (ram,0x00011d45418c) */
/* WARNING: Removing unreachable block (ram,0x00011d4540dc) */
/* WARNING: Removing unreachable block (ram,0x00011d4540ec) */
/* WARNING: Removing unreachable block (ram,0x00011d454108) */
/* WARNING: Removing unreachable block (ram,0x00011d454114) */
/* WARNING: Removing unreachable block (ram,0x00011d454100) */
/* WARNING: Type propagation algorithm not settling */

xunknown8 F_8A5B80(xunknown8 param_1,uint4 param_2,char param_3,int8 param_4)

{
  uint4 uVar1;
  int4 iVar2;
  xunknown4 xVar3;
  int4 iVar4;
  xunknown4 xVar5;
  int2 iVar6;
  uint4 uVar7;
  uint4 uVar8;
  uint4 uVar9;
  xunknown2 xVar10;
  xunknown2 xVar11;
  bool bVar12;
  bool bVar13;
  char *pcVar14;
  bool bVar15;
  bool bVar16;
  bool bVar17;
  int4 *piVar18;
  int8 iVar19;
  int2 *piVar20;
  xunknown1 *pxVar22;
  xunknown1 *pxVar21;
  code *pcVar23;
  int2 iVar24;
  int4 iVar25;
  xunknown8 *pxVar27;
  xunknown8 *pxVar26;
  uint4 uVar28;
  int8 iVar29;
  char cVar30;
  uint4 uVar31;
  int4 iVar32;
  uint4 uVar33;
  int4 iVar34;
  int4 iVar35;
  uint4 uVar36;
  int4 iVar37;
  int8 iVar38;
  int4 iVar39;
  int4 iVar40;
  xunknown1 xVar41;
  int2 iVar42;
  int8 iVar43;
  int2 iVar44;
  int2 iVar45;
  int2 iVar46;
  int4 *unaff_x19;
  int8 iVar47;
  int4 iVar48;
  uint4 uVar49;
  uint4 uVar50;
  xunknown8 unaff_x20;
  xunknown8 xVar51;
  uint4 uVar52;
  uint8 unaff_x21;
  int4 *piVar53;
  uint8 uVar54;
  uint4 uVar55;
  xunknown8 unaff_x22;
  xunknown8 unaff_x23;
  xunknown1 xVar56;
  xunknown8 unaff_x24;
  xunknown8 unaff_x25;
  xunknown8 unaff_x26;
  xunknown8 unaff_x27;
  int2 iVar57;
  xunknown8 unaff_x30;
  char acStack_b0 [128];
  
  if (param_4 == 0) {
    return param_1;
  }
  uVar49 = (uint4)param_1 & 0xffff;
  if (*(char *)(param_4 + 1) == '\0') {
    return 0;
  }
  iVar48 = 2;
  if (param_2 < 3) {
    iVar48 = *(int4 *)(iRam000000011d2dbd28 + (uint8)param_2 * 4);
    if (param_3 != '\0') goto code_r0x00011d2dbc04;
code_r0x00011d2dbbc4:
    func_0x00011ca370a4(piRam000000011d2dbd40,param_4 + 4,0x2c);
    *puRam000000011d2dbd30 = (uint2)param_1;
    *piRam000000011d2dbd38 = iVar48;
  }
  else {
    if (param_3 == '\0') goto code_r0x00011d2dbbc4;
code_r0x00011d2dbc04:
    if ((((((*puRam000000011d2dbd30 != uVar49) || (*piRam000000011d2dbd38 != iVar48)) ||
          (*piRam000000011d2dbd40 != *(int4 *)(param_4 + 4))) ||
         ((piRam000000011d2dbd40[1] != *(int4 *)(param_4 + 8) ||
          (piRam000000011d2dbd40[2] != *(int4 *)(param_4 + 0xc))))) ||
        (piRam000000011d2dbd40[3] != *(int4 *)(param_4 + 0x10))) ||
       (((piRam000000011d2dbd40[4] != *(int4 *)(param_4 + 0x14) ||
         (piRam000000011d2dbd40[5] != *(int4 *)(param_4 + 0x18))) ||
        ((piRam000000011d2dbd40[6] != *(int4 *)(param_4 + 0x1c) ||
         (((piRam000000011d2dbd40[7] != *(int4 *)(param_4 + 0x20) ||
           (piRam000000011d2dbd40[8] != *(int4 *)(param_4 + 0x24))) ||
          (piRam000000011d2dbd40[9] != *(int4 *)(param_4 + 0x28))))))))) goto code_r0x00011d2dbbc4;
    iVar35 = piRam000000011d2dbd40[10];
    iVar4 = *(int4 *)(param_4 + 0x2c);
    xVar51 = func_0x00011ca370a4(piRam000000011d2dbd40,param_4 + 4,0x2c);
    if (iVar35 == iVar4) {
      return xVar51;
    }
  }
  piVar53 = (int4 *)(param_4 + 4);
  pcVar14 = acStack_b0 + 0x90;
  if (piVar53 == (int4 *)0x0) {
    return 2;
  }
  uVar54 = (uint8)uVar49;
  if ((*(uint4 *)(param_4 + 0x10) & 1) == 0) {
    if (*(int4 *)(param_4 + 0x1c) < 0x41 && *(int4 *)(param_4 + 0x1c) != 0) {
      uVar36 = *(uint4 *)(param_4 + 0x20);
      if (uVar36 == 0 || 0x203f < (int4)uVar36) {
        if ((*puRam000000011d454198 & 1) == 0) {
          return 1;
        }
        if ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) == 0) {
          return 1;
        }
        pcVar23 = (code *)func_0x00011ca368dc();
        if (pcVar23 == (code *)0x0) {
          return 1;
        }
        xVar51 = 1;
        (*pcVar23)(xRam000000011d4541c8,0x6e9,xRam000000011d4541b0,xRam000000011d4541a8,0x6e9,
                   *(xunknown4 *)(param_4 + 0x20));
      }
      else {
        uVar52 = *(uint4 *)(param_4 + 0x24);
        if ((int4)uVar52 < 0x2040) {
          if (uVar52 != 0 && uVar52 != uVar36) {
            if (((uVar36 | uVar52) & 1) == 0) {
              if ((int4)uVar36 < 0x103 && (int4)uVar52 < 0x103) goto code_r0x00011d454004;
              if ((*puRam000000011d454198 & 1) == 0) {
                return 1;
              }
              if ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) == 0) {
                return 1;
              }
              pcVar23 = (code *)func_0x00011ca368dc();
              if (pcVar23 == (code *)0x0) {
                return 1;
              }
              xVar51 = 0x6f9;
              xVar3 = *(xunknown4 *)(param_4 + 0x20);
              xVar5 = *(xunknown4 *)(param_4 + 0x24);
            }
            else {
              if ((*puRam000000011d454198 & 1) == 0) {
                return 1;
              }
              if ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) == 0) {
                return 1;
              }
              pcVar23 = (code *)func_0x00011ca368dc();
              if (pcVar23 == (code *)0x0) {
                return 1;
              }
              xVar51 = 0x6f3;
              xVar3 = *(xunknown4 *)(param_4 + 0x20);
              xVar5 = *(xunknown4 *)(param_4 + 0x24);
            }
            (*pcVar23)(xRam000000011d4541d8,xVar51,xRam000000011d4541b0,xRam000000011d4541a8,xVar51,xVar3,xVar5);
            return 1;
          }
code_r0x00011d454004:
          if (iVar48 == 2) {
            iVar48 = 0;
            unaff_x30 = 0x11d4540d4;
            unaff_x19 = piVar53;
          }
          else {
            pcVar14 = (char *)register0x00000008;
            uVar54 = unaff_x21;
          }
          if (piVar53 == (int4 *)0x0) {
            return 2;
          }
          *(int4 **)(pcVar14 + -0x60) = unaff_x19;
          *(xunknown8 *)(pcVar14 + -0x58) = unaff_x20;
          *(uint8 *)(pcVar14 + -0x50) = uVar54;
          *(xunknown8 *)(pcVar14 + -0x48) = unaff_x22;
          *(xunknown8 *)(pcVar14 + -0x40) = unaff_x23;
          *(xunknown8 *)(pcVar14 + -0x38) = unaff_x24;
          *(xunknown8 *)(pcVar14 + -0x30) = unaff_x25;
          *(xunknown8 *)(pcVar14 + -0x18) = unaff_x30;
          iVar35 = *(int4 *)(param_4 + 0x14);
          iVar4 = *(int4 *)(param_4 + 0x18);
          uVar36 = *(uint4 *)(param_4 + 0x1c);
          uVar52 = *(uint4 *)(param_4 + 0x20);
          uVar55 = *(uint4 *)(param_4 + 0x24);
          func_0x00011d4ec770(uVar49);
          piVar18 = (int4 *)func_0x00011d4ec7a0();
          iVar25 = *piVar18;
          if (1 < iVar25 - 0x16U) {
            iVar34 = 0;
            iVar32 = 0;
            iVar37 = 0;
            iVar40 = 1;
            do {
              if (iVar25 == 3) {
                if (piVar18[2] == iVar48) {
                  if (uVar55 != 0) {
                    uVar49 = uVar55;
                  }
                  else {
                    uVar49 = uVar52;
                  }
                  bVar13 = uVar55 == 0;
                  bVar17 = uVar52 == uVar55;
                  bVar12 = bVar13 || bVar17;
                  bVar15 = iVar40 != 1;
                  bVar16 = iVar37 != 0;
                  if (bVar16 || bVar15) {
                    if (uVar36 != 2 && (uVar36 & 3) != 0) {
                      if ((*puRam000000011d44a090 & 1) == 0) {
                        return 1;
                      }
                      if ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0) {
                        return 1;
                      }
                      pcVar23 = (code *)func_0x00011ca368dc();
                      if (pcVar23 == (code *)0x0) {
                        return 1;
                      }
                      (*pcVar23)(xRam000000011d44a0b8,0x755,xRam000000011d44a0a8,xRam000000011d44a0a0,0x755,uVar36);
                      return 1;
                    }
                    if (iVar40 == 1) goto code_r0x00011d4498f8;
                    if (!bVar13 && !bVar17) {
                      if ((((*puRam000000011d44a090 & 1) == 0) || ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0))
                         || (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 == (code *)0x0)) {
                        return 1;
                      }
                      (*pcVar23)(xRam000000011d44a0c0,0x75d,xRam000000011d44a0a8,xRam000000011d44a0a0,0x75d,uVar52,
                                 uVar49);
                      return 1;
                    }
                    if ((uVar52 & 1) != 0) {
                      if ((*puRam000000011d44a090 & 1) == 0) {
                        return 1;
                      }
                      if ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0) {
                        return 1;
                      }
                      pcVar23 = (code *)func_0x00011ca368dc();
                      if (pcVar23 == (code *)0x0) {
                        return 1;
                      }
                      (*pcVar23)(xRam000000011d44a0c8,0x762,xRam000000011d44a0a8,xRam000000011d44a0a0,0x762,uVar52);
                      return 1;
                    }
                    if ((uVar52 & 3) == 0) goto code_r0x00011d4498f8;
                    if (0x102 < *(int4 *)(param_4 + 0x20)) {
                      if ((*puRam000000011d44a090 & 1) == 0) {
                        return 1;
                      }
                      if ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) == 0) {
                        return 1;
                      }
                      pcVar23 = (code *)func_0x00011ca368dc();
                      if (pcVar23 == (code *)0x0) {
                        return 1;
                      }
                      (*pcVar23)(xRam000000011d44a0d0,0x76a,xRam000000011d44a0a8,xRam000000011d44a0a0,0x76a,
                                 *(xunknown4 *)(param_4 + 0x20));
                      return 1;
                    }
                    *(xunknown8 *)(pcVar14 + -0x28) = unaff_x26;
                    *(xunknown8 *)(pcVar14 + -0x20) = unaff_x27;
                    bVar12 = false;
                  }
                  else {
code_r0x00011d4498f8:
                    *(xunknown8 *)(pcVar14 + -0x28) = unaff_x26;
                    *(xunknown8 *)(pcVar14 + -0x20) = unaff_x27;
                  }
                  if (iVar32 == 0) {
                    iVar32 = *(int4 *)(param_4 + 0x28);
                    iVar34 = *(int4 *)(param_4 + 0x2c);
                  }
                  iVar2 = piVar18[0xc];
                  uVar55 = piVar18[0xd];
                  iVar24 = (int2)piVar18[0xe];
                  iVar48 = piVar18[0xf];
                  iVar25 = *(int4 *)(param_4 + 0xc);
                  iVar37 = *(int4 *)(param_4 + 0x10);
                  if ((iVar25 != 0) || (uVar31 = uVar55, iVar37 != 0)) {
                    iVar39 = *piVar53 - iVar32;
                    uVar28 = *(int4 *)(param_4 + 8) - iVar34;
                    if (bVar16 || bVar15) {
                      iVar39 = iVar39 / 2;
                      iVar25 = iVar25 / 2;
                      if (iVar40 != 1) {
                        uVar28 = (int4)uVar28 / 2;
                        iVar37 = iVar37 / 2;
                      }
                    }
                    iVar24 = (int2)iVar25;
                    if (iVar39 < iVar2) {
                      iVar24 = (iVar24 + (int2)iVar39) - (int2)iVar2;
                      iVar39 = iVar2;
                    }
                    uVar31 = uVar28;
                    iVar48 = iVar37;
                    iVar2 = iVar39;
                    if ((int4)uVar28 < (int4)uVar55) {
                      uVar31 = uVar55;
                      iVar48 = (iVar37 + uVar28) - uVar55;
                    }
                  }
                  if ((uVar31 & 1) != 0) {
                    uVar55 = -(uVar31 & 1);
                    if (-1 < (int4)uVar31) {
                      uVar55 = uVar31 & 1;
                    }
                    iVar48 = iVar48 + uVar55;
                    uVar31 = uVar31 - uVar55;
                  }
                  if ((int4)uVar31 < 2) {
                    iVar48 = iVar48 - (2 - uVar31);
                    uVar31 = 2;
                  }
                  uVar55 = iVar35 - iVar32;
                  uVar28 = iVar4 - iVar34;
                  uVar54 = (uint8)uVar28;
                  uVar33 = uVar31;
                  if (bVar16 || bVar15) {
                    iVar35 = iVar2 * 2;
                    if (iVar40 != 1) {
                      uVar33 = uVar31 * 2;
                    }
                  }
                  else {
                    iVar35 = iVar2;
                  }
                  if ((int4)uVar55 < iVar35) {
                    if (uVar36 != 0) {
                      uVar50 = 0;
                      if (uVar36 != 0) {
                        uVar50 = ((iVar35 - uVar55) + (uVar36 - 1)) / uVar36;
                      }
                      uVar55 = uVar55 + uVar50 * uVar36;
                    }
                  }
                  else if ((iVar35 < (int4)uVar55) && (uVar36 != 0)) {
                    uVar50 = uVar55 - iVar35;
                    uVar1 = 0;
                    if (uVar36 != 0) {
                      uVar1 = uVar50 / uVar36;
                    }
                    uVar7 = uVar1 * uVar36;
                    if (uVar50 == uVar1 * uVar36) {
                      uVar7 = uVar50;
                    }
                    uVar55 = uVar55 - uVar7;
                  }
                  uVar50 = uVar49;
                  if (bVar13 || bVar17) {
                    if ((int4)uVar28 < (int4)uVar33) {
                      if (uVar52 != 0) {
                        uVar49 = 0;
                        if (uVar52 != 0) {
                          uVar49 = ((uVar52 - 1) + (uVar33 - uVar28)) / uVar52;
                        }
                        uVar54 = (uint8)(uVar28 + uVar49 * uVar52);
                      }
                    }
                    else if (((int4)uVar33 < (int4)uVar28) && (uVar52 != 0)) {
                      uVar33 = uVar28 - uVar33;
                      uVar49 = 0;
                      if (uVar52 != 0) {
                        uVar49 = uVar33 / uVar52;
                      }
                      uVar1 = uVar49 * uVar52;
                      if (uVar33 == uVar49 * uVar52) {
                        uVar1 = uVar33;
                      }
                      uVar54 = (uint8)(uVar28 - uVar1);
                    }
                  }
                  else {
                    if ((int4)uVar28 < (int4)uVar33) {
                      uVar1 = uVar52 + uVar49;
                      if (uVar1 != 0) {
                        uVar7 = 0;
                        if (uVar1 != 0) {
                          uVar7 = ((uVar1 - 1) + (uVar33 - uVar28)) / uVar1;
                        }
                        uVar54 = (uint8)(uVar28 + uVar7 * uVar1);
                      }
                    }
                    else if (((int4)uVar33 < (int4)uVar28) && (uVar1 = uVar52 + uVar49, uVar1 != 0)) {
                      uVar7 = uVar28 - uVar33;
                      uVar8 = 0;
                      if (uVar1 != 0) {
                        uVar8 = uVar7 / uVar1;
                      }
                      uVar9 = uVar8 * uVar1;
                      if (uVar7 == uVar8 * uVar1) {
                        uVar9 = uVar7;
                      }
                      uVar54 = (uint8)(uVar28 - uVar9);
                    }
                    if ((int4)(uVar33 + uVar49) < (int4)uVar54) {
                      uVar54 = (uint8)((int4)uVar54 - uVar49);
                      uVar50 = uVar52;
                      uVar52 = uVar49;
                    }
                  }
                  iVar47 = *(int8 *)(piVar18 + 10);
                  uVar49 = (uint4)uVar54;
                  if (bVar16 || bVar15) {
                    uVar28 = uVar55 + 3;
                    if (-1 < (int4)uVar55) {
                      uVar28 = uVar55;
                    }
                    uVar33 = -(uVar55 & 1);
                    if (-1 < (int4)uVar55) {
                      uVar33 = uVar55 & 1;
                    }
                    xVar41 = (xunknown1)(uVar36 - ((int4)uVar36 >> 0x1f) >> 1);
                    if (uVar36 == 2) {
                      xVar41 = 2;
                    }
                    iVar43 = 1L << ((uint8)((iVar2 - (uVar33 + ((int4)uVar28 >> 2) * 2)) + 0x3f) & 0x3f);
                    if (iVar40 == 1) {
                      iVar48 = iVar48 - ((uVar49 & 0xfffffffe) - uVar31);
                      uVar49 = uVar49 - (uVar49 & 0xfffffffe);
                      uVar36 = uVar49 & 1;
                      iVar35 = (int4)uVar49 / 2;
                      goto code_r0x00011d4499dc;
                    }
                    uVar36 = uVar49 + 3;
                    if (-1 < (int4)uVar49) {
                      uVar36 = uVar49;
                    }
                    uVar55 = -(uVar49 & 1);
                    if (-1 < (int4)uVar49) {
                      uVar55 = uVar49 & 1;
                    }
                    uVar55 = uVar55 + ((int4)uVar36 >> 2) * 2;
                    uVar54 = (uint8)uVar55;
                    iVar48 = iVar48 - ((uVar55 & 0xfffffffe) - uVar31);
                    uVar49 = uVar55 - (uVar55 & 0xfffffffe);
                    uVar36 = uVar49 & 1;
                    iVar35 = (int4)uVar49 / 2;
                    if ((uVar52 & 3) != 0) goto code_r0x00011d4499dc;
                    if (uVar52 != 2) {
                      uVar50 = (int4)uVar52 / 2;
                      uVar52 = uVar50;
                      goto code_r0x00011d4499dc;
                    }
                    iVar45 = 0;
                    iVar57 = 1;
                    uVar55 = 0;
                    iVar46 = 0;
                    iVar42 = 1;
                    xVar56 = 1;
                    iVar44 = 1;
                    uVar50 = 1;
                    uVar31 = 1;
                  }
                  else {
                    iVar48 = iVar48 - ((uVar49 & 0xfffffffe) - uVar31);
                    uVar49 = uVar49 - (uVar49 & 0xfffffffe);
                    iVar43 = 1L << ((uint8)((iVar2 - uVar55) + 0x3f) & 0x3f);
                    xVar41 = (xunknown1)uVar36;
                    uVar36 = uVar49 & 1;
                    iVar35 = (int4)uVar49 / 2;
code_r0x00011d4499dc:
                    uVar31 = (int4)uVar52 / 2;
                    if ((uVar52 & 1) != 0) {
                      pcVar14[-10] = 1;
                      pcVar14[-9] = 1;
                      iVar44 = (int2)uVar52;
                      xVar56 = (xunknown1)((int4)uVar52 % 0x41);
                      iVar42 = (int2)((int4)uVar52 % 0x41);
                      iVar46 = iVar44 - iVar42;
                      uVar55 = uVar31 & 0xff;
                      iVar57 = (int2)uVar55 + 1;
                      iVar45 = (iVar44 + -1) - (int2)uVar55;
                      uVar31 = uVar52;
                      if (uVar36 == 0) {
                        cVar30 = '\x01';
                        *(int4 *)(pcVar14 + -8) = iVar35;
                        *(int4 *)(pcVar14 + -4) = (int4)(uVar52 + uVar49) / 2;
                      }
                      else {
                        cVar30 = '\x01';
                        *(int4 *)(pcVar14 + -8) = (int4)(uVar52 + uVar49 + 1) / 2;
                        *(int4 *)(pcVar14 + -4) = iVar35;
                      }
                      goto code_r0x00011d449a58;
                    }
                    uVar50 = (int4)uVar50 / 2;
                    iVar44 = (int2)uVar31;
                    iVar4 = uVar31 + (((int4)uVar31 / 0x41 + ((int4)uVar31 >> 0x1f)) -
                                     ((int4)(uVar52 - ((int4)uVar52 >> 0x1f)) >> 0x1f)) * -0x41;
                    xVar56 = (xunknown1)iVar4;
                    iVar42 = (int2)iVar4;
                    iVar46 = iVar44 - iVar42;
                    uVar49 = uVar52 + 3;
                    if (-1 < (int4)uVar52) {
                      uVar49 = uVar52;
                    }
                    uVar55 = uVar49 >> 2 & 0xff;
                    iVar57 = (int2)uVar55 + 1;
                    iVar45 = (iVar44 + -1) - (int2)uVar55;
                  }
                  if (uVar36 == 0) {
                    pcVar14[-10] = 1;
                    pcVar14[-9] = 0;
                    cVar30 = '\x01';
                    *(int4 *)(pcVar14 + -8) = iVar35;
                    *(xunknown4 *)(pcVar14 + -4) = 0;
                  }
                  else {
                    pcVar14[-10] = 0;
                    pcVar14[-9] = 1;
                    cVar30 = '\0';
                    *(xunknown4 *)(pcVar14 + -8) = 0;
                    *(int4 *)(pcVar14 + -4) = iVar35;
                  }
code_r0x00011d449a58:
                  xVar10 = (xunknown2)((uint4)(iVar48 - (iVar48 >> 0x1f)) >> 1);
                  xVar11 = (xunknown2)(uVar54 >> 1);
                  iVar38 = 0;
                  iVar6 = (int2)uVar50 + -1;
                  iVar29 = iVar47;
                  while( true ) {
                    piVar20 = (int2 *)(iVar29 + 0x5c2);
                    pxVar26 = (xunknown8 *)(iVar29 + 0x520);
                    uVar54 = 0;
                    do {
                      if ((uVar54 & 0xffff) == 0 && cVar30 != '\0') {
                        *(int8 *)(iVar29 + 0x520) = iVar43;
                      }
                      else {
                        *pxVar26 = 0;
                      }
                      *(xunknown1 *)(iVar29 + uVar54 + 0x5b0) = xVar41;
                      *piVar20 = iVar24;
                      piVar20[0x12] = 0;
                      piVar20[0x24] = iVar24;
                      piVar20[0x36] = (int2)iVar2;
                      uVar54 = uVar54 + 1;
                      piVar20 = piVar20 + 1;
                      pxVar26 = pxVar26 + 1;
                    } while (uVar54 != 9);
                    iVar19 = 0;
                    do {
                      if ((cVar30 == '\0') || (*(int4 *)(pcVar14 + iVar38 * 4 + -8) != (int4)iVar19)) {
                        *(xunknown1 *)(iVar29 + iVar19 + 0x652) = 1;
                      }
                      else {
                        *(xunknown1 *)
                         (iVar47 + (int8)(int4)iVar38 * 0x1d0 + (int8)*(int4 *)(pcVar14 + iVar38 * 4 + -8) + 0x652) =
                             0;
                      }
                      iVar19 = iVar19 + 1;
                    } while (iVar19 != 0x40);
                    if (bVar12) {
                      *(xunknown1 *)(iVar29 + 0x6d2) = xVar56;
                      *(int2 *)(iVar29 + 0x6d4) = iVar42;
                      *(int2 *)(iVar29 + 0x6d8) = iVar46;
                    }
                    else if (iVar40 == 1) {
                      *(char *)(iVar29 + 0x6d2) = (char)uVar31;
                      *(int2 *)(iVar29 + 0x6d4) = iVar44 + 1;
                      *(int2 *)(iVar29 + 0x6d8) = iVar6;
                    }
                    else {
                      *(char *)(iVar29 + 0x6d2) = (char)uVar55;
                      *(int2 *)(iVar29 + 0x6d4) = iVar57;
                      *(int2 *)(iVar29 + 0x6d8) = iVar45;
                    }
                    *(xunknown2 *)(iVar29 + 0x6dc) = xVar10;
                    *(xunknown2 *)(iVar29 + 0x6e0) = xVar11;
                    piVar20 = (int2 *)(iVar29 + 0x5d4);
                    pxVar26 = (xunknown8 *)(iVar29 + 0x568);
                    pxVar22 = (xunknown1 *)(iVar29 + 0x5b9);
                    do {
                      pxVar27 = pxVar26 + 1;
                      *pxVar26 = 0;
                      *pxVar22 = xVar41;
                      *piVar20 = iVar24;
                      piVar20[0x12] = 0;
                      piVar20[0x24] = iVar24;
                      piVar20[0x36] = (int2)iVar2;
                      piVar20 = piVar20 + 1;
                      pxVar26 = pxVar27;
                      pxVar22 = pxVar22 + 1;
                    } while ((xunknown8 *)(iVar29 + 0x5b0) != pxVar27);
                    pxVar22 = (xunknown1 *)(iVar29 + 0x692);
                    do {
                      pxVar21 = pxVar22 + 1;
                      *pxVar22 = 1;
                      pxVar22 = pxVar21;
                    } while (pxVar21 != (xunknown1 *)(iVar29 + 0x6d2));
                    if (bVar12) {
                      *(xunknown1 *)(iVar29 + 0x6d3) = xVar56;
                      *(int2 *)(iVar29 + 0x6d6) = iVar42;
                      *(int2 *)(iVar29 + 0x6da) = iVar46;
                    }
                    else if (iVar40 == 1) {
                      *(char *)(iVar29 + 0x6d3) = (char)uVar31;
                      *(int2 *)(iVar29 + 0x6d6) = iVar44 + 1;
                      *(int2 *)(iVar29 + 0x6da) = iVar6;
                    }
                    else {
                      *(char *)(iVar29 + 0x6d3) = (char)uVar55;
                      *(int2 *)(iVar29 + 0x6d6) = iVar57;
                      *(int2 *)(iVar29 + 0x6da) = iVar45;
                    }
                    *(xunknown2 *)(iVar29 + 0x6de) = xVar10;
                    *(xunknown2 *)(iVar29 + 0x6e2) = xVar11;
                    iVar29 = iVar29 + 0x1d0;
                    if (iVar38 != 0) break;
                    cVar30 = pcVar14[-9];
                    iVar38 = 1;
                  }
                  return 0;
                }
              }
              else if (iVar25 == 2) {
                iVar32 = piVar18[0xc];
                iVar34 = piVar18[0xd];
                iVar40 = *(int4 *)(*(int8 *)(piVar18 + 10) + 0x2cc);
                iVar37 = *(int4 *)(*(int8 *)(piVar18 + 10) + 0x430);
              }
              piVar18 = piVar18 + 0xb4;
              iVar25 = *piVar18;
            } while (1 < iVar25 - 0x16U);
          }
          if ((((*puRam000000011d44a090 & 1) != 0) && ((*(uint2 *)*pxRam000000011d44a098 >> 2 & 1) != 0)) &&
             (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
            (*pcVar23)(xRam000000011d44a0b0,0x735,xRam000000011d44a0a8,xRam000000011d44a0a0);
          }
          return 7;
        }
        if ((*puRam000000011d454198 & 1) == 0) {
          return 1;
        }
        if ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) == 0) {
          return 1;
        }
        pcVar23 = (code *)func_0x00011ca368dc();
        if (pcVar23 == (code *)0x0) {
          return 1;
        }
        xVar51 = 1;
        (*pcVar23)(xRam000000011d4541d0,0x6ed,xRam000000011d4541b0,xRam000000011d4541a8,0x6ed,
                   *(xunknown4 *)(param_4 + 0x24));
      }
    }
    else {
      if ((((*puRam000000011d454198 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) == 0)) ||
         (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 == (code *)0x0)) {
        return 1;
      }
      xVar51 = 1;
      (*pcVar23)(xRam000000011d4541c0,0x6e5,xRam000000011d4541b0,xRam000000011d4541a8,0x6e5,
                 *(xunknown4 *)(param_4 + 0x1c));
    }
  }
  else {
    if ((((*puRam000000011d454198 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4541a0 >> 2 & 1) != 0)) &&
       (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
      (*pcVar23)(xRam000000011d4541b8,0x6e1,xRam000000011d4541b0,xRam000000011d4541a8,0x6e1,
                 *(xunknown4 *)(param_4 + 0x10));
    }
    xVar51 = 3;
  }
  return xVar51;
}
