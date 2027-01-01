
/* WARNING: Type propagation algorithm not settling */

xunknown8 F_A30730(int2 param_1,char *param_2)

{
  int8 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  int2 iVar5;
  uint4 uVar6;
  uint4 uVar7;
  int4 iVar8;
  uint4 uVar9;
  int8 iVar10;
  int8 iVar11;
  int8 iVar12;
  xunknown8 xVar13;
  code *pcVar14;
  int8 iVar15;
  uint2 *puVar16;
  int8 iVar17;
  char *pcVar18;
  uint8 uVar19;
  int8 iVar20;
  xunknown4 xVar21;
  int8 iVar22;
  uint8 uVar23;
  uint4 uVar24;
  int8 iVar25;
  float8 fVar26;
  uint4 uStack_cc;
  xunknown1 xStack_85;
  uint1 uStack_84;
  char cStack_83;
  xunknown8 *pxStack_80;
  uint4 auStack_78 [3];
  xunknown1 xStack_6c;
  xunknown4 xStack_68;
  int4 iStack_64;
  uint4 uStack_60;
  uint4 uStack_5c;
  uint2 uStack_54;
  uint2 uStack_52;
  xunknown4 xStack_50;
  xunknown4 xStack_4c;
  xunknown4 xStack_48;
  xunknown4 xStack_44;
  xunknown1 xStack_40;
  xunknown4 xStack_3c;
  xunknown4 xStack_38;
  xunknown1 xStack_34;
  xunknown4 xStack_30;
  int4 iStack_2c;
  uint4 uStack_28;
  uint4 uStack_24;
  xunknown2 xStack_1c;
  uint2 uStack_1a;
  xunknown2 xStack_18;
  xunknown2 xStack_16;
  xunknown2 xStack_14;
  xunknown2 xStack_12;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  xunknown1 xStack_8;
  xunknown4 xStack_4;
  
  pxStack_80 = (xunknown8 *)0x0;
  auStack_78[0] = 0;
  auStack_78[1] = 1;
  iStack_64 = 5;
  iStack_2c = 5;
  iVar10 = (int8)(int4)param_1;
  iVar11 = iRam000000011d467720 + iVar10 * 0x2d0;
  uVar3 = *(uint4 *)(iVar11 + 8);
  if ((*(char *)(iVar11 + 0x124) == '\x02' && (uVar3 & 0xff) == 1) && (*(int2 *)(iVar11 + 0x138) == 0x303)) {
    *param_2 = '\0';
    goto code_r0x00011d466920;
  }
  *param_2 = '\x01';
  iVar15 = iRam000000011d467720;
  uVar3 = uVar3 & 0xff;
  iVar20 = (int8)(int4)uVar3;
  iVar11 = iRam000000011d467748 + iVar20 * 0x18;
  iVar22 = (uint8)uVar3 * 0x18;
  iVar25 = iRam000000011d467720 + iVar10 * 0x2d0;
  iVar5 = *(int2 *)(iVar25 + 0x52);
  iVar12 = *(int8 *)(iRam000000011d467720 + (int8)iVar5 * 0x2d0 + 0x28);
  *(xunknown8 *)(iRam000000011d467748 + iVar20 * 0x18) = *(xunknown8 *)(iVar12 + 8);
  *(xunknown8 *)(iVar11 + 8) = *(xunknown8 *)(iVar12 + 0x10);
  xVar13 = func_0x00011d496dc0(0,(int8)iVar5,0,0,iRam000000011d4677d8 + iVar22);
  if ((int4)xVar13 == 0) {
    iVar11 = (uint8)uVar3 * 0x10;
    xVar13 = func_0x00011d496dc0(4,*(xunknown2 *)(iVar25 + 0x52),0,*(xunknown1 *)(iVar25 + 0x139),
                                 iRam000000011d467728 + iVar11);
    if ((int4)xVar13 == 0) {
      iVar5 = *(int2 *)(iVar25 + 0x5a);
      if ((((iVar5 != -1) && (iVar12 = (int8)(int4)iVar5 * 0x2d0, *(int4 *)(iVar15 + iVar12) == 1)) &&
          (*(char *)(iVar15 + iVar12 + 0xc) != '\x01')) &&
         (((xVar13 = func_0x00011d496dc0(1,(int8)iVar5,0,*(xunknown1 *)(iVar25 + 0x139),iRam000000011d467730 + iVar22)
           , (int4)xVar13 != 0 ||
           (xVar13 = func_0x00011d496dc0(1,*(xunknown2 *)(iVar25 + 0x5a),0,0,iRam000000011d467738 + iVar22),
           (int4)xVar13 != 0)) ||
          (xVar13 = func_0x00011d496dc0(5,*(xunknown2 *)(iVar25 + 0x5a),0,*(xunknown1 *)(iVar25 + 0x139),
                                        iRam000000011d467740 + iVar11), (int4)xVar13 != 0)))) {
        return xVar13;
      }
      if (*param_2 != '\0') {
        func_0x00011d462a90(param_1,&xStack_85);
        uStack_cc = (uint4)(uStack_84 != 0xff);
        if (cStack_83 == -1) {
          if (uStack_84 == 0xff) goto code_r0x00011d466920;
        }
        else {
          auStack_78[(int4)uStack_cc] = 1;
          uStack_cc = (uStack_84 != 0xff) + 1;
        }
        uVar23 = 0;
        uVar24 = 0;
        iVar15 = iVar10 * 0x2d0;
        iVar11 = iRam000000011d467720 + iVar15;
        iVar12 = iVar20 * 0x18;
        do {
          uVar4 = auStack_78[uVar23];
          xVar21 = (xunknown4)uVar23;
          if (uVar4 == 0) {
            uVar7 = (uint4)(char)uStack_84;
            if (uStack_84 != 0) {
              if (uStack_84 != 2) goto code_r0x00011d466a54;
              goto code_r0x00011d466c3c;
            }
            uVar7 = 0;
            uVar24 = 0;
          }
          else {
            uVar7 = (uint4)cStack_83;
            if ((cStack_83 == '\x01') || (cStack_83 == '\x03')) {
code_r0x00011d466c3c:
              uVar24 = uVar7;
            }
            else {
code_r0x00011d466a54:
              uVar7 = uVar24 & 0xff;
            }
          }
          puVar16 = *(uint2 **)(iRam000000011d467720 + (int8)*(int2 *)(iVar11 + 0x52) * 0x2d0 + 0x28);
          iStack_64 = *(int4 *)(puVar16 + 0x14);
          if (iStack_64 != 5) {
            xStack_6c = 0;
            auStack_78[2] = 2;
            xStack_50 = 0;
            uVar2 = *(uint4 *)(puVar16 + 0x10) & 0xff0fffff;
            if (uVar2 == 0x2224) {
code_r0x00011d466f14:
              xStack_68 = 2;
              uStack_54 = *puVar16;
              if (uVar4 != 1) goto code_r0x00011d466aec;
code_r0x00011d466f38:
              uStack_52 = puVar16[1];
              uVar2 = *(uint4 *)(puVar16 + 0x10);
              if (!(((uVar2 & 0xff0fefff) != 0x214 && (uVar2 & 0xff0fffff) != 0x51214) &&
                   (uVar2 & 0xff0effff) != 0x2214)) {
                uStack_52 = uStack_52 >> 1;
              }
            }
            else {
              if (uVar2 < 0x2225) {
                if (uVar2 != 0x1214) {
                  if (uVar2 < 0x1215) {
                    if (((uVar2 == 0x224) || (uVar2 == 0x334)) || (uVar2 == 0x214)) {
                      xStack_68 = 0;
                    }
                    goto code_r0x00011d466ad0;
                  }
                  if (uVar2 != 0x1334) {
                    if (uVar2 == 0x2214) goto code_r0x00011d466f14;
                    if (uVar2 != 0x1224) goto code_r0x00011d466ad0;
                  }
                }
                xStack_68 = 1;
              }
              else if (uVar2 == 0x12334) {
code_r0x00011d46713c:
                xStack_68 = 10;
              }
              else if (uVar2 < 0x12335) {
                if ((uVar2 == 0x12214) || (uVar2 == 0x12224)) goto code_r0x00011d46713c;
                if (uVar2 == 0x2334) goto code_r0x00011d466f14;
              }
              else if (((uVar2 == 0x51224) || (uVar2 == 0x51334)) || (uVar2 == 0x51214)) {
                xStack_68 = 9;
              }
code_r0x00011d466ad0:
              uStack_54 = *puVar16;
              if (uVar4 == 1) goto code_r0x00011d466f38;
code_r0x00011d466aec:
              uStack_52 = puVar16[1];
            }
            xStack_40 = 0;
            xStack_44 = 0;
            xStack_4c = 0;
            uStack_60 = (uint4)puVar16[2];
            uStack_5c = (uint4)*puVar16;
            xStack_48 = 0;
            xStack_3c = 2;
            if (1 < uStack_84) {
              xStack_3c = 3;
            }
            if (*(int4 *)(puVar16 + 0x14) == 5) goto code_r0x00011d466c48;
            iVar22 = iVar20 * 3 + (uint8)uVar4;
            xVar13 = *(xunknown8 *)(iRam000000011d467748 + iVar22 * 8);
            iVar8 = func_0x00011ca36adc(0x33,uVar7,xVar13,&pxStack_80,0,0,auStack_78 + 2);
            if (iVar8 == 0) goto code_r0x00011d466b60;
            if ((((*puRam000000011d467750 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467758 >> 2 & 1) != 0)) &&
               (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
              (*pcVar14)(xRam000000011d467778,0xfa2,xRam000000011d467770,xRam000000011d467768,0xfa2,
                         xRam000000011d467760,iVar8,(int8)*(int2 *)(iRam000000011d467720 + iVar10 * 0x2d0 + 4),xVar21)
              ;
            }
            pcVar18 = (char *)func_0x00011d418e50(param_1,1);
            if (pcVar18 == (char *)0x0) {
              return 1;
            }
            if (*pcVar18 != '\0') {
              return 1;
            }
            func_0x00011db383d0(pcVar18,0x20,xRam000000011d467780,iVar8);
            iVar10 = func_0x00011d418e50(param_1,0);
            xVar13 = 0xfa3;
joined_r0x00011d4674c8:
            if (iVar10 == 0) {
              return 1;
            }
code_r0x00011d4673e4:
            func_0x00011db383d0(iVar10,0x20,xRam000000011d467790,xRam000000011d467788,xVar13);
            return 1;
          }
code_r0x00011d466c48:
          if ((uVar4 == 1) && ((*(uint4 *)(puVar16 + 0x10) & 0xf0) == 0x10)) {
            xVar13 = *(xunknown8 *)(iRam000000011d467748 + iVar12 + 8);
          }
          else {
            xVar13 = *(xunknown8 *)(iRam000000011d467748 + (iVar20 * 3 + (uint8)uVar4) * 8);
          }
          iVar8 = func_0x00011ca36adc(0x33,uVar7,xVar13,&pxStack_80,0,0,auStack_78 + 2);
          if (iVar8 != 0) {
            if ((((*puRam000000011d467750 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467758 >> 2 & 1) != 0)) &&
               (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
              (*pcVar14)(xRam000000011d467778,0xfb4,xRam000000011d467770,xRam000000011d467768,0xfb4,
                         xRam000000011d467760,iVar8,(int8)*(int2 *)(iRam000000011d467720 + iVar10 * 0x2d0 + 4),xVar21)
              ;
            }
            pcVar18 = (char *)func_0x00011d418e50(param_1,1);
            if (pcVar18 == (char *)0x0) {
              return 1;
            }
            if (*pcVar18 != '\0') {
              return 1;
            }
            func_0x00011db383d0(pcVar18,0x20,xRam000000011d467780,iVar8);
            iVar10 = func_0x00011d418e50(param_1,0);
            xVar13 = 0xfb5;
            goto joined_r0x00011d4674c8;
          }
          iVar22 = iVar20 * 3 + (uint8)uVar4;
code_r0x00011d466b60:
          *(xunknown8 **)(iRam000000011d467798 + iVar22 * 8) = pxStack_80;
          if (((*puRam000000011d467750 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467758 >> 3 & 1) != 0)) {
            pcVar14 = (code *)func_0x00011ca368dc();
            if (pcVar14 != (code *)0x0) {
              (*pcVar14)(xRam000000011d4677a0,xRam000000011d467768,0xfbb,xRam000000011d467760,uVar3,
                         uVar23 & 0xffffffff,*(xunknown8 *)(iRam000000011d467748 + iVar12),xVar13,
                         (int4)*(int2 *)(iRam000000011d467720 + iVar15 + 4));
            }
            if ((((*puRam000000011d467750 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467758 >> 3 & 1) != 0)) &&
               (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
              (*pcVar14)(xRam000000011d4677a8,xRam000000011d467768,0xfbc,xRam000000011d467760,uVar3,
                         uVar23 & 0xffffffff,*(xunknown8 *)(iRam000000011d467748 + iVar12),
                         (int8)*(int2 *)(iRam000000011d467720 + iVar15 + 4));
            }
          }
          iVar25 = iRam000000011d467720;
          iVar22 = iRam000000011d467720 + iVar15;
          iVar8 = func_0x00011ca36adc(0x33,uVar7,*(xunknown8 *)(*(int8 *)(iVar22 + 0x28) + 0x10),&pxStack_80,0,1,0);
          if (iVar8 != 0) {
            if ((((*puRam000000011d467750 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467758 >> 2 & 1) != 0)) &&
               (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
              (*pcVar14)(xRam000000011d4677b0,0xfc2,xRam000000011d467770,xRam000000011d467768,0xfc2,
                         xRam000000011d467760,iVar8,(int8)*(int2 *)(iVar22 + 4),xVar21);
            }
            pcVar18 = (char *)func_0x00011d418e50(param_1,1);
            if (pcVar18 == (char *)0x0) {
              return 1;
            }
            if (*pcVar18 != '\0') {
              return 1;
            }
            func_0x00011db383d0(pcVar18,0x20,xRam000000011d467780,iVar8);
            iVar10 = func_0x00011d418e50(param_1,0);
            xVar13 = 0xfc3;
            goto joined_r0x00011d4674c8;
          }
          uVar4 = auStack_78[uVar23];
          uVar19 = (uint8)uVar4;
          *(xunknown8 **)(iRam000000011d4677b8 + (iVar20 * 3 + uVar19) * 8) = pxStack_80;
          if (((*(int2 *)(iVar22 + 0x5a) != -1) &&
              (iVar17 = (int8)*(int2 *)(iVar22 + 0x5a) * 0x2d0, iVar1 = iVar25 + iVar17,
              *(int4 *)(iVar25 + iVar17) == 1)) && (*(char *)(iVar1 + 0xc) != '\x01')) {
            puVar16 = *(uint2 **)(iVar1 + 0x28);
            iStack_2c = *(int4 *)(puVar16 + 0x14);
            if (iStack_2c != 5) {
              xStack_34 = 0;
              uVar9 = (uint4)*pxStack_80;
              uVar2 = uVar9 >> 0x1c & 7;
              uVar6 = uVar9 >> 0x10 & 0x3f;
              fVar26 = (float8)func_0x00011cb1fbd0(0x4000000000000000,(float8)(uVar9 >> 0xc & 7));
              xStack_16 = (xunknown2)(int4)((float8)(int4)((uVar9 & 0x3f) - 1) * fVar26);
              uVar9 = func_0x00011d462a00(*(xunknown4 *)(iVar22 + 0x128),uVar4);
              if (uVar9 == 4) {
code_r0x00011d4671b4:
                fVar26 = (float8)func_0x00011cb1fbd0(0x4000000000000000,(float8)uVar2);
                fVar26 = (float8)(int4)(uVar6 - 1) * fVar26;
                xStack_18 = (xunknown2)(int4)(fVar26 + fVar26);
              }
              else if (uVar9 < 5) {
                if (uVar9 == 0) {
                  fVar26 = (float8)func_0x00011cb1fbd0(0x4000000000000000,(float8)uVar2);
                  xStack_18 = (xunknown2)(int4)((float8)(int4)(uVar6 - 1) * fVar26);
                }
                else if (uVar9 == 2) {
                  fVar26 = (float8)func_0x00011cb1fbd0(0x4000000000000000,(float8)uVar2);
                  xStack_18 = (xunknown2)(int4)(((float8)(int4)(uVar6 - 1) * fVar26 * 4.0) / 3.0);
                }
              }
              else if (uVar9 == 6) {
                fVar26 = (float8)func_0x00011cb1fbd0(0x4000000000000000,(float8)uVar2);
                xStack_18 = (xunknown2)(int4)((float8)(int4)(uVar6 - 1) * fVar26 * 6.0 * 0.25);
              }
              else if (uVar9 == 8) goto code_r0x00011d4671b4;
              iVar22 = iRam000000011d467738;
              xStack_38 = 1;
              uVar2 = *(uint4 *)(puVar16 + 0x10) & 0xff0fffff;
              if (uVar2 == 0x2224) {
code_r0x00011d46718c:
                xStack_30 = 2;
              }
              else if (uVar2 < 0x2225) {
                if (uVar2 != 0x1214) {
                  if (uVar2 < 0x1215) {
                    if (((uVar2 == 0x224) || (uVar2 == 0x334)) || (uVar2 == 0x214)) {
                      xStack_30 = 0;
                    }
                    goto code_r0x00011d466dd0;
                  }
                  if (uVar2 != 0x1334) {
                    if (uVar2 == 0x2214) goto code_r0x00011d46718c;
                    if (uVar2 != 0x1224) goto code_r0x00011d466dd0;
                  }
                }
                xStack_30 = 1;
              }
              else if (uVar2 == 0x12334) {
code_r0x00011d467198:
                xStack_30 = 10;
              }
              else if (uVar2 < 0x12335) {
                if ((uVar2 == 0x12214) || (uVar2 == 0x12224)) goto code_r0x00011d467198;
                if (uVar2 == 0x2334) goto code_r0x00011d46718c;
              }
              else if (((uVar2 == 0x51224) || (uVar2 == 0x51334)) || (uVar2 == 0x51214)) {
                xStack_30 = 9;
              }
code_r0x00011d466dd0:
              xStack_8 = 0;
              iVar25 = iRam000000011d467740 + iVar20 * 0x10;
              xStack_12 = 0;
              xStack_1c = *(xunknown2 *)(iVar25 + 4);
              xStack_14 = (xunknown2)*(uint4 *)(iVar25 + 0xc);
              uStack_1a = *(uint2 *)(iVar25 + 6);
              xStack_c = 0;
              if ((uVar4 == 1) &&
                 (uVar4 = *(uint4 *)(puVar16 + 0x10),
                 ((uVar4 & 0xff0fefff) == 0x214 || (uVar4 & 0xff0fffff) == 0x51214) || (uVar4 & 0xff0effff) == 0x2214)
                 ) {
                uStack_1a = uStack_1a >> 1;
              }
              uStack_28 = (uint4)puVar16[2];
              uStack_24 = (uint4)*puVar16;
              xStack_10 = 0;
              xStack_4 = 0;
              if (*(int4 *)(puVar16 + 0x14) != 5) {
                iVar1 = iVar20 * 3 + uVar19;
                iVar8 = func_0x00011ca36adc(0x33,uVar7,
                                            (uint8)*(uint4 *)(iVar25 + 0xc) +
                                            *(int8 *)(iRam000000011d467738 + iVar1 * 8),&pxStack_80,1,0,&xStack_38);
                if (iVar8 != 0) {
                  if ((((*puRam000000011d467750 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467758 >> 2 & 1) != 0)) &&
                     (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
                    (*pcVar14)(xRam000000011d4677c0,0x1045,xRam000000011d467770,xRam000000011d467768,0x1045,
                               xRam000000011d467760,iVar8,(int8)*(int2 *)(iRam000000011d467720 + iVar10 * 0x2d0 + 4),
                               xVar21);
                  }
                  pcVar18 = (char *)func_0x00011d418e50(param_1,1);
                  if (pcVar18 == (char *)0x0) {
                    return 1;
                  }
                  if (*pcVar18 != '\0') {
                    return 1;
                  }
                  func_0x00011db383d0(pcVar18,0x20,xRam000000011d467780,iVar8);
                  iVar10 = func_0x00011d418e50(param_1,0);
                  xVar13 = 0x1046;
                  goto joined_r0x00011d4674c8;
                }
                *(int8 *)(iRam000000011d4677c8 + iVar1 * 8) =
                     (int8)pxStack_80 + (*(int8 *)(iRam000000011d467730 + iVar1 * 8) - *(int8 *)(iVar22 + iVar1 * 8));
                goto code_r0x00011d466c08;
              }
            }
            iVar22 = iVar20 * 3 + uVar19;
            iVar8 = func_0x00011ca36adc(0x33,uVar7,
                                        (uint8)*(uint4 *)(iRam000000011d467740 + iVar20 * 0x10 + 0xc) +
                                        *(int8 *)(iRam000000011d467730 + iVar22 * 8),&pxStack_80,1,0,&xStack_38);
            if (iVar8 != 0) {
              if ((((*puRam000000011d467750 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467758 >> 2 & 1) != 0)) &&
                 (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
                (*pcVar14)(xRam000000011d4677c0,0x1050,xRam000000011d467770,xRam000000011d467768,0x1050,
                           xRam000000011d467760,iVar8,(int8)*(int2 *)(iRam000000011d467720 + iVar10 * 0x2d0 + 4),
                           xVar21);
              }
              pcVar18 = (char *)func_0x00011d418e50(param_1,1);
              if (pcVar18 == (char *)0x0) {
                return 1;
              }
              if (*pcVar18 != '\0') {
                return 1;
              }
              func_0x00011db383d0(pcVar18,0x20,xRam000000011d467780,iVar8);
              iVar10 = func_0x00011d418e50(param_1,0);
              if (iVar10 == 0) {
                return 1;
              }
              xVar13 = 0x1051;
              goto code_r0x00011d4673e4;
            }
            *(xunknown8 **)(iRam000000011d4677c8 + iVar22 * 8) = pxStack_80;
          }
code_r0x00011d466c08:
          uVar23 = uVar23 + 1;
        } while (((uint4)uVar23 & 0xff) < uStack_cc);
      }
code_r0x00011d466920:
      if ((((*puRam000000011d467750 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467758 >> 3 & 1) != 0)) &&
         (pcVar14 = (code *)func_0x00011ca368dc(), pcVar14 != (code *)0x0)) {
        iVar10 = iRam000000011d467720 + iVar10 * 0x2d0;
        (*pcVar14)(xRam000000011d4677d0,xRam000000011d467768,0x105b,xRam000000011d467760,(int8)*(int2 *)(iVar10 + 4),
                   *(xunknown1 *)(iVar10 + 0x139),*(xunknown1 *)(iVar10 + 0x138));
      }
      return 0;
    }
  }
  return xVar13;
}
