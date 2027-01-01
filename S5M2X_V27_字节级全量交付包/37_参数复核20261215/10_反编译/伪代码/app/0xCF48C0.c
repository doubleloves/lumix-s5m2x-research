
int4 F_CF48C0(int8 param_1,int8 param_2,int8 param_3)

{
  char cVar1;
  xunknown1 xVar2;
  uint2 uVar3;
  int2 iVar4;
  uint4 uVar5;
  xunknown8 *pxVar6;
  int4 iVar7;
  code *pcVar8;
  int4 iVar9;
  int8 iVar10;
  xunknown8 xVar11;
  int8 iVar12;
  xunknown8 xVar13;
  int8 iVar14;
  int8 iVar15;
  int8 iVar16;
  int8 iVar17;
  char cVar18;
  int8 iVar19;
  xunknown4 xStack_c0;
  xunknown4 xStack_bc;
  xunknown4 xStack_b6;
  xunknown2 xStack_b2;
  xunknown8 xStack_b0;
  xunknown4 axStack_a8 [2];
  xunknown8 xStack_a0;
  xunknown8 xStack_98;
  xunknown8 xStack_90;
  xunknown8 xStack_88;
  xunknown8 xStack_80;
  xunknown8 xStack_78;
  xunknown8 xStack_70;
  xunknown8 xStack_68;
  xunknown8 xStack_60;
  xunknown8 xStack_58;
  xunknown8 xStack_50;
  xunknown8 xStack_48;
  xunknown8 xStack_40;
  xunknown8 xStack_38;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  xStack_70 = 0;
  xStack_68 = 0;
  xStack_38 = 0;
  xStack_30 = 0;
  xStack_28 = 0;
  xStack_20 = 0;
  xStack_50 = 0;
  xStack_48 = 0;
  xStack_80 = 0;
  xStack_78 = 0;
  xStack_b2 = 0;
  xStack_60 = 0;
  xStack_58 = 0;
  xStack_c0 = 0;
  xStack_bc = 0;
  xStack_b6 = 0;
  xStack_b0 = 0;
  xStack_a0 = 0;
  xStack_98 = 0;
  xStack_90 = 0;
  xStack_88 = 0;
  xStack_40 = 0;
  xStack_8 = 0;
  xStack_18 = 0;
  xStack_10 = 0;
  if (param_1 == 0) {
    return 4;
  }
  cVar18 = *(char *)(*(int8 *)(param_1 + 0x318) + 0xcd0);
  if (cVar18 == '\0') {
    func_0x00011db00b60(&xStack_c0);
    return 0;
  }
  xStack_c0 = 1;
  func_0x00011db00b60();
  iVar19 = *(int8 *)(param_1 + 0x378);
  if (((iVar19 == 0) || (*(int8 *)(param_1 + 0x3f8) == 0)) || (*(int8 *)(param_1 + 0x478) == 0)) {
    return 0x1b;
  }
  uVar3 = *(uint2 *)(iVar19 + 8);
  if (uVar3 < 4) {
    *(xunknown4 *)(param_2 + (uint8)uVar3 * 4 + 0x10) = 1;
    uVar3 = *(uint2 *)(iVar19 + 8);
  }
  xStack_a0 = CONCAT71(xStack_a0._1_7_,(char)uVar3);
  xStack_a0 = CONCAT44(1,(xunknown4)xStack_a0);
  func_0x00011db00d20(&xStack_a0);
  *(xunknown4 *)(param_3 + 4) = 1;
  xStack_b0 = *(xunknown8 *)(iVar19 + 0x18);
  iVar7 = func_0x00011db00fe0();
  pxVar6 = pxRam000000011d72b4b0;
  if (iVar7 == 0) {
    iVar17 = *(int8 *)(param_1 + 0x378);
    if (iVar17 != 0) {
      cVar1 = *(char *)(param_1 + 0x7fc);
      if ((((((cVar1 != '\0') && (cVar18 = cVar1, *(int4 *)(iVar17 + 0x10) == *(int4 *)(iRam000000011d72b508 + 0x10)))
            && ((*(int8 *)(iVar17 + 0x20) == *(int8 *)(iRam000000011d72b508 + 0x20) &&
                ((*(int4 *)(iVar17 + 0x28) == *(int4 *)(iRam000000011d72b508 + 0x28) &&
                 (*(int8 *)(iVar17 + 0x30) == *(int8 *)(iRam000000011d72b508 + 0x30))))))) &&
           (*(int8 *)(iVar17 + 0x38) == *(int8 *)(iRam000000011d72b508 + 0x38))) &&
          ((((*(int4 *)(iVar17 + 0x40) == *(int4 *)(iRam000000011d72b508 + 0x40) &&
             (iVar14 = *(int8 *)(iVar17 + 0x48), iVar14 == *(int8 *)(iRam000000011d72b508 + 0x48))) &&
            (iVar16 = *(int8 *)(iVar17 + 0x50), iVar16 == *(int8 *)(iRam000000011d72b508 + 0x50))) &&
           ((iVar15 = *(int8 *)(iVar17 + 0x58), iVar15 == *(int8 *)(iRam000000011d72b508 + 0x58) &&
            (iVar12 = *(int8 *)(iVar17 + 0x60), iVar12 == *(int8 *)(iRam000000011d72b508 + 0x60))))))) &&
         ((*(int8 *)(iVar17 + 0x68) == *(int8 *)(iRam000000011d72b508 + 0x68) &&
          ((*(int8 *)(iVar17 + 0x70) == *(int8 *)(iRam000000011d72b508 + 0x70) &&
           ((*(uint8 *)(iVar17 + 0x78) & 0xffffffffff) == (*(uint8 *)(iRam000000011d72b508 + 0x78) & 0xffffffffff)))))
         )) {
        if (iVar14 != 0) {
          iVar10 = 0;
          do {
            if (*(char *)(iVar14 + iVar10) != *(char *)(iVar10 + iRam000000011d72b510)) goto code_r0x00011d72aa5c;
            iVar10 = iVar10 + 1;
          } while (iVar10 != 0xff);
        }
        if (iVar16 != 0) {
          iVar14 = 0;
          do {
            if (*(char *)(iVar16 + iVar14) != *(char *)(iVar14 + iRam000000011d72b518)) goto code_r0x00011d72aa5c;
            iVar14 = iVar14 + 1;
          } while (iVar14 != 0x99);
        }
        if (iVar15 != 0) {
          iVar14 = 0;
          do {
            if (*(int2 *)(iVar15 + iVar14) != *(int2 *)(iVar14 + iRam000000011d72b520)) goto code_r0x00011d72aa5c;
            iVar14 = iVar14 + 2;
          } while (iVar14 != 0x20);
        }
        if (iVar12 != 0) {
          iVar14 = 0;
          do {
            if (*(int2 *)(iVar12 + iVar14) != *(int2 *)(iVar14 + iRam000000011d72b528)) goto code_r0x00011d72aa5c;
            iVar14 = iVar14 + 2;
          } while (iVar14 != 0x22);
        }
        cVar18 = '\0';
      }
code_r0x00011d72aa5c:
      func_0x00011ca370a4(iRam000000011d72b508,iVar17,0x80);
      if (*(int8 *)(iVar17 + 0x48) != 0) {
        func_0x00011ca370a4(iRam000000011d72b510,*(int8 *)(iVar17 + 0x48),0xff);
        iVar17 = *(int8 *)(param_1 + 0x378);
      }
      if (*(int8 *)(iVar17 + 0x50) != 0) {
        func_0x00011ca370a4(iRam000000011d72b518,*(int8 *)(iVar17 + 0x50),0x99);
        iVar17 = *(int8 *)(param_1 + 0x378);
      }
      if (*(int8 *)(iVar17 + 0x58) != 0) {
        func_0x00011ca370a4(iRam000000011d72b520,*(int8 *)(iVar17 + 0x58),0x20);
        iVar17 = *(int8 *)(param_1 + 0x378);
      }
      if (*(int8 *)(iVar17 + 0x60) != 0) {
        func_0x00011ca370a4(iRam000000011d72b528,*(int8 *)(iVar17 + 0x60),0x22);
      }
    }
    pxVar6 = pxRam000000011d72b4b0;
    if (((((*(uint2 *)*pxRam000000011d72b4b0 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d72b4b8 >> 3 & 1) != 0))
        && (*(int2 *)*pxRam000000011d72b530 != 0)) && (iVar7 = func_0x00011da31800(axStack_a8), iVar7 == 0)) {
      if (((*(uint2 *)*pxVar6 >> 1 & 1) != 0) && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d72b538,axStack_a8[0],xRam000000011d72b4d0,0x203,cVar18);
      }
      iVar4 = *(int2 *)*pxRam000000011d72b530;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d72b530 = iVar4 + -1;
      }
    }
    if (cVar18 == '\0') {
      return 0;
    }
    iVar7 = func_0x00011d729bc0(param_1,&xStack_88);
    if (iVar7 != 0) {
      return iVar7;
    }
    iVar17 = *(int8 *)(param_1 + 0x318);
    xStack_68._4_4_ = *(int4 *)(iVar17 + 0xb04);
    iVar9 = *(int4 *)(iVar17 + 0xb14);
    xStack_68._0_4_ = *(int4 *)(iVar17 + 0xb00) << 8;
    iVar7 = xStack_88._4_4_;
    if (iVar9 == 2) {
      iVar9 = (int4)xStack_88 + 3;
      if (-1 < (int4)xStack_88) {
        iVar9 = (int4)xStack_88;
      }
      iVar9 = iVar9 >> 2;
      xStack_88 = CONCAT44(xStack_88._4_4_,iVar9);
      xStack_68._0_4_ = (uint4)xStack_68 / 0x3c0;
    }
    else if (iVar9 == 4) {
code_r0x00011d72ad2c:
      iVar9 = (int4)xStack_88 / 2;
      xStack_88 = CONCAT44(xStack_88._4_4_,iVar9);
      xStack_68._0_4_ = (uint4)xStack_68 / 0x1e0;
    }
    else {
      if (iVar9 == 1) {
        if (1 < *(uint1 *)(param_1 + 0xb)) goto code_r0x00011d72ad2c;
      }
      else {
        if (*(char *)(param_1 + 0x9dd) != '\0') goto code_r0x00011d72ad2c;
        if (*(char *)(param_1 + 0x9dc) != '\0') {
          iVar9 = (int4)xStack_88 / 2;
          iVar7 = xStack_88._4_4_ / 2;
          xStack_68._0_4_ = (uint4)xStack_68 / 0x1e0;
          xStack_68._4_4_ = xStack_68._4_4_ / 2;
          xStack_88 = CONCAT44(iVar7,iVar9);
          goto code_r0x00011d72ac20;
        }
      }
      xStack_68._0_4_ = (uint4)xStack_68 / 0xf0;
      iVar9 = (int4)xStack_88;
    }
code_r0x00011d72ac20:
    if (iVar9 < 2) {
      iVar9 = 2;
    }
    xVar2 = *(xunknown1 *)(iVar19 + 0x7c);
    if (iVar7 < 4) {
      iVar7 = 4;
    }
    xStack_70 = CONCAT44(iVar7,iVar9);
    iVar7 = func_0x00011daff1a0(&xStack_70,xVar2);
    pxVar6 = pxRam000000011d72b4b0;
    if (iVar7 == 0) {
      func_0x00011daff2d0();
      func_0x00011daff4d0();
      xStack_38 = CONCAT44(xStack_38._4_4_,1);
      iVar17 = 0;
      iVar14 = *(int8 *)(iVar19 + 0x58);
      do {
        *(char *)((int8)&xStack_38 + iVar17 + 4) = (char)*(xunknown2 *)(iVar14 + iVar17 * 2);
        iVar17 = iVar17 + 1;
      } while (iVar17 != 0x10);
      iVar17 = 0;
      iVar14 = *(int8 *)(iVar19 + 0x60);
      do {
        *(xunknown2 *)((int8)&xStack_28 + iVar17 + 4) = *(xunknown2 *)(iVar14 + iVar17);
        iVar17 = iVar17 + 2;
      } while (iVar17 != 0x22);
      func_0x00011daff7a0();
      pxVar6 = pxRam000000011d72b4b0;
      if (*(int8 *)(iVar19 + 0x30) != 0) {
        if ((*(uint2 *)*pxRam000000011d72b4b0 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d72b4c0 >> 1 & 1) != 0) &&
              (iVar7 = func_0x00011da31800(axStack_a8), iVar7 == 0)) &&
             (((*(uint2 *)*pxVar6 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))))
          {
            (*pcVar8)(xRam000000011d72b560,axStack_a8[0],xRam000000011d72b4d0,0x26d,xRam000000011d72b558,
                      *(xunknown4 *)(iVar19 + 0x30),*(xunknown4 *)(iVar19 + 0x34));
          }
          *(int2 *)*pxRam000000011d72b4e0 = *(int2 *)*pxRam000000011d72b4e0 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d72b4f0,0x26d,xRam000000011d72b568,xRam000000011d72b558,
                            *(xunknown4 *)(iVar19 + 0x30),*(xunknown4 *)(iVar19 + 0x34));
        return 9;
      }
      xStack_48._4_4_ = *(uint4 *)(iVar19 + 0x3c);
      xStack_48._0_4_ = *(int4 *)(iVar19 + 0x38) << 8;
      xStack_50 = 0;
      if (*(char *)(param_1 + 0x9dd) == '\0') {
        if (*(char *)(param_1 + 0x9dc) == '\0') {
          xStack_48._0_4_ = (uint4)xStack_48 / 0xf0;
        }
        else {
          xStack_48._0_4_ = (uint4)xStack_48 / 0x1e0;
          xStack_48._4_4_ = xStack_48._4_4_ >> 1;
        }
      }
      else {
        xStack_48._0_4_ = (uint4)xStack_48 / 0x1e0;
      }
      uVar5 = *(int4 *)(iVar19 + 0x24) << 8;
      xStack_40 = CONCAT44(*(int4 *)(iVar19 + 0x28),uVar5 / 0xf0);
      if (((uint4)xStack_48 < uVar5 / 0xf0) || ((int4)xStack_48._4_4_ < *(int4 *)(iVar19 + 0x28))) {
        if ((*(uint2 *)*pxRam000000011d72b4b0 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d72b4c0 >> 1 & 1) != 0) &&
               (iVar7 = func_0x00011da31800(axStack_a8), iVar7 == 0)) && ((*(uint2 *)*pxVar6 >> 1 & 1) != 0)) &&
             (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
            (*pcVar8)(xRam000000011d72b570,axStack_a8[0],xRam000000011d72b4d0,0x281,xRam000000011d72b558,
                      xStack_40 & 0xffffffff,(uint4)xStack_48,xStack_40._4_4_,xStack_48._4_4_);
          }
          *(int2 *)*pxRam000000011d72b4e0 = *(int2 *)*pxRam000000011d72b4e0 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d72b4f0,0x281,xRam000000011d72b578,xRam000000011d72b558,
                            xStack_40 & 0xffffffff,(uint4)xStack_48,xStack_40._4_4_,xStack_48._4_4_);
        return 9;
      }
      func_0x00011db00340(&xStack_50,xVar2);
      xStack_80 = *(xunknown8 *)(iVar19 + 0x48);
      xStack_78 = *(xunknown8 *)(iVar19 + 0x50);
      func_0x00011db00420(&xStack_80);
      func_0x00011db00c20();
      xStack_b6 = CONCAT22((int2)((uint8)(uint4)(*(int4 *)(iVar19 + 0x24) << 8) / 0xf0),
                           (int2)*(xunknown4 *)(iVar19 + 0x20));
      xStack_b2 = (xunknown2)*(xunknown4 *)(iVar19 + 0x28);
      iVar7 = func_0x00011db011e0(&xStack_b6);
      pxVar6 = pxRam000000011d72b4b0;
      if (iVar7 == 0) {
        xStack_60 = CONCAT26(*(xunknown2 *)(iVar19 + 0x70),
                             CONCAT24(*(xunknown2 *)(iVar19 + 0x72),*(xunknown4 *)(iVar19 + 0x6c)));
        xStack_58 = CONCAT26(*(xunknown2 *)(iVar19 + 0x78),
                             CONCAT24(*(xunknown2 *)(iVar19 + 0x7a),*(xunknown4 *)(iVar19 + 0x74)));
        func_0x00011db013a0(&xStack_60);
        xStack_bc = 0;
        func_0x00011db014d0();
        xStack_98 = 0;
        func_0x00011db01550(&xStack_98);
        xStack_90 = 0x100000001;
        func_0x00011db01590(&xStack_90);
        return 0;
      }
      if (iVar7 == 6) {
        if ((*(uint2 *)*pxRam000000011d72b4b0 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d72b4c0 >> 1 & 1) != 0) &&
              (iVar7 = func_0x00011da31800(axStack_a8), iVar7 == 0)) &&
             (((*(uint2 *)*pxVar6 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0))))
          {
            (*pcVar8)(xRam000000011d72b580,axStack_a8[0],xRam000000011d72b4d0,0x297,xRam000000011d72b4c8,
                      (xunknown2)xStack_b6);
          }
          *(int2 *)*pxRam000000011d72b4e0 = *(int2 *)*pxRam000000011d72b4e0 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d72b4f0,0x297,xRam000000011d72b588,xRam000000011d72b4c8,
                            (xunknown2)xStack_b6);
        return 3;
      }
    }
    else if (iVar7 == 3) {
      if ((*(uint2 *)*pxRam000000011d72b4b0 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d72b4c0 >> 1 & 1) != 0) &&
            (iVar7 = func_0x00011da31800(axStack_a8), iVar7 == 0)) &&
           (((*(uint2 *)*pxVar6 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
          (*pcVar8)(xRam000000011d72b548,axStack_a8[0],xRam000000011d72b4d0,0x246,xRam000000011d72b540,xStack_68._4_4_
                   );
        }
        *(int2 *)*pxRam000000011d72b4e0 = *(int2 *)*pxRam000000011d72b4e0 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d72b4f0,0x246,xRam000000011d72b550,xRam000000011d72b540,xStack_68._4_4_);
      return 6;
    }
code_r0x00011d72a9b4:
    if (iVar7 == 2) {
      return 4;
    }
    iVar7 = 0xd;
  }
  else {
    if (iVar7 == 6) {
      if ((*(uint2 *)*pxRam000000011d72b4b0 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d72b4c0 >> 1 & 1) != 0) &&
             (iVar7 = func_0x00011da31800(axStack_a8), iVar7 == 0)) && ((*(uint2 *)*pxVar6 >> 1 & 1) != 0)) &&
           (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
          (*pcVar8)(xRam000000011d72b4d8,axStack_a8[0],xRam000000011d72b4d0,500,xRam000000011d72b4c8,xStack_b0);
        }
        *(int2 *)*pxRam000000011d72b4e0 = *(int2 *)*pxRam000000011d72b4e0 + 1;
      }
      xVar11 = 500;
      xVar13 = xRam000000011d72b4e8;
    }
    else {
      if (iVar7 != 1) goto code_r0x00011d72a9b4;
      if ((*(uint2 *)*pxRam000000011d72b4b0 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d72b4c0 >> 1 & 1) != 0) &&
            (iVar7 = func_0x00011da31800(axStack_a8), iVar7 == 0)) &&
           (((*(uint2 *)*pxVar6 >> 1 & 1) != 0 && (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)))) {
          (*pcVar8)(xRam000000011d72b4f8,axStack_a8[0],xRam000000011d72b4d0,0x1f8,xRam000000011d72b4c8,xStack_b0);
        }
        *(int2 *)*pxRam000000011d72b4e0 = *(int2 *)*pxRam000000011d72b4e0 + 1;
      }
      xVar11 = 0x1f8;
      xVar13 = xRam000000011d72b500;
    }
    func_0x00011ca37134(0,xRam000000011d72b4f0,xVar11,xVar13,xRam000000011d72b4c8,xStack_b0);
    iVar7 = 3;
  }
  return iVar7;
}
