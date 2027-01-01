
/* WARNING: Type propagation algorithm not settling */

uint8 F_A3B940(int2 param_1,xunknown1 *param_2)

{
  uint4 uVar1;
  uint4 uVar2;
  uint2 uVar3;
  int2 iVar4;
  uint4 *puVar5;
  bool bVar6;
  uint4 uVar7;
  uint4 uVar8;
  int4 iVar9;
  int8 iVar10;
  int8 iVar11;
  char *pcVar12;
  code *pcVar13;
  uint2 *puVar14;
  xunknown1 xVar15;
  uint8 uVar16;
  uint8 uVar17;
  xunknown8 xVar18;
  int8 iVar19;
  int8 iStack_b0;
  xunknown1 axStack_a8 [4];
  xunknown4 xStack_a4;
  uint2 uStack_a0;
  int4 iStack_98;
  uint2 uStack_94;
  xunknown2 xStack_92;
  xunknown4 xStack_90;
  xunknown2 xStack_8c;
  xunknown2 xStack_8a;
  xunknown1 axStack_88 [8];
  uint2 uStack_80;
  xunknown1 axStack_78 [4];
  int2 iStack_74;
  xunknown2 xStack_72;
  uint2 uStack_70;
  unkbyte6 Stack_6e;
  uint4 uStack_6c;
  uint8 uStack_68;
  uint8 uStack_60;
  xunknown8 xStack_58;
  int8 iStack_50;
  int8 iStack_48;
  xunknown8 xStack_40;
  xunknown4 xStack_38;
  xunknown1 xStack_34;
  xunknown4 xStack_30;
  int4 iStack_2c;
  uint4 uStack_28;
  uint4 uStack_24;
  xunknown2 xStack_1c;
  xunknown2 xStack_1a;
  xunknown4 xStack_18;
  uint2 uStack_14;
  xunknown2 xStack_12;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  xunknown1 xStack_8;
  xunknown4 xStack_4;
  
  uVar16 = (uint8)param_1;
  uStack_68 = 0;
  uStack_60 = 0;
  xStack_58 = 0;
  iStack_50 = 0;
  iStack_48 = 0;
  xStack_40 = 0;
  iStack_2c = 5;
  iVar10 = iRam000000011d4732d8 + uVar16 * 0x2d0;
  uVar2 = *(uint4 *)(iVar10 + 8);
  if (uVar2 == 0) {
    xVar18 = 0x36;
    *param_2 = 1;
    iVar10 = iRam000000011d4732d8 + uVar16 * 0x2d0;
    iVar4 = *(int2 *)(iVar10 + 0x52);
    iVar19 = iRam000000011d4732d8;
  }
  else {
    xVar18 = 0x38;
    if ((*(char *)(iVar10 + 0x124) == '\x02' && uVar2 == 1) && (*(int2 *)(iVar10 + 0x138) == 0x303)) {
      *param_2 = 0;
      goto code_r0x00011d471d88;
    }
    *param_2 = 1;
    iVar10 = iRam000000011d4732d8 + uVar16 * 0x2d0;
    iVar4 = *(int2 *)(iVar10 + 0x52);
    iVar19 = iRam000000011d4732d8;
  }
  iRam000000011d4732d8 = iVar19;
  if (iVar4 != -1) {
    if ((*(int4 *)(iVar19 + (int8)(int4)iVar4 * 0x2d0) == 1) &&
       (*(char *)(iVar19 + (int8)(int4)iVar4 * 0x2d0 + 0xc) != '\x01')) {
      uVar17 = func_0x00011d496dc0(0,(int8)iVar4,0,*(xunknown1 *)(iVar10 + 0x139),&uStack_68);
      if ((int4)uVar17 != 0) {
        return uVar17 & 0xffffffff;
      }
      uVar7 = func_0x00011d496dc0(uVar17,*(xunknown2 *)(iVar10 + 0x52),0,0,&iStack_50);
      if (uVar7 != 0) {
        return (uint8)uVar7;
      }
      uVar7 = func_0x00011d496dc0(4,*(xunknown2 *)(iVar10 + 0x52),0,*(xunknown1 *)(iVar10 + 0x139),axStack_a8);
      iVar11 = iRam000000011d4732e0;
      if (uVar7 != 0) {
        return (uint8)uVar7;
      }
      puVar14 = *(uint2 **)(iVar19 + (int8)*(int2 *)(iVar10 + 0x52) * 0x2d0 + 0x28);
      uVar17 = (uint8)uVar2;
      iVar19 = iRam000000011d4732e0 + uVar17 * 0x16;
      *(xunknown2 *)(iVar19 + 6) = (xunknown2)xStack_a4;
      *(xunknown2 *)(iVar19 + 8) = xStack_a4._2_2_;
      *(uint2 *)(iVar11 + uVar17 * 0x16) = puVar14[2];
      uVar7 = *(uint4 *)(iVar10 + 0x128) & 0xf000;
      bVar6 = (*(uint4 *)(iVar10 + 0x128) & 0xf0000) == 0;
      if (uVar7 != 0x1000 || bVar6) {
        if (uVar7 != 0x2000 || bVar6) {
          *(xunknown2 *)(iVar19 + 10) = 0;
        }
        else {
          xVar15 = 0;
          if (uStack_68 != (uStack_68 / 3) * 3) {
            xVar15 = 2;
          }
          *(xunknown1 *)(iVar19 + 10) = xVar15;
          xVar15 = 2;
          if (uStack_60 == (uStack_60 / 3) * 3) {
            xVar15 = 0;
          }
          *(xunknown1 *)(iVar19 + 0xb) = xVar15;
        }
      }
      else {
        if ((uStack_68 & 3) == 0) {
          *(xunknown1 *)(iVar19 + 10) = 0;
        }
        else {
          xVar15 = 1;
          if ((uStack_68 & 1) == 0) {
            xVar15 = 2;
          }
          *(xunknown1 *)(iVar19 + 10) = xVar15;
        }
        if ((uStack_60 & 3) == 0) {
          *(xunknown1 *)(iRam000000011d4732e0 + uVar17 * 0x16 + 0xb) = 0;
        }
        else if ((uStack_60 & 1) == 0) {
          *(xunknown1 *)(iRam000000011d4732e0 + uVar17 * 0x16 + 0xb) = 2;
        }
        else {
          *(xunknown1 *)(iRam000000011d4732e0 + uVar17 * 0x16 + 0xb) = 1;
        }
      }
      iVar9 = func_0x00011daaed20(uVar2,iRam000000011d4732e0 + uVar17 * 0x16);
      if (iVar9 != 0) {
        if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d473310,0xaae,xRam000000011d473308,xRam000000011d473300,0xaae,xRam000000011d4732f8,
                     iVar9);
        }
        return 2;
      }
      iStack_2c = *(int4 *)(puVar14 + 0x14);
      if (iStack_2c != 5) {
        xStack_34 = 0;
        xStack_38 = 0;
        xStack_18 = 0;
        if (uVar7 == 0) {
          xStack_30 = 0;
        }
        else if (uVar7 == 0x1000) {
          xStack_30 = 1;
        }
        else if (uVar7 == 0x2000) {
          xStack_30 = 2;
        }
        else {
          if ((uVar7 - 0x3000 & 0xffffe000) != 0) {
            if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
               (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
              (*pcVar13)(xRam000000011d473318,0xac7,xRam000000011d473308,xRam000000011d473300,0xac7,
                         xRam000000011d4732f8,(int8)*(int2 *)(iRam000000011d4732d8 + uVar16 * 0x2d0 + 4));
            }
            pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
            if (pcVar12 == (char *)0x0) {
              return 1;
            }
            if (*pcVar12 != '\0') {
              return 1;
            }
            func_0x00011db383d0(pcVar12,0x20,xRam000000011d473320,uVar2);
            iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
            if (iVar10 == 0) {
              return 1;
            }
            xVar18 = 0xac8;
            goto code_r0x00011d4722c0;
          }
          xStack_30 = 3;
        }
        xStack_8 = 0;
        uStack_14 = uStack_a0;
        xStack_12 = 0;
        xStack_1c = (xunknown2)xStack_a4;
        xStack_1a = xStack_a4._2_2_;
        xStack_c = 0;
        uStack_28 = (uint4)puVar14[2];
        uStack_24 = (uint4)*puVar14;
        xStack_10 = 0;
        xStack_4 = 0;
        if (*(int4 *)(puVar14 + 0x14) != 5) {
          iVar9 = func_0x00011ca36adc(xVar18,0,iStack_50,&iStack_b0,0,0,&xStack_38);
          if (iVar9 != 0) {
            if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
               (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
              (*pcVar13)(xRam000000011d473338,0xadc,xRam000000011d473308,xRam000000011d473300,0xadc,iVar9);
            }
            pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
            if (pcVar12 == (char *)0x0) {
              return 1;
            }
            if (*pcVar12 != '\0') {
              return 1;
            }
            func_0x00011db383d0(pcVar12,0x20,xRam000000011d473340,iVar9);
            iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
            if (iVar10 == 0) {
              return 1;
            }
            xVar18 = 0xadd;
            goto code_r0x00011d4722c0;
          }
          iVar10 = iRam000000011d473348 + uVar17 * 0x10;
          *(uint8 *)(iRam000000011d473348 + uVar17 * 0x10) = (uStack_68 + iStack_b0) - iStack_50;
          iVar9 = func_0x00011ca36adc(xVar18,1,iStack_48,&iStack_b0,0,0,&xStack_38);
          if (iVar9 != 0) {
            if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
               (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
              (*pcVar13)(xRam000000011d473350,0xae4,xRam000000011d473308,xRam000000011d473300,0xae4,iVar9);
            }
            pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
            if (pcVar12 == (char *)0x0) {
              return 1;
            }
            if (*pcVar12 != '\0') {
              return 1;
            }
            func_0x00011db383d0(pcVar12,0x20,xRam000000011d473358,iVar9);
            iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
            if (iVar10 == 0) {
              return 1;
            }
            xVar18 = 0xae5;
            goto code_r0x00011d4722c0;
          }
          *(uint8 *)(iVar10 + 8) = (uStack_60 + iStack_b0) - iStack_48;
          goto code_r0x00011d4719cc;
        }
      }
      iVar9 = func_0x00011ca36adc(xVar18,0,uStack_68,&iStack_b0,0,0,&xStack_38);
      if (iVar9 != 0) {
        if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d473338,0xaed,xRam000000011d473308,xRam000000011d473300,0xaed,iVar9);
        }
        pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
        if (pcVar12 == (char *)0x0) {
          return 1;
        }
        if (*pcVar12 != '\0') {
          return 1;
        }
        func_0x00011db383d0(pcVar12,0x20,xRam000000011d473340,iVar9);
        iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
        if (iVar10 == 0) {
          return 1;
        }
        xVar18 = 0xaee;
        goto code_r0x00011d4722c0;
      }
      iVar10 = iRam000000011d473348 + uVar17 * 0x10;
      *(int8 *)(iRam000000011d473348 + uVar17 * 0x10) = iStack_b0;
      iVar9 = func_0x00011ca36adc(xVar18,1,uStack_60,&iStack_b0,0,0,&xStack_38);
      if (iVar9 != 0) {
        if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d473350,0xaf5,xRam000000011d473308,xRam000000011d473300,0xaf5,iVar9);
        }
        pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
        if (pcVar12 == (char *)0x0) {
          return 1;
        }
        if (*pcVar12 != '\0') {
          return 1;
        }
        func_0x00011db383d0(pcVar12,0x20,xRam000000011d473358,iVar9);
        iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
        if (iVar10 == 0) {
          return 1;
        }
        xVar18 = 0xaf6;
        goto code_r0x00011d4722c0;
      }
      *(int8 *)(iVar10 + 8) = iStack_b0;
    }
  }
code_r0x00011d4719cc:
  iVar10 = iRam000000011d4732d8 + uVar16 * 0x2d0;
  if (*(char *)(iVar10 + 0xc) != '\x01') {
    uVar7 = func_0x00011d417f00(uVar16 & 0xffffffff,&iStack_98);
    if (uVar7 != 0) {
      return (uint8)uVar7;
    }
    func_0x00011d417ca0(uVar16 & 0xffffffff,CONCAT26(xStack_92,CONCAT24(uStack_94,iStack_98)),
                        CONCAT26(xStack_8a,CONCAT24(xStack_8c,xStack_90)),axStack_88,axStack_78);
    if (((*puRam000000011d4732e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 3 & 1) != 0)) {
      pcVar13 = (code *)func_0x00011ca368dc();
      if (pcVar13 != (code *)0x0) {
        (*pcVar13)(xRam000000011d473360,xRam000000011d473300,0xb0e,xRam000000011d4732f8,iStack_98,uStack_94,xStack_90,
                   xStack_8c,(int4)*(int2 *)(iVar10 + 4));
      }
      if ((((*puRam000000011d4732e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 3 & 1) != 0)) &&
         (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
        (*pcVar13)(xRam000000011d473368,xRam000000011d473300,0xb0f,xRam000000011d4732f8,uStack_80,uStack_70);
      }
    }
    iVar10 = iRam000000011d4732d8 + uVar16 * 0x2d0;
    if ((*(uint4 *)(iVar10 + 0x24) >> 5 & 1) == 0) {
      if (*(char *)(iVar10 + 0x139) != '\0') {
        iStack_98 = iStack_98 + (uint4)uStack_80 * (uint4)uStack_94 + (uint4)uStack_70 * -0x4000;
        if ((*(int2 *)(iVar10 + 0x54) != -1) &&
           (*(int4 *)(iRam000000011d4732d8 + (int8)*(int2 *)(iVar10 + 0x54) * 0x2d0) == 1)) {
          iStack_98 = iStack_98 + 0x4000;
        }
        if ((((*puRam000000011d4732e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 3 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d473370,xRam000000011d473300,0xb1d,xRam000000011d4732f8,iStack_98,
                     (int8)*(int2 *)(iRam000000011d4732d8 + uVar16 * 0x2d0 + 4));
        }
      }
      iVar9 = func_0x00011daaf370(uVar2,&iStack_98);
      if (iVar9 != 0) {
        if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d473310,0xb21,xRam000000011d473308,xRam000000011d473300,0xb21,xRam000000011d4732f8,
                     iVar9);
        }
        return 2;
      }
    }
    uVar17 = (uint8)uVar2;
    iVar10 = iRam000000011d473378 + uVar17 * 0x38;
    *(int2 *)(iVar10 + 0xc) = iStack_74;
    iVar19 = iRam000000011d4732d8 + uVar16 * 0x2d0;
    iVar4 = *(int2 *)(iVar19 + 0x54);
    if ((iVar4 == -1) || (*(int4 *)(iRam000000011d4732d8 + (int8)iVar4 * 0x2d0) != 1)) {
      *(xunknown2 *)(iVar10 + 0xe) = xStack_72;
    }
    else {
      uVar7 = (uint4)*(uint1 *)(iVar19 + 0x139);
      if (uVar7 != 0) {
        *(int2 *)(iVar10 + 0xc) = iStack_74 + 1;
      }
      iVar10 = iRam000000011d473378 + uVar17 * 0x38;
      if ((int4)uVar7 < (int4)(*(uint1 *)(iRam000000011d4732d8 + uVar16 * 0x2d0 + 0x138) - 1)) {
        *(int2 *)(iVar10 + 0xc) = *(int2 *)(iVar10 + 0xc) + 1;
        *(xunknown2 *)(iVar10 + 0xe) = xStack_72;
      }
      else {
        *(xunknown2 *)(iVar10 + 0xe) = xStack_72;
      }
      iVar10 = iRam000000011d4732d8;
      iVar19 = iRam000000011d4732d8 + (int8)iVar4 * 0x2d0;
      if (*(char *)(iVar19 + 0xc) != '\x01') {
        xStack_a4 = CONCAT22(xStack_72,iStack_74);
        uStack_a0 = uStack_70;
        puVar14 = *(uint2 **)(iVar19 + 0x28);
        iStack_50 = *(int8 *)(puVar14 + 4);
        iStack_48 = *(int8 *)(puVar14 + 8);
        xStack_58 = *(xunknown8 *)(puVar14 + 0xc);
        uStack_68 = *(int8 *)(puVar14 + 4) + (uint8)uStack_6c;
        uStack_60 = *(int8 *)(puVar14 + 8) + (uint8)uStack_6c;
        xStack_40 = xStack_58;
        if (((*puRam000000011d4732e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 3 & 1) != 0)) {
          pcVar13 = (code *)func_0x00011ca368dc();
          if (pcVar13 != (code *)0x0) {
            (*pcVar13)(xRam000000011d473380,xRam000000011d473300,0xb4f,xRam000000011d4732f8,
                       (int8)*(int2 *)(iVar10 + uVar16 * 0x2d0 + 4));
          }
          puVar5 = puRam000000011d4732e8;
          if (((*puRam000000011d4732e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 3 & 1) != 0)) {
            pcVar13 = (code *)func_0x00011ca368dc();
            if (pcVar13 == (code *)0x0) {
              uVar7 = *puVar5;
            }
            else {
              iVar10 = iRam000000011d4732d8 +
                       ((uint8)*(uint1 *)(iRam000000011d4732d8 + uVar16 * 0x2d0 + 0x139) + uVar16 * 0x2d + 10) * 0x10;
              (*pcVar13)(xRam000000011d473388,xRam000000011d473300,0xb50,xRam000000011d4732f8,
                         *(xunknown2 *)(iVar10 + 8),(xunknown2)xStack_a4,*(xunknown2 *)(iVar10 + 10),xStack_a4._2_2_);
              uVar7 = *puVar5;
            }
            if (((uVar7 & 8) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 3 & 1) != 0)) {
              pcVar13 = (code *)func_0x00011ca368dc();
              if (pcVar13 != (code *)0x0) {
                (*pcVar13)(xRam000000011d473390,xRam000000011d473300,0xb51,xRam000000011d4732f8,0,iStack_50,iStack_48,
                           xStack_40,
                           (int4)*(int2 *)(iRam000000011d4732d8 +
                                           (int8)*(int2 *)(iRam000000011d4732d8 + uVar16 * 0x2d0 + 0x54) * 0x2d0 + 4))
                ;
              }
              if ((((*puRam000000011d4732e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 3 & 1) != 0)) &&
                 (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
                iVar10 = iRam000000011d4732d8 + uVar16 * 0x2d0;
                (*pcVar13)(xRam000000011d473390,xRam000000011d473300,0xb52,xRam000000011d4732f8,
                           *(xunknown1 *)(iVar10 + 0x139),uStack_68,uStack_60,xStack_58,
                           (int4)*(int2 *)(iRam000000011d4732d8 + (int8)*(int2 *)(iVar10 + 0x54) * 0x2d0 + 4));
              }
            }
          }
        }
        iVar10 = iRam000000011d473378 + uVar17 * 0x38;
        *(uint2 *)(iVar10 + 0x10) = puVar14[2];
        *(uint2 *)(iVar10 + 0x12) = puVar14[2];
        iStack_2c = *(int4 *)(puVar14 + 0x14);
        if (iStack_2c == 5) {
code_r0x00011d472238:
          iVar9 = func_0x00011ca36adc(xVar18,2,uStack_68,&iStack_b0,0,0,&xStack_38);
          if (iVar9 == 0) {
            iVar10 = iRam000000011d4733a8 + uVar17 * 0x10;
            *(int8 *)(iRam000000011d4733a8 + uVar17 * 0x10) = iStack_b0;
            iVar9 = func_0x00011ca36adc(xVar18,2,uStack_60,&iStack_b0,0,0,&xStack_38);
            if (iVar9 != 0) {
              if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
                 (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
                (*pcVar13)(xRam000000011d4733b0,0xbd0,xRam000000011d473308,xRam000000011d473300,0xbd0,iVar9);
              }
              pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
              if (pcVar12 == (char *)0x0) {
                return 1;
              }
              if (*pcVar12 != '\0') {
                return 1;
              }
              func_0x00011db383d0(pcVar12,0x20,xRam000000011d4733b8,iVar9);
              iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
              if (iVar10 == 0) {
                return 1;
              }
              xVar18 = 0xbd1;
              goto code_r0x00011d4722c0;
            }
            *(int8 *)(iVar10 + 8) = iStack_b0;
code_r0x00011d4727fc:
            if (*(char *)(iRam000000011d4732d8 + uVar16 * 0x2d0 + 0x139) != '\0') {
              iVar19 = uVar17 * 0x10;
              iVar10 = iRam000000011d4733a8 + iVar19;
              *(int8 *)(iRam000000011d4733a8 + iVar19) = *(int8 *)(iRam000000011d4733a8 + iVar19) + -2;
              *(int8 *)(iVar10 + 8) = *(int8 *)(iVar10 + 8) + -2;
            }
            goto code_r0x00011d4719e4;
          }
          if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
            (*pcVar13)(xRam000000011d473398,0xbc8,xRam000000011d473308,xRam000000011d473300,0xbc8,iVar9);
          }
          pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
          if (pcVar12 == (char *)0x0) {
            return 1;
          }
          if (*pcVar12 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar12,0x20,xRam000000011d4733a0,iVar9);
          iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
          xVar18 = 0xbc9;
        }
        else {
          xStack_34 = 0;
          iVar10 = iRam000000011d4732d8 + uVar16 * 0x2d0;
          xStack_38 = 0;
          xStack_18 = 0;
          uVar7 = *(uint4 *)(iVar10 + 0x128) & 0xf000;
          if (uVar7 == 0) {
            xStack_30 = 0;
          }
          else if (uVar7 == 0x1000) {
            xStack_30 = 1;
          }
          else if (uVar7 == 0x2000) {
            xStack_30 = 2;
          }
          else {
            if ((uVar7 - 0x3000 & 0xffffe000) != 0) {
              if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
                 (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
                (*pcVar13)(xRam000000011d473318,0xba1,xRam000000011d473308,xRam000000011d473300,0xba1,
                           xRam000000011d4732f8,(int8)*(int2 *)(iVar10 + 4));
              }
              pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
              if (pcVar12 == (char *)0x0) {
                return 1;
              }
              if (*pcVar12 != '\0') {
                return 1;
              }
              func_0x00011db383d0(pcVar12,0x20,xRam000000011d473320,uVar2);
              iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
              if (iVar10 == 0) {
                return 1;
              }
              xVar18 = 0xba2;
              goto code_r0x00011d4722c0;
            }
            xStack_30 = 3;
          }
          xStack_8 = 0;
          uStack_14 = uStack_a0;
          xStack_12 = 0;
          xStack_1c = (xunknown2)xStack_a4;
          xStack_1a = xStack_a4._2_2_;
          xStack_c = 0;
          uStack_28 = (uint4)puVar14[2];
          uStack_24 = (uint4)*puVar14;
          xStack_10 = 0;
          xStack_4 = 0;
          if (*(int4 *)(puVar14 + 0x14) == 5) goto code_r0x00011d472238;
          iVar9 = func_0x00011ca36adc(xVar18,2,iStack_50,&iStack_b0,0,0,&xStack_38);
          if (iVar9 == 0) {
            iVar10 = iRam000000011d4733a8 + uVar17 * 0x10;
            *(uint8 *)(iRam000000011d4733a8 + uVar17 * 0x10) = (uStack_68 + iStack_b0) - iStack_50;
            iVar9 = func_0x00011ca36adc(xVar18,2,iStack_48,&iStack_b0,0,0,&xStack_38);
            if (iVar9 != 0) {
              if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
                 (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
                (*pcVar13)(xRam000000011d4733b0,0xbbe,xRam000000011d473308,xRam000000011d473300,0xbbe,iVar9);
              }
              pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
              if (pcVar12 == (char *)0x0) {
                return 1;
              }
              if (*pcVar12 != '\0') {
                return 1;
              }
              func_0x00011db383d0(pcVar12,0x20,xRam000000011d4733b8,iVar9);
              iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
              if (iVar10 == 0) {
                return 1;
              }
              xVar18 = 0xbbf;
              goto code_r0x00011d4722c0;
            }
            *(uint8 *)(iVar10 + 8) = (uStack_60 + iStack_b0) - iStack_48;
            goto code_r0x00011d4727fc;
          }
          if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
             (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
            (*pcVar13)(xRam000000011d473398,0xbb6,xRam000000011d473308,xRam000000011d473300,0xbb6,iVar9);
          }
          pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
          if (pcVar12 == (char *)0x0) {
            return 1;
          }
          if (*pcVar12 != '\0') {
            return 1;
          }
          func_0x00011db383d0(pcVar12,0x20,xRam000000011d4733a0,iVar9);
          iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
          xVar18 = 2999;
        }
        if (iVar10 == 0) {
          return 1;
        }
code_r0x00011d4722c0:
        func_0x00011db383d0(iVar10,0x20,xRam000000011d473330,xRam000000011d473328,xVar18);
        return 1;
      }
    }
  }
code_r0x00011d4719e4:
  iVar10 = iRam000000011d4732d8;
  iVar19 = iRam000000011d4732d8 + uVar16 * 0x2d0;
  iVar4 = *(int2 *)(iVar19 + 0x5a);
  if (((iVar4 == -1) || (iVar11 = (int8)(int4)iVar4 * 0x2d0, *(int4 *)(iRam000000011d4732d8 + iVar11) != 1)) ||
     (*(char *)(iRam000000011d4732d8 + iVar11 + 0xc) == '\x01')) {
code_r0x00011d471d88:
    if ((((*puRam000000011d4732e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 3 & 1) != 0)) &&
       (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
      iVar10 = iRam000000011d4732d8 + uVar16 * 0x2d0;
      (*pcVar13)(xRam000000011d4733e8,xRam000000011d473300,0xc7b,xRam000000011d4732f8,(int8)*(int2 *)(iVar10 + 4),
                 *(xunknown1 *)(iVar10 + 0x139),*(xunknown1 *)(iVar10 + 0x138));
    }
    return 0;
  }
  uVar7 = func_0x00011d496dc0(1,(int8)iVar4,0,*(xunknown1 *)(iVar19 + 0x139),&uStack_68);
  if (uVar7 != 0) {
    return (uint8)uVar7;
  }
  uVar7 = func_0x00011d496dc0(1,*(xunknown2 *)(iVar19 + 0x5a),0,0,&iStack_50);
  if (uVar7 != 0) {
    return (uint8)uVar7;
  }
  uVar7 = func_0x00011d496dc0(5,*(xunknown2 *)(iVar19 + 0x5a),0,*(xunknown1 *)(iVar19 + 0x139),axStack_a8);
  if (uVar7 != 0) {
    return (uint8)uVar7;
  }
  uVar7 = *(uint4 *)(iVar19 + 300) & 0xf000;
  uVar1 = uVar7 - 0x1000 & 0xffffefff;
  puVar14 = *(uint2 **)(iVar10 + (int8)*(int2 *)(iVar19 + 0x5a) * 0x2d0 + 0x28);
  uVar3 = puVar14[2];
  if ((*(uint4 *)(iVar19 + 300) & 0xf0000) == 0) {
    uVar8 = uVar3 + 1 & 0xfffe;
    if (uVar7 != 0x4000 && uVar1 != 0) {
      uVar8 = (uint4)uVar3;
    }
  }
  else {
    uVar8 = uVar3 + 0x1f & 0xffe0;
    if (uVar1 != 0) {
      uVar8 = (uint4)uVar3;
    }
  }
  uVar17 = (uint8)uVar2;
  iVar10 = iRam000000011d4733c0 + uVar17 * 0x18;
  *(int2 *)(iVar10 + 0x10) = (int2)uVar8;
  *(int2 *)(iVar10 + 0x12) = (int2)uVar8;
  iStack_2c = *(int4 *)(puVar14 + 0x14);
  if (iStack_2c != 5) {
    xStack_34 = 0;
    xStack_38 = 0;
    xStack_18 = 0;
    if (uVar7 == 0) {
      xStack_30 = 0;
    }
    else if (uVar7 == 0x1000) {
      xStack_30 = 1;
    }
    else if (uVar7 == 0x2000) {
      xStack_30 = 2;
    }
    else {
      if ((uVar7 - 0x3000 & 0xffffe000) != 0) {
        if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d473318,0xc42,xRam000000011d473308,xRam000000011d473300,0xc42,xRam000000011d4732f8,
                     (int8)*(int2 *)(iRam000000011d4732d8 + uVar16 * 0x2d0 + 4));
        }
        pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
        if (pcVar12 == (char *)0x0) {
          return 1;
        }
        if (*pcVar12 != '\0') {
          return 1;
        }
        func_0x00011db383d0(pcVar12,0x20,xRam000000011d473320,uVar2);
        iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
        if (iVar10 == 0) {
          return 1;
        }
        xVar18 = 0xc43;
        goto code_r0x00011d472a24;
      }
      xStack_30 = 3;
    }
    xStack_8 = 0;
    uStack_14 = uStack_a0;
    xStack_12 = 0;
    xStack_1c = (xunknown2)xStack_a4;
    xStack_1a = xStack_a4._2_2_;
    xStack_c = 0;
    uStack_24 = (uint4)*puVar14;
    xStack_10 = 0;
    xStack_4 = 0;
    uStack_28 = uVar8;
    if (*(int4 *)(puVar14 + 0x14) != 5) {
      iVar9 = func_0x00011ca36adc(xVar18,0,iStack_50,&iStack_b0,1,0,&xStack_38);
      if (iVar9 == 0) {
        iVar10 = iRam000000011d4733c0 + uVar17 * 0x18;
        *(uint8 *)(iRam000000011d4733c0 + uVar17 * 0x18) = (uStack_68 + iStack_b0) - iStack_50;
        iVar9 = func_0x00011ca36adc(xVar18,1,iStack_48,&iStack_b0,1,0,&xStack_38);
        if (iVar9 == 0) {
          *(uint8 *)(iVar10 + 8) = (uStack_60 + iStack_b0) - iStack_48;
          goto code_r0x00011d471d88;
        }
        if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d4733d8,0xc60,xRam000000011d473308,xRam000000011d473300,0xc60,iVar9);
        }
        pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
        if (pcVar12 == (char *)0x0) {
          return 1;
        }
        if (*pcVar12 != '\0') {
          return 1;
        }
        func_0x00011db383d0(pcVar12,0x20,xRam000000011d4733e0,iVar9);
        iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
        if (iVar10 == 0) {
          return 1;
        }
        xVar18 = 0xc61;
      }
      else {
        if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
           (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
          (*pcVar13)(xRam000000011d4733c8,0xc58,xRam000000011d473308,xRam000000011d473300,0xc58,iVar9);
        }
        pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
        if (pcVar12 == (char *)0x0) {
          return 1;
        }
        if (*pcVar12 != '\0') {
          return 1;
        }
        func_0x00011db383d0(pcVar12,0x20,xRam000000011d4733d0,iVar9);
        iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
        if (iVar10 == 0) {
          return 1;
        }
        xVar18 = 0xc59;
      }
      goto code_r0x00011d472a24;
    }
  }
  iVar9 = func_0x00011ca36adc(xVar18,0,uStack_68,&iStack_b0,1,0,&xStack_38);
  if (iVar9 == 0) {
    iVar10 = iRam000000011d4733c0 + uVar17 * 0x18;
    *(int8 *)(iRam000000011d4733c0 + uVar17 * 0x18) = iStack_b0;
    iVar9 = func_0x00011ca36adc(xVar18,1,uStack_60,&iStack_b0,1,0,&xStack_38);
    if (iVar9 == 0) {
      *(int8 *)(iVar10 + 8) = iStack_b0;
      goto code_r0x00011d471d88;
    }
    if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
       (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
      (*pcVar13)(xRam000000011d4733d8,0xc72,xRam000000011d473308,xRam000000011d473300,0xc72,iVar9);
    }
    pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
    if (pcVar12 == (char *)0x0) {
      return 1;
    }
    if (*pcVar12 != '\0') {
      return 1;
    }
    func_0x00011db383d0(pcVar12,0x20,xRam000000011d4733e0,iVar9);
    iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
    if (iVar10 == 0) {
      return 1;
    }
    xVar18 = 0xc73;
  }
  else {
    if ((((*puRam000000011d4732e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4732f0 >> 2 & 1) != 0)) &&
       (pcVar13 = (code *)func_0x00011ca368dc(), pcVar13 != (code *)0x0)) {
      (*pcVar13)(xRam000000011d4733c8,0xc6a,xRam000000011d473308,xRam000000011d473300,0xc6a,iVar9);
    }
    pcVar12 = (char *)func_0x00011d418e50(uVar16 & 0xffffffff,1);
    if (pcVar12 == (char *)0x0) {
      return 1;
    }
    if (*pcVar12 != '\0') {
      return 1;
    }
    func_0x00011db383d0(pcVar12,0x20,xRam000000011d4733d0,iVar9);
    iVar10 = func_0x00011d418e50(uVar16 & 0xffffffff,0);
    if (iVar10 == 0) {
      return 1;
    }
    xVar18 = 0xc6b;
  }
code_r0x00011d472a24:
  func_0x00011db383d0(iVar10,0x20,xRam000000011d473330,xRam000000011d473328,xVar18);
  return 1;
}
