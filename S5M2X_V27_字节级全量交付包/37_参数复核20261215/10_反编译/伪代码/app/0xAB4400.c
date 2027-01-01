
/* WARNING: Type propagation algorithm not settling */

void F_AB4400(xunknown4 param_1)

{
  uint1 uVar1;
  uint4 uVar2;
  xunknown4 xVar3;
  uint2 uVar4;
  int2 iVar5;
  uint1 uVar6;
  uint4 uVar7;
  xunknown8 *pxVar8;
  int8 iVar9;
  uint4 uVar10;
  bool bVar11;
  int4 iVar12;
  code *pcVar13;
  char *pcVar14;
  xunknown8 xVar15;
  uint8 uVar16;
  uint1 uVar17;
  uint1 uVar18;
  uint8 uVar19;
  int8 iVar20;
  uint8 uVar21;
  int8 iVar22;
  uint4 uStack_4;
  
  iVar22 = (int8)(int2)param_1;
  uVar2 = *(uint4 *)(iRam000000011d4eb088 + iVar22 * 0x2d0 + 8);
  if ((((*puRam000000011d4eb090 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4eb098 >> 3 & 1) != 0)) &&
     (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
    (*pcVar13)(xRam000000011d4eb0b0,xRam000000011d4eb0a8,0xe26,xRam000000011d4eb0a0,uVar2);
  }
  iVar9 = iRam000000011d4eb0d8;
  pxVar8 = pxRam000000011d4eb098;
  if (uVar2 < 2) {
    uVar21 = (uint8)uVar2;
    while (iVar12 = func_0x00011ca364bc(*(xunknown4 *)(iVar9 + uVar21 * 4),0x111f1111,1,&uStack_4,0xffffffff),
          pxVar8 = pxRam000000011d4eb098, iVar12 == 0) {
      iVar12 = func_0x00011ca375a4(*(xunknown4 *)(iVar9 + uVar21 * 4),~uStack_4);
      uVar10 = uStack_4;
      pxVar8 = pxRam000000011d4eb098;
      if (iVar12 != 0) {
        uVar4 = *(uint2 *)*pxRam000000011d4eb098;
        if ((*puRam000000011d4eb090 & 1) != 0) {
          if ((uVar4 & 4) == 0) goto code_r0x00011d4eaa58;
          pcVar13 = (code *)func_0x00011ca368dc();
          if (pcVar13 != (code *)0x0) {
            (*pcVar13)(xRam000000011d4eb0f0,0xe59,xRam000000011d4eb0b8,xRam000000011d4eb0a8,0xe59,xRam000000011d4eb0a0
                       ,(int8)*(int2 *)(iRam000000011d4eb088 + iVar22 * 0x2d0 + 4),iVar12);
          }
          uVar4 = *(uint2 *)*pxVar8;
        }
        if (((uVar4 & 4) == 0) || (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0))
        goto code_r0x00011d4eaa58;
        xVar15 = 0xe5a;
        xVar3 = *(xunknown4 *)(iRam000000011d4eb088 + iVar22 * 0x2d0 + 8);
        goto code_r0x00011d4eabb4;
      }
      if ((uStack_4 & 0x1f0000) != 0) {
        iVar5 = *(int2 *)(iRam000000011d4eb0f8 + uVar21 * 2);
        uVar16 = (uint8)iVar5;
        uVar7 = uStack_4 >> 0x10;
        iVar20 = *(int8 *)(iRam000000011d4eb088 + uVar16 * 0x2d0 + 0x28);
        if ((uVar7 & 1) == 0) {
          bVar11 = false;
        }
        else {
          uVar19 = uVar16;
          if (((*puRam000000011d4eb090 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4eb098 >> 3 & 1) != 0)) {
            pcVar13 = (code *)func_0x00011ca368dc();
            uVar19 = (uint8)(uint4)(int4)iVar5;
            if (pcVar13 != (code *)0x0) {
              (*pcVar13)(xRam000000011d4eb108,xRam000000011d4eb100,0x1018,xRam000000011d4eb0a0,uVar2);
              uVar19 = (uint8)(uint4)(int4)iVar5;
            }
          }
          bVar11 = *(char *)(iVar20 + 5) != '\0';
          iVar12 = func_0x00011d4e5de0(uVar19 & 0xffffffff,0);
          if (iVar12 != 0) {
            if ((((*puRam000000011d4eb090 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4eb098 >> 2 & 1) != 0)) &&
               (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
              (*pcVar13)(xRam000000011d4eb110,0x1023,xRam000000011d4eb0b8,xRam000000011d4eb100,0x1023,
                         xRam000000011d4eb0a0,(int8)*(int2 *)(iRam000000011d4eb088 + uVar16 * 0x2d0 + 4));
            }
            goto code_r0x00011d4ea5b4;
          }
          iVar12 = func_0x00011d417a80(uVar19 & 0xffffffff);
          uVar16 = uVar19 & 0xffffffff;
          if (((iVar12 != 0) && ((*puRam000000011d4eb090 & 1) != 0)) &&
             ((*(uint2 *)*pxRam000000011d4eb098 >> 2 & 1) != 0)) {
            pcVar13 = (code *)func_0x00011ca368dc();
            uVar16 = uVar19 & 0xffffffff;
            if (pcVar13 != (code *)0x0) {
              (*pcVar13)(xRam000000011d4eb118,0x102a,xRam000000011d4eb0b8,xRam000000011d4eb100,0x102a,
                         xRam000000011d4eb0a0,uVar2);
              uVar16 = uVar19 & 0xffffffff;
            }
          }
        }
        uVar18 = bVar11;
        if ((uVar10 >> 0x11 & 1) != 0) {
          uVar19 = uVar16;
          if (((*puRam000000011d4eb090 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4eb098 >> 3 & 1) != 0)) {
            pcVar13 = (code *)func_0x00011ca368dc();
            uVar19 = uVar16 & 0xffffffff;
            if (pcVar13 != (code *)0x0) {
              (*pcVar13)(xRam000000011d4eb120,xRam000000011d4eb100,0x102f,xRam000000011d4eb0a0,uVar2);
              uVar19 = uVar16 & 0xffffffff;
            }
          }
          uVar16 = uVar19;
          uVar18 = bVar11 | 2;
          if (*(char *)(iVar20 + 6) == '\0') {
            uVar18 = bVar11;
          }
        }
        uVar19 = uVar16;
        uVar17 = uVar18;
        if ((uVar10 >> 0x12 & 1) != 0) {
          if (((*puRam000000011d4eb090 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4eb098 >> 3 & 1) != 0)) {
            pcVar13 = (code *)func_0x00011ca368dc();
            uVar19 = uVar16 & 0xffffffff;
            if (pcVar13 != (code *)0x0) {
              (*pcVar13)(xRam000000011d4eb128,xRam000000011d4eb100,0x103a,xRam000000011d4eb0a0,uVar2);
              uVar19 = uVar16 & 0xffffffff;
            }
          }
          uVar17 = uVar18 | 4;
          if (*(char *)(iVar20 + 7) == '\0') {
            uVar17 = uVar18;
          }
        }
        uVar16 = uVar19;
        if ((uVar10 >> 0x13 & 1) == 0) {
code_r0x00011d4ea910:
          if ((uVar7 & 0x10) != 0) {
code_r0x00011d4ea914:
            uVar19 = uVar16;
            if (((*puRam000000011d4eb090 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4eb098 >> 3 & 1) != 0)) {
              pcVar13 = (code *)func_0x00011ca368dc();
              uVar19 = uVar16 & 0xffffffff;
              if (pcVar13 != (code *)0x0) {
                (*pcVar13)(xRam000000011d4eb138,xRam000000011d4eb100,0x1050,xRam000000011d4eb0a0,uVar2);
                uVar19 = uVar16 & 0xffffffff;
              }
            }
            uVar16 = uVar19;
            if (*(char *)(iVar20 + 9) != '\0') {
              uVar17 = uVar17 | 0x10;
              goto code_r0x00011d4ea93c;
            }
          }
          if (uVar17 == 0) goto code_r0x00011d4ea5b4;
        }
        else {
          if (((*puRam000000011d4eb090 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4eb098 >> 3 & 1) != 0)) {
            pcVar13 = (code *)func_0x00011ca368dc();
            uVar16 = uVar19 & 0xffffffff;
            if (pcVar13 != (code *)0x0) {
              (*pcVar13)(xRam000000011d4eb130,xRam000000011d4eb100,0x1045,xRam000000011d4eb0a0,uVar2);
              uVar16 = uVar19 & 0xffffffff;
            }
          }
          if (*(char *)(iVar20 + 8) == '\0') goto code_r0x00011d4ea910;
          uVar17 = uVar17 | 8;
          if ((uVar7 & 0x10) != 0) goto code_r0x00011d4ea914;
        }
code_r0x00011d4ea93c:
        func_0x00011d40b260(uVar16 & 0xffffffff,0x16,uVar17);
      }
code_r0x00011d4ea5b4:
      uVar10 = uStack_4;
      if ((uStack_4 & 0x1111) != 0) {
        iVar5 = *(int2 *)(iRam000000011d4eb0f8 + uVar21 * 2);
        if ((uStack_4 & 1) == 0) {
          uVar18 = 0;
joined_r0x00011d4ea850:
          uVar17 = uVar18;
          if ((((uVar10 & 0x10) != 0) && (uVar17 = uVar18 | 2, (*puRam000000011d4eb090 & 1) != 0)) &&
             ((*(uint2 *)*pxRam000000011d4eb098 >> 2 & 1) != 0)) {
            uVar17 = uVar18 | 2;
            pcVar13 = (code *)func_0x00011ca368dc();
            if (pcVar13 != (code *)0x0) {
              (*pcVar13)(xRam000000011d4eb150,0xfd2,xRam000000011d4eb0b8,xRam000000011d4eb140,0xfd2,
                         xRam000000011d4eb0a0,uVar2);
            }
          }
joined_r0x00011d4ead1c:
          if ((uVar10 >> 8 & 1) != 0) {
            if ((*puRam000000011d4eb090 & 1) != 0) {
code_r0x00011d4ea888:
              if (((*(uint2 *)*pxRam000000011d4eb098 >> 2 & 1) != 0) &&
                 (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
                (*pcVar13)(xRam000000011d4eb158,0xfd7,xRam000000011d4eb0b8,xRam000000011d4eb140,0xfd7,
                           xRam000000011d4eb0a0,uVar2);
              }
            }
code_r0x00011d4ea89c:
            uVar17 = uVar17 | 4;
          }
        }
        else {
          if ((((*puRam000000011d4eb090 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4eb098 >> 3 & 1) != 0)) &&
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
            (*pcVar13)(xRam000000011d4eb148,xRam000000011d4eb140,0xfbe,xRam000000011d4eb0a0,uVar2);
          }
          iVar12 = func_0x00011d417a80((int4)iVar5);
          if (iVar12 == 0) {
joined_r0x00011d4eb080:
            uVar18 = 1;
            goto joined_r0x00011d4ea850;
          }
          if ((*puRam000000011d4eb090 & 1) != 0) {
            if ((*(uint2 *)*pxRam000000011d4eb098 >> 2 & 1) != 0) {
              pcVar13 = (code *)func_0x00011ca368dc();
              if (pcVar13 != (code *)0x0) {
                (*pcVar13)(xRam000000011d4eb118,0xfcd,xRam000000011d4eb0b8,xRam000000011d4eb140,0xfcd,
                           xRam000000011d4eb0a0,uVar2);
              }
              goto joined_r0x00011d4eb080;
            }
            if ((uVar10 & 0x10) != 0) goto code_r0x00011d4eafd0;
            uVar17 = 1;
            if ((uVar10 >> 8 & 1) == 0) goto joined_r0x00011d4ea6d8;
            goto code_r0x00011d4ea888;
          }
          if ((uVar10 & 0x10) != 0) {
code_r0x00011d4eafd0:
            uVar17 = 3;
            goto joined_r0x00011d4ead1c;
          }
          uVar17 = 1;
          if ((uVar10 >> 8 & 1) != 0) goto code_r0x00011d4ea89c;
        }
joined_r0x00011d4ea6d8:
        if ((uVar10 >> 0xc & 1) != 0) {
          if ((((*puRam000000011d4eb090 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4eb098 >> 2 & 1) == 0)) ||
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 == (code *)0x0)) {
            uVar17 = uVar17 | 8;
          }
          else {
            (*pcVar13)(xRam000000011d4eb160,0xfdc,xRam000000011d4eb0b8,xRam000000011d4eb140,0xfdc,xRam000000011d4eb0a0
                       ,uVar2);
            uVar17 = uVar17 | 8;
          }
        }
        *(xunknown1 *)(iRam000000011d4eb168 + uVar21) = 0;
        pcVar14 = *(char **)(iRam000000011d4eb088 + (int8)(int4)iVar5 * 0x2d0 + 0x28);
        uVar18 = *pcVar14 != '\0' | 2;
        if (pcVar14[1] == '\0') {
          uVar18 = *pcVar14 != '\0';
        }
        uVar6 = (pcVar14[2] != '\0') << 2;
        uVar1 = uVar6 | 8;
        if (pcVar14[3] == '\0') {
          uVar1 = uVar6;
        }
        uVar17 = (uVar18 | uVar1) & uVar17;
        if (uVar17 != 0) {
          func_0x00011d40b260((int4)iVar5,0x15,uVar17);
        }
      }
      if ((uStack_4 >> 0x18 & 1) != 0) {
        iVar5 = *(int2 *)(iRam000000011d4eb0f8 + uVar21 * 2);
        if ((((*puRam000000011d4eb090 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4eb098 >> 3 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d4eb178,xRam000000011d4eb170,0x106b,xRam000000011d4eb0a0,
                     (int8)*(int2 *)(iRam000000011d4eb088 + (int8)(int4)iVar5 * 0x2d0 + 4));
        }
        iVar12 = func_0x00011d4e6250((int4)iVar5,0);
        if (((iVar12 != 0) && ((*puRam000000011d4eb090 & 1) != 0)) &&
           (((*(uint2 *)*pxRam000000011d4eb098 >> 2 & 1) != 0 &&
            (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)))) {
          (*pcVar13)(xRam000000011d4eb180,0x1087,xRam000000011d4eb0b8,xRam000000011d4eb170,0x1087,xRam000000011d4eb0a0
                     ,(int8)*(int2 *)(iRam000000011d4eb088 + (int8)(int4)iVar5 * 0x2d0 + 4));
        }
      }
    }
    uVar4 = *(uint2 *)*pxRam000000011d4eb098;
    if ((*puRam000000011d4eb090 & 1) != 0) {
      if ((uVar4 & 4) == 0) goto code_r0x00011d4eaa58;
      pcVar13 = (code *)func_0x00011ca368dc();
      if (pcVar13 != (code *)0x0) {
        (*pcVar13)(xRam000000011d4eb0e0,0xe33,xRam000000011d4eb0b8,xRam000000011d4eb0a8,0xe33,xRam000000011d4eb0a0,
                   (int8)*(int2 *)(iRam000000011d4eb088 + iVar22 * 0x2d0 + 4),iVar12);
      }
      uVar4 = *(uint2 *)*pxVar8;
    }
    if (((uVar4 & 4) != 0) && (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
      xVar15 = 0xe34;
      xVar3 = *(xunknown4 *)(iRam000000011d4eb088 + iVar22 * 0x2d0 + 8);
code_r0x00011d4eabb4:
      (*pcVar13)(xRam000000011d4eb0e8,xVar15,xRam000000011d4eb0b8,xRam000000011d4eb0c8,xVar15,xVar3,iVar12);
      func_0x00011ca36de4();
      return;
    }
code_r0x00011d4eaa58:
    func_0x00011ca36de4();
    return;
  }
  uVar4 = *(uint2 *)*pxRam000000011d4eb098;
  if ((*puRam000000011d4eb090 & 1) != 0) {
    if ((uVar4 & 4) == 0) goto code_r0x00011d4ea4c4;
    pcVar13 = (code *)func_0x00011ca368dc();
    if (pcVar13 != (code *)0x0) {
      (*pcVar13)(xRam000000011d4eb0c0,0xe29,xRam000000011d4eb0b8,xRam000000011d4eb0a8,0xe29,xRam000000011d4eb0a0,
                 param_1,*(xunknown4 *)(iRam000000011d4eb088 + iVar22 * 0x2d0 + 8),uVar2);
    }
    uVar4 = *(uint2 *)*pxVar8;
  }
  if (((uVar4 & 4) != 0) && (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
    (*pcVar13)(xRam000000011d4eb0d0,0xe2a,xRam000000011d4eb0b8,xRam000000011d4eb0c8,0xe2a,
               *(xunknown4 *)(iRam000000011d4eb088 + iVar22 * 0x2d0 + 8),uVar2);
  }
code_r0x00011d4ea4c4:
  func_0x00011ca36de4();
  return;
}
