
void F_9938A0(void)

{
  int4 iVar1;
  uint1 uVar2;
  uint2 uVar3;
  bool bVar4;
  xunknown1 xVar5;
  char cVar6;
  xunknown2 xVar7;
  int2 iVar8;
  int2 iVar9;
  xunknown4 xVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint4 uVar13;
  int4 iVar14;
  uint4 uVar15;
  uint4 uVar16;
  int8 iVar17;
  xunknown2 *pxVar18;
  xunknown2 *pxVar19;
  int8 iVar20;
  xunknown2 *pxVar21;
  uint4 uVar22;
  uint4 uVar23;
  int8 iVar24;
  int8 iVar25;
  uint8 uVar26;
  int4 iVar27;
  int4 iVar28;
  uint2 *puVar29;
  int4 iVar30;
  int8 unaff_x19;
  int8 unaff_x20;
  int2 *piVar31;
  int2 *piVar32;
  int8 unaff_x21;
  int8 unaff_x22;
  int8 unaff_x23;
  xunknown4 *unaff_x24;
  int8 unaff_x25;
  int8 unaff_x27;
  int8 unaff_x28;
  xunknown8 in_stack_00000068;
  int8 in_stack_00000070;
  xunknown1 xStack0000000000000078;
  int4 iStack000000000000007c;
  xunknown1 xStack0000000000000080;
  xunknown4 xStack0000000000000084;
  xunknown1 *in_stack_00000090;
  xunknown1 xStack00000000000000a0;
  uint1 uStack00000000000000a4;
  int4 iStack00000000000000b8;
  int4 iStack00000000000000bc;
  uint2 uVar33;
  uint4 uStack00000000000000c8;
  uint2 uVar34;
  xunknown8 in_stack_00000118;
  xunknown8 in_stack_00000120;
  xunknown8 in_stack_00000128;
  xunknown4 in_stack_00000130;
  
  func_0x00011ce75e90();
  *(xunknown2 *)(unaff_x28 + 0x21c) = in_stack_00000118._6_2_;
  *(xunknown2 *)(unaff_x28 + 0x21e) = in_stack_00000118._4_2_;
  *(xunknown2 *)(unaff_x28 + 0x220) = in_stack_00000118._4_2_;
  *(xunknown2 *)(unaff_x28 + 0x222) = in_stack_00000118._2_2_;
  *(bool *)(unaff_x28 + 0x238) = *(char *)(unaff_x22 + 0x41) == '\x01';
  *(uint1 *)(unaff_x28 + 0x239) = *(uint1 *)(unaff_x22 + 0x3e) >> 5 & 1;
  if (pxRam000000011d3c9ed8 < (xunknown2 *)(unaff_x28 + 0x242U) &&
      (xunknown2 *)(unaff_x28 + 0x23aU) < pxRam000000011d3c9ed8 + 4) {
    iVar20 = *(int8 *)(unaff_x25 + 0xe80);
    pxVar19 = pxRam000000011d3c9ed8;
    pxVar21 = (xunknown2 *)(unaff_x28 + 0x23aU);
    do {
      pxVar18 = pxVar19 + 1;
      *pxVar21 = *pxVar19;
      pxVar19 = pxVar18;
      pxVar21 = pxVar21 + 1;
    } while (pxVar18 != (xunknown2 *)(iVar20 + 0x278));
  }
  else {
    iVar20 = *(int8 *)(unaff_x25 + 0xe80);
    *(xunknown8 *)(unaff_x28 + 0x23a) = *(xunknown8 *)(iVar20 + 0x268);
    *(xunknown8 *)(unaff_x28 + 0x242) = *(xunknown8 *)(iVar20 + 0x270);
  }
  if (unaff_x24 == (xunknown4 *)0x0) {
    *(xunknown8 *)(unaff_x28 + 0x228) = 0;
    *(xunknown8 *)(unaff_x28 + 0x230) = 0;
  }
  else {
    *(xunknown4 *)(unaff_x28 + 0x228) = *unaff_x24;
    *(xunknown4 *)(unaff_x28 + 0x22c) = unaff_x24[1];
    *(xunknown4 *)(unaff_x28 + 0x230) = unaff_x24[2];
    *(xunknown4 *)(unaff_x28 + 0x234) = unaff_x24[3];
  }
  if ((*(char *)(unaff_x28 + 0x1e4) == '\0') || (cVar6 = func_0x00011d1c4200(), cVar6 == '\0')) {
    *(xunknown1 *)(unaff_x28 + 0x24d) = 0;
    func_0x00011ca3625c(unaff_x28 + 0x24e,0,0x1e);
  }
  else {
    xVar5 = func_0x00011d1c4200();
    *(xunknown1 *)(unaff_x28 + 0x24d) = xVar5;
    iVar20 = func_0x00011d1c4220();
    cVar6 = func_0x00011d1e9490();
    if (cVar6 == '\0') {
      uVar15 = *(uint4 *)(unaff_x28 + 0x1dc);
      uVar16 = *(uint4 *)(unaff_x28 + 0x1e0);
    }
    else {
      uVar15 = func_0x00011d1ec150();
      uVar15 = uVar15 & 0xff;
      uVar16 = func_0x00011d1ec170();
      uVar16 = uVar16 & 0xff;
    }
    uVar2 = *(uint1 *)(iVar20 + 2);
    uVar22 = (uint4)uVar2;
    uVar13 = uVar2 - 1;
    uVar34 = *(uint2 *)(iVar20 + 4);
    uStack00000000000000c8 = uVar13 & 0xff;
    if ((int4)(uint4)uVar34 < (int4)uVar15) {
      uVar11 = (uint4)*(uint1 *)(iVar20 + 1);
      uVar23 = uVar11 - 1 & 0xff;
      iVar25 = iVar20 + (uint8)(uint1)(uVar11 - 1) * 2;
      uVar3 = *(uint2 *)(iVar25 + 4);
      if ((int4)uVar15 < (int4)(uint4)uVar3) {
        if (1 < uVar11) {
          uVar33 = *(uint2 *)(iVar20 + 6);
          if ((int4)uVar15 <= (int4)(uint4)uVar33) {
            uVar23 = 1;
            bVar4 = false;
            goto code_r0x00011d3c9744;
          }
          iVar17 = 2;
          puVar29 = (uint2 *)(iVar20 + 8);
          while( true ) {
            uVar12 = (uint4)iVar17;
            if (iVar17 == ((uint8)(uVar11 - 2) & 0xffff) + 2) break;
            uVar33 = *puVar29;
            iVar17 = iVar17 + 1;
            if ((int4)uVar15 <= (int4)(uint4)uVar33) {
              uVar34 = *(uint2 *)(iVar20 + (int8)(int4)(uVar12 - 1) * 2 + 4);
              uVar22 = uVar2 * uVar12 & 0xff;
              bVar4 = false;
              uVar23 = uVar12 & 0xffff;
              goto code_r0x00011d3c9744;
            }
            puVar29 = puVar29 + 1;
          }
        }
        uVar22 = uVar23 * uVar2 & 0xff;
        bVar4 = false;
        uVar33 = uVar3;
        uVar34 = *(uint2 *)(iVar25 + 2);
      }
      else {
        uVar22 = uVar23 * uVar2 & 0xff;
        bVar4 = true;
        uVar33 = 0;
        uVar34 = 0;
      }
    }
    else {
      uVar23 = 0;
      uVar22 = 0;
      bVar4 = true;
      uVar33 = 0;
      uVar34 = 0;
    }
code_r0x00011d3c9744:
    cVar6 = func_0x00011d1e9490();
    iVar25 = iVar20 + (int8)(int4)uVar22 * 4;
    if (cVar6 == '\0') {
      if (*(int4 *)(iVar25 + 0x24) <= (int4)uVar16) goto code_r0x00011d3c97fc;
      uVar26 = (uint8)uVar13 & 0xff;
      iVar17 = iVar20 + (int8)(int4)(uStack00000000000000c8 + uVar22) * 4;
      iVar28 = *(int4 *)(iVar17 + 0x24);
      if ((int4)uVar16 <= iVar28) goto code_r0x00011d3c9800;
      iVar30 = *(int4 *)(iVar17 + 0x20);
      if (*(uint1 *)(iVar20 + 2) < 2) {
        iVar14 = uStack00000000000000c8 - 1;
      }
      else {
        iVar27 = uVar22 + 1;
        if ((int4)uVar16 < *(int4 *)(iVar25 + 0x28)) {
          uVar13 = 1;
          iVar14 = uVar22 + 2;
          do {
            iVar27 = iVar14;
            uVar13 = uVar13 + 1 & 0xffff;
            if (uVar13 == *(uint1 *)(iVar20 + 2)) {
              iVar14 = uStack00000000000000c8 - 1;
              goto code_r0x00011d3c9958;
            }
            iVar1 = *(int4 *)(iVar20 + (int8)iVar27 * 4 + 0x24);
            iVar14 = iVar27 + 1;
          } while ((int4)uVar16 < iVar1);
          uVar26 = (uint8)uVar13;
          iVar14 = uVar13 - 1;
          iVar28 = iVar1;
        }
        else {
          iVar14 = 0;
          uVar26 = 1;
          iVar28 = *(int4 *)(iVar25 + 0x28);
        }
        iVar30 = *(int4 *)(iVar20 + (int8)(iVar27 + -1) * 4 + 0x24);
      }
code_r0x00011d3c9958:
      if (uVar16 == 0) {
        uVar16 = 0x7fffffff;
      }
      else {
        uVar22 = 0;
        if (uVar16 != 0) {
          uVar22 = 0x7fffffff / (int4)uVar16;
        }
        uVar16 = uVar22;
      }
      iVar27 = 0x7fffffff;
      if ((iVar30 != 0) && (iVar27 = 0, iVar30 != 0)) {
        iVar27 = 0x7fffffff / iVar30;
      }
      iVar30 = 0x7fffffff;
      if ((iVar28 != 0) && (iVar30 = 0, iVar28 != 0)) {
        iVar30 = 0x7fffffff / iVar28;
      }
code_r0x00011d3c998c:
      if (bVar4) {
        iVar25 = (int8)(int4)uVar23 * 0xf + 0x2a;
        piVar31 = (int2 *)(iVar20 + (iVar25 + iVar14) * 8);
        piVar32 = (int2 *)(iVar20 + (iVar25 + (int4)uVar26) * 8);
        pxVar19 = (xunknown2 *)(unaff_x28 + 0x256);
        do {
          xVar7 = func_0x00011d3d1e40(uVar16,iVar27,iVar30,(int8)*piVar31,(int8)*piVar32);
          *pxVar19 = xVar7;
          xVar7 = func_0x00011d3d1e40(uVar16,iVar27,iVar30,(int8)piVar31[900],(int8)piVar32[900]);
          pxVar19[4] = xVar7;
          piVar31 = piVar31 + 1;
          piVar32 = piVar32 + 1;
          pxVar19 = pxVar19 + 1;
        } while (pxVar19 != (xunknown2 *)(unaff_x28 + 0x25e));
      }
      else {
        iVar25 = (int8)iVar14;
        iVar17 = (int8)(int4)(uVar23 - 1) * 0xf;
        piVar31 = (int2 *)(iVar20 + (iVar17 + 0x2a + iVar25) * 8);
        pxVar19 = (xunknown2 *)(unaff_x28 + 0x256);
        piVar32 = (int2 *)(iVar20 + (iVar17 + 0x10b + iVar25) * 8);
        iVar17 = (int8)(int4)(uVar23 - 1);
        iVar20 = (int8)(int4)uVar23;
        do {
          iVar8 = func_0x00011d3d1e40(uVar15,uVar34,uVar33,(int8)*piVar31,
                                      (int8)piVar31[iVar17 * -0x3c + iVar20 * 0x3c]);
          iVar9 = func_0x00011d3d1e40(uVar15,uVar34,uVar33,(int8)piVar31[uVar26 * 4 + iVar25 * -4],
                                      (int8)piVar31[iVar25 * -4 + uVar26 * 4 + iVar17 * -0x3c + iVar20 * 0x3c]);
          piVar31 = piVar31 + 1;
          xVar7 = func_0x00011d3d1e40(uVar16,iVar27,iVar30,(int4)iVar8,(int4)iVar9);
          *pxVar19 = xVar7;
          iVar8 = func_0x00011d3d1e40(uVar15,uVar34,uVar33,(int8)*piVar32,
                                      (int8)piVar32[iVar17 * -0x3c + iVar20 * 0x3c]);
          iVar9 = func_0x00011d3d1e40(uVar15,uVar34,uVar33,(int8)piVar32[uVar26 * 4 + iVar25 * -4],
                                      (int8)piVar32[iVar25 * -4 + uVar26 * 4 + iVar17 * -0x3c + iVar20 * 0x3c]);
          piVar32 = piVar32 + 1;
          xVar7 = func_0x00011d3d1e40(uVar16,iVar27,iVar30,(int4)iVar8,(int4)iVar9);
          pxVar19[4] = xVar7;
          pxVar19 = pxVar19 + 1;
        } while (pxVar19 != (xunknown2 *)(unaff_x28 + 0x25e));
      }
    }
    else {
      if (*(int4 *)(iVar25 + 0x24) < (int4)uVar16) {
        uVar26 = (uint8)uVar13 & 0xff;
        iVar17 = iVar20 + (int8)(int4)(uStack00000000000000c8 + uVar22) * 4;
        iVar30 = *(int4 *)(iVar17 + 0x24);
        if ((int4)uVar16 < iVar30) {
          iVar27 = *(int4 *)(iVar17 + 0x20);
          if (*(uint1 *)(iVar20 + 2) < 2) {
            iVar14 = uStack00000000000000c8 - 1;
          }
          else {
            iVar28 = uVar22 + 1;
            iVar1 = *(int4 *)(iVar25 + 0x28);
            if ((int4)uVar16 < iVar1) {
              uVar26 = 1;
              iVar14 = 0;
            }
            else {
              uVar13 = 1;
              iVar14 = uVar22 + 2;
              do {
                iVar28 = iVar14;
                uVar13 = uVar13 + 1 & 0xffff;
                if (uVar13 == *(uint1 *)(iVar20 + 2)) {
                  iVar14 = uStack00000000000000c8 - 1;
                  goto code_r0x00011d3c998c;
                }
                iVar1 = *(int4 *)(iVar20 + (int8)iVar28 * 4 + 0x24);
                iVar14 = iVar28 + 1;
              } while (iVar1 <= (int4)uVar16);
              uVar26 = (uint8)uVar13;
              iVar14 = uVar13 - 1;
            }
            iVar27 = *(int4 *)(iVar20 + (int8)(iVar28 + -1) * 4 + 0x24);
            iVar30 = iVar1;
          }
          goto code_r0x00011d3c998c;
        }
      }
      else {
code_r0x00011d3c97fc:
        uStack00000000000000c8 = 0;
      }
code_r0x00011d3c9800:
      if (bVar4) {
        iVar17 = (int8)(int4)uVar23 * 0xf;
        iVar24 = (int8)(int4)uStack00000000000000c8;
        pxVar19 = (xunknown2 *)(unaff_x28 + 0x256);
        iVar25 = (iVar24 + iVar17) * 8;
        if (pxVar19 < (xunknown2 *)(iVar20 + (iVar17 + 0x2b + iVar24) * 8) &&
            (uint8)(iVar20 + iVar25 + 0x150) < unaff_x28 + 0x266U ||
            pxVar19 < (xunknown2 *)(iVar20 + (iVar17 + 0x10c + iVar24) * 8) &&
            (uint8)(iVar20 + iVar25 + 0x858) < unaff_x28 + 0x266U) {
          pxVar21 = (xunknown2 *)(iVar20 + (iVar17 + 0x2a + iVar24) * 8);
          do {
            *pxVar19 = *pxVar21;
            pxVar19[4] = pxVar21[900];
            pxVar21 = pxVar21 + 1;
            pxVar19 = pxVar19 + 1;
          } while (pxVar19 != (xunknown2 *)(unaff_x28 + 0x25eU));
        }
        else {
          *(xunknown8 *)(unaff_x28 + 0x256) = *(xunknown8 *)(iVar20 + iVar25 + 0x150);
          *(xunknown8 *)(unaff_x28 + 0x25e) = *(xunknown8 *)(iVar20 + iVar25 + 0x858);
        }
      }
      else {
        iVar25 = (int8)(int4)(uVar23 - 1) * 0xf;
        piVar31 = (int2 *)(iVar20 + (iVar25 + 0x2a + (int8)(int4)uStack00000000000000c8) * 8);
        piVar32 = (int2 *)(iVar20 + (iVar25 + 0x39 + (int8)(int4)uStack00000000000000c8) * 8);
        pxVar19 = (xunknown2 *)(unaff_x28 + 0x256);
        do {
          xVar7 = func_0x00011d3d1e40(uVar15,uVar34,uVar33,(int8)*piVar31,(int8)*piVar32);
          *pxVar19 = xVar7;
          xVar7 = func_0x00011d3d1e40(uVar15,uVar34,uVar33,(int8)piVar31[900],(int8)piVar32[900]);
          pxVar19[4] = xVar7;
          piVar31 = piVar31 + 1;
          piVar32 = piVar32 + 1;
          pxVar19 = pxVar19 + 1;
        } while (pxVar19 != (xunknown2 *)(unaff_x28 + 0x25e));
      }
    }
    iVar8 = func_0x00011d1c8820();
    func_0x00011d3c75b0(unaff_x28 + 0x24e,iVar8 == 0x58c);
  }
  if (unaff_x20 == 0) {
    *(xunknown2 *)(unaff_x28 + 0x24a) = *(xunknown2 *)(unaff_x22 + 0x3a);
    *(xunknown1 *)(unaff_x28 + 0x24c) = xStack00000000000000a0;
    iVar20 = iRam000000011d3c9ee0;
    *(xunknown1 *)(unaff_x28 + 0xa70) = *(xunknown1 *)(iRam000000011d3c9ee0 + 0x2f47);
    *(uint1 *)(unaff_x28 + 0xa71) = *(uint1 *)(iVar20 + 0x2f4c) >> 6 & 1;
    *(xunknown1 *)(unaff_x28 + 0xa72) = xStack0000000000000080;
    *(xunknown1 *)(unaff_x28 + 0xa73) = 0;
    func_0x00011d272de0(unaff_x27 + 0x20);
    xVar7 = func_0x00011d273660();
    *(xunknown2 *)(unaff_x28 + 0xad2) = xVar7;
    *(xunknown4 *)(unaff_x28 + 0xad4) = in_stack_00000130;
    if (in_stack_00000070 == 0) goto code_r0x00011d3c9320;
code_r0x00011d3c8c18:
    if (_xStack0000000000000078 == 0) {
      *(xunknown4 *)(unaff_x28 + 0xa74) = 4;
      goto code_r0x00011d3c8c2c;
    }
  }
  else {
    *(xunknown2 *)(unaff_x28 + 0x24a) = *(xunknown2 *)(unaff_x20 + 0x13d8);
    *(xunknown1 *)(unaff_x28 + 0x24c) = xStack00000000000000a0;
    iVar20 = iRam000000011d3c9ee0;
    *(xunknown1 *)(unaff_x28 + 0xa70) = *(xunknown1 *)(iRam000000011d3c9ee0 + 0x2f47);
    *(uint1 *)(unaff_x28 + 0xa71) = *(uint1 *)(iVar20 + 0x2f4c) >> 6 & 1;
    *(xunknown1 *)(unaff_x28 + 0xa72) = xStack0000000000000080;
    if ((iStack000000000000007c == 0) && (*(char *)(unaff_x19 + 0x10a) != '\x01' && iStack00000000000000b8 != 0xd)) {
      *(xunknown1 *)(unaff_x28 + 0xa73) = 0;
    }
    else {
      *(xunknown1 *)(unaff_x28 + 0xa73) = 1;
    }
    func_0x00011d272de0(unaff_x27 + 0x20);
    xVar7 = func_0x00011d273660();
    *(xunknown2 *)(unaff_x28 + 0xad2) = xVar7;
    *(xunknown4 *)(unaff_x28 + 0xad4) = in_stack_00000130;
    if (in_stack_00000070 != 0) goto code_r0x00011d3c8c18;
code_r0x00011d3c9320:
    if (unaff_x23 != 0 || iStack00000000000000bc != 0) {
      *(xunknown4 *)(unaff_x28 + 0xa74) = 0;
      goto code_r0x00011d3c8c2c;
    }
    if (_xStack0000000000000078 == 0) {
      if (in_stack_00000120._4_4_ == 5) {
code_r0x00011d3c9c30:
        *(xunknown4 *)(unaff_x28 + 0xa74) = 3;
      }
      else {
        if (in_stack_00000120._4_4_ < 6) {
          if (in_stack_00000120._4_4_ != 0) {
            if (in_stack_00000120._4_4_ < 3) {
              *(xunknown4 *)(unaff_x28 + 0xa74) = 2;
              goto code_r0x00011d3c8c2c;
            }
            if (in_stack_00000120._4_4_ == 3) goto code_r0x00011d3c9c30;
          }
        }
        else {
          if (in_stack_00000120._4_4_ < 9) {
            *(xunknown4 *)(unaff_x28 + 0xa74) = 5;
            goto code_r0x00011d3c8c2c;
          }
          if (in_stack_00000120._4_4_ == 9) {
            *(xunknown4 *)(unaff_x28 + 0xa74) = 4;
            goto code_r0x00011d3c8c2c;
          }
        }
        *(xunknown4 *)(unaff_x28 + 0xa74) = 1;
      }
      goto code_r0x00011d3c8c2c;
    }
  }
  xVar10 = F_991790(*(xunknown1 *)(unaff_x19 + 0x10c),*(xunknown1 *)(unaff_x19 + 0x117),unaff_x19 + 0x1b4,
                    *(xunknown1 *)(unaff_x19 + 0x1f9),unaff_x27);
  *(xunknown4 *)(unaff_x28 + 0xa74) = xVar10;
code_r0x00011d3c8c2c:
  *(uint4 *)(unaff_x28 + 0xa78) = in_stack_00000120._4_4_;
  *(xunknown4 *)(unaff_x28 + 0xa7c) = in_stack_00000128._4_4_;
  if (unaff_x20 == 0) {
    *(xunknown1 *)(unaff_x28 + 0xa84) = 0;
    *(xunknown1 *)(unaff_x28 + 0xa85) = 0;
    *(xunknown4 *)(unaff_x28 + 0xa80) = 1;
    *(bool *)(unaff_x28 + 0xa86) = *(char *)(unaff_x19 + 0x528) != '\0';
    xVar5 = func_0x00011d272110(unaff_x27 + 0x20);
    *(xunknown1 *)(unaff_x28 + 0xa87) = xVar5;
    iVar20 = iRam000000011d3c9ee0;
    *(xunknown1 *)(unaff_x28 + 0xa8b) = *(xunknown1 *)(iRam000000011d3c9ee0 + 0x8d8);
    *(xunknown1 *)(unaff_x28 + 0xa8c) = *(xunknown1 *)(iVar20 + 0x9a1);
    bVar4 = false;
    *(xunknown4 *)(unaff_x28 + 0xa90) = 0xffffffff;
    *(xunknown8 *)(unaff_x28 + 0xa98) = 0;
    *(xunknown4 *)(unaff_x28 + 0xab0) = in_stack_00000068._4_4_;
  }
  else {
    xVar10 = func_0x00011cd2cc00(unaff_x20);
    *(xunknown4 *)(unaff_x28 + 0xa80) = xVar10;
    bVar4 = false;
    if (*(char *)(unaff_x28 + 0x15) == '\x05') {
      cVar6 = func_0x00011cd2f9b0(unaff_x19);
      bVar4 = cVar6 == '\x03';
    }
    *(bool *)(unaff_x28 + 0xa84) = bVar4;
    *(xunknown1 *)(unaff_x28 + 0xa85) = *(xunknown1 *)(unaff_x20 + 0x13da);
    *(bool *)(unaff_x28 + 0xa86) = *(char *)(unaff_x19 + 0x528) != '\0';
    xVar5 = func_0x00011d272110(unaff_x27 + 0x20);
    *(xunknown1 *)(unaff_x28 + 0xa87) = xVar5;
    iVar20 = iRam000000011d3c9ee0;
    cVar6 = '\0';
    if ((*(char *)(iRam000000011d3c9ee0 + 0x8d8) != '\0') &&
       (cVar6 = func_0x00011d3c8690(unaff_x27 + 0x20), cVar6 == '\0')) {
      cVar6 = *(char *)(iVar20 + 0x8d9);
    }
    *(char *)(unaff_x28 + 0xa8b) = cVar6;
    bVar4 = true;
    *(xunknown4 *)(unaff_x28 + 0xa90) = *(xunknown4 *)(unaff_x20 + 0x3c);
    *(xunknown8 *)(unaff_x28 + 0xa98) = 0;
    *(xunknown1 *)(unaff_x28 + 0xa8c) = *(xunknown1 *)(iRam000000011d3c9ee0 + 0x9a0);
    *(xunknown4 *)(unaff_x28 + 0xab0) = in_stack_00000068._4_4_;
    if ((*(char *)(unaff_x19 + 0x2be) != '\x01') && (bVar4 = false, *(char *)(unaff_x19 + 0x10c) == '\t')) {
      bVar4 = *(char *)(unaff_x19 + 0x1ff) == '\x03';
    }
  }
  xVar10 = func_0x00011d3c7ad0(xStack0000000000000084,xStack0000000000000078,bVar4,*(xunknown1 *)(unaff_x28 + 0x2c),
                               *(xunknown1 *)(unaff_x21 + 0xaf8));
  *(xunknown4 *)(unaff_x28 + 0xab4) = xVar10;
  *(xunknown8 *)(unaff_x28 + 0xac0) = 0;
  *(xunknown4 *)(unaff_x28 + 0xac8) = 0x3f800000;
  if (unaff_x23 == 0) {
    *(xunknown2 *)(unaff_x28 + 0xad0) = 0;
    *(xunknown4 *)(unaff_x28 + 0xacc) = 0;
    *(xunknown8 *)(unaff_x28 + 0xad8) = *(xunknown8 *)(unaff_x19 + 0x4e8);
    *(uint1 *)(unaff_x28 + 0xae0) = uStack00000000000000a4 & *(uint1 *)(unaff_x21 + 0xaf8);
  }
  else {
    iVar8 = 0;
    *(xunknown4 *)(unaff_x28 + 0xacc) = *(xunknown4 *)(unaff_x23 + 0x70);
    if (1 < *(uint4 *)(unaff_x23 + 0x70)) {
      if ((uint4)*(uint2 *)(unaff_x23 + 0x78) == (*(uint4 *)(unaff_x23 + 0x70) - 1 & 0xffff)) {
        iVar8 = (int2)*(xunknown4 *)(unaff_x23 + 0x6c) -
                *(uint2 *)(unaff_x23 + 0x78) * (int2)*(xunknown4 *)(unaff_x23 + 0x74);
        F_98B440(0 < iVar8,xRam000000011d3c9e78,600);
        if (iVar8 < 1) {
          iVar8 = 1;
        }
        iVar8 = func_0x00011cd4f9d0((int4)iVar8,*(xunknown2 *)(unaff_x23 + 0x7a));
        iVar8 = -iVar8;
      }
      else {
        iVar8 = func_0x00011cd4f9d0(*(xunknown4 *)(unaff_x23 + 0x74),*(xunknown2 *)(unaff_x23 + 0x7a));
        iVar8 = -iVar8;
      }
    }
    *(int2 *)(unaff_x28 + 0xad0) = iVar8;
    *(xunknown8 *)(unaff_x28 + 0xad8) = *(xunknown8 *)(unaff_x19 + 0x4e8);
    *(uint1 *)(unaff_x28 + 0xae0) = uStack00000000000000a4 & *(uint1 *)(unaff_x21 + 0xaf8);
  }
  if (unaff_x20 == 0) {
    *(xunknown8 *)(unaff_x28 + 0xae4) = 0;
  }
  else {
    *(xunknown4 *)(unaff_x28 + 0xae4) = *(xunknown4 *)(unaff_x20 + 0x13f4);
    *(uint4 *)(unaff_x28 + 0xae8) = (uint4)(*(int4 *)(unaff_x20 + 0x13f8) * 100) >> 10;
  }
  func_0x00011d3c71d0(unaff_x28,unaff_x21 + 8,unaff_x28 + 0x2e,unaff_x28 + 0xfe,unaff_x28 + 0x26c,unaff_x28 + 0xa6c);
  *in_stack_00000090 = *(xunknown1 *)(unaff_x28 + 0xa71);
  *(xunknown2 *)(in_stack_00000090 + 2) = *(xunknown2 *)(unaff_x28 + 0x1fa);
  *(xunknown2 *)(in_stack_00000090 + 4) = *(xunknown2 *)(unaff_x28 + 0x1ee);
  in_stack_00000090[6] = *(xunknown1 *)(unaff_x28 + 9);
  return;
}
