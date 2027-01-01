
int4 F_CF3C20(int8 param_1,int8 param_2,xunknown4 *param_3)

{
  int4 iVar1;
  int4 iVar2;
  int4 iVar3;
  char cVar4;
  xunknown1 xVar5;
  int2 iVar6;
  xunknown8 *pxVar7;
  int4 iVar8;
  uint8 uVar9;
  code *pcVar10;
  int8 iVar11;
  int4 iVar12;
  xunknown8 xVar13;
  int8 iVar14;
  xunknown8 xVar15;
  int8 iVar16;
  int8 iVar17;
  int8 iVar18;
  int8 iVar19;
  char cVar20;
  int8 iVar21;
  xunknown4 xStack_b0;
  xunknown4 xStack_ac;
  xunknown4 xStack_a6;
  xunknown2 xStack_a2;
  xunknown8 xStack_a0;
  xunknown4 axStack_98 [2];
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
  xStack_18 = 0;
  xStack_10 = 0;
  xStack_50 = 0;
  xStack_48 = 0;
  xStack_80 = 0;
  xStack_78 = 0;
  xStack_a2 = 0;
  xStack_60 = 0;
  xStack_58 = 0;
  xStack_b0 = 0;
  xStack_ac = 0;
  xStack_a6 = 0;
  xStack_a0 = 0;
  xStack_90 = 0;
  xStack_88 = 0;
  xStack_40 = 0;
  xStack_8 = 0;
  if (param_1 == 0) {
    return 4;
  }
  cVar20 = *(char *)(*(int8 *)(param_1 + 0x318) + 0xcc8);
  if (cVar20 == '\0') {
    func_0x00011db00b30(&xStack_b0);
    return 0;
  }
  xStack_b0 = 1;
  func_0x00011db00b30();
  iVar21 = *(int8 *)(param_1 + 0x370);
  if (((iVar21 == 0) || (*(int8 *)(param_1 + 0x3f0) == 0)) || (*(int8 *)(param_1 + 0x470) == 0)) {
    return 0x1b;
  }
  uVar9 = (uint8)*(uint2 *)(iVar21 + 8);
  if (*(uint2 *)(iVar21 + 8) < 4) {
    *(xunknown4 *)(param_2 + uVar9 * 4) = 1;
    uVar9 = (uint8)*(uint2 *)(iVar21 + 8);
  }
  xStack_90 = CONCAT71(xStack_90._1_7_,(char)uVar9);
  xStack_90 = CONCAT44(1,(xunknown4)xStack_90);
  func_0x00011db00ce0(&xStack_90);
  *param_3 = 1;
  xStack_a0 = *(xunknown8 *)(iVar21 + 0x18);
  iVar8 = func_0x00011db00f60();
  pxVar7 = pxRam000000011d72a7d8;
  if (iVar8 == 0) {
    iVar19 = *(int8 *)(param_1 + 0x370);
    if (iVar19 != 0) {
      cVar4 = *(char *)(param_1 + 0x7fc);
      if ((((((cVar4 != '\0') && (cVar20 = cVar4, *(int4 *)(iVar19 + 0x10) == *(int4 *)(iRam000000011d72a830 + 0x10)))
            && ((*(int8 *)(iVar19 + 0x20) == *(int8 *)(iRam000000011d72a830 + 0x20) &&
                ((*(int4 *)(iVar19 + 0x28) == *(int4 *)(iRam000000011d72a830 + 0x28) &&
                 (*(int8 *)(iVar19 + 0x30) == *(int8 *)(iRam000000011d72a830 + 0x30))))))) &&
           (*(int8 *)(iVar19 + 0x38) == *(int8 *)(iRam000000011d72a830 + 0x38))) &&
          ((((*(int4 *)(iVar19 + 0x40) == *(int4 *)(iRam000000011d72a830 + 0x40) &&
             (iVar16 = *(int8 *)(iVar19 + 0x48), iVar16 == *(int8 *)(iRam000000011d72a830 + 0x48))) &&
            (iVar18 = *(int8 *)(iVar19 + 0x50), iVar18 == *(int8 *)(iRam000000011d72a830 + 0x50))) &&
           ((iVar17 = *(int8 *)(iVar19 + 0x58), iVar17 == *(int8 *)(iRam000000011d72a830 + 0x58) &&
            (iVar14 = *(int8 *)(iVar19 + 0x60), iVar14 == *(int8 *)(iRam000000011d72a830 + 0x60))))))) &&
         ((*(int8 *)(iVar19 + 0x68) == *(int8 *)(iRam000000011d72a830 + 0x68) &&
          ((*(int8 *)(iVar19 + 0x70) == *(int8 *)(iRam000000011d72a830 + 0x70) &&
           ((*(uint8 *)(iVar19 + 0x78) & 0xffffffffff) == (*(uint8 *)(iRam000000011d72a830 + 0x78) & 0xffffffffff)))))
         )) {
        if (iVar16 != 0) {
          iVar11 = 0;
          do {
            if (*(char *)(iVar16 + iVar11) != *(char *)(iVar11 + iRam000000011d72a838)) goto code_r0x00011d729db0;
            iVar11 = iVar11 + 1;
          } while (iVar11 != 0xff);
        }
        if (iVar18 != 0) {
          iVar16 = 0;
          do {
            if (*(char *)(iVar18 + iVar16) != *(char *)(iVar16 + iRam000000011d72a840)) goto code_r0x00011d729db0;
            iVar16 = iVar16 + 1;
          } while (iVar16 != 0x99);
        }
        if (iVar17 != 0) {
          iVar16 = 0;
          do {
            if (*(int2 *)(iVar17 + iVar16) != *(int2 *)(iVar16 + iRam000000011d72a848)) goto code_r0x00011d729db0;
            iVar16 = iVar16 + 2;
          } while (iVar16 != 0x20);
        }
        if (iVar14 != 0) {
          iVar16 = 0;
          do {
            if (*(int2 *)(iVar14 + iVar16) != *(int2 *)(iVar16 + iRam000000011d72a850)) goto code_r0x00011d729db0;
            iVar16 = iVar16 + 2;
          } while (iVar16 != 0x22);
        }
        cVar20 = '\0';
      }
code_r0x00011d729db0:
      func_0x00011ca370a4(iRam000000011d72a830,iVar19,0x80);
      if (*(int8 *)(iVar19 + 0x48) != 0) {
        func_0x00011ca370a4(iRam000000011d72a838,*(int8 *)(iVar19 + 0x48),0xff);
        iVar19 = *(int8 *)(param_1 + 0x370);
      }
      if (*(int8 *)(iVar19 + 0x50) != 0) {
        func_0x00011ca370a4(iRam000000011d72a840,*(int8 *)(iVar19 + 0x50),0x99);
        iVar19 = *(int8 *)(param_1 + 0x370);
      }
      if (*(int8 *)(iVar19 + 0x58) != 0) {
        func_0x00011ca370a4(iRam000000011d72a848,*(int8 *)(iVar19 + 0x58),0x20);
        iVar19 = *(int8 *)(param_1 + 0x370);
      }
      if (*(int8 *)(iVar19 + 0x60) != 0) {
        func_0x00011ca370a4(iRam000000011d72a850,*(int8 *)(iVar19 + 0x60),0x22);
      }
    }
    pxVar7 = pxRam000000011d72a7d8;
    if (((((*(uint2 *)*pxRam000000011d72a7d8 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d72a7e0 >> 3 & 1) != 0))
        && (*(int2 *)*pxRam000000011d72a858 != 0)) && (iVar8 = func_0x00011da31800(axStack_98), iVar8 == 0)) {
      if (((*(uint2 *)*pxVar7 >> 1 & 1) != 0) && (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
        (*pcVar10)(xRam000000011d72a860,axStack_98[0],xRam000000011d72a7f8,0xf6,cVar20);
      }
      iVar6 = *(int2 *)*pxRam000000011d72a858;
      if (iVar6 != -1) {
        *(int2 *)*pxRam000000011d72a858 = iVar6 + -1;
      }
    }
    if (cVar20 == '\0') {
      return 0;
    }
    iVar8 = func_0x00011d729bc0(param_1,&xStack_88);
    if (iVar8 != 0) {
      return iVar8;
    }
    iVar19 = *(int8 *)(param_1 + 0x318);
    iVar2 = *(int4 *)(iVar19 + 0xb00);
    iVar3 = *(int4 *)(iVar19 + 0xb04);
    xStack_68 = *(xunknown8 *)(iVar19 + 0xb00);
    iVar12 = *(int4 *)(iVar19 + 0xb10);
    iVar8 = xStack_88._4_4_;
    if (iVar12 == 2) {
      iVar12 = (int4)xStack_88 + 3;
      if (-1 < (int4)xStack_88) {
        iVar12 = (int4)xStack_88;
      }
      iVar12 = iVar12 >> 2;
      iVar1 = iVar2 + 3;
      if (-1 < iVar2) {
        iVar1 = iVar2;
      }
      xStack_88 = CONCAT44(xStack_88._4_4_,iVar12);
      xStack_68 = CONCAT44(iVar3,iVar1 >> 2);
    }
    else if (iVar12 == 4) {
code_r0x00011d72a0b0:
      iVar12 = (int4)xStack_88 / 2;
      xStack_88 = CONCAT44(xStack_88._4_4_,iVar12);
      xStack_68 = CONCAT44(iVar3,iVar2 / 2);
    }
    else if (iVar12 == 1) {
      if (*(uint1 *)(param_1 + 0xb) < 2) {
code_r0x00011d72a41c:
        iVar12 = (int4)xStack_88;
      }
      else {
        iVar12 = (int4)xStack_88 / 2;
        xStack_88 = CONCAT44(xStack_88._4_4_,iVar12);
        xStack_68 = CONCAT44(iVar3,iVar2 / 2);
      }
    }
    else {
      if (*(char *)(param_1 + 0x9dd) != '\0') goto code_r0x00011d72a0b0;
      if (*(char *)(param_1 + 0x9dc) == '\0') goto code_r0x00011d72a41c;
      iVar12 = (int4)xStack_88 / 2;
      iVar8 = xStack_88._4_4_ / 2;
      xStack_88 = CONCAT44(iVar8,iVar12);
      xStack_68 = CONCAT44(iVar3 / 2,iVar2 / 2);
    }
    if (iVar12 < 2) {
      iVar12 = 2;
    }
    xVar5 = *(xunknown1 *)(iVar21 + 0x7c);
    if (iVar8 < 4) {
      iVar8 = 4;
    }
    xStack_70 = CONCAT44(iVar8,iVar12);
    iVar8 = func_0x00011daff110(&xStack_70,xVar5);
    pxVar7 = pxRam000000011d72a7d8;
    if (iVar8 == 0) {
      func_0x00011daff230();
      func_0x00011daff490();
      xStack_38 = CONCAT44(xStack_38._4_4_,1);
      iVar19 = 0;
      iVar16 = *(int8 *)(iVar21 + 0x58);
      do {
        *(char *)((int8)&xStack_38 + iVar19 + 4) = (char)*(xunknown2 *)(iVar16 + iVar19 * 2);
        iVar19 = iVar19 + 1;
      } while (iVar19 != 0x10);
      iVar19 = 0;
      iVar16 = *(int8 *)(iVar21 + 0x60);
      do {
        *(xunknown2 *)((int8)&xStack_28 + iVar19 + 4) = *(xunknown2 *)(iVar16 + iVar19);
        iVar19 = iVar19 + 2;
      } while (iVar19 != 0x22);
      func_0x00011daff5a0();
      pxVar7 = pxRam000000011d72a7d8;
      if (*(int8 *)(iVar21 + 0x30) != 0) {
        if ((*(uint2 *)*pxRam000000011d72a7d8 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d72a7e8 >> 1 & 1) != 0) &&
              (iVar8 = func_0x00011da31800(axStack_98), iVar8 == 0)) &&
             (((*(uint2 *)*pxVar7 >> 1 & 1) != 0 && (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0))
             )) {
            (*pcVar10)(xRam000000011d72a888,axStack_98[0],xRam000000011d72a7f8,0x15b,xRam000000011d72a880,
                       *(xunknown4 *)(iVar21 + 0x30),*(xunknown4 *)(iVar21 + 0x34));
          }
          *(int2 *)*pxRam000000011d72a808 = *(int2 *)*pxRam000000011d72a808 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d72a818,0x15b,xRam000000011d72a890,xRam000000011d72a880,
                            *(xunknown4 *)(iVar21 + 0x30),*(xunknown4 *)(iVar21 + 0x34));
        return 9;
      }
      xStack_48._0_4_ = *(uint4 *)(iVar21 + 0x38);
      xStack_48._4_4_ = *(uint4 *)(iVar21 + 0x3c);
      xStack_50 = 0;
      if (*(char *)(param_1 + 0x9dd) == '\0') {
        if (*(char *)(param_1 + 0x9dc) != '\0') {
          xStack_48._0_4_ = (uint4)xStack_48 >> 1;
          xStack_48._4_4_ = xStack_48._4_4_ >> 1;
        }
      }
      else {
        xStack_48._0_4_ = (uint4)xStack_48 >> 1;
      }
      xStack_40 = *(uint8 *)(iVar21 + 0x24);
      if (((int4)(uint4)xStack_48 < *(int4 *)(iVar21 + 0x24)) || ((int4)xStack_48._4_4_ < *(int4 *)(iVar21 + 0x28))) {
        if ((*(uint2 *)*pxRam000000011d72a7d8 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d72a7e8 >> 1 & 1) != 0) &&
               (iVar8 = func_0x00011da31800(axStack_98), iVar8 == 0)) && ((*(uint2 *)*pxVar7 >> 1 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d72a898,axStack_98[0],xRam000000011d72a7f8,0x16f,xRam000000011d72a880,
                       xStack_40 & 0xffffffff,(uint4)xStack_48,xStack_40._4_4_,xStack_48._4_4_);
          }
          *(int2 *)*pxRam000000011d72a808 = *(int2 *)*pxRam000000011d72a808 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d72a818,0x16f,xRam000000011d72a8a0,xRam000000011d72a880,
                            xStack_40 & 0xffffffff,(uint4)xStack_48,xStack_40._4_4_,xStack_48._4_4_);
        return 9;
      }
      func_0x00011db00170(&xStack_50,xVar5);
      xStack_80 = *(xunknown8 *)(iVar21 + 0x48);
      xStack_78 = *(xunknown8 *)(iVar21 + 0x50);
      func_0x00011db00250(&xStack_80);
      func_0x00011db00bf0();
      xStack_a6 = CONCAT22((int2)*(xunknown4 *)(iVar21 + 0x24),(int2)*(xunknown4 *)(iVar21 + 0x20));
      xStack_a2 = (xunknown2)*(xunknown4 *)(iVar21 + 0x28);
      iVar8 = func_0x00011db01160(&xStack_a6);
      pxVar7 = pxRam000000011d72a7d8;
      if (iVar8 == 0) {
        xStack_60 = CONCAT26(*(xunknown2 *)(iVar21 + 0x70),
                             CONCAT24(*(xunknown2 *)(iVar21 + 0x72),*(xunknown4 *)(iVar21 + 0x6c)));
        xStack_58 = CONCAT26(*(xunknown2 *)(iVar21 + 0x78),
                             CONCAT24(*(xunknown2 *)(iVar21 + 0x7a),*(xunknown4 *)(iVar21 + 0x74)));
        func_0x00011db01330(&xStack_60);
        if ((*(int4 *)(*(int8 *)(param_1 + 0x318) + 0xb10) == 1) && (1 < *(uint1 *)(param_1 + 0xb))) {
          xStack_ac = 1;
        }
        else {
          xStack_ac = 0;
        }
        func_0x00011db015d0(&xStack_ac);
        return 0;
      }
      if (iVar8 == 6) {
        if ((*(uint2 *)*pxRam000000011d72a7d8 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d72a7e8 >> 1 & 1) != 0) &&
              (iVar8 = func_0x00011da31800(axStack_98), iVar8 == 0)) &&
             (((*(uint2 *)*pxVar7 >> 1 & 1) != 0 && (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0))
             )) {
            (*pcVar10)(xRam000000011d72a8a8,axStack_98[0],xRam000000011d72a7f8,0x185,xRam000000011d72a7f0,
                       (xunknown2)xStack_a6);
          }
          *(int2 *)*pxRam000000011d72a808 = *(int2 *)*pxRam000000011d72a808 + 1;
        }
        func_0x00011ca37134(0,xRam000000011d72a818,0x185,xRam000000011d72a8b0,xRam000000011d72a7f0,
                            (xunknown2)xStack_a6);
        return 3;
      }
    }
    else if (iVar8 == 3) {
      if ((*(uint2 *)*pxRam000000011d72a7d8 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d72a7e8 >> 1 & 1) != 0) &&
             (iVar8 = func_0x00011da31800(axStack_98), iVar8 == 0)) && ((*(uint2 *)*pxVar7 >> 1 & 1) != 0)) &&
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
          (*pcVar10)(xRam000000011d72a870,axStack_98[0],xRam000000011d72a7f8,0x138,xRam000000011d72a868,
                     xStack_68._4_4_);
        }
        *(int2 *)*pxRam000000011d72a808 = *(int2 *)*pxRam000000011d72a808 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d72a818,0x138,xRam000000011d72a878,xRam000000011d72a868,xStack_68._4_4_);
      return 6;
    }
code_r0x00011d729d08:
    if (iVar8 == 2) {
      return 4;
    }
    iVar8 = 0xd;
  }
  else {
    if (iVar8 == 6) {
      if ((*(uint2 *)*pxRam000000011d72a7d8 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d72a7e8 >> 1 & 1) != 0) &&
            (iVar8 = func_0x00011da31800(axStack_98), iVar8 == 0)) &&
           (((*(uint2 *)*pxVar7 >> 1 & 1) != 0 && (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0))))
        {
          (*pcVar10)(xRam000000011d72a800,axStack_98[0],xRam000000011d72a7f8,0xe7,xRam000000011d72a7f0,xStack_a0);
        }
        *(int2 *)*pxRam000000011d72a808 = *(int2 *)*pxRam000000011d72a808 + 1;
      }
      xVar13 = 0xe7;
      xVar15 = xRam000000011d72a810;
    }
    else {
      if (iVar8 != 1) goto code_r0x00011d729d08;
      if ((*(uint2 *)*pxRam000000011d72a7d8 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d72a7e8 >> 1 & 1) != 0) &&
            (iVar8 = func_0x00011da31800(axStack_98), iVar8 == 0)) &&
           (((*(uint2 *)*pxVar7 >> 1 & 1) != 0 && (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0))))
        {
          (*pcVar10)(xRam000000011d72a820,axStack_98[0],xRam000000011d72a7f8,0xeb,xRam000000011d72a7f0,xStack_a0);
        }
        *(int2 *)*pxRam000000011d72a808 = *(int2 *)*pxRam000000011d72a808 + 1;
      }
      xVar13 = 0xeb;
      xVar15 = xRam000000011d72a828;
    }
    func_0x00011ca37134(0,xRam000000011d72a818,xVar13,xVar15,xRam000000011d72a7f0,xStack_a0);
    iVar8 = 3;
  }
  return iVar8;
}
