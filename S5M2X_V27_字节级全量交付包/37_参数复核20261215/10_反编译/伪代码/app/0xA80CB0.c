
void F_A80CB0(void)

{
  uint4 uVar1;
  uint4 uVar2;
  xunknown4 xVar3;
  int4 iVar4;
  int8 iVar5;
  code *pcVar6;
  uint4 uVar7;
  char *pcVar8;
  xunknown8 xVar9;
  xunknown8 xVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint8 uVar13;
  int2 *piVar14;
  xunknown2 *pxVar15;
  int4 iVar16;
  int8 iVar17;
  uint4 uVar18;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4b75d0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b75d8 >> 3 & 1) != 0)) &&
     (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
    (*pcVar6)(xRam000000011d4b75f0,xRam000000011d4b75e8,0x1772,xRam000000011d4b75e0);
  }
  xVar3 = *pxRam000000011d4b75f8;
code_r0x00011d4b6d00:
  func_0x00011ca364bc(xVar3,0xfff,1,&uStack_4,0xffffffff);
  iVar17 = 0;
  uVar18 = 0;
  xVar3 = *pxRam000000011d4b75f8;
  iVar16 = 0;
  uVar7 = 0xf;
  uVar1 = uStack_4 & 0xf;
  uStack_4 = uStack_4 & 0xfff;
  do {
    if (uVar1 != 0) {
      func_0x00011ca375a4(xVar3,~uVar7);
      uVar7 = *(uint4 *)(iRam000000011d4b7600 + iVar17 * 8 + 4);
      if (iVar17 == 0) {
        if ((uVar1 & 1) == 0) {
          uVar12 = 0;
code_r0x00011d4b7434:
          uVar11 = uVar12;
          if ((((uVar1 & 2) != 0) && (uVar11 = uVar12 | 2, (*puRam000000011d4b75d0 >> 3 & 1) != 0)) &&
             ((*(uint2 *)*pxRam000000011d4b75d8 >> 3 & 1) != 0)) {
            uVar11 = uVar12 | 2;
            pcVar6 = (code *)func_0x00011ca368dc();
            if (pcVar6 != (code *)0x0) {
              (*pcVar6)(xRam000000011d4b7618,xRam000000011d4b7608,0x1931,xRam000000011d4b75e0,0);
            }
          }
        }
        else {
          if (((*puRam000000011d4b75d0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b75d8 >> 3 & 1) != 0)) {
            pcVar6 = (code *)func_0x00011ca368dc();
            if (pcVar6 == (code *)0x0) {
              uVar12 = 1;
            }
            else {
              (*pcVar6)(xRam000000011d4b7610,xRam000000011d4b7608,0x192b,xRam000000011d4b75e0,0);
              uVar12 = 1;
            }
            goto code_r0x00011d4b7434;
          }
          uVar11 = 3;
          if ((uVar1 & 2) == 0) {
            uVar11 = 1;
          }
        }
        if ((uVar1 >> 2 & 1) != 0) {
          if ((((*puRam000000011d4b75d0 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b75d8 >> 2 & 1) == 0)) ||
             (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) {
            uVar11 = uVar11 | 4;
          }
          else {
            (*pcVar6)(xRam000000011d4b7628,0x1943,xRam000000011d4b7620,xRam000000011d4b7608,0x1943,
                      xRam000000011d4b75e0,0);
            uVar11 = uVar11 | 4;
          }
        }
        if ((uVar1 >> 3 & 1) != 0) {
          if ((((*puRam000000011d4b75d0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b75d8 >> 2 & 1) != 0)) &&
             (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
            xVar10 = 0;
            xVar9 = 0x1949;
code_r0x00011d4b6f88:
            (*pcVar6)(xRam000000011d4b7630,xVar9,xRam000000011d4b7620,xRam000000011d4b7608,xVar9,xRam000000011d4b75e0,
                      xVar10);
          }
code_r0x00011d4b6e10:
          uVar11 = uVar11 | 8;
        }
      }
      else {
        if (((uint4)iVar17 & 0xff) != 1) {
          uVar11 = 0;
          if ((uVar1 >> 8 & 1) != 0) {
            if ((((*puRam000000011d4b75d0 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b75d8 >> 3 & 1) == 0)) ||
               (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) {
              uVar11 = 1;
            }
            else {
              (*pcVar6)(xRam000000011d4b7610,xRam000000011d4b7608,0x197d,xRam000000011d4b75e0,2);
              uVar11 = 1;
            }
          }
          if ((uVar1 >> 9 & 1) != 0) {
            if ((((*puRam000000011d4b75d0 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b75d8 >> 3 & 1) == 0)) ||
               (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) {
              uVar11 = uVar11 | 2;
            }
            else {
              (*pcVar6)(xRam000000011d4b7618,xRam000000011d4b7608,0x1983,xRam000000011d4b75e0,2);
              uVar11 = uVar11 | 2;
            }
          }
          if ((uVar1 >> 10 & 1) != 0) {
            if ((((*puRam000000011d4b75d0 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b75d8 >> 2 & 1) == 0)) ||
               (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) {
              uVar11 = uVar11 | 4;
            }
            else {
              (*pcVar6)(xRam000000011d4b7628,0x1995,xRam000000011d4b7620,xRam000000011d4b7608,0x1995,
                        xRam000000011d4b75e0,2);
              uVar11 = uVar11 | 4;
            }
          }
          if ((uVar1 >> 0xb & 1) == 0) goto code_r0x00011d4b6e14;
          if ((((*puRam000000011d4b75d0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b75d8 >> 2 & 1) != 0)) &&
             (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
            xVar10 = 2;
            xVar9 = 0x199b;
            goto code_r0x00011d4b6f88;
          }
          goto code_r0x00011d4b6e10;
        }
        uVar11 = uVar1 & 0x10;
        if ((uVar1 >> 4 & 1) != 0) {
          if ((((*puRam000000011d4b75d0 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b75d8 >> 3 & 1) == 0)) ||
             (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) {
            uVar11 = 1;
          }
          else {
            (*pcVar6)(xRam000000011d4b7610,xRam000000011d4b7608,0x1954,xRam000000011d4b75e0,1);
            uVar11 = 1;
          }
        }
        if ((uVar1 >> 5 & 1) != 0) {
          if ((((*puRam000000011d4b75d0 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b75d8 >> 3 & 1) == 0)) ||
             (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) {
            uVar11 = uVar11 | 2;
          }
          else {
            (*pcVar6)(xRam000000011d4b7618,xRam000000011d4b7608,0x195a,xRam000000011d4b75e0,1);
            uVar11 = uVar11 | 2;
          }
        }
        if ((uVar1 >> 6 & 1) != 0) {
          if ((((*puRam000000011d4b75d0 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b75d8 >> 2 & 1) == 0)) ||
             (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) {
            uVar11 = uVar11 | 4;
          }
          else {
            (*pcVar6)(xRam000000011d4b7628,0x196c,xRam000000011d4b7620,xRam000000011d4b7608,0x196c,
                      xRam000000011d4b75e0,1);
            uVar11 = uVar11 | 4;
          }
        }
        if ((uVar1 >> 7 & 1) != 0) {
          if ((((*puRam000000011d4b75d0 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b75d8 >> 2 & 1) == 0)) ||
             (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) goto code_r0x00011d4b6e10;
          xVar10 = 1;
          xVar9 = 0x1972;
          goto code_r0x00011d4b6f88;
        }
      }
code_r0x00011d4b6e14:
      uVar7 = uVar7 & 0xffff;
      if ((uVar11 >> 1 & 1) != 0) {
        pxVar15 = (xunknown2 *)((uint8)uVar7 * 0x2e0 + 0x21c + iRam000000011d4b7638);
        uVar13 = 0;
        iVar5 = (int8)(int4)uVar7;
        do {
          if ((iVar16 == (int2)pxVar15[5]) &&
             (((int4)(uint4)*(uint1 *)(iRam000000011d4b7638 + iVar5 * 0x2e0 + (int8)iVar16 + 0x245) >>
               ((uint4)uVar13 & 0x1f) & 1U) != 0)) {
            iVar4 = func_0x00011d4afe90(*pxVar15,0);
            if (iVar4 != 0) {
              if ((((*puRam000000011d4b75d0 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b75d8 >> 2 & 1) == 0)) ||
                 (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) goto code_r0x00011d4b6f00;
              (*pcVar6)(xRam000000011d4b7648,0x19cb,xRam000000011d4b7620,xRam000000011d4b7608,0x19cb,
                        xRam000000011d4b75e0,
                        (int8)*(int2 *)(iRam000000011d4b7640 +
                                        (int8)*(int2 *)(iRam000000011d4b7638 +
                                                        (iVar5 * 0x170 + (int8)(int4)(uint4)uVar13) * 2 + 0x21c) *
                                        0x2d0 + 4));
              xVar3 = *pxRam000000011d4b75f8;
              goto code_r0x00011d4b6d48;
            }
            iVar4 = func_0x00011d417a80(*pxVar15);
            if (((iVar4 != 0) && ((*puRam000000011d4b75d0 & 1) != 0)) &&
               (((*(uint2 *)*pxRam000000011d4b75d8 >> 2 & 1) != 0 &&
                (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)))) {
              (*pcVar6)(xRam000000011d4b7650,0x19d3,xRam000000011d4b7620,xRam000000011d4b7608,0x19d3,
                        xRam000000011d4b75e0,uVar13 & 0xffffffff);
            }
          }
          uVar13 = uVar13 + 1;
          pxVar15 = pxVar15 + 1;
        } while (uVar13 != 5);
        *(xunknown1 *)(iRam000000011d4b7638 + iVar5 * 0x2e0 + (int8)iVar16 + 0x233) = 0;
      }
      piVar14 = (int2 *)((uint8)uVar7 * 0x2e0 + 0x21c + iRam000000011d4b7638);
      iVar5 = 0;
      do {
        if ((iVar16 == piVar14[5]) &&
           (((int4)(uint4)*(uint1 *)(iRam000000011d4b7638 + (int8)(int4)uVar7 * 0x2e0 + (int8)iVar16 + 0x245) >>
             ((uint4)iVar5 & 0x1f) & 1U) != 0)) {
          pcVar8 = *(char **)(iRam000000011d4b7640 + (int8)(int4)*piVar14 * 0x2d0 + 0x28);
          uVar1 = *pcVar8 != '\0' | 2;
          if (pcVar8[1] == '\0') {
            uVar1 = (uint4)(*pcVar8 != '\0');
          }
          uVar2 = (uint4)(pcVar8[2] != '\0') << 2;
          uVar12 = uVar2 | 8;
          if (pcVar8[3] == '\0') {
            uVar12 = uVar2;
          }
          uVar1 = (uVar12 | uVar1) & uVar11;
          if (uVar1 != 0) {
            func_0x00011d40b260((int8)*piVar14,0x1f,uVar1);
          }
        }
        iVar5 = iVar5 + 1;
        piVar14 = piVar14 + 1;
      } while (iVar5 != 5);
code_r0x00011d4b6f00:
      xVar3 = *pxRam000000011d4b75f8;
    }
code_r0x00011d4b6d48:
    iVar17 = iVar17 + 1;
    uVar18 = uVar18 + 4;
    if (iVar17 == 3) goto code_r0x00011d4b6d00;
    iVar16 = (int4)iVar17;
    uVar7 = 0xf << (uint8)(uVar18 & 0x1f);
    uVar1 = uVar7 & uStack_4;
  } while( true );
}
