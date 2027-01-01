
/* WARNING: Type propagation algorithm not settling */

xunknown8 F_A84F70(int8 param_1,xunknown8 param_2,int8 param_3,xunknown8 param_4,uint4 param_5,int8 param_6)

{
  char cVar1;
  int2 iVar2;
  int2 iVar3;
  uint4 uVar4;
  bool bVar5;
  int4 iVar6;
  uint4 uVar7;
  uint4 uVar8;
  code *pcVar9;
  int8 iVar10;
  char *pcVar11;
  uint4 uVar12;
  int8 iVar13;
  int8 iVar14;
  int2 iVar15;
  int8 iVar16;
  int2 *piVar17;
  int2 *piVar18;
  xunknown8 xVar19;
  xunknown4 xVar20;
  uint4 uVar21;
  int8 iVar22;
  int8 unaff_x19;
  int8 unaff_x20;
  int8 unaff_x21;
  int8 unaff_x22;
  uint8 uVar23;
  uint4 unaff_w24;
  uint4 *puVar24;
  int4 *piVar25;
  int8 iVar26;
  int4 iVar27;
  int4 iVar28;
  uint8 uVar29;
  uint4 in_stack_00000070;
  int2 *piStack0000000000000078;
  int4 iStack0000000000000080;
  int4 iStack0000000000000090;
  xunknown4 xStack00000000000000b0;
  xunknown8 xStack00000000000000b8;
  xunknown8 xStack00000000000000c0;
  uint4 uStack00000000000000c8;
  xunknown4 xStack00000000000000cc;
  xunknown1 xStack00000000000000d0;
  xunknown4 xStack00000000000000d4;
  int2 iStack00000000000000d8;
  int2 iStack00000000000000da;
  uint2 uStack00000000000000dc;
  int2 iStack00000000000000de;
  int2 iStack00000000000000e0;
  int2 iStack00000000000000e2;
  uint2 uStack00000000000000e4;
  xunknown1 xStack00000000000000e8;
  xunknown1 xStack0000000000000108;
  xunknown8 xStack0000000000000148;
  xunknown4 xStack0000000000000150;
  xunknown2 xStack0000000000000154;
  xunknown1 xStack0000000000000156;
  xunknown2 xStack0000000000000158;
  xunknown8 xStack000000000000015c;
  int4 iStack0000000000000164;
  uint4 uStack0000000000000168;
  uint4 uStack000000000000016c;
  uint4 in_stack_00000170;
  xunknown4 in_stack_00000188;
  uint2 in_stack_00000332;
  uint2 in_stack_00000334;
  uint2 in_stack_00000336;
  int2 in_stack_00000338;
  uint2 in_stack_0000033a;
  uint2 uVar30;
  uint2 uVar31;
  uint2 uVar32;
  int2 iVar33;
  int2 aiStack_7ffffffe [1073741823];
  
  if ((*(int4 *)(param_1 + param_6 * param_3) == 3) && (*(int4 *)(unaff_x22 + 1000) == 1)) {
    unaff_w24 = 4;
    param_5 = 4;
code_r0x00011d4baee4:
    iVar33 = *(int2 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 0x30);
    uVar8 = 0;
    piVar17 = (int2 *)((int8)(int4)in_stack_00000070 * 0x2d0 + 0xac + *(int8 *)(unaff_x19 + 0xd0));
    piVar18 = aiStack_7ffffffe + 0x40000198;
    do {
      *piVar18 = iVar33 + *piVar17;
      uVar8 = uVar8 + 1 & 0xff;
      piVar17 = piVar17 + 8;
      piVar18 = piVar18 + 1;
    } while (uVar8 < param_5);
    if (unaff_w24 < 2) goto code_r0x00011d4bb988;
    iVar10 = *(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0;
    uVar30 = *(uint2 *)(iVar10 + 0xa8);
    uVar31 = *(uint2 *)(iVar10 + 0xb8);
    in_stack_0000033a = in_stack_00000334;
    if (unaff_w24 == 2) goto code_r0x00011d4bb9ac;
    uVar32 = *(uint2 *)(iVar10 + 200);
    if (unaff_w24 == 3) goto code_r0x00011d4bb9b4;
    iVar33 = *(int2 *)(iVar10 + 0xd8);
  }
  else {
    if (param_5 != 0) {
      param_5 = param_5 & 0xff;
      goto code_r0x00011d4baee4;
    }
code_r0x00011d4bb988:
    uVar30 = (uint2)*(xunknown4 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 0x38);
    uVar31 = 4;
code_r0x00011d4bb9ac:
    uVar32 = 2;
code_r0x00011d4bb9b4:
    iVar33 = 2;
  }
  piVar17 = aiStack_7ffffffe + 0x400001a0;
  iVar10 = 0;
  uVar8 = 0;
  iVar22 = unaff_x21 * 0x2d0;
  piVar18 = (int2 *)((int8)(int4)in_stack_00000070 * 0x2d0 + 0x5e + *(int8 *)(unaff_x19 + 0xd0));
  do {
    iVar3 = *piVar18;
    if ((((iVar3 != -1) && (iVar13 = (int8)iVar3 * 0x2d0, *(int4 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar13) == 1)) &&
        (*(char *)(*(int8 *)(unaff_x19 + 0xd0) + iVar13 + 0xc) != '\x01')) &&
       (((&xStack00000000000000d0)[iVar10 + -0x1c] == '\0' || (*(int4 *)(unaff_x22 + 0x2cc) != 1)))) {
      iVar13 = *(int8 *)(*(int8 *)(unaff_x19 + 0xd0) + (int8)iVar3 * 0x2d0 + 0x28);
      unaff_w24 = (uint4)*(uint1 *)(iVar13 + 0x24);
      if (*(uint1 *)(iVar13 + 0x24) != 0) {
        iVar3 = *(int2 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar22 + 0x30);
        uVar23 = 0;
        do {
          piVar17[-8] = iVar3 + *(int2 *)(iVar13 + 0xf4);
          iVar15 = *(int2 *)(iVar13 + 0xf0);
          *piVar17 = iVar15;
          uVar7 = (uint4)*(uint1 *)(iVar13 + 0x24);
          if (0 < (int4)(*(uint1 *)(iVar13 + 0x24) - 1)) {
            aiStack_7ffffffe[(int8)(int4)iVar10 + 0x400001a0] =
                 iVar15 + (int2)*(xunknown4 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar22 + 0x144);
            uVar7 = (uint4)*(uint1 *)(iVar13 + 0x24);
          }
          while( true ) {
            uVar8 = uVar8 + 1;
            uVar12 = (int4)uVar23 + 1U & 0xff;
            uVar23 = (uint8)uVar12;
            if (uVar7 <= uVar12) goto code_r0x00011d4baa04;
            if (uVar12 == 0) break;
            iVar16 = iVar13 + uVar23 * 0x10;
            iVar26 = *(int8 *)(unaff_x19 + 0xd0) + iVar22;
            iVar2 = *(int2 *)(iVar26 + 0x140);
            iVar14 = (int8)(int4)((int4)iVar10 + uVar12);
            aiStack_7ffffffe[iVar14 + 0x40000198] = (iVar3 - iVar2) + *(int2 *)(iVar16 + 0xf4);
            iVar15 = *(int2 *)(iVar16 + 0xf0);
            aiStack_7ffffffe[iVar14 + 0x400001a0] = iVar15;
            if ((int4)uVar12 < (int4)(*(uint1 *)(iVar13 + 0x24) - 1)) {
              iVar2 = *(int2 *)(iVar26 + 0x140);
              iVar15 = iVar15 + (int2)*(xunknown4 *)(iVar26 + 0x144);
            }
            aiStack_7ffffffe[iVar14 + 0x400001a0] = iVar15 + iVar2;
            uVar7 = (uint4)*(uint1 *)(iVar13 + 0x24);
          }
        } while( true );
      }
    }
code_r0x00011d4baa04:
    iVar10 = iVar10 + 1;
    piVar18 = piVar18 + 1;
    piVar17 = piVar17 + 1;
  } while (iVar10 != 4);
  if (4 < uVar8) {
    if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
      return 2;
    }
    if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar9 = (code *)func_0x00011ca368dc();
    if (pcVar9 == (code *)0x0) {
      return 2;
    }
    (*pcVar9)(xRam000000011d4bd140,0xb78,xRam000000011d4bd100,xRam000000011d4bd0f0,0xb78,xRam000000011d4bd0e8,uVar8,
              (int8)*(int2 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 4));
    return 2;
  }
  piVar25 = (int4 *)(unaff_x22 + 0x3d4);
  uVar23 = 0;
  while (iVar6 = func_0x00011daca4d0(0,aiStack_7ffffffe + 0x4000018f), iVar6 == 0) {
    while( true ) {
      uVar23 = uVar23 + 1;
      piVar25 = piVar25 + 1;
      if (uVar23 == 0) break;
      if ((*piVar25 == 1) &&
         (iVar6 = func_0x00011daca4d0(uVar23 & 0xffffffff,aiStack_7ffffffe + uVar23 * 0x3c + 0x4000018f), iVar6 != 0))
      goto code_r0x00011d4bb034;
      if (((uint4)uVar23 & 0xff) == 3) {
        if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0))
           || (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
          uVar8 = *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 0x24);
        }
        else {
          iVar10 = *(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0;
          (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xb9d,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar10 + 4),8
                   );
          uVar8 = *(uint4 *)(iVar10 + 0x24);
        }
        piVar25 = (int4 *)(unaff_x22 + 0x2b4);
        iVar10 = 0;
        iVar22 = unaff_x21 * 0x2d0;
        goto code_r0x00011d4bb0c0;
      }
    }
  }
code_r0x00011d4bb034:
  if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
    return 2;
  }
  if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
    return 2;
  }
  pcVar9 = (code *)func_0x00011ca368dc();
  if (pcVar9 == (code *)0x0) {
    return 2;
  }
  xVar19 = 0xb99;
code_r0x00011d4bb508:
  (*pcVar9)(xRam000000011d4bd108,xVar19,xRam000000011d4bd100,xRam000000011d4bd0f0,xVar19,xRam000000011d4bd0e8,iVar6);
  return 2;
code_r0x00011d4bb0c0:
  do {
    if (*piVar25 != 1) {
      if (iVar10 == 0) {
        iStack0000000000000080 = 0;
        iStack0000000000000090 = 8;
      }
      else {
        bVar5 = ((uint4)iVar10 & 0xff) != 1;
        iStack0000000000000090 = 10;
        if (bVar5) {
          iStack0000000000000090 = 0xc;
        }
        iStack0000000000000080 = 3;
        if (bVar5) {
          iStack0000000000000080 = 6;
        }
      }
      uVar7 = 0x4000 << (uint8)((uint4)iVar10 & 0x1f);
      iVar27 = 0;
      while( true ) {
        if ((uVar7 & uVar8) == 0) {
          uVar8 = iStack0000000000000090 + iVar27;
          iVar6 = func_0x00011dacaf40(uVar8,unaff_x22 + (uint8)uVar8 * 0xa0 + 0x7f8);
          if (iVar6 != 0) {
            if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
              return 2;
            }
            if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar9 = (code *)func_0x00011ca368dc();
            if (pcVar9 == (code *)0x0) {
              return 2;
            }
            xVar19 = 0xbb6;
            goto code_r0x00011d4bb508;
          }
          iVar13 = unaff_x22 + (uint8)uVar8 * 0xa0;
          xStack00000000000000c0._4_4_ = 1;
          uStack00000000000000c8 = *(uint4 *)(iVar13 + 0x808);
          xStack00000000000000cc = *(xunknown4 *)(iVar13 + 0x80c);
          iVar6 = func_0x00011daccb30(uVar8,(int8)&xStack00000000000000c0 + 4);
          uVar12 = uStack00000000000000c8;
          if (iVar6 != 0) {
            if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
              return 2;
            }
            if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar9 = (code *)func_0x00011ca368dc();
            if (pcVar9 == (code *)0x0) {
              return 2;
            }
            xVar19 = 0xbbe;
            goto code_r0x00011d4bb508;
          }
          if ((uStack00000000000000c8 & 0xfffffffd) == 1) {
            iVar6 = func_0x00011daccc80(uVar8,*(xunknown4 *)(iVar13 + 0x810));
            if (iVar6 != 0) {
              if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                return 2;
              }
              if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                return 2;
              }
              pcVar9 = (code *)func_0x00011ca368dc();
              if (pcVar9 == (code *)0x0) {
                return 2;
              }
              xVar19 = 0xbc2;
              goto code_r0x00011d4bb508;
            }
            iVar13 = unaff_x22 + (uint8)uVar8 * 0xa0 + 0x858;
            iVar6 = func_0x00011dacccc0(uVar8,0,iVar13);
            if (iVar6 != 0) {
              if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                return 2;
              }
              if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                return 2;
              }
              pcVar9 = (code *)func_0x00011ca368dc();
              if (pcVar9 == (code *)0x0) {
                return 2;
              }
              xVar19 = 0xbc6;
              goto code_r0x00011d4bb508;
            }
            func_0x00011dacccc0(uVar8,uVar12 & 0xfffffffd,iVar13);
          }
          xStack00000000000000b8._4_4_ = *(int4 *)(unaff_x22 + (uint8)uVar8 * 0xa0 + 0x820);
          xStack00000000000000b8._0_4_ = xStack00000000000000b8._4_4_ + 0x3fe;
          if (-1 < (int4)(xStack00000000000000b8._4_4_ + 0x1ffU)) {
            xStack00000000000000b8._0_4_ = xStack00000000000000b8._4_4_ + 0x1ffU;
          }
          xStack00000000000000b8._0_4_ = (uint4)xStack00000000000000b8 & 0xfffffe00;
          xStack00000000000000c0._0_4_ = 1;
          iVar6 = func_0x00011dacd320(iStack0000000000000080 + iVar27,&xStack00000000000000b8);
          if (iVar6 != 0) {
            if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
              return 2;
            }
            if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar9 = (code *)func_0x00011ca368dc();
            if (pcVar9 == (code *)0x0) {
              return 2;
            }
            xVar19 = 0xbd0;
            goto code_r0x00011d4bb508;
          }
          if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0))
             || (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
            uVar8 = *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar22 + 0x24);
          }
          else {
            iVar13 = *(int8 *)(unaff_x19 + 0xd0) + iVar22;
            (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xbd2,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar13 + 4)
                      ,uVar7);
            uVar8 = *(uint4 *)(iVar13 + 0x24);
          }
        }
        if ((uVar8 >> 9 & 1) == 0) {
          iVar6 = func_0x00011dacd170((uint8)(uint4)(iStack0000000000000080 + iVar27),
                                      unaff_x22 + (uint8)(uint4)(iStack0000000000000080 + iVar27) * 3 + 0x7d8);
          if (iVar6 != 0) {
            if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
              return 2;
            }
            if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar9 = (code *)func_0x00011ca368dc();
            if (pcVar9 == (code *)0x0) {
              return 2;
            }
            xVar19 = 0xbd8;
            goto code_r0x00011d4bb508;
          }
          if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0))
             || (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
            uVar8 = *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar22 + 0x24);
          }
          else {
            iVar13 = *(int8 *)(unaff_x19 + 0xd0) + iVar22;
            (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xbda,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar13 + 4)
                      ,0x200);
            uVar8 = *(uint4 *)(iVar13 + 0x24);
          }
        }
        if (iVar27 != 0) break;
        iVar27 = 1;
      }
    }
    iVar10 = iVar10 + 1;
    piVar25 = piVar25 + 1;
  } while (iVar10 != 3);
  piVar25 = (int4 *)(unaff_x22 + 0x2c0);
  iVar10 = 0;
  iVar22 = unaff_x21 * 0x2d0;
  do {
    uVar7 = (uint4)iVar10;
    if (*piVar25 != 1) {
      if (iVar10 == 0) {
        uVar21 = 0;
        uVar12 = 2;
      }
      else {
        bVar5 = (uVar7 & 0xff) == 1;
        uVar21 = 2;
        if (bVar5) {
          uVar21 = 1;
        }
        uVar12 = 5;
        if (!bVar5) {
          uVar12 = 8;
        }
      }
      if ((uVar8 >> 8 & 1) == 0) {
        iVar6 = func_0x00011daccf90(uVar21,unaff_x22 + (uint8)uVar21 * 0x28 + 0x760);
        if (iVar6 != 0) {
          if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar9 = (code *)func_0x00011ca368dc();
          if (pcVar9 == (code *)0x0) {
            return 2;
          }
          xVar19 = 0xbf7;
          goto code_r0x00011d4bb508;
        }
        if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0))
           || (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
          uVar8 = *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar22 + 0x24);
        }
        else {
          iVar13 = *(int8 *)(unaff_x19 + 0xd0) + iVar22;
          (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xbf9,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar13 + 4),
                    0x100);
          uVar8 = *(uint4 *)(iVar13 + 0x24);
        }
      }
      uVar4 = 0x20000 << (uint8)(uVar7 & 0x1f);
      if ((uVar4 & uVar8) == 0) {
        iVar13 = unaff_x22 + 0x10b8 + iVar10 * 0x30;
        iVar6 = func_0x00011d415c80(in_stack_00000070 & 0xffff,uVar21,2,iVar13);
        if (iVar6 != 0) {
          if ((((**(uint4 **)(unaff_x20 + 0xd8) & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) != 0)) &&
             (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
            (*pcVar9)(xRam000000011d4bd148,0xc01,xRam000000011d4bd100,xRam000000011d4bd0f0,0xc01,xRam000000011d4bd0e8,
                      (int8)*(int2 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 4));
          }
          if (iVar6 == 1) {
            pcVar11 = (char *)func_0x00011d418e50(in_stack_00000070 & 0xffff,1);
            if (pcVar11 == (char *)0x0) {
              return 1;
            }
            if (*pcVar11 != '\0') {
              return 1;
            }
            iVar10 = unaff_x22 + (int8)(int4)uVar7 * 0x30;
            func_0x00011db383d0(pcVar11,0x20,xRam000000011d4bd150,uVar21,*(xunknown2 *)(iVar10 + 0x10ca),
                                *(xunknown2 *)(iVar10 + 0x10c8));
            iVar10 = func_0x00011d418e50(in_stack_00000070 & 0xffff,0);
            if (iVar10 == 0) {
              return 1;
            }
            xVar19 = 0xc03;
          }
          else {
            if (iVar6 != 2) {
              return 1;
            }
            pcVar11 = (char *)func_0x00011d418e50(in_stack_00000070 & 0xffff,1);
            if (pcVar11 == (char *)0x0) {
              return 1;
            }
            if (*pcVar11 != '\0') {
              return 1;
            }
            func_0x00011db383d0(pcVar11,0x20,xRam000000011d4bd168);
            iVar10 = func_0x00011d418e50(in_stack_00000070 & 0xffff,0);
            if (iVar10 == 0) {
              return 1;
            }
            xVar19 = 0xc05;
          }
          func_0x00011db383d0(iVar10,0x20,xRam000000011d4bd160,xRam000000011d4bd158,xVar19);
          return 1;
        }
        func_0x00011d4161c0(in_stack_00000070 & 0xffff,iVar13,&xStack00000000000000b8);
        iVar6 = func_0x00011dacd320(uVar12,&xStack00000000000000b8);
        if (iVar6 != 0) {
          if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar9 = (code *)func_0x00011ca368dc();
          if (pcVar9 == (code *)0x0) {
            return 2;
          }
          xVar19 = 0xc19;
          goto code_r0x00011d4bb508;
        }
        if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0))
           || (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
          uVar8 = *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar22 + 0x24);
        }
        else {
          iVar13 = *(int8 *)(unaff_x19 + 0xd0) + iVar22;
          (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xc1b,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar13 + 4),
                    uVar4);
          uVar8 = *(uint4 *)(iVar13 + 0x24);
        }
      }
      if ((uVar8 >> 9 & 1) == 0) {
        iVar6 = func_0x00011dacd170(uVar12,unaff_x22 + (uint8)uVar12 * 3 + 0x7d8);
        if (iVar6 != 0) {
          if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar9 = (code *)func_0x00011ca368dc();
          if (pcVar9 == (code *)0x0) {
            return 2;
          }
          xVar19 = 0xc22;
          goto code_r0x00011d4bb508;
        }
        if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0))
           || (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
          uVar8 = *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar22 + 0x24);
        }
        else {
          iVar13 = *(int8 *)(unaff_x19 + 0xd0) + iVar22;
          (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xc23,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar13 + 4),
                    0x200);
          uVar8 = *(uint4 *)(iVar13 + 0x24);
        }
      }
    }
    iVar10 = iVar10 + 1;
    piVar25 = piVar25 + 1;
  } while (iVar10 != 3);
  if ((uVar8 >> 0x14 & 1) == 0) {
    uVar8 = **(uint4 **)(unaff_x20 + 0xd8) & 0x10;
    if (*(int4 *)(unaff_x22 + 0x2cc) == 1) {
      if (uVar8 != 0) goto code_r0x00011d4bb494;
    }
    else {
      uVar7 = (*(int4 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 0x30) +
               ((uint4)uVar30 - (uint4)in_stack_0000033a) >> 1 & 0x7fff) + 1 & 0xfffe;
      uVar12 = (uint4)in_stack_0000033a;
      if (unaff_w24 < 3) {
        _xStack00000000000000d0 = 0;
        if (unaff_w24 == 1) {
          iStack00000000000000e2 = 0;
          _xStack00000000000000d4 = 0;
          iStack00000000000000de = 0;
          iStack00000000000000e0 = 0;
          uStack00000000000000dc = uVar30;
        }
        else {
          if (unaff_w24 != 2) goto code_r0x00011d4bb3c8;
          iVar27 = uVar30 - uVar7;
          iVar6 = iVar27 + 3;
          iVar27 = iVar27 + 6;
          if (-1 < iVar6) {
            iVar27 = iVar6;
          }
          iVar6 = (iVar27 >> 2 & 0x3fffU) * 4;
          uStack00000000000000dc = (uint2)iVar6;
          iVar6 = ((uint4)in_stack_00000332 - (uint4)in_stack_0000033a) + iVar6;
          xStack00000000000000d4 = iVar6 * 0x10000;
          iStack00000000000000de = uVar31 - (int2)iVar6;
          _iStack00000000000000d8 = 0;
          iStack00000000000000e0 = 0;
          iStack00000000000000e2 = 0;
        }
      }
      else {
        _xStack00000000000000d0 = 1;
        if (unaff_w24 == 3) {
          iVar27 = uVar30 - uVar7;
          iVar6 = iVar27 + 3;
          iVar27 = iVar27 + 6;
          if (-1 < iVar6) {
            iVar27 = iVar6;
          }
          iVar28 = (iVar27 >> 2 & 0x3fffU) * 4;
          uVar7 = (in_stack_00000332 - uVar12) + iVar28;
          xStack00000000000000d4 = uVar7 * 0x10000;
          iVar27 = (uint4)uVar31 - (uVar7 & 0xffff);
          iVar6 = iVar27 + 3;
          iVar27 = iVar27 + 6;
          if (-1 < iVar6) {
            iVar27 = iVar6;
          }
          iStack00000000000000de = (int2)(iVar27 >> 2) * 4;
          iStack00000000000000d8 = (in_stack_0000033a - in_stack_00000336) + iStack00000000000000de;
          iStack00000000000000e0 = uVar32 - iStack00000000000000d8;
          iStack00000000000000da = 0;
          iStack00000000000000e2 = 0;
          uStack00000000000000dc = (uint2)iVar28;
        }
        else {
code_r0x00011d4bb3c8:
          if (unaff_w24 == 4) {
            iVar27 = uVar30 - uVar7;
            iVar6 = iVar27 + 3;
            iVar27 = iVar27 + 6;
            if (-1 < iVar6) {
              iVar27 = iVar6;
            }
            iVar28 = (iVar27 >> 2 & 0x3fffU) * 4;
            uVar7 = (in_stack_00000332 - uVar12) + iVar28;
            xStack00000000000000d4 = uVar7 * 0x10000;
            iVar27 = (uint4)uVar31 - (uVar7 & 0xffff);
            iVar6 = iVar27 + 3;
            iVar27 = iVar27 + 6;
            if (-1 < iVar6) {
              iVar27 = iVar6;
            }
            iVar6 = (iVar27 >> 2 & 0x3fffU) * 4;
            iStack00000000000000de = (int2)iVar6;
            uVar7 = (uVar12 - in_stack_00000336) + iVar6;
            iStack00000000000000d8 = (int2)uVar7;
            iVar27 = (uint4)uVar32 - (uVar7 & 0xffff);
            iVar6 = iVar27 + 3;
            iVar27 = iVar27 + 6;
            if (-1 < iVar6) {
              iVar27 = iVar6;
            }
            iStack00000000000000e0 = (int2)(iVar27 >> 2) * 4;
            iStack00000000000000da = (in_stack_00000336 - in_stack_00000338) + iStack00000000000000e0;
            iStack00000000000000e2 = iVar33 - iStack00000000000000da;
            uStack00000000000000dc = (uint2)iVar28;
          }
        }
      }
      uStack00000000000000e4 = *(uint2 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 0x3c) >> 1;
      if (uVar8 != 0) {
code_r0x00011d4bb494:
        if (((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0) &&
           (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
          (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xc67,xRam000000011d4bd0e8,
                    (int8)*(int2 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 4),0x100000);
        }
      }
      uVar8 = *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 0x24);
      if ((uVar8 >> 0x14 & 1) != 0) goto joined_r0x00011d4bcbf0;
    }
    iVar6 = func_0x00011dacd440(&xStack00000000000000d0);
    if (iVar6 != 0) {
      if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar9 = (code *)func_0x00011ca368dc();
      if (pcVar9 == (code *)0x0) {
        return 2;
      }
      xVar19 = 0xc71;
      goto code_r0x00011d4bb508;
    }
    if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar8 = *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 0x24);
    }
    else {
      iVar10 = *(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0;
      (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xc73,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar10 + 4),
                0x100000);
      uVar8 = *(uint4 *)(iVar10 + 0x24);
    }
  }
joined_r0x00011d4bcbf0:
  if ((uVar8 >> 2 & 1) == 0) {
    iVar6 = func_0x00011dac8750(unaff_x22 + 1000);
    if (iVar6 != 0) {
      if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar9 = (code *)func_0x00011ca368dc();
      if (pcVar9 == (code *)0x0) {
        return 2;
      }
      xVar19 = 0xc7b;
      goto code_r0x00011d4bb508;
    }
    if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0)) ||
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
      uVar8 = *(uint4 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 0x24);
    }
    else {
      iVar10 = *(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0;
      (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xc7d,xRam000000011d4bd0e8,(int8)*(int2 *)(iVar10 + 4),4);
      uVar8 = *(uint4 *)(iVar10 + 0x24);
    }
  }
  if ((uVar8 >> 6 & 1) == 0) {
    if (*(int4 *)(unaff_x22 + 1000) == 1) {
      uVar23 = 0;
      iVar10 = *(int8 *)(unaff_x19 + 0xd0);
      while( true ) {
        uVar8 = func_0x00011d4b8710(in_stack_00000070 & 0xffff);
        uVar7 = (uint4)uVar23;
        if ((uVar8 & 0xff) <= uVar7) break;
        uVar29 = (uint8)(uVar7 * 4);
        iVar22 = *(int8 *)(unaff_x19 + 0xd0);
        piVar17 = (int2 *)((int8)(int4)in_stack_00000070 * 0x2d0 + 0x5e + iVar10);
        do {
          uVar8 = (int4)uVar29 + 2;
          do {
            iVar16 = iVar22 + (int8)*piVar17 * 0x2d0;
            iVar13 = *(int8 *)(iVar16 + 0x28) + uVar23 * 0x10;
            iStack0000000000000164 = *(int4 *)(iVar16 + 0x30) + (uint4)*(uint2 *)(iVar13 + 0xf4);
            uStack0000000000000168 = *(uint4 *)(iVar16 + 0x34);
            in_stack_00000170 = *(uint2 *)(iVar13 + 0xf2) + 1 >> 1;
            uStack000000000000016c = (uint4)*(uint2 *)(iVar13 + 0xf0);
            iVar13 = unaff_x22 + (-(uVar29 >> 0x1f) & 0xffffffe000000000 | uVar29 << 5);
            xStack0000000000000148._0_4_ = *(xunknown4 *)(iVar13 + 0x648);
            xStack0000000000000148._4_4_ = *(xunknown4 *)(iVar13 + 0x64c);
            xStack0000000000000150 = *(xunknown4 *)(iVar13 + 0x650);
            xStack0000000000000154 = *(xunknown2 *)(iVar13 + 0x654);
            xStack0000000000000156 = *(xunknown1 *)(iVar13 + 0x656);
            xStack0000000000000158 = *(xunknown2 *)(iVar13 + 0x658);
            in_stack_00000188 = *(xunknown4 *)(iVar13 + 0x664);
            xStack000000000000015c = *(xunknown8 *)(iVar13 + 0x65c);
            iVar6 = func_0x00011dacc3e0(uVar29,&xStack0000000000000148);
            if (iVar6 != 0) {
              if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                return 2;
              }
              if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                return 2;
              }
              pcVar9 = (code *)func_0x00011ca368dc();
              if (pcVar9 == (code *)0x0) {
                return 2;
              }
              xVar19 = 0xca5;
              goto code_r0x00011d4bb508;
            }
            uVar12 = (int4)uVar29 + 1;
            uVar29 = (uint8)uVar12;
          } while (uVar8 != uVar12);
          piVar17 = piVar17 + 1;
        } while (uVar7 * 4 + 4 != uVar8);
        uVar23 = (uint8)(uVar7 + 1 & 0xff);
      }
    }
    else {
      iVar10 = 0;
      piStack0000000000000078 = (int2 *)((int8)(int4)in_stack_00000070 * 0x2d0 + 0x5e + *(int8 *)(unaff_x19 + 0xd0));
      uVar8 = 0;
      do {
        if (*piStack0000000000000078 != -1) {
          iVar16 = *(int8 *)(unaff_x19 + 0xd0);
          iVar13 = (int8)*piStack0000000000000078 * 0x2d0;
          iVar22 = iVar16 + iVar13;
          if ((*(int4 *)(iVar16 + iVar13) == 1) && (*(char *)(iVar22 + 0xc) != '\x01')) {
            iVar26 = *(int8 *)(iVar22 + 0x28);
            if (*(char *)(iVar26 + 0x24) != '\0') {
              uVar23 = 0;
              iVar27 = uVar8 + 1;
              do {
                iVar28 = (int4)uVar23;
                if (iVar28 == 0) {
                  iStack0000000000000164 = *(int4 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar13 + 0x30);
                }
                else {
                  iStack0000000000000164 = *(int4 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 0x13c);
                }
                uStack0000000000000168 = *(uint4 *)(iVar22 + 0x34) >> 1;
                iVar14 = iVar26 + uVar23 * 0x10;
                in_stack_00000170 = *(uint2 *)(iVar14 + 0xf2) + 1 >> 1;
                uStack000000000000016c = (uint4)*(uint2 *)(iVar14 + 0xf0);
                uVar7 = iVar28 + (int4)iVar10;
                uVar12 = uVar7 * 2;
                uVar8 = uVar12 + 1;
                if (7 < (int4)uVar8) {
                  if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                    return 4;
                  }
                  if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                    return 4;
                  }
                  pcVar9 = (code *)func_0x00011ca368dc();
                  if (pcVar9 == (code *)0x0) {
                    return 4;
                  }
                  xVar19 = 0xcc9;
                  iVar16 = iVar16 + unaff_x21 * 0x2d0;
                  iVar10 = (int8)*(int2 *)(iVar16 + 4);
                  xVar20 = *(xunknown4 *)(iVar16 + 0x7c);
                  goto code_r0x00011d4bc8e8;
                }
                iVar14 = unaff_x22 +
                         (-(uint8)((uVar7 & 0x7fffffff) >> 0x1e) & 0xffffffe000000000 | (uint8)uVar12 << 5);
                xStack0000000000000148._0_4_ = *(xunknown4 *)(iVar14 + 0x648);
                xStack0000000000000148._4_4_ = *(xunknown4 *)(iVar14 + 0x64c);
                xStack0000000000000150 = *(xunknown4 *)(iVar14 + 0x650);
                xStack0000000000000154 = *(xunknown2 *)(iVar14 + 0x654);
                xStack0000000000000156 = *(xunknown1 *)(iVar14 + 0x656);
                xStack0000000000000158 = *(xunknown2 *)(iVar14 + 0x658);
                xStack000000000000015c = *(xunknown8 *)(iVar14 + 0x65c);
                in_stack_00000188 = *(xunknown4 *)(iVar14 + 0x664);
                iVar6 = func_0x00011dacc3e0((uint8)uVar12,&xStack0000000000000148);
                if (iVar6 != 0) {
                  if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                    return 2;
                  }
                  if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                    return 2;
                  }
                  pcVar9 = (code *)func_0x00011ca368dc();
                  if (pcVar9 == (code *)0x0) {
                    return 2;
                  }
                  xVar19 = 0xcd9;
                  goto code_r0x00011d4bb508;
                }
                xStack0000000000000148._0_4_ = *(xunknown4 *)(iVar14 + 0x668);
                xStack0000000000000148._4_4_ = *(xunknown4 *)(iVar14 + 0x66c);
                xStack0000000000000150 = *(xunknown4 *)(iVar14 + 0x670);
                xStack0000000000000154 = *(xunknown2 *)(iVar14 + 0x674);
                xStack0000000000000156 = *(xunknown1 *)(iVar14 + 0x676);
                iVar14 = unaff_x22 + (-(uint8)(uVar8 >> 0x1f) & 0xffffffe000000000 | (uint8)uVar8 << 5);
                xStack0000000000000158 = *(xunknown2 *)(iVar14 + 0x658);
                in_stack_00000188 = *(xunknown4 *)(iVar14 + 0x664);
                xStack000000000000015c = *(xunknown8 *)(iVar14 + 0x65c);
                iVar6 = func_0x00011dacc3e0((uint8)uVar8,&xStack0000000000000148);
                if (iVar6 != 0) {
                  if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                    return 2;
                  }
                  if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                    return 2;
                  }
                  pcVar9 = (code *)func_0x00011ca368dc();
                  if (pcVar9 == (code *)0x0) {
                    return 2;
                  }
                  xVar19 = 0xce7;
                  goto code_r0x00011d4bb508;
                }
                uVar8 = iVar28 + iVar27 & 0xff;
                uVar7 = iVar28 + 1U & 0xff;
                uVar23 = (uint8)uVar7;
              } while (uVar7 < *(uint1 *)(iVar26 + 0x24));
            }
            if (4 < uVar8) {
              if ((((**(uint4 **)(unaff_x20 + 0xd8) & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) != 0))
                 && (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
                iVar22 = *(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0;
                iVar10 = (int8)*(int2 *)(iVar22 + 4);
                xVar19 = 0xcec;
                xVar20 = *(xunknown4 *)(iVar22 + 0x7c);
code_r0x00011d4bc8e8:
                (*pcVar9)(xRam000000011d4bd170,xVar19,xRam000000011d4bd100,xRam000000011d4bd0f0,xVar19,
                          xRam000000011d4bd0e8,iVar10,xVar20);
              }
              return 4;
            }
          }
        }
        iVar10 = iVar10 + 1;
        piStack0000000000000078 = piStack0000000000000078 + 1;
      } while (iVar10 != 4);
    }
    if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xcf5,xRam000000011d4bd0e8,
                (int8)*(int2 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 4),0x40);
    }
  }
  iVar10 = *(int8 *)(unaff_x19 + 0xd0);
  if (*(int4 *)(iRam000000011d4bd178 + (uint8)*(uint2 *)(iVar10 + unaff_x21 * 0x2d0 + 0x50) * 0x2e0 + 0x2b8) == 0) {
    func_0x00011ca3625c(&xStack0000000000000108,0,0x40);
    func_0x00011ca3625c(&xStack00000000000000e8,0,0x20);
    piVar18 = (int2 *)((int8)(int4)in_stack_00000070 * 0x2d0 + 0x5e + iVar10);
    iVar10 = 0;
    piVar17 = piVar18;
    do {
      if (((*piVar17 != -1) &&
          (iVar13 = (int8)*piVar17 * 0x2d0, iVar22 = *(int8 *)(unaff_x19 + 0xd0) + iVar13,
          *(int4 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar13) == 1)) &&
         ((*(char *)(iVar22 + 0xc) != '\x01' && (cVar1 = *(char *)(*(int8 *)(iVar22 + 0x28) + 0x24), cVar1 != '\0'))))
      {
        iVar6 = (int4)iVar10 * 2;
        do {
          *(xunknown4 *)(&xStack00000000000000e8 + (int8)iVar6 * 4) = 1;
          *(xunknown4 *)(&xStack00000000000000e8 + (int8)(iVar6 + 1) * 4) = 1;
          iVar6 = iVar6 + 2;
        } while (((int4)iVar10 + 1 + (uint4)(uint1)(cVar1 - 1)) * 2 != iVar6);
      }
      iVar10 = iVar10 + 1;
      piVar17 = piVar17 + 1;
    } while (iVar10 != 4);
    iVar6 = func_0x00011dac8480(&xStack00000000000000e8);
    if (iVar6 == 0xe000005) {
      if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
         (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
        (*pcVar9)(xRam000000011d4bd180,xRam000000011d4bd0f0,0xd10,xRam000000011d4bd0e8);
      }
    }
    else if (iVar6 != 0) {
      if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar9 = (code *)func_0x00011ca368dc();
      if (pcVar9 == (code *)0x0) {
        return 2;
      }
      xVar19 = 0xd13;
      goto code_r0x00011d4bb508;
    }
    iVar10 = 0;
    do {
      iVar33 = *piVar18;
      if (iVar33 != -1) {
        iVar16 = *(int8 *)(unaff_x19 + 0xd0);
        iVar13 = (int8)(int4)iVar33 * 0x2d0;
        iVar22 = iVar16 + iVar13;
        if (((*(int4 *)(iVar16 + iVar13) == 1) && (*(char *)(iVar22 + 0xc) != '\x01')) &&
           (iVar22 = *(int8 *)(iVar22 + 0x28), *(char *)(iVar22 + 0x24) != '\0')) {
          uVar8 = 0;
          do {
            iVar6 = (uVar8 + (int4)iVar10) * 2;
            piVar17 = (int2 *)((int8)(int4)iVar33 * 0x2d0 + 0x5a + iVar16);
            do {
              if ((*piVar17 != -1) &&
                 (iVar13 = (int8)*piVar17 * 0x2d0, *(int4 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar13) == 3)) {
                iVar27 = *(int4 *)(*(int8 *)(unaff_x19 + 0xd0) + iVar13 + 8);
                if (iVar27 == 0) {
                  *(xunknown4 *)(&xStack0000000000000108 + (int8)iVar6 * 4) = 1;
                  *(xunknown4 *)(&xStack0000000000000108 + (int8)(iVar6 + 1) * 4) = 1;
                }
                else {
                  if (iVar27 != 1) {
                    return 2;
                  }
                  *(xunknown4 *)(&xStack0000000000000108 + ((int8)iVar6 + 8) * 4) = 1;
                  *(xunknown4 *)(&xStack0000000000000108 + ((int8)(iVar6 + 1) + 8) * 4) = 1;
                }
              }
              piVar17 = piVar17 + 1;
            } while ((int2 *)(iVar16 + 0x66 + (int8)(int4)iVar33 * 0x2d0) != piVar17);
            uVar8 = uVar8 + 1 & 0xff;
          } while (uVar8 < *(uint1 *)(iVar22 + 0x24));
        }
      }
      iVar10 = iVar10 + 1;
      piVar18 = piVar18 + 1;
    } while (iVar10 != 4);
    iVar6 = func_0x00011dac8560(&xStack0000000000000108);
    if (iVar6 == 0xe000005) {
      puVar24 = *(uint4 **)(unaff_x20 + 0xd8);
      uVar8 = *puVar24;
      if ((uVar8 >> 3 & 1) != 0) {
        if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) == 0) goto code_r0x00011d4bb768;
        pcVar9 = (code *)func_0x00011ca368dc();
        if (pcVar9 != (code *)0x0) {
          (*pcVar9)(xRam000000011d4bd188,xRam000000011d4bd0f0,0xd3b,xRam000000011d4bd0e8);
        }
        uVar8 = *puVar24;
      }
    }
    else {
      uVar8 = **(uint4 **)(unaff_x20 + 0xd8);
      if (iVar6 != 0) {
        if ((((uVar8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0)) ||
           (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
          return 2;
        }
        xVar19 = 0xd3e;
        goto code_r0x00011d4bb508;
      }
    }
    if ((((uVar8 >> 4 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d4bd190,xRam000000011d4bd0f0,0xd41,xRam000000011d4bd0e8,
                (int8)*(int2 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 4));
    }
  }
code_r0x00011d4bb768:
  if (*(int4 *)(unaff_x22 + 1000) == 1) {
    iVar10 = *(int8 *)(unaff_x19 + 0xd0);
    for (uVar8 = 0; uVar7 = func_0x00011d4b8710(in_stack_00000070 & 0xffff), uVar8 < (uVar7 & 0xff);
        uVar8 = uVar8 + 1 & 0xff) {
      iVar27 = uVar8 << 2;
      iVar13 = *(int8 *)(unaff_x19 + 0xd0);
      iVar22 = iVar13 + unaff_x21 * 0x2d0;
      piVar17 = (int2 *)((int8)(int4)in_stack_00000070 * 0x2d0 + 0x5e + iVar10);
      do {
        iVar28 = iVar27 + 2;
        do {
          iVar16 = *(int8 *)(iVar13 + (int8)*piVar17 * 0x2d0 + 0x28);
          if ((*(uint4 *)(iVar22 + 0x24) >> 7 & 1) == 0) {
            iVar6 = func_0x00011dacc650(iVar27,unaff_x22 + (int8)iVar27 * 3 + 0x748);
            if (iVar6 != 0) {
              if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                return 2;
              }
              if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                return 2;
              }
              pcVar9 = (code *)func_0x00011ca368dc();
              if (pcVar9 == (code *)0x0) {
                return 2;
              }
              xVar19 = 0xd5e;
              goto code_r0x00011d4bb508;
            }
            if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) != 0) &&
                ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
               (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
              (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xd5f,xRam000000011d4bd0e8,
                        (int8)*(int2 *)(iVar22 + 4),0x80);
            }
          }
          iVar26 = *(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0;
          if (*(int4 *)(iRam000000011d4bd178 + (uint8)*(uint2 *)(iVar26 + 0x50) * 0x2e0 + 0x2b8) == 0) {
            xStack00000000000000b0 = (uint4)*(uint2 *)(iVar16 + 4) * 2;
            iVar6 = func_0x00011dacc950(iVar27,&xStack00000000000000b0);
            if (iVar6 != 0) {
              if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                return 2;
              }
              if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                return 2;
              }
              pcVar9 = (code *)func_0x00011ca368dc();
              if (pcVar9 == (code *)0x0) {
                return 2;
              }
              xVar19 = 0xd6c;
              goto code_r0x00011d4bb508;
            }
            if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) != 0) &&
                ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
               (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
              (*pcVar9)(xRam000000011d4bd190,xRam000000011d4bd0f0,0xd72,xRam000000011d4bd0e8,
                        (int8)*(int2 *)(iVar26 + 4));
            }
          }
          iVar27 = iVar27 + 1;
        } while (iVar28 != iVar27);
        piVar17 = piVar17 + 1;
      } while ((int2 *)(iVar10 + 0x62 + (int8)(int4)in_stack_00000070 * 0x2d0) != piVar17);
    }
  }
  else {
    iVar10 = 0;
    piStack0000000000000078 = (int2 *)((int8)(int4)in_stack_00000070 * 0x2d0 + 0x5e + *(int8 *)(unaff_x19 + 0xd0));
    do {
      if (*piStack0000000000000078 != -1) {
        iVar13 = *(int8 *)(unaff_x19 + 0xd0);
        iVar16 = (int8)*piStack0000000000000078 * 0x2d0;
        iVar22 = iVar13 + iVar16;
        if (((*(int4 *)(iVar13 + iVar16) == 1) && (*(char *)(iVar22 + 0xc) != '\x01')) &&
           (iVar22 = *(int8 *)(iVar22 + 0x28), *(char *)(iVar22 + 0x24) != '\0')) {
          iVar28 = (int4)iVar10 * 2;
          iVar27 = iVar28 + 1;
          uVar8 = 0;
          iVar13 = iVar13 + unaff_x21 * 0x2d0;
          while( true ) {
            if ((*(uint4 *)(iVar13 + 0x24) >> 7 & 1) == 0) {
              iVar6 = func_0x00011dacc650(iVar28,unaff_x22 + (int8)iVar28 * 3 + 0x748);
              if (iVar6 != 0) {
                if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar9 = (code *)func_0x00011ca368dc();
                if (pcVar9 == (code *)0x0) {
                  return 2;
                }
                xVar19 = 0xd8d;
                goto code_r0x00011d4bb508;
              }
              iVar6 = func_0x00011dacc650(iVar27,unaff_x22 + (int8)iVar27 * 3 + 0x748);
              if (iVar6 != 0) {
                if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar9 = (code *)func_0x00011ca368dc();
                if (pcVar9 == (code *)0x0) {
                  return 2;
                }
                xVar19 = 0xd91;
                goto code_r0x00011d4bb508;
              }
              if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) != 0) &&
                  ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
                 (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
                (*pcVar9)(xRam000000011d4bd110,xRam000000011d4bd0f0,0xd93,xRam000000011d4bd0e8,
                          (int8)*(int2 *)(iVar13 + 4),0x80);
              }
            }
            iVar16 = *(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0;
            if (*(int4 *)(iRam000000011d4bd178 + (uint8)*(uint2 *)(iVar16 + 0x50) * 0x2e0 + 0x2b8) == 0) {
              xStack00000000000000b0 = (uint4)*(uint2 *)(iVar22 + 4) * 2;
              iVar6 = func_0x00011dacc950(iVar28,&xStack00000000000000b0);
              if (iVar6 != 0) {
                if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar9 = (code *)func_0x00011ca368dc();
                if (pcVar9 == (code *)0x0) {
                  return 2;
                }
                xVar19 = 0xda0;
                goto code_r0x00011d4bb508;
              }
              iVar6 = func_0x00011dacc950(iVar27,&xStack00000000000000b0);
              if (iVar6 != 0) {
                if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                  return 2;
                }
                if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                  return 2;
                }
                pcVar9 = (code *)func_0x00011ca368dc();
                if (pcVar9 == (code *)0x0) {
                  return 2;
                }
                xVar19 = 0xda4;
                goto code_r0x00011d4bb508;
              }
              if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 4 & 1) != 0) &&
                  ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
                 (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
                (*pcVar9)(xRam000000011d4bd190,xRam000000011d4bd0f0,0xdad,xRam000000011d4bd0e8,
                          (int8)*(int2 *)(iVar16 + 4));
              }
            }
            uVar8 = uVar8 + 1 & 0xff;
            if (*(uint1 *)(iVar22 + 0x24) <= uVar8) break;
            iVar28 = (uVar8 + (int4)iVar10) * 2;
            iVar27 = iVar28 + 1;
            if (7 < iVar27) {
              if ((**(uint4 **)(unaff_x20 + 0xd8) & 1) == 0) {
                return 4;
              }
              if ((*(uint2 *)*pxRam000000011d4bd0e0 >> 2 & 1) == 0) {
                return 4;
              }
              pcVar9 = (code *)func_0x00011ca368dc();
              if (pcVar9 == (code *)0x0) {
                return 4;
              }
              iVar22 = *(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0;
              iVar10 = (int8)*(int2 *)(iVar22 + 4);
              xVar19 = 0xd85;
              xVar20 = *(xunknown4 *)(iVar22 + 0x7c);
              goto code_r0x00011d4bc8e8;
            }
          }
        }
      }
      iVar10 = iVar10 + 1;
      piStack0000000000000078 = piStack0000000000000078 + 1;
    } while (iVar10 != 4);
  }
  if ((((**(uint4 **)(unaff_x20 + 0xd8) >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4bd0e0 >> 3 & 1) != 0)) &&
     (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
    (*pcVar9)(xRam000000011d4bd198,xRam000000011d4bd0f0,0xdb7,xRam000000011d4bd0e8,
              (int8)*(int2 *)(*(int8 *)(unaff_x19 + 0xd0) + unaff_x21 * 0x2d0 + 4));
  }
  return 0;
}
