
xunknown8 F_A347B0(int2 param_1)

{
  uint4 uVar1;
  uint4 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  int2 iVar5;
  uint4 uVar6;
  uint4 uVar7;
  bool bVar8;
  int4 iVar9;
  int4 iVar10;
  code *pcVar11;
  int8 iVar12;
  uint8 uVar13;
  xunknown8 xVar14;
  uint4 uVar15;
  uint4 uVar16;
  uint4 uVar17;
  uint8 uVar18;
  uint8 *puVar19;
  xunknown8 xVar20;
  xunknown8 xVar21;
  uint8 uVar22;
  uint4 uVar23;
  uint4 uVar24;
  uint4 uVar25;
  uint4 uVar26;
  int8 iVar27;
  int8 iVar28;
  uint8 *puVar29;
  uint8 uVar30;
  uint8 *puVar31;
  int4 iStack_5c;
  xunknown4 xStack_34;
  xunknown1 axStack_2d [4];
  char cStack_29;
  uint8 uStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  uint8 uStack_8;
  
  xStack_34 = 0;
  uVar30 = (uint8)param_1;
  xStack_20 = *pxRam000000011d46b778;
  xStack_18 = pxRam000000011d46b778[1];
  xStack_10 = pxRam000000011d46b778[2];
  uStack_8 = pxRam000000011d46b778[3];
  iVar27 = iRam000000011d46b780 + uVar30 * 0x2d0;
  iVar28 = *(int8 *)(iVar27 + 0x28);
  if (*(char *)(iVar27 + 0xc) != '\x01') {
    if (*(int4 *)(iVar28 + 8) == 1) {
      *(int4 *)(iVar28 + 0x90) = *(int4 *)(iVar28 + 0x18) * *(int4 *)(iVar28 + 0x1c);
      if ((*puRam000000011d46b788 >> 2 & 1) == 0) {
        return 0;
      }
      if ((*(uint2 *)*pxRam000000011d46b7e0 >> 3 & 1) == 0) {
        return 0;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 0;
      }
      (*pcVar11)(xRam000000011d46b838,xRam000000011d46b828,0x75e,xRam000000011d46b7e8,(int8)*(int2 *)(iVar27 + 4),
                 *(xunknown4 *)(iVar28 + 0x90));
      return 0;
    }
    func_0x00011d462a90(uVar30 & 0xffffffff,axStack_2d);
    iVar12 = iRam000000011d46b840;
    xStack_20._0_5_ = CONCAT14(cStack_29,(xunknown4)xStack_20);
    iVar9 = func_0x00011ca36adc(0x33,*(xunknown4 *)(iRam000000011d46b840 + (int8)(int4)cStack_29 * 4),
                                *(xunknown8 *)(iVar28 + 0x88),&uStack_28,0,1,0);
    uVar22 = uStack_28;
    if (iVar9 != 0) {
      if ((*puRam000000011d46b788 & 1) == 0) {
        return 1;
      }
      if ((*(uint2 *)*pxRam000000011d46b7e0 >> 2 & 1) == 0) {
        return 1;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 1;
      }
      (*pcVar11)(xRam000000011d46b848,0x76b,xRam000000011d46b810,xRam000000011d46b828,0x76b,xRam000000011d46b7e8,iVar9
                 ,(int8)*(int2 *)(iVar27 + 4));
      return 1;
    }
    iVar9 = func_0x00011ca36adc(0x33,*(xunknown4 *)(iVar12 + (int8)cStack_29 * 4),*(xunknown8 *)(iVar28 + 0x10),
                                &uStack_28,1,1,0);
    if (iVar9 != 0) {
      if ((*puRam000000011d46b788 & 1) == 0) {
        return 1;
      }
      if ((*(uint2 *)*pxRam000000011d46b7e0 >> 2 & 1) == 0) {
        return 1;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 1;
      }
      (*pcVar11)(xRam000000011d46b850,0x772,xRam000000011d46b810,xRam000000011d46b828,0x772,xRam000000011d46b7e8,iVar9
                 ,(int8)*(int2 *)(iVar27 + 4));
      return 1;
    }
    iVar9 = func_0x00011ca3647c(0x33,*(xunknown4 *)(iVar12 + (int8)cStack_29 * 4),*(xunknown8 *)(iVar28 + 0x88),0,1);
    if (iVar9 != 0) {
      if ((*puRam000000011d46b788 & 1) == 0) {
        return 1;
      }
      if ((*(uint2 *)*pxRam000000011d46b7e0 >> 2 & 1) == 0) {
        return 1;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 1;
      }
      iVar5 = *(int2 *)(iVar27 + 4);
      xVar20 = 0x77b;
      xVar14 = 0x77b;
      xVar21 = xRam000000011d46b858;
code_r0x00011d46b0b4:
      (*pcVar11)(xVar21,xVar14,xRam000000011d46b810,xRam000000011d46b828,xVar20,xRam000000011d46b7e8,iVar9,(int8)iVar5
                );
      return 1;
    }
    iVar9 = func_0x00011ca3647c(0x33,*(xunknown4 *)(iVar12 + (int8)cStack_29 * 4),*(xunknown8 *)(iVar28 + 0x10),1);
    iVar12 = iRam000000011d46b870;
    if (iVar9 != 0) {
      if ((*puRam000000011d46b788 & 1) == 0) {
        return 1;
      }
      if ((*(uint2 *)*pxRam000000011d46b7e0 >> 2 & 1) == 0) {
        return 1;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 1;
      }
      iVar5 = *(int2 *)(iVar27 + 4);
      xVar20 = 0x782;
      xVar14 = 0x782;
      xVar21 = xRam000000011d46b860;
      goto code_r0x00011d46b0b4;
    }
    if (uStack_28 < uVar22) {
      uVar18 = uStack_28;
      uVar13 = uVar22;
    }
    else {
      uVar18 = uVar22;
      uVar13 = uStack_28;
    }
    if (0xffffffff < uVar13 - (uVar18 & 0xfffffffffffff000)) {
      if ((((*puRam000000011d46b788 & 1) == 0) || ((*(uint2 *)*pxRam000000011d46b7e0 >> 2 & 1) == 0)) ||
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
        return 2;
      }
      (*pcVar11)(xRam000000011d46b868,0x799,xRam000000011d46b810,xRam000000011d46b828,0x799,xRam000000011d46b7e8,
                 uVar22,uStack_28,(int4)*(int2 *)(iRam000000011d46b780 + uVar30 * 0x2d0 + 4));
      return 2;
    }
    uStack_8 = uVar18 & 0xf00000000;
    *(xunknown8 *)(iRam000000011d46b870 + (int8)cStack_29 * 8) = 0;
    iVar9 = func_0x00011ca39680(&xStack_20,iVar12 + (int8)cStack_29 * 8);
    if (iVar9 != 0) {
      if ((*puRam000000011d46b788 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d46b7e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 2;
      }
      (*pcVar11)(xRam000000011d46b878,0x7a2,xRam000000011d46b810,xRam000000011d46b828,0x7a2,xRam000000011d46b7e8,iVar9
                 ,0);
      return 2;
    }
    if ((((*puRam000000011d46b788 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46b7e0 >> 3 & 1) != 0)) &&
       (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
      (*pcVar11)(xRam000000011d46b880,xRam000000011d46b828,0x7a4,xRam000000011d46b7e8,
                 (int8)*(int2 *)(iRam000000011d46b780 + uVar30 * 0x2d0 + 4),(int8)cStack_29);
    }
    iVar9 = func_0x00011ca39630((int8)cStack_29 & 0xffffffff,xRam000000011d46b888,(int8)cStack_29,uVar30 & 0xffffffff)
    ;
    if (iVar9 != 0) {
      if ((*puRam000000011d46b788 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d46b7e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 2;
      }
      xVar14 = 0;
      xVar21 = 0x7a8;
code_r0x00011d46b318:
      (*pcVar11)(xRam000000011d46b878,xVar21,xRam000000011d46b810,xRam000000011d46b828,xVar21,xRam000000011d46b7e8,
                 iVar9,xVar14);
      return 2;
    }
    iVar9 = *(int4 *)(iVar28 + 0x80);
    *(int4 *)(iVar28 + 0x90) = iVar9;
    if (iVar9 == 0) {
      if ((((*puRam000000011d46b788 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46b7e0 >> 2 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d46b890,0x7b1,xRam000000011d46b810,xRam000000011d46b828,0x7b1,xRam000000011d46b7e8,
                   (int8)*(int2 *)(iRam000000011d46b780 + uVar30 * 0x2d0 + 4),*(xunknown4 *)(iVar28 + 0x90));
      }
      iVar27 = iRam000000011d46b870;
      func_0x00011ca3a060(*(xunknown8 *)(iRam000000011d46b870 + (int8)cStack_29 * 8));
      *(xunknown8 *)(iVar27 + (int8)cStack_29 * 8) = 0;
      return 2;
    }
    iVar9 = func_0x00011ca39970(*(xunknown8 *)(iRam000000011d46b870 + (int8)cStack_29 * 8),iVar9 << 4,uVar22,
                                *(xunknown8 *)(iVar28 + 0x70),*(xunknown8 *)(iVar28 + 0x78),uStack_28);
    if (iVar9 != 1) {
      if ((*puRam000000011d46b788 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d46b7e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 2;
      }
      xVar14 = 1;
      xVar21 = 0x7bb;
      goto code_r0x00011d46b318;
    }
    if ((((*puRam000000011d46b788 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46b7e0 >> 3 & 1) != 0)) &&
       (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
      (*pcVar11)(xRam000000011d46b898,xRam000000011d46b828,0x7bd,xRam000000011d46b7e8,
                 (int8)*(int2 *)(iRam000000011d46b780 + uVar30 * 0x2d0 + 4),(int8)cStack_29);
    }
    iVar27 = iRam000000011d46b8a0;
    iVar9 = func_0x00011ca364bc(*(xunknown4 *)(iRam000000011d46b8a0 + (int8)cStack_29 * 4),0x200,1,&xStack_34,5000);
    if (iVar9 != 0) {
      if ((((*puRam000000011d46b788 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46b7e0 >> 2 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d46b8a8,0x7c2,xRam000000011d46b810,xRam000000011d46b828,0x7c2,xRam000000011d46b7e8,
                   (int8)*(int2 *)(iRam000000011d46b780 + uVar30 * 0x2d0 + 4),iVar9);
      }
      iVar27 = iRam000000011d46b870;
      func_0x00011ca3a060(*(xunknown8 *)(iRam000000011d46b870 + (int8)cStack_29 * 8));
      *(xunknown8 *)(iVar27 + (int8)cStack_29 * 8) = 0;
      return 4;
    }
    func_0x00011ca375a4(*(xunknown4 *)(iVar27 + (int8)cStack_29 * 4),0xfffffdff);
    if ((((*puRam000000011d46b788 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46b7e0 >> 3 & 1) != 0)) &&
       (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
      (*pcVar11)(xRam000000011d46b8b0,xRam000000011d46b828,0x7cb,xRam000000011d46b7e8,
                 (int8)*(int2 *)(iRam000000011d46b780 + uVar30 * 0x2d0 + 4),(int8)cStack_29);
    }
    iVar27 = iRam000000011d46b870;
    func_0x00011ca3a060(*(xunknown8 *)(iRam000000011d46b870 + (int8)cStack_29 * 8));
    *(xunknown8 *)(iVar27 + (int8)cStack_29 * 8) = 0;
    if ((*puRam000000011d46b788 >> 3 & 1) == 0) {
      return 0;
    }
    if ((*(uint2 *)*pxRam000000011d46b7e0 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar11 = (code *)func_0x00011ca368dc();
    if (pcVar11 == (code *)0x0) {
      return 0;
    }
    uVar22 = (uint8)cStack_29;
    iVar5 = *(int2 *)(iRam000000011d46b780 + uVar30 * 0x2d0 + 4);
    xVar14 = 2000;
    xVar21 = xRam000000011d46b8b8;
    goto code_r0x00011d46aef8;
  }
  uVar1 = (*(uint4 *)(iVar27 + 0x128) & 0xff0fffff) - 0x51214 & 0xffffffef;
  uVar15 = 0x70030000;
  if (uVar1 == 0) {
    uVar15 = 0x60040000;
  }
  bVar8 = uVar1 == 0;
  uVar1 = 0x70035003;
  if (bVar8) {
    uVar1 = 0x60045003;
  }
  uVar16 = 0x100;
  if (bVar8) {
    uVar16 = 0xc0;
  }
  iVar9 = 3;
  if (bVar8) {
    iVar9 = 4;
  }
  iVar10 = 7;
  if (bVar8) {
    iVar10 = 6;
  }
  iVar12 = (uint8)*(uint1 *)(iVar27 + 0x139) + uVar30 * 0x2d;
  iVar27 = iRam000000011d46b780 + (iVar12 + 0xe) * 0x10;
  uVar3 = *(uint2 *)(iVar27 + 8);
  uVar4 = *(uint2 *)(iVar27 + 10);
  iVar27 = iRam000000011d46b780 + (iVar12 + 10) * 0x10;
  uVar26 = (uint4)*(uint2 *)(iVar27 + 0xc);
  uVar24 = (uint4)*(uint2 *)(iVar27 + 0xe);
  uVar7 = 0;
  if (uVar16 != 0) {
    uVar7 = ((uVar3 - 1) + uVar16) / uVar16;
  }
  uVar6 = uVar4 + 0x3f >> 6;
  uVar2 = *puRam000000011d46b788;
  puVar31 = *(uint8 **)(iVar28 + 0x10);
  if (((((((puVar31 == (uint8 *)*pxRam000000011d46b790) && (*piRam000000011d46b798 == 0x2d5a0)) &&
         (uVar26 == *puRam000000011d46b7a0)) &&
        ((uVar24 == *puRam000000011d46b7a8 && ((uint4)uVar3 == *puRam000000011d46b7b0)))) &&
       ((uint4)uVar4 == *puRam000000011d46b7b8)) &&
      ((iVar9 == *piRam000000011d46b7c0 && (*piRam000000011d46b7c8 == 3)))) &&
     ((iVar10 == *piRam000000011d46b7d0 && (*piRam000000011d46b7d8 == 5)))) {
    if ((((uVar2 & 8) != 0) && ((*(uint2 *)*pxRam000000011d46b7e0 >> 3 & 1) != 0)) &&
       (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
      (*pcVar11)(xRam000000011d46b7f8,xRam000000011d46b7f0,0x1222,xRam000000011d46b7e8);
    }
  }
  else {
    *pxRam000000011d46b790 = puVar31;
    *piRam000000011d46b798 = 0x2d5a0;
    *puRam000000011d46b7a0 = uVar26;
    *puRam000000011d46b7a8 = uVar24;
    *puRam000000011d46b7b0 = (uint4)uVar3;
    *puRam000000011d46b7b8 = (uint4)uVar4;
    *piRam000000011d46b7c0 = iVar9;
    *piRam000000011d46b7c8 = 3;
    *piRam000000011d46b7d0 = iVar10;
    *piRam000000011d46b7d8 = 5;
    if (((uVar2 & 8) != 0) && ((*(uint2 *)*pxRam000000011d46b7e0 >> 3 & 1) != 0)) {
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 != (code *)0x0) {
        (*pcVar11)(xRam000000011d46b800,xRam000000011d46b7f0,0x1233,xRam000000011d46b7e8,uVar16,0x40);
      }
      if ((((*puRam000000011d46b788 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46b7e0 >> 3 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d46b808,xRam000000011d46b7f0,0x1235,xRam000000011d46b7e8,0x2d5a0,uVar26,uVar24,
                   (uint4)uVar3,(uint4)uVar4,iVar9,3,iVar10,5);
      }
    }
    uVar2 = uVar7 * uVar6 * 0x10;
    if (0x2d5a0 < uVar2) {
      if ((((*puRam000000011d46b788 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46b7e0 >> 2 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d46b818,0x1238,xRam000000011d46b810,xRam000000011d46b7f0,0x1238,xRam000000011d46b7e8,
                   uVar2,0x2d5a0);
      }
code_r0x00011d46ac00:
      *(xunknown4 *)(iVar28 + 0x90) = 0;
      return 1;
    }
    if (uVar6 == 0) {
      func_0x00011db03b90(puVar31,uVar2);
      if ((*puRam000000011d46b788 >> 3 & 1) == 0) goto code_r0x00011d46ac00;
      if ((*(uint2 *)*pxRam000000011d46b7e0 >> 3 & 1) == 0) {
        *(uint4 *)(iVar28 + 0x90) = uVar7 * uVar6;
        return 1;
      }
    }
    else {
      iVar9 = uVar24 << 8;
      uVar22 = 0;
      uVar24 = 0;
      puVar29 = puVar31;
      do {
        if (uVar7 != 0) {
          uVar18 = 0;
          uVar17 = 0;
          puVar19 = puVar29;
          iVar10 = uVar26 << 8;
          do {
            if (uVar17 == uVar7 - 1) {
              uVar25 = 0x80000000;
              if (uVar24 != uVar6 - 1) {
                uVar25 = 0;
              }
              uVar23 = uVar15 | 0x8005003;
            }
            else {
              uVar25 = 0;
              uVar23 = uVar1;
            }
            *puVar19 = (uVar18 & 0x7fff) << 0x30 | uVar22 & 0x7fff00000000 | 0x8000000000000000 |
                       (uint8)(uVar25 | uVar23);
            uVar13 = CONCAT44(iVar10,iVar9);
            uVar17 = uVar17 + 1;
            uVar18 = (uint8)((int4)uVar18 + uVar16);
            iVar10 = iVar10 + uVar16 * 0x100;
            puVar19[1] = uVar13;
            puVar19 = puVar19 + 2;
          } while (uVar7 != uVar17);
          puVar29 = puVar29 + (uint8)(uVar7 - 1) * 2 + 2;
        }
        uVar24 = uVar24 + 1;
        uVar22 = uVar22 + 0x4000000000;
        iVar9 = iVar9 + 0x4000;
      } while (uVar6 != uVar24);
      func_0x00011db03b90(puVar31,uVar2);
      if (((*puRam000000011d46b788 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d46b7e0 >> 3 & 1) == 0))
      goto code_r0x00011d46ad20;
    }
    iStack_5c = uVar7 * uVar6;
    pcVar11 = (code *)func_0x00011ca368dc();
    if (pcVar11 != (code *)0x0) {
      (*pcVar11)(xRam000000011d46b820,xRam000000011d46b7f0,0x124f,xRam000000011d46b7e8,uVar7,uVar6,iStack_5c);
    }
  }
code_r0x00011d46ad20:
  iStack_5c = uVar7 * uVar6;
  *(int4 *)(iVar28 + 0x90) = iStack_5c;
  if (iStack_5c == 0) {
    return 1;
  }
  if ((((*puRam000000011d46b788 >> 2 & 1) == 0) || ((*(uint2 *)*pxRam000000011d46b7e0 >> 3 & 1) == 0)) ||
     (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
    return 0;
  }
  iVar5 = *(int2 *)(iRam000000011d46b780 + uVar30 * 0x2d0 + 4);
  xVar14 = 0x757;
  uVar22 = (uint8)*(uint4 *)(iVar28 + 0x90);
  xVar21 = xRam000000011d46b830;
code_r0x00011d46aef8:
  (*pcVar11)(xVar21,xRam000000011d46b828,xVar14,xRam000000011d46b7e8,(int8)iVar5,uVar22);
  return 0;
}
