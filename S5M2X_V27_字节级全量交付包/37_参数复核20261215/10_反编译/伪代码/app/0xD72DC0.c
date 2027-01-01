
int4 F_D72DC0(xunknown4 *param_1,char param_2,char param_3,int8 param_4)

{
  xunknown4 *pxVar1;
  int2 iVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  xunknown4 xVar6;
  uint4 uVar7;
  int4 iVar8;
  uint8 uVar9;
  bool bVar10;
  char cVar11;
  xunknown2 xVar12;
  int4 iVar13;
  int4 iVar14;
  uint4 uVar15;
  int4 iVar16;
  uint4 uVar17;
  uint4 uVar18;
  int4 iVar19;
  int8 iVar20;
  int4 *piVar21;
  xunknown8 *pxVar22;
  code *pcVar23;
  xunknown8 xVar24;
  int8 iVar25;
  xunknown8 *pxVar26;
  uint4 uVar27;
  uint2 *puVar28;
  xunknown8 xVar29;
  uint4 uVar30;
  uint4 *puVar31;
  char cStack_19;
  xunknown8 xStack_18;
  xunknown4 *pxStack_10;
  xunknown8 xStack_8;
  
  cStack_19 = '\0';
  if ((param_1 != (xunknown4 *)0x0) && (param_4 != 0 || param_2 == '\0')) {
    xVar12 = func_0x00011d4ec770(*(xunknown2 *)(param_1 + 2));
    *(xunknown2 *)((int8)param_1 + 0x16) = xVar12;
    iVar20 = func_0x00011d4ec7a0();
    *(int8 *)(param_1 + 6) = iVar20;
    if (iVar20 != 0) {
      *(xunknown1 *)(param_1 + 0x23d) = 0;
      *(xunknown1 *)((int8)param_1 + 0x8f5) = 0;
      *(xunknown4 *)((int8)param_1 + 0x8f6) = 0;
      if (param_1[1] == 0x16) {
        *(xunknown1 *)((int8)param_1 + 0x8f5) = 1;
      }
      else if (param_1[1] == 0x23) {
        *(xunknown1 *)(param_1 + 0x23d) = 1;
      }
      func_0x00011d7307f0(param_1,param_1 + 0x264);
      uVar27 = **(uint4 **)(param_1 + 6);
      pxVar26 = pxRam000000011d7aa5f8;
      do {
        pxRam000000011d7aa5f8 = pxVar26;
        if (uVar27 - 0x16 < 2) {
          if (param_2 == '\0') {
            func_0x00011d405fc0(*(xunknown2 *)(param_1 + 2),param_1 + 8,0);
            return 0;
          }
          return 0;
        }
        if (uVar27 == 5) {
          if (((((*(uint2 *)*pxVar26 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d7aa600 >> 1 & 1) != 0)) &&
              (*(int2 *)*pxRam000000011d7aa610 != 0)) && (iVar13 = func_0x00011da31800(&xStack_18), iVar13 == 0)) {
            if (((*(uint2 *)*pxVar26 >> 1 & 1) != 0) &&
               (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
              (*pcVar23)(xRam000000011d7aa640,xStack_18 & 0xffffffff,xRam000000011d7aa618,0xc2,
                         (int8)*(int2 *)(*(int8 *)(param_1 + 6) + 4));
            }
            iVar2 = *(int2 *)*pxRam000000011d7aa610;
            if (iVar2 != -1) {
              *(int2 *)*pxRam000000011d7aa610 = iVar2 + -1;
            }
          }
          iVar13 = func_0x00011d7a4270(param_1,param_2);
joined_r0x00011d7a9d38:
          if (iVar13 != 0) {
code_r0x00011d7a93c8:
            pxVar26 = pxRam000000011d7aa5f8;
            if ((*(uint2 *)*pxRam000000011d7aa5f8 >> 0xc & 1) != 0) {
              if (((((*(uint2 *)*pxRam000000011d7aa608 >> 1 & 1) != 0) &&
                   (iVar19 = func_0x00011da31800(&xStack_18), iVar19 == 0)) && ((*(uint2 *)*pxVar26 >> 1 & 1) != 0))
                 && (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
                iVar19 = **(int4 **)(param_1 + 6);
                if (iVar19 == 0) {
                  xVar24 = xRam000000011d7aa538;
                }
                else if (iVar19 == 1) {
                  xVar24 = xRam000000011d7aa530;
                }
                else if (iVar19 == 2) {
                  xVar24 = xRam000000011d7aa540;
                }
                else if (iVar19 == 3) {
                  xVar24 = xRam000000011d7aa548;
                }
                else if (iVar19 == 4) {
                  xVar24 = xRam000000011d7aa550;
                }
                else if (iVar19 == 5) {
                  xVar24 = xRam000000011d7aa558;
                }
                else if (iVar19 == 6) {
                  xVar24 = xRam000000011d7aa560;
                }
                else if (iVar19 == 7) {
                  xVar24 = xRam000000011d7aa568;
                }
                else if (iVar19 == 8) {
                  xVar24 = xRam000000011d7aa570;
                }
                else if (iVar19 == 9) {
                  xVar24 = xRam000000011d7aa578;
                }
                else if (iVar19 == 10) {
                  xVar24 = xRam000000011d7aa580;
                }
                else if (iVar19 == 0xb) {
                  xVar24 = xRam000000011d7aa588;
                }
                else if (iVar19 == 0xc) {
                  xVar24 = xRam000000011d7aa590;
                }
                else if (iVar19 == 0xd) {
                  xVar24 = xRam000000011d7aa598;
                }
                else if (iVar19 == 0xe) {
                  xVar24 = xRam000000011d7aa5a0;
                }
                else if (iVar19 == 0xf) {
                  xVar24 = xRam000000011d7aa5a8;
                }
                else if (iVar19 == 0x10) {
                  xVar24 = xRam000000011d7aa5b0;
                }
                else if (iVar19 == 0x11) {
                  xVar24 = xRam000000011d7aa5b8;
                }
                else if (iVar19 == 0x12) {
                  xVar24 = xRam000000011d7aa5c0;
                }
                else if (iVar19 == 0x13) {
                  xVar24 = xRam000000011d7aa5c8;
                }
                else if (iVar19 == 0x14) {
                  xVar24 = xRam000000011d7aa5d0;
                }
                else if (iVar19 == 0x15) {
                  xVar24 = xRam000000011d7aa5d8;
                }
                else if (iVar19 == 0x16) {
                  xVar24 = xRam000000011d7aa5e0;
                }
                else {
                  xVar24 = xRam000000011d7aa5f0;
                  if (iVar19 != 0x17) {
                    xVar24 = xRam000000011d7aa5e8;
                  }
                }
                (*pcVar23)(xRam000000011d7aa670,xStack_18,xRam000000011d7aa618,0xe8,xVar24,
                           (int8)(int2)(*(int4 **)(param_1 + 6))[1]);
              }
              *(int2 *)*pxRam000000011d7aa678 = *(int2 *)*pxRam000000011d7aa678 + 1;
            }
            iVar19 = **(int4 **)(param_1 + 6);
            if (iVar19 == 0) {
              xVar24 = xRam000000011d7aa538;
            }
            else if (iVar19 == 1) {
              xVar24 = xRam000000011d7aa530;
            }
            else if (iVar19 == 2) {
              xVar24 = xRam000000011d7aa540;
            }
            else if (iVar19 == 3) {
              xVar24 = xRam000000011d7aa548;
            }
            else if (iVar19 == 4) {
              xVar24 = xRam000000011d7aa550;
            }
            else if (iVar19 == 5) {
              xVar24 = xRam000000011d7aa558;
            }
            else if (iVar19 == 6) {
              xVar24 = xRam000000011d7aa560;
            }
            else if (iVar19 == 7) {
              xVar24 = xRam000000011d7aa568;
            }
            else if (iVar19 == 8) {
              xVar24 = xRam000000011d7aa570;
            }
            else if (iVar19 == 9) {
              xVar24 = xRam000000011d7aa578;
            }
            else if (iVar19 == 10) {
              xVar24 = xRam000000011d7aa580;
            }
            else if (iVar19 == 0xb) {
              xVar24 = xRam000000011d7aa588;
            }
            else if (iVar19 == 0xc) {
              xVar24 = xRam000000011d7aa590;
            }
            else if (iVar19 == 0xd) {
              xVar24 = xRam000000011d7aa598;
            }
            else if (iVar19 == 0xe) {
              xVar24 = xRam000000011d7aa5a0;
            }
            else if (iVar19 == 0xf) {
              xVar24 = xRam000000011d7aa5a8;
            }
            else if (iVar19 == 0x10) {
              xVar24 = xRam000000011d7aa5b0;
            }
            else if (iVar19 == 0x11) {
              xVar24 = xRam000000011d7aa5b8;
            }
            else if (iVar19 == 0x12) {
              xVar24 = xRam000000011d7aa5c0;
            }
            else if (iVar19 == 0x13) {
              xVar24 = xRam000000011d7aa5c8;
            }
            else if (iVar19 == 0x14) {
              xVar24 = xRam000000011d7aa5d0;
            }
            else if (iVar19 == 0x15) {
              xVar24 = xRam000000011d7aa5d8;
            }
            else if (iVar19 == 0x16) {
              xVar24 = xRam000000011d7aa5e0;
            }
            else {
              xVar24 = xRam000000011d7aa5f0;
              if (iVar19 != 0x17) {
                xVar24 = xRam000000011d7aa5e8;
              }
            }
            func_0x00011ca37134(0,xRam000000011d7aa688,0xe8,xRam000000011d7aa680,xVar24,
                                (int8)(int2)(*(int4 **)(param_1 + 6))[1]);
            return iVar13;
          }
          iVar20 = *(int8 *)(param_1 + 6);
          goto code_r0x00011d7a95b8;
        }
        if (uVar27 < 6) {
          if (uVar27 == 2) {
            if ((((*(uint2 *)*pxVar26 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d7aa600 >> 1 & 1) != 0)) &&
               ((*(int2 *)*pxRam000000011d7aa610 != 0 && (iVar13 = func_0x00011da31800(&xStack_18), iVar13 == 0)))) {
              if (((*(uint2 *)*pxVar26 >> 1 & 1) != 0) &&
                 (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
                (*pcVar23)(xRam000000011d7aa628,xStack_18 & 0xffffffff,xRam000000011d7aa618,0xb3,
                           (int8)*(int2 *)(*(int8 *)(param_1 + 6) + 4));
              }
              iVar2 = *(int2 *)*pxRam000000011d7aa610;
              if (iVar2 != -1) {
                *(int2 *)*pxRam000000011d7aa610 = iVar2 + -1;
              }
            }
            iVar13 = F_D6D920(param_1,param_2,&cStack_19,param_3);
            goto joined_r0x00011d7a9d38;
          }
          if (uVar27 < 3) {
            if (uVar27 != 1) {
              return 0xd;
            }
            if (((((*(uint2 *)*pxVar26 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d7aa600 >> 1 & 1) != 0)) &&
                (*(int2 *)*pxRam000000011d7aa610 != 0)) && (iVar13 = func_0x00011da31800(&xStack_18), iVar13 == 0)) {
              if (((*(uint2 *)*pxVar26 >> 1 & 1) != 0) &&
                 (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
                (*pcVar23)(xRam000000011d7aa620,xStack_18 & 0xffffffff,xRam000000011d7aa618,0xae,
                           (int8)*(int2 *)(*(int8 *)(param_1 + 6) + 4));
              }
              iVar2 = *(int2 *)*pxRam000000011d7aa610;
              if (iVar2 != -1) {
                *(int2 *)*pxRam000000011d7aa610 = iVar2 + -1;
              }
            }
            cVar11 = func_0x00011d7a8300(param_1,param_2,&cStack_19,param_4);
            if ((cVar11 == '\0') && (cVar11 = func_0x00011d7a31e0(param_1,param_2), cVar11 == '\0')) {
code_r0x00011d7a9d60:
              iVar13 = 0xd;
              goto code_r0x00011d7a93c8;
            }
            cStack_19 = cStack_19 + '\x01';
            iVar20 = *(int8 *)(param_1 + 6);
          }
          else if (uVar27 == 3) {
            if (((((*(uint2 *)*pxVar26 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d7aa600 >> 1 & 1) != 0)) &&
                (*(int2 *)*pxRam000000011d7aa610 != 0)) && (iVar13 = func_0x00011da31800(&xStack_18), iVar13 == 0)) {
              if (((*(uint2 *)*pxVar26 >> 1 & 1) != 0) &&
                 (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
                (*pcVar23)(xRam000000011d7aa630,xStack_18 & 0xffffffff,xRam000000011d7aa618,0xb8,
                           (int8)*(int2 *)(*(int8 *)(param_1 + 6) + 4));
              }
              iVar2 = *(int2 *)*pxRam000000011d7aa610;
              if (iVar2 != -1) {
                *(int2 *)*pxRam000000011d7aa610 = iVar2 + -1;
              }
            }
            iVar20 = *(int8 *)(param_1 + 6);
            if (param_2 == '\0') {
              iVar25 = *(int8 *)(param_1 + 0xc6);
              iVar13 = *(int4 *)(iVar25 + 0xaf8);
              iVar19 = *(int4 *)(iVar25 + 0xafc);
              uVar27 = *(uint4 *)(iVar25 + 0xb00);
              uVar30 = *(uint4 *)(iVar25 + 0xb04);
              if (*(int4 *)(iVar20 + 8) == 0) {
                *(int8 *)(param_1 + 0x242) = iVar20;
              }
              else {
                *(int8 *)(param_1 + 0x244) = iVar20;
              }
              piVar21 = (int4 *)(iVar20 + (int8)(int4)(int2)(*(int2 *)(iVar20 + 4) - *(int2 *)(iVar20 + 0xe)) * -0x2d0
                                );
              if (*piVar21 == 2) {
                *(xunknown8 *)(param_1 + 0x13c) = *(xunknown8 *)(param_1 + 0x130);
                *(xunknown8 *)(param_1 + 0x13e) = *(xunknown8 *)(param_1 + 0x132);
                *(xunknown8 *)(param_1 + 0x140) = *(xunknown8 *)(param_1 + 0x134);
                *(xunknown8 *)(param_1 + 0x142) = *(xunknown8 *)(param_1 + 0x136);
                *(xunknown8 *)(param_1 + 0x144) = *(xunknown8 *)(param_1 + 0x138);
                *(xunknown8 *)(param_1 + 0x146) = *(xunknown8 *)(param_1 + 0x13a);
                uVar18 = (uint4)*(uint2 *)(param_1 + 0x146);
                uVar3 = *(uint2 *)((int8)param_1 + 0x51a);
              }
              else {
                puVar28 = *(uint2 **)(piVar21 + 10);
                *(xunknown8 *)(param_1 + 0x13e) = 0;
                *(xunknown8 *)(param_1 + 0x140) = 0;
                xVar24 = *(xunknown8 *)(iVar25 + 400);
                *(xunknown8 *)(param_1 + 0x146) = xVar24;
                uVar18 = (uint4)xVar24 & 0xffff;
                *(xunknown8 *)(param_1 + 0x142) = 0;
                uVar3 = *(uint2 *)((int8)param_1 + 0x51a);
                param_1[0x144] = (*puVar28 - uVar18) - (uint4)uVar3;
                param_1[0x145] =
                     ((uint4)puVar28[1] - (uint4)*(uint2 *)(param_1 + 0x147)) -
                     (uint4)*(uint2 *)((int8)param_1 + 0x51e);
                param_1[0x13c] = (uint4)*puVar28;
                param_1[0x13d] = (uint4)puVar28[1];
              }
              if ((*(uint8 *)(iVar25 + 0xb70) & 0xffff000000) == 0) {
                uVar4 = *(uint2 *)((int8)param_1 + 0x51e) >> 1;
                *(int2 *)(param_1 + 0x152) = (int2)(uVar18 >> 1);
                *(uint2 *)((int8)param_1 + 0x54a) = uVar3 >> 1;
                *(uint2 *)(param_1 + 0x153) = *(uint2 *)(param_1 + 0x147) >> 1;
                *(uint2 *)((int8)param_1 + 0x54e) = uVar4;
                *(xunknown8 *)(param_1 + 0x14e) = 0;
                if ((*(int8 *)(param_1 + 0xe6) != 0) && ((*(uint4 *)(*(int8 *)(param_1 + 0xe6) + 8) & 0x1f) != 0)) {
                  *(xunknown8 *)(param_1 + 0x14e) = *(xunknown8 *)(param_1 + 0x142);
                }
                param_1[0x150] = (uint4)param_1[0x144] >> 1;
                param_1[0x151] = (uint4)param_1[0x145] >> 1;
                param_1[0x148] = (uVar18 >> 1) + (uint4)(uVar3 >> 1) + ((uint4)param_1[0x144] >> 1);
                param_1[0x149] =
                     (uint4)(*(uint2 *)(param_1 + 0x147) >> 1) + (uint4)uVar4 + ((uint4)param_1[0x145] >> 1);
              }
              else {
                iVar8 = (*(int4 *)(iVar25 + 0x184) - uVar18) - (uint4)uVar3;
                pxVar1 = (xunknown4 *)(*(int8 *)(param_1 + 200) + 0x2e4);
                if (*(char *)(iVar25 + 0xbdc) != '\0') {
                  pxVar1 = (xunknown4 *)(*(int8 *)(param_1 + 200) + 0x16c);
                }
                iVar14 = func_0x00011d70f530(iVar8,*pxVar1);
                param_1[0x148] = (((*(uint4 *)(*(int8 *)(param_1 + 0xc6) + 0x184) >> 1) * iVar14) / 9) * 2;
                param_1[0x149] = (((*(uint4 *)(*(int8 *)(param_1 + 0xc6) + 0x188) >> 1) * iVar14) / 9) * 2;
                uVar15 = func_0x00011d70f450(*(xunknown2 *)(param_1 + 0x146),iVar14);
                iVar16 = func_0x00011d70f450((uint4)*(uint2 *)(param_1 + 0x146) + iVar8,iVar14);
                iVar8 = param_1[0x148];
                uVar18 = iVar16 - (uVar15 & 0xffff);
                uVar17 = func_0x00011d70f4c0(*(xunknown2 *)(param_1 + 0x147),iVar14);
                iVar14 = func_0x00011d70f4c0(*(int4 *)(*(int8 *)(param_1 + 0xc6) + 0x188) -
                                             (uint4)*(uint2 *)((int8)param_1 + 0x51e),iVar14);
                uVar7 = iVar14 - (uVar17 & 0xffff);
                *(int2 *)(param_1 + 0x152) = (int2)((uVar15 & 0xffff) >> 1);
                *(int2 *)((int8)param_1 + 0x54a) = (int2)(((iVar8 - (uVar15 & 0xffff)) - uVar18 & 0xffff) >> 1);
                *(int2 *)(param_1 + 0x153) = (int2)((uVar17 & 0xffff) >> 1);
                *(uint2 *)((int8)param_1 + 0x54e) =
                     (uint2)((param_1[0x149] - (uVar17 & 0xffff)) - uVar7 >> 1) & 0x7fff;
                *(xunknown8 *)(param_1 + 0x14e) = 0;
                param_1[0x150] = uVar18 >> 1;
                param_1[0x151] = uVar7 >> 1;
                param_1[0x148] = (uint4)param_1[0x148] >> 1;
                param_1[0x149] = (uint4)param_1[0x149] >> 1;
              }
              if (*piVar21 == 2) {
                iVar13 = iVar13 - piVar21[0xc];
                iVar19 = iVar19 - piVar21[0xd];
                if (*(char *)(param_1 + 0x277) != '\0') {
                  iVar13 = iVar13 / 2;
                  iVar19 = iVar19 / 2;
                  uVar27 = uVar27 >> 1;
                  uVar30 = uVar30 >> 1;
                }
                if (*(char *)((int8)param_1 + 0x9dd) != '\0') {
                  iVar13 = iVar13 / 2;
                  uVar27 = uVar27 >> 1;
                }
                *(uint4 *)(iVar20 + 0x30) = iVar13 - (uint4)*(uint2 *)(param_1 + 0x146);
                *(uint4 *)(iVar20 + 0x34) = iVar19 - (uint4)*(uint2 *)(param_1 + 0x147);
                *(uint4 *)(iVar20 + 0x38) =
                     (uint4)*(uint2 *)(param_1 + 0x146) + (uint4)*(uint2 *)((int8)param_1 + 0x51a) + uVar27;
                *(uint4 *)(iVar20 + 0x3c) =
                     (uint4)*(uint2 *)(param_1 + 0x147) + (uint4)*(uint2 *)((int8)param_1 + 0x51e) + uVar30;
              }
              else {
                puVar28 = *(uint2 **)(piVar21 + 10);
                *(xunknown4 *)(iVar20 + 0x30) = 0;
                uVar3 = *puVar28;
                *(xunknown4 *)(iVar20 + 0x34) = 0;
                *(uint4 *)(iVar20 + 0x38) = (uint4)uVar3;
                *(uint4 *)(iVar20 + 0x3c) = (uint4)puVar28[1];
              }
              *(xunknown2 *)(iVar20 + 0x48) = 0;
              F_CD83A0(param_1,*(xunknown8 *)(iVar20 + 0x28));
              if (param_3 != '\0') {
                iVar13 = param_1[4];
                if (iVar13 != 2) {
                  iVar13 = *(int4 *)(iVar20 + 8);
                }
                xStack_18._0_5_ = CONCAT14((char)iVar13,*param_1);
                xStack_8 = CONCAT44(xStack_8._4_4_,param_1[0x265]);
                pxStack_10 = param_1;
                iVar13 = func_0x00011d7faec0(&xStack_18);
                if (iVar13 != 0) goto code_r0x00011d7a93c8;
              }
              goto code_r0x00011d7a99f8;
            }
          }
          else {
            if (uVar27 != 4) {
              pxRam000000011d7aa5f8 = pxVar26;
              return 0xd;
            }
            if (((((*(uint2 *)*pxVar26 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d7aa600 >> 1 & 1) != 0)) &&
                (*(int2 *)*pxRam000000011d7aa610 != 0)) && (iVar13 = func_0x00011da31800(&xStack_18), iVar13 == 0)) {
              if (((*(uint2 *)*pxRam000000011d7aa5f8 >> 1 & 1) != 0) &&
                 (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
                (*pcVar23)(xRam000000011d7aa638,xStack_18 & 0xffffffff,xRam000000011d7aa618,0xbd,
                           (int8)*(int2 *)(*(int8 *)(param_1 + 6) + 4));
              }
              iVar2 = *(int2 *)*pxRam000000011d7aa610;
              if (iVar2 != -1) {
                *(int2 *)*pxRam000000011d7aa610 = iVar2 + -1;
              }
            }
            xStack_18 = 0;
            pxStack_10 = (xunknown4 *)0x0;
            iVar20 = *(int8 *)(param_1 + 6);
            xStack_8 = 0;
            if (param_2 == '\0') {
              if (*(int4 *)(iVar20 + 8) == 0) {
                *(int8 *)(param_1 + 0x246) = iVar20;
              }
              else {
                *(int8 *)(param_1 + 0x248) = iVar20;
              }
              piVar21 = (int4 *)(iVar20 + (int8)(int4)(int2)(*(int2 *)(iVar20 + 4) - *(int2 *)(iVar20 + 0xe)) * -0x2d0
                                );
              if (*piVar21 == 3) {
                if ((*(uint8 *)(*(int8 *)(param_1 + 0xc6) + 0xb70) & 0xffff000000) == 0) {
                  *(xunknown8 *)(param_1 + 0x154) = *(xunknown8 *)(param_1 + 0x13c);
                  *(xunknown8 *)(param_1 + 0x156) = *(xunknown8 *)(param_1 + 0x13e);
                  *(xunknown8 *)(param_1 + 0x158) = *(xunknown8 *)(param_1 + 0x140);
                  *(xunknown8 *)(param_1 + 0x15a) = *(xunknown8 *)(param_1 + 0x142);
                  xVar29 = *(xunknown8 *)(param_1 + 0x144);
                  xVar24 = *(xunknown8 *)(param_1 + 0x146);
                }
                else {
                  *(xunknown8 *)(param_1 + 0x154) = *(xunknown8 *)(param_1 + 0x148);
                  *(xunknown8 *)(param_1 + 0x156) = *(xunknown8 *)(param_1 + 0x14a);
                  *(xunknown8 *)(param_1 + 0x158) = *(xunknown8 *)(param_1 + 0x14c);
                  *(xunknown8 *)(param_1 + 0x15a) = *(xunknown8 *)(param_1 + 0x14e);
                  xVar29 = *(xunknown8 *)(param_1 + 0x150);
                  xVar24 = *(xunknown8 *)(param_1 + 0x152);
                }
                iVar13 = (int4)xVar29;
                *(xunknown8 *)(param_1 + 0x15c) = xVar29;
                *(xunknown8 *)(param_1 + 0x15e) = xVar24;
                uVar27 = (uint4)*(uint2 *)(param_1 + 0x15e);
                uVar3 = *(uint2 *)((int8)param_1 + 0x57a);
                uVar4 = *(uint2 *)(param_1 + 0x15f);
                uVar5 = *(uint2 *)((int8)param_1 + 0x57e);
                uVar30 = param_1[0x15d];
              }
              else {
                puVar28 = *(uint2 **)(piVar21 + 10);
                *(xunknown8 *)(param_1 + 0x156) = 0;
                *(xunknown8 *)(param_1 + 0x158) = 0;
                xVar24 = *(xunknown8 *)(*(int8 *)(param_1 + 0xc6) + 400);
                *(xunknown8 *)(param_1 + 0x15a) = 0;
                *(xunknown8 *)(param_1 + 0x15e) = xVar24;
                uVar27 = (uint4)xVar24 & 0xffff;
                uVar3 = *(uint2 *)((int8)param_1 + 0x57a);
                iVar13 = (*puVar28 - uVar27) - (uint4)uVar3;
                uVar4 = *(uint2 *)(param_1 + 0x15f);
                uVar5 = *(uint2 *)((int8)param_1 + 0x57e);
                param_1[0x15c] = iVar13;
                uVar30 = ((uint4)puVar28[1] - (uint4)uVar4) - (uint4)uVar5;
                param_1[0x15d] = uVar30;
                param_1[0x154] = (uint4)*puVar28;
                param_1[0x155] = (uint4)puVar28[1];
              }
              *(xunknown8 *)(param_1 + 0x166) = 0;
              if ((*(int8 *)(param_1 + 0xe6) != 0) && ((*(uint4 *)(*(int8 *)(param_1 + 0xe6) + 8) & 0x1f) != 0)) {
                *(xunknown8 *)(param_1 + 0x166) = *(xunknown8 *)(param_1 + 0x15a);
              }
              *(int2 *)(param_1 + 0x16a) = (int2)uVar27;
              *(uint2 *)((int8)param_1 + 0x5aa) = uVar3;
              *(uint2 *)(param_1 + 0x16b) = uVar4 >> 1;
              *(uint2 *)((int8)param_1 + 0x5ae) = uVar5 >> 1;
              param_1[0x168] = iVar13;
              param_1[0x169] = uVar30 >> 1;
              param_1[0x160] = uVar27 + uVar3 + iVar13;
              param_1[0x161] = (uint4)(uVar4 >> 1) + (uint4)(uVar5 >> 1) + (uVar30 >> 1);
              if (*piVar21 == 3) {
                xVar24 = *(xunknown8 *)(piVar21 + 0xe);
                *(xunknown8 *)(iVar20 + 0x30) = *(xunknown8 *)(piVar21 + 0xc);
                *(xunknown8 *)(iVar20 + 0x38) = xVar24;
              }
              else {
                puVar28 = *(uint2 **)(piVar21 + 10);
                *(xunknown4 *)(iVar20 + 0x30) = 0;
                uVar3 = *puVar28;
                *(xunknown4 *)(iVar20 + 0x34) = 0;
                *(uint4 *)(iVar20 + 0x38) = (uint4)uVar3;
                *(uint4 *)(iVar20 + 0x3c) = (uint4)puVar28[1];
              }
              *(xunknown2 *)(iVar20 + 0x48) = 0;
              func_0x00011d6fb140(param_1,*(xunknown8 *)(iVar20 + 0x28));
              uVar9 = xStack_18;
              if (param_3 != '\0') {
                iVar13 = param_1[4];
                if (iVar13 != 2) {
                  iVar13 = *(int4 *)(iVar20 + 8);
                }
                xStack_18._0_5_ = CONCAT14((char)iVar13,*param_1);
                iVar20 = *(int8 *)(param_1 + 0xc6);
                xStack_18._7_1_ = SUB81(uVar9,7);
                xStack_18._0_7_ =
                     CONCAT16(*(xunknown1 *)(iVar20 + 0xb7b),
                              CONCAT15(*(xunknown1 *)(iVar20 + 0xb7a),(unkbyte5)xStack_18));
                if ((*(char *)(iVar20 + 0xc00) != '\0') && (*(int4 *)(iVar20 + 0xc14) == 3)) {
                  xStack_18 = CONCAT17(1,(unkbyte7)xStack_18);
                }
                xStack_8 = CONCAT44(xStack_8._4_4_,param_1[0x265]);
                pxStack_10 = param_1;
                iVar13 = func_0x00011d7faf90(&xStack_18);
                goto joined_r0x00011d7a9248;
              }
              goto code_r0x00011d7a9250;
            }
          }
        }
        else if (uVar27 == 8) {
          if (((((*(uint2 *)*pxVar26 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d7aa600 >> 1 & 1) != 0)) &&
              (*(int2 *)*pxRam000000011d7aa610 != 0)) && (iVar13 = func_0x00011da31800(&xStack_18), iVar13 == 0)) {
            if (((*(uint2 *)*pxVar26 >> 1 & 1) != 0) &&
               (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
              (*pcVar23)(xRam000000011d7aa650,xStack_18 & 0xffffffff,xRam000000011d7aa618,0xcc,
                         (int8)*(int2 *)(*(int8 *)(param_1 + 6) + 4));
            }
            iVar2 = *(int2 *)*pxRam000000011d7aa610;
            if (iVar2 != -1) {
              *(int2 *)*pxRam000000011d7aa610 = iVar2 + -1;
            }
          }
          iVar20 = *(int8 *)(param_1 + 6);
          if (param_2 == '\0') {
            if (*(int4 *)(iVar20 + 8) == 0) {
              pxVar26 = (xunknown8 *)(param_1 + 400);
              pxVar22 = (xunknown8 *)(param_1 + 0x1a8);
              *(int8 *)(param_1 + 0x256) = iVar20;
            }
            else {
              pxVar26 = (xunknown8 *)(param_1 + 0x19c);
              pxVar22 = (xunknown8 *)(param_1 + 0x1b4);
              *(int8 *)(param_1 + 600) = iVar20;
            }
            xVar24 = pxVar26[1];
            *pxVar22 = *pxVar26;
            pxVar22[1] = xVar24;
            xVar24 = pxVar26[3];
            pxVar22[2] = pxVar26[2];
            pxVar22[3] = xVar24;
            xVar24 = pxVar26[5];
            pxVar22[4] = pxVar26[4];
            pxVar22[5] = xVar24;
            *(xunknown8 *)(iVar20 + 0x30) = 0;
            *(xunknown4 *)(iVar20 + 0x38) = *(xunknown4 *)pxVar22;
            *(xunknown4 *)(iVar20 + 0x3c) = *(xunknown4 *)((int8)pxVar22 + 4);
            if (*(char *)(param_1 + 0x1ff) == '\0') {
              *(xunknown1 *)(iVar20 + 0xc) = 0;
            }
            *(uint2 *)(iVar20 + 0x48) = (uint2)(param_1[0x265] == 0);
            func_0x00011d6fd350(param_1,*(xunknown4 *)(iVar20 + 8),*(xunknown8 *)(iVar20 + 0x28));
            iVar20 = *(int8 *)(param_1 + 6);
          }
        }
        else if (uVar27 < 9) {
          if (uVar27 == 6) {
            if ((((*(uint2 *)*pxVar26 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d7aa600 >> 1 & 1) != 0)) &&
               ((*(int2 *)*pxRam000000011d7aa610 != 0 && (iVar13 = func_0x00011da31800(&xStack_18), iVar13 == 0)))) {
              if (((*(uint2 *)*pxVar26 >> 1 & 1) != 0) &&
                 (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
                (*pcVar23)(xRam000000011d7aa668,xStack_18 & 0xffffffff,xRam000000011d7aa618,0xdb,
                           (int8)*(int2 *)(*(int8 *)(param_1 + 6) + 4));
              }
              iVar2 = *(int2 *)*pxRam000000011d7aa610;
              if (iVar2 != -1) {
                *(int2 *)*pxRam000000011d7aa610 = iVar2 + -1;
              }
            }
            iVar20 = *(int8 *)(param_1 + 6);
            if (param_2 == '\0') {
              if (*(int4 *)(iVar20 + 8) == 0) {
                *(int8 *)(param_1 + 0x24e) = iVar20;
              }
              else {
                *(int8 *)(param_1 + 0x250) = iVar20;
              }
              *(xunknown8 *)(param_1 + 0x1f0) = *(xunknown8 *)(param_1 + 0x178);
              *(xunknown8 *)(param_1 + 0x1f2) = *(xunknown8 *)(param_1 + 0x17a);
              *(xunknown8 *)(param_1 + 500) = *(xunknown8 *)(param_1 + 0x17c);
              *(xunknown8 *)(param_1 + 0x1f6) = *(xunknown8 *)(param_1 + 0x17e);
              *(xunknown8 *)(param_1 + 0x1f8) = *(xunknown8 *)(param_1 + 0x180);
              *(xunknown8 *)(param_1 + 0x1fa) = *(xunknown8 *)(param_1 + 0x182);
              *(xunknown2 *)(iVar20 + 0x48) = 0;
              func_0x00011d6fc390(param_1,*(xunknown8 *)(iVar20 + 0x28));
              iVar20 = *(int8 *)(param_1 + 6);
            }
          }
          else {
            if (uVar27 != 7) {
              pxRam000000011d7aa5f8 = pxVar26;
              return 0xd;
            }
            if (((((*(uint2 *)*pxVar26 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d7aa600 >> 1 & 1) != 0)) &&
                (*(int2 *)*pxRam000000011d7aa610 != 0)) && (iVar13 = func_0x00011da31800(&xStack_18), iVar13 == 0)) {
              if (((*(uint2 *)*pxRam000000011d7aa5f8 >> 1 & 1) != 0) &&
                 (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
                (*pcVar23)(xRam000000011d7aa648,xStack_18 & 0xffffffff,xRam000000011d7aa618,199,
                           (int8)*(int2 *)(*(int8 *)(param_1 + 6) + 4));
              }
              iVar2 = *(int2 *)*pxRam000000011d7aa610;
              if (iVar2 != -1) {
                *(int2 *)*pxRam000000011d7aa610 = iVar2 + -1;
              }
            }
            iVar20 = *(int8 *)(param_1 + 6);
            if (param_2 == '\0') {
              if (*(int4 *)(iVar20 + 8) == 0) {
                puVar31 = param_1 + 400;
                *(int8 *)(param_1 + 0x252) = iVar20;
              }
              else {
                puVar31 = param_1 + 0x19c;
                *(int8 *)(param_1 + 0x254) = iVar20;
              }
              *(xunknown8 *)(param_1 + 0x184) = *(xunknown8 *)(param_1 + 0x148);
              *(xunknown8 *)(param_1 + 0x186) = *(xunknown8 *)(param_1 + 0x14a);
              *(xunknown8 *)(param_1 + 0x188) = *(xunknown8 *)(param_1 + 0x14c);
              *(xunknown8 *)(param_1 + 0x18a) = *(xunknown8 *)(param_1 + 0x14e);
              *(xunknown8 *)(param_1 + 0x18c) = *(xunknown8 *)(param_1 + 0x150);
              *(xunknown8 *)(param_1 + 0x18e) = *(xunknown8 *)(param_1 + 0x152);
              *(xunknown8 *)(iVar20 + 0x30) = 0;
              *(xunknown4 *)(iVar20 + 0x38) = param_1[0x184];
              *(xunknown4 *)(iVar20 + 0x3c) = param_1[0x185];
              if (*(char *)(param_1 + 0x1ff) == '\0') {
                *(xunknown1 *)(iVar20 + 0xc) = 0;
              }
              piVar21 = (int4 *)func_0x00011d4ec7a0(*(xunknown2 *)(iVar20 + 0x16));
              if (piVar21 == (int4 *)0x0) {
code_r0x00011d7a9dc4:
                func_0x00011d6fd000(*(xunknown4 *)(iVar20 + 8),param_1 + 0x184,0,puVar31);
              }
              else {
                iVar13 = *piVar21;
                piVar21 = (int4 *)func_0x00011d4ec7a0(*(xunknown2 *)((int8)piVar21 + 0x16));
                bVar10 = false;
                if (piVar21 != (int4 *)0x0) {
                  bVar10 = *piVar21 == 1;
                }
                if ((!bVar10 && iVar13 != 1) || (*(int8 *)(param_1 + 0xcc) == 0)) goto code_r0x00011d7a9dc4;
                *puVar31 = (uint4)*(uint2 *)(*(int8 *)(param_1 + 0xcc) + 0x32);
                puVar31[1] = (uint4)*(uint2 *)(*(int8 *)(param_1 + 0xcc) + 0x36);
              }
              *(uint2 *)(iVar20 + 0x48) = (uint2)(param_1[0x265] == 0);
              func_0x00011d6fd1b0(param_1,*(xunknown4 *)(iVar20 + 8),*(xunknown8 *)(iVar20 + 0x28));
code_r0x00011d7a99f8:
              iVar20 = *(int8 *)(param_1 + 6);
            }
          }
        }
        else if (uVar27 == 9) {
          if ((((*(uint2 *)*pxVar26 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d7aa600 >> 1 & 1) != 0)) &&
             ((*(int2 *)*pxRam000000011d7aa610 != 0 && (iVar13 = func_0x00011da31800(&xStack_18), iVar13 == 0)))) {
            if (((*(uint2 *)*pxVar26 >> 1 & 1) != 0) &&
               (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
              (*pcVar23)(xRam000000011d7aa658,xStack_18 & 0xffffffff,xRam000000011d7aa618,0xd1,
                         (int8)*(int2 *)(*(int8 *)(param_1 + 6) + 4));
            }
            iVar2 = *(int2 *)*pxRam000000011d7aa610;
            if (iVar2 != -1) {
              *(int2 *)*pxRam000000011d7aa610 = iVar2 + -1;
            }
          }
          uVar9 = xStack_18 >> 0x20;
          xStack_18 = xStack_18 & 0xffffffff00000000;
          if (param_2 != '\0') goto code_r0x00011d7a9250;
          if (*(int8 *)(param_1 + 0xc6) == 0) goto code_r0x00011d7a9d60;
          iVar20 = *(int8 *)(param_1 + 6);
          if (*(int4 *)(iVar20 + 8) == 0) {
            *(int8 *)(param_1 + 0x25a) = iVar20;
          }
          else {
            *(int8 *)(param_1 + 0x25c) = iVar20;
          }
          *(xunknown8 *)(param_1 + 0x1c0) = *(xunknown8 *)(param_1 + 0x178);
          *(xunknown8 *)(param_1 + 0x1c2) = *(xunknown8 *)(param_1 + 0x17a);
          *(xunknown8 *)(param_1 + 0x1c4) = *(xunknown8 *)(param_1 + 0x17c);
          *(xunknown8 *)(param_1 + 0x1c6) = *(xunknown8 *)(param_1 + 0x17e);
          *(xunknown8 *)(param_1 + 0x1c8) = *(xunknown8 *)(param_1 + 0x180);
          *(xunknown8 *)(param_1 + 0x1ca) = *(xunknown8 *)(param_1 + 0x182);
          *(xunknown8 *)(iVar20 + 0x30) = 0;
          *(xunknown4 *)(iVar20 + 0x38) = param_1[0x1c0];
          *(xunknown4 *)(iVar20 + 0x3c) = param_1[0x1c1];
          iVar13 = *(int4 *)(*(int8 *)(param_1 + 0xc6) + 0xc2c);
          if ((iVar13 == 9) || ((iVar13 == 10 && (*(char *)(*(int8 *)(param_1 + 0xc6) + 0xb2e) != '\0')))) {
            *(xunknown1 *)(iVar20 + 0xc) = 0;
          }
          else {
            *(xunknown1 *)(iVar20 + 0xc) = 1;
          }
          iVar25 = *(int8 *)(param_1 + 0xca);
          if (iVar25 == 0) {
            xVar6 = 0x12224;
            xStack_18 = CONCAT44((int4)uVar9,0x12224);
          }
          else {
            func_0x00011d72f590(*(xunknown8 *)(iVar25 + 0x10),*(xunknown4 *)(iVar25 + 0x18),
                                *(xunknown4 *)(iVar25 + 0x60),&xStack_18);
            xVar6 = (xunknown4)xStack_18;
          }
          *(uint2 *)(iVar20 + 0x48) = (uint2)(param_1[0x265] == 0);
          func_0x00011d6fd480(param_1,xVar6,*(xunknown8 *)(iVar20 + 0x28));
          iVar20 = *(int8 *)(param_1 + 6);
        }
        else {
          if (uVar27 != 10) {
            pxRam000000011d7aa5f8 = pxVar26;
            return 0xd;
          }
          if (((((*(uint2 *)*pxVar26 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d7aa600 >> 1 & 1) != 0)) &&
              (*(int2 *)*pxRam000000011d7aa610 != 0)) && (iVar13 = func_0x00011da31800(&xStack_18), iVar13 == 0)) {
            if (((*(uint2 *)*pxRam000000011d7aa5f8 >> 1 & 1) != 0) &&
               (pcVar23 = (code *)func_0x00011ca368dc(), pcVar23 != (code *)0x0)) {
              (*pcVar23)(xRam000000011d7aa660,xStack_18 & 0xffffffff,xRam000000011d7aa618,0xd6,
                         (int8)*(int2 *)(*(int8 *)(param_1 + 6) + 4));
            }
            iVar2 = *(int2 *)*pxRam000000011d7aa610;
            if (iVar2 != -1) {
              *(int2 *)*pxRam000000011d7aa610 = iVar2 + -1;
            }
          }
          iVar20 = *(int8 *)(param_1 + 6);
          if (param_2 == '\0') {
            if (*(int4 *)(iVar20 + 8) == 0) {
              *(int8 *)(param_1 + 0x25e) = iVar20;
            }
            else {
              *(int8 *)(param_1 + 0x260) = iVar20;
            }
            piVar21 = (int4 *)(iVar20 + (int8)(int4)(int2)(*(int2 *)(iVar20 + 4) - *(int2 *)(iVar20 + 0xe)) * -0x2d0);
            if (*piVar21 == 9) {
              *(xunknown8 *)(param_1 + 0x1cc) = *(xunknown8 *)(param_1 + 0x1c0);
              *(xunknown8 *)(param_1 + 0x1ce) = *(xunknown8 *)(param_1 + 0x1c2);
              *(xunknown8 *)(param_1 + 0x1d0) = *(xunknown8 *)(param_1 + 0x1c4);
              *(xunknown8 *)(param_1 + 0x1d2) = *(xunknown8 *)(param_1 + 0x1c6);
              *(xunknown8 *)(param_1 + 0x1d4) = *(xunknown8 *)(param_1 + 0x1c8);
              *(xunknown8 *)(param_1 + 0x1d6) = *(xunknown8 *)(param_1 + 0x1ca);
            }
            else {
              puVar28 = *(uint2 **)(piVar21 + 10);
              *(xunknown8 *)(param_1 + 0x1ce) = 0;
              *(xunknown8 *)(param_1 + 0x1d0) = 0;
              xVar24 = *(xunknown8 *)(*(int8 *)(param_1 + 0xc6) + 0x1e8);
              *(xunknown8 *)(param_1 + 0x1d2) = 0;
              *(xunknown8 *)(param_1 + 0x1d6) = xVar24;
              param_1[0x1d4] =
                   ((uint4)*puVar28 - (uint4)*(uint2 *)(param_1 + 0x1d6)) - (uint4)*(uint2 *)((int8)param_1 + 0x75a);
              param_1[0x1d5] =
                   ((uint4)puVar28[1] - (uint4)*(uint2 *)(param_1 + 0x1d7)) - (uint4)*(uint2 *)((int8)param_1 + 0x75e)
              ;
              param_1[0x1cc] = (uint4)*puVar28;
              param_1[0x1cd] = (uint4)puVar28[1];
            }
            *(xunknown8 *)(iVar20 + 0x30) = 0;
            *(xunknown4 *)(iVar20 + 0x38) = param_1[0x1cc];
            *(xunknown4 *)(iVar20 + 0x3c) = param_1[0x1cd];
            if ((*(char *)(*(int8 *)(param_1 + 0xc6) + 0xb2d) == '\0') ||
               (*(int4 *)(*(int8 *)(param_1 + 0xc6) + 0x870) == 0)) {
              *(xunknown1 *)(iVar20 + 0xc) = 1;
            }
            else {
              *(xunknown1 *)(iVar20 + 0xc) = 0;
            }
            *(uint2 *)(iVar20 + 0x48) = (uint2)(param_1[0x265] == 0);
            iVar13 = func_0x00011d72e6d0(param_1,*(xunknown8 *)(iVar20 + 0x28));
joined_r0x00011d7a9248:
            if (iVar13 != 0) goto code_r0x00011d7a93c8;
code_r0x00011d7a9250:
            iVar20 = *(int8 *)(param_1 + 6);
          }
        }
code_r0x00011d7a95b8:
        *(int8 *)(param_1 + 6) = iVar20 + 0x2d0;
        uVar27 = *(uint4 *)(iVar20 + 0x2d0);
        pxVar26 = pxRam000000011d7aa5f8;
      } while( true );
    }
  }
  return 0xd;
}
