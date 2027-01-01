
xunknown8 F_A67D80(int2 param_1)

{
  uint4 uVar1;
  uint1 uVar2;
  int2 iVar3;
  int2 iVar4;
  char cVar5;
  int8 iVar6;
  int4 iVar7;
  uint4 uVar8;
  uint4 uVar9;
  uint4 uVar10;
  code *pcVar11;
  uint1 *puVar12;
  xunknown8 xVar13;
  uint4 uVar14;
  int8 iVar15;
  uint8 uVar16;
  int8 iVar17;
  uint8 uVar18;
  uint4 *puVar19;
  int4 iVar20;
  int8 iVar21;
  xunknown1 xStack_28;
  char cStack_12;
  char cStack_11;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  uVar18 = (uint8)param_1;
  iVar15 = iRam000000011d49e998 + uVar18 * 0x2d0;
  uVar1 = *(uint4 *)(iVar15 + 8);
  iVar17 = *(int8 *)(iVar15 + 0x28);
  if ((((*puRam000000011d49e9a0 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d49e9a8 >> 3 & 1) == 0)) ||
     (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
    iVar15 = iRam000000011d49e998 + uVar18 * 0x2d0;
    iVar7 = *(int4 *)(iVar15 + 0x7c);
    iVar6 = iRam000000011d49e998;
  }
  else {
    (*pcVar11)(xRam000000011d49e9c0,xRam000000011d49e9b8,0x1659,xRam000000011d49e9b0,*(xunknown4 *)(iVar15 + 0x7c),
               *(xunknown4 *)(iVar15 + 0x130),*(xunknown4 *)(iVar15 + 0x134));
    iVar15 = iRam000000011d49e998 + uVar18 * 0x2d0;
    iVar7 = *(int4 *)(iVar15 + 0x7c);
    iVar6 = iRam000000011d49e998;
  }
  if (1 < iVar7 - 4U) {
    iRam000000011d49e998 = iVar6;
    return 0;
  }
  iRam000000011d49e998 = iVar6;
  if (*(int4 *)(iVar15 + 0x134) != *(int4 *)(iVar15 + 0x130)) goto code_r0x00011d49de18;
  if ((*(char *)(iVar15 + 0x124) == '\x02' && uVar1 == 1) && (*(int2 *)(iVar15 + 0x138) == 0x303)) {
    uVar14 = (uint4)*(uint1 *)(iVar15 + 0x139);
    iVar20 = 0;
    uVar8 = *puRam000000011d49e9a0;
    uVar2 = *(uint1 *)(iVar15 + 0x138);
code_r0x00011d49dfbc:
    iVar15 = iRam000000011d49e998 + uVar18 * 0x2d0;
    if (uVar2 < 3) {
      *(char *)(iVar15 + 0x139) = (char)*(xunknown4 *)(iVar15 + 8);
    }
    else {
      *(uint1 *)(iVar15 + 0x139) = (char)uVar14 + 2U & 3;
    }
  }
  else {
    iVar15 = iVar6 + uVar18 * 0x2d0;
    xStack_10 = 0x1000000000001;
    xStack_8 = 0x4000000000004;
    uVar8 = *(uint4 *)(iVar15 + 8);
    uVar16 = (uint8)uVar8;
    iVar7 = func_0x00011ca3784c(*(xunknown4 *)(iRam000000011d49e9e8 + uVar16 * 4),0xffffffff);
    puVar19 = puRam000000011d49e9a0;
    if (iVar7 == 0) {
      if (*(int4 *)(iVar15 + 0x7c) - 4U < 2 || *(int4 *)(iVar15 + 0x7c) == 7) {
        if (((*(int2 *)(iVar15 + 0x52) == -1) ||
            (iVar21 = (int8)*(int2 *)(iVar15 + 0x52) * 0x2d0, *(int4 *)(iVar6 + iVar21) != 1)) ||
           (*(char *)(iVar6 + iVar21 + 0xc) != '\x01')) {
          if (*pcRam000000011d49ea00 != '\0') {
            iVar15 = iRam000000011d49ea08 + uVar16 * 0x80000;
            *(uint4 *)(iVar15 + 0x9200) = *(uint4 *)(iVar15 + 0x9200) & 0xfffffffc | 1;
            puVar12 = puRam000000011d49ea10;
            *puRam000000011d49ea10 = 0;
            if ((*(uint4 *)(iVar15 + 0x9200) & 3) != 3) {
              while ((*puVar12 = *puVar12 + 1, *puVar12 < 2 &&
                     (func_0x00011ca3688c(0), (*(uint4 *)(iRam000000011d49ea08 + uVar16 * 0x80000 + 0x9200) & 3) != 3)
                     )) {
                puVar12 = puRam000000011d49ea10;
              }
            }
            iVar15 = iRam000000011d49ea08 + uVar16 * 0x80000;
            *(uint4 *)(iVar15 + 0x9100) = *(uint4 *)(iVar15 + 0x9100) & 0xfffffffc | 1;
            puVar12 = puRam000000011d49ea10;
            *puRam000000011d49ea10 = 0;
            if ((*(uint4 *)(iVar15 + 0x9100) & 3) != 3) {
              while ((*puVar12 = *puVar12 + 1, *puVar12 < 2 &&
                     (func_0x00011ca3688c(0), (*(uint4 *)(iRam000000011d49ea08 + uVar16 * 0x80000 + 0x9100) & 3) != 3)
                     )) {
                puVar12 = puRam000000011d49ea10;
              }
            }
            iVar15 = iRam000000011d49ea08 + uVar16 * 0x80000;
            *(uint4 *)(iVar15 + 0x9200) = *(uint4 *)(iVar15 + 0x9200) & 0xfffffffc;
            puVar12 = puRam000000011d49ea10;
            *puRam000000011d49ea10 = 0;
            if ((*(uint4 *)(iVar15 + 0x9200) & 3) != 2) {
              while ((*puVar12 = *puVar12 + 1, *puVar12 < 2 &&
                     (func_0x00011ca3688c(0), (*(uint4 *)(iRam000000011d49ea08 + uVar16 * 0x80000 + 0x9200) & 3) != 2)
                     )) {
                puVar12 = puRam000000011d49ea10;
              }
            }
            iVar15 = iRam000000011d49ea08 + uVar16 * 0x80000;
            *(uint4 *)(iVar15 + 0x9100) = *(uint4 *)(iVar15 + 0x9100) & 0xfffffffc;
            puVar12 = puRam000000011d49ea10;
            *puRam000000011d49ea10 = 0;
            if ((*(uint4 *)(iVar15 + 0x9100) & 3) != 2) {
              while ((*puVar12 = *puVar12 + 1, *puVar12 < 2 &&
                     (func_0x00011ca3688c(0), (*(uint4 *)(iRam000000011d49ea08 + uVar16 * 0x80000 + 0x9100) & 3) != 2)
                     )) {
                puVar12 = puRam000000011d49ea10;
              }
            }
            *pcRam000000011d49ea00 = '\0';
          }
          xStack_28 = (xunknown1)uVar8;
          iVar15 = iRam000000011d49e998 + uVar18 * 0x2d0;
          if (*(int4 *)(iVar15 + 0x78) == 2) {
            uVar8 = func_0x00011dae7000(xStack_28,&cStack_12);
            puVar19 = puRam000000011d49e9a0;
            if (cStack_12 != '\x02') {
              iVar20 = 1;
              uVar8 = *puRam000000011d49e9a0;
              if (((uVar8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d49e9a8 >> 2 & 1) == 0)) goto code_r0x00011d49df98;
              pcVar11 = (code *)func_0x00011ca368dc();
              if (pcVar11 == (code *)0x0) goto code_r0x00011d49e57c;
              iVar3 = *(int2 *)(iVar15 + 4);
              iVar4 = *(int2 *)(iRam000000011d49ea18 + uVar16 * 2);
              xVar13 = 0xd8f;
code_r0x00011d49e47c:
              iVar20 = 1;
              (*pcVar11)(xRam000000011d49ea20,xVar13,xRam000000011d49e9d0,xRam000000011d49e9c8,xVar13,
                         xRam000000011d49e9b0,(int8)iVar4,(int8)iVar3);
              uVar8 = *puVar19;
              goto code_r0x00011d49df98;
            }
            uVar14 = func_0x00011d49cff0(uVar18 & 0xffffffff,1);
            iVar6 = iRam000000011d49ea18;
            *(xunknown2 *)(iRam000000011d49ea18 + uVar16 * 2) = 0xffff;
            uVar9 = func_0x00011dae7300(xStack_28);
            uVar10 = func_0x00011dae6950(xStack_28);
            uVar14 = uVar9 | uVar10 | uVar8 | uVar14;
            if ((((*puRam000000011d49e9a0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49e9a8 >> 3 & 1) != 0)) &&
               (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
              iVar3 = *(int2 *)(iVar15 + 4);
              iVar4 = *(int2 *)(iVar6 + uVar16 * 2);
              xVar13 = 0xd99;
              goto code_r0x00011d49e91c;
            }
          }
          else {
            uVar8 = func_0x00011dad5010(uVar8 & 0xff,&cStack_11);
            if (cStack_11 == '\0') {
              uVar14 = func_0x00011dad5100(xStack_28,&cStack_11);
              uVar8 = uVar8 | uVar14;
              if (cStack_11 != '\0') {
                uVar14 = 0;
                goto code_r0x00011d49e414;
              }
            }
            else {
              uVar14 = *(uint4 *)((int8)&xStack_10 + uVar16 * 4);
              uVar9 = func_0x00011dad5100(xStack_28,&cStack_11);
              uVar8 = uVar8 | uVar9;
              if (cStack_11 != '\0') {
code_r0x00011d49e414:
                uVar14 = uVar14 | *(uint4 *)((int8)&xStack_8 + uVar16 * 4);
              }
              puVar19 = puRam000000011d49e9a0;
              if (uVar14 != 0) {
                iVar20 = 1;
                uVar8 = *puRam000000011d49e9a0;
                if (((uVar8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d49e9a8 >> 2 & 1) == 0))
                goto code_r0x00011d49df98;
                pcVar11 = (code *)func_0x00011ca368dc();
                if (pcVar11 == (code *)0x0) goto code_r0x00011d49e57c;
                iVar3 = *(int2 *)(iRam000000011d49e998 + uVar18 * 0x2d0 + 4);
                iVar4 = *(int2 *)(iRam000000011d49ea18 + uVar16 * 2);
                xVar13 = 0xd6c;
                goto code_r0x00011d49e47c;
              }
            }
            uVar9 = func_0x00011d49cff0(uVar18 & 0xffffffff,1);
            iVar15 = iRam000000011d49ea18;
            *(xunknown2 *)(iRam000000011d49ea18 + uVar16 * 2) = 0xffff;
            uVar14 = func_0x00011dae2bb0(xStack_28);
            uVar14 = uVar8 | uVar9 | uVar14;
            if ((((*puRam000000011d49e9a0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49e9a8 >> 3 & 1) != 0)) &&
               (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
              iVar3 = *(int2 *)(iRam000000011d49e998 + uVar18 * 0x2d0 + 4);
              iVar4 = *(int2 *)(iVar15 + uVar16 * 2);
              xVar13 = 0xd77;
code_r0x00011d49e91c:
              (*pcVar11)(xRam000000011d49ea28,xRam000000011d49e9c8,xVar13,xRam000000011d49e9b0,(int8)iVar4,(int8)iVar3
                        );
            }
          }
          iVar7 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d49e9e8 + uVar16 * 4));
          puVar19 = puRam000000011d49e9a0;
          if (iVar7 == 0) {
            uVar8 = *puRam000000011d49e9a0;
            if (uVar14 == 0) {
              if (((uVar8 >> 2 & 1) == 0) || ((*(uint2 *)*pxRam000000011d49e9a8 >> 3 & 1) == 0)) {
                iVar20 = 0;
              }
              else {
                pcVar11 = (code *)func_0x00011ca368dc();
                if (pcVar11 != (code *)0x0) {
                  (*pcVar11)(xRam000000011d49ea38,xRam000000011d49e9c8,0xdaf,xRam000000011d49e9b0,
                             (int8)*(int2 *)(iRam000000011d49e998 + uVar18 * 0x2d0 + 4));
                }
                iVar20 = 0;
                uVar8 = *puVar19;
              }
            }
            else {
              if (((uVar8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49e9a8 >> 2 & 1) != 0)) {
                pcVar11 = (code *)func_0x00011ca368dc();
                if (pcVar11 != (code *)0x0) {
                  (*pcVar11)(xRam000000011d49ea30,0xdab,xRam000000011d49e9d0,xRam000000011d49e9c8,0xdab,
                             xRam000000011d49e9b0,(int8)*(int2 *)(iRam000000011d49e998 + uVar18 * 0x2d0 + 4));
                }
                uVar8 = *puVar19;
              }
              iVar20 = 4;
            }
          }
          else {
            iVar20 = 1;
            uVar8 = *puRam000000011d49e9a0;
            if (((uVar8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49e9a8 >> 2 & 1) != 0)) {
              pcVar11 = (code *)func_0x00011ca368dc();
              if (pcVar11 != (code *)0x0) {
                iVar15 = (int8)*(int2 *)(iRam000000011d49e998 + uVar18 * 0x2d0 + 4);
                xVar13 = 0xda6;
                goto code_r0x00011d49e55c;
              }
              goto code_r0x00011d49e57c;
            }
          }
        }
        else {
          if ((((*puRam000000011d49e9a0 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49e9a8 >> 3 & 1) != 0)) &&
             (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
            (*pcVar11)(xRam000000011d49e9f8,xRam000000011d49e9c8,0xd2b,xRam000000011d49e9b0,
                       (int8)*(int2 *)(iVar15 + 4));
          }
          iVar7 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d49e9e8 + uVar16 * 4));
          puVar19 = puRam000000011d49e9a0;
          if (iVar7 == 0) {
            iVar20 = 0;
            uVar8 = *puRam000000011d49e9a0;
          }
          else {
            iVar20 = 1;
            uVar8 = *puRam000000011d49e9a0;
            if (((uVar8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49e9a8 >> 2 & 1) != 0)) {
              pcVar11 = (code *)func_0x00011ca368dc();
              if (pcVar11 != (code *)0x0) {
                iVar15 = (int8)*(int2 *)(iRam000000011d49e998 + uVar18 * 0x2d0 + 4);
                xVar13 = 0xd2f;
                goto code_r0x00011d49e55c;
              }
code_r0x00011d49e57c:
              iVar20 = 1;
              uVar8 = *puVar19;
            }
          }
        }
      }
      else {
        if ((((*puRam000000011d49e9a0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49e9a8 >> 2 & 1) != 0)) &&
           (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
          (*pcVar11)(xRam000000011d49e9e0,0xd1d,xRam000000011d49e9d0,xRam000000011d49e9c8,0xd1d,xRam000000011d49e9b0,
                     (int8)*(int2 *)(iVar15 + 4),*(xunknown4 *)(iVar15 + 0x7c));
        }
        iVar7 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d49e9e8 + uVar16 * 4));
        puVar19 = puRam000000011d49e9a0;
        if (iVar7 == 0) {
          iVar20 = 4;
          uVar8 = *puRam000000011d49e9a0;
        }
        else {
          iVar20 = 1;
          uVar8 = *puRam000000011d49e9a0;
          if (((uVar8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49e9a8 >> 2 & 1) != 0)) {
            pcVar11 = (code *)func_0x00011ca368dc();
            if (pcVar11 == (code *)0x0) goto code_r0x00011d49e57c;
            iVar15 = (int8)*(int2 *)(iRam000000011d49e998 + uVar18 * 0x2d0 + 4);
            xVar13 = 0xd21;
code_r0x00011d49e55c:
            (*pcVar11)(xRam000000011d49e9f0,xVar13,xRam000000011d49e9d0,xRam000000011d49e9c8,xVar13,
                       xRam000000011d49e9b0,iVar15,iVar7);
            goto code_r0x00011d49e57c;
          }
        }
      }
    }
    else {
      iVar20 = 1;
      uVar8 = *puRam000000011d49e9a0;
      if (((uVar8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49e9a8 >> 2 & 1) != 0)) {
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 != (code *)0x0) {
          (*pcVar11)(xRam000000011d49e9d8,0xd15,xRam000000011d49e9d0,xRam000000011d49e9c8,0xd15,xRam000000011d49e9b0,
                     (int8)*(int2 *)(iVar15 + 4),iVar7);
        }
        uVar8 = *puVar19;
      }
    }
code_r0x00011d49df98:
    iVar15 = iRam000000011d49e998 + uVar18 * 0x2d0;
    uVar14 = (uint4)*(uint1 *)(iVar15 + 0x139);
    uVar2 = *(uint1 *)(iVar15 + 0x138);
    if (*(char *)(iVar15 + 0x124) != '\x01') goto code_r0x00011d49dfbc;
    cVar5 = '\0';
    if (uVar2 != 0) {
      cVar5 = (char)((uVar14 + 1) / (uint4)uVar2);
    }
    *(uint1 *)(iVar15 + 0x139) = (char)(uVar14 + 1) - cVar5 * uVar2;
  }
  if ((((uVar8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49e9a8 >> 3 & 1) != 0)) &&
     (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
    iVar15 = iRam000000011d49e998 + uVar18 * 0x2d0;
    (*pcVar11)(xRam000000011d49ea48,xRam000000011d49ea40,0x1380,xRam000000011d49e9b0,uVar14,
               *(xunknown1 *)(iVar15 + 0x139),(int8)*(int2 *)(iVar15 + 4));
  }
  if (iVar20 != 0) {
    if ((((*puRam000000011d49e9a0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49e9a8 >> 2 & 1) != 0)) &&
       (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
      (*pcVar11)(xRam000000011d49ea50,0x167c,xRam000000011d49e9d0,xRam000000011d49e9b8,0x167c,xRam000000011d49e9b0,
                 (int8)*(int2 *)(iRam000000011d49e998 + uVar18 * 0x2d0 + 4));
    }
    return 4;
  }
  *(xunknown1 *)(iVar17 + 0x198) = *(xunknown1 *)(iVar17 + 0x104);
  *(xunknown1 *)(iVar17 + 0x199) = *(xunknown1 *)(iVar17 + 0x92);
  *(xunknown8 *)(iVar17 + 0x1a0) = *(xunknown8 *)(iVar17 + 0x138);
  *(xunknown8 *)(iVar17 + 0x1a8) = *(xunknown8 *)(iVar17 + 0x140);
  *(xunknown8 *)(iVar17 + 0x1b0) = *(xunknown8 *)(iVar17 + 0x148);
  *(xunknown8 *)(iVar17 + 0x1b8) = *(xunknown8 *)(iVar17 + 0x150);
  *(xunknown8 *)(iVar17 + 0x1c0) = *(xunknown8 *)(iVar17 + 0x158);
  *(xunknown8 *)(iVar17 + 0x1c8) = *(xunknown8 *)(iVar17 + 0x160);
  *(xunknown8 *)(iVar17 + 0x1d0) = *(xunknown8 *)(iVar17 + 0x168);
  *(xunknown8 *)(iVar17 + 0x1d8) = *(xunknown8 *)(iVar17 + 0x170);
  *(xunknown8 *)(iVar17 + 0x1e0) = *(xunknown8 *)(iVar17 + 0x178);
  *(xunknown8 *)(iVar17 + 0x1e8) = *(xunknown8 *)(iVar17 + 0x180);
  *(xunknown8 *)(iVar17 + 0x1f0) = *(xunknown8 *)(iVar17 + 0x188);
  *(xunknown8 *)(iVar17 + 0x1f8) = *(xunknown8 *)(iVar17 + 400);
  func_0x00011d40ba20(uVar18 & 0xffffffff,6);
  func_0x00011d49d710(uVar18 & 0xffffffff,0);
code_r0x00011d49de18:
  iVar15 = iRam000000011d49e998 + uVar18 * 0x2d0;
  if (*(uint1 *)(iVar15 + 0x138) != 1) {
    if (*(uint1 *)(iVar15 + 0x138) < 2) {
      return 0;
    }
    if (*(uint1 *)(iVar15 + 0x124) < 2) {
      if (*(uint1 *)(iVar15 + 0x124) != 1) {
        return 0;
      }
      if (*(char *)(iVar15 + 0x139) != '\0') {
        return 0;
      }
    }
    else if (uVar1 != *(uint1 *)(iVar15 + 0x139)) {
      return 0;
    }
  }
  iVar15 = iRam000000011d49e998 + uVar18 * 0x2d0;
  *(int4 *)(iVar15 + 0x134) = *(int4 *)(iVar15 + 0x134) + 1;
  return 0;
}
