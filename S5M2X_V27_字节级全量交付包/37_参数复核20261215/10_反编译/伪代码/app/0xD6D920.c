
xunknown8 F_D6D920(xunknown4 *param_1,char param_2,char *param_3,char param_4)

{
  int4 iVar1;
  xunknown4 xVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  uint2 uVar6;
  xunknown2 xVar7;
  int4 iVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  int8 iVar12;
  xunknown8 xVar13;
  int4 iVar14;
  uint4 uVar15;
  int8 iVar16;
  char cStack_bd;
  uint2 uStack_bc;
  xunknown2 xStack_ba;
  uint4 uStack_b8;
  uint4 uStack_b4;
  xunknown8 xStack_b0;
  uint2 uStack_a8;
  uint2 uStack_a6;
  uint2 uStack_a4;
  uint2 uStack_a2;
  xunknown8 xStack_a0;
  xunknown8 xStack_98;
  xunknown4 xStack_90;
  xunknown1 xStack_8c;
  xunknown1 xStack_8b;
  xunknown4 *pxStack_88;
  xunknown4 xStack_80;
  xunknown8 xStack_78;
  xunknown8 xStack_70;
  xunknown8 xStack_68;
  xunknown4 xStack_60;
  xunknown4 xStack_5c;
  xunknown4 xStack_58;
  xunknown4 xStack_54;
  xunknown4 xStack_50;
  xunknown4 xStack_4c;
  xunknown4 xStack_48;
  xunknown4 xStack_44;
  xunknown8 xStack_40;
  xunknown8 xStack_38;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  xStack_78 = 0;
  xStack_70 = 0;
  xStack_ba = 0;
  xStack_60 = 0;
  xStack_5c = 0;
  xStack_58 = 0;
  xStack_54 = 0;
  xStack_50 = 0;
  xStack_4c = 0;
  xStack_48 = 0;
  xStack_44 = 0;
  uStack_b8 = 0;
  uStack_b4 = 0;
  xStack_68 = 0;
  *param_3 = *param_3 + '\x01';
  if (param_2 != '\0') {
    return 0;
  }
  if (param_1 == (xunknown4 *)0x0) {
    return 4;
  }
  iVar16 = *(int8 *)(param_1 + 6);
  iVar12 = *(int8 *)(param_1 + 0xc6);
  xStack_a0 = *(xunknown8 *)(iVar12 + 0xaf8);
  xStack_98 = *(xunknown8 *)(iVar12 + 0xb00);
  xVar2 = *(xunknown4 *)(iVar12 + 0xbd8);
  xStack_b0 = *(xunknown8 *)(iVar12 + 0xba4);
  *(int8 *)(param_1 + 0x240) = iVar16;
  cStack_bd = *(char *)(param_1 + 0x277);
  *(char *)((int8)param_1 + 0x8f6) = *(char *)((int8)param_1 + 0x8f6) + '\x01';
  iVar12 = *(int8 *)(param_1 + 0xe6);
  if (iVar12 == 0) {
    func_0x00011ca3625c(&xStack_40,0,0x40);
    uVar10 = 0;
  }
  else {
    uVar10 = *(uint4 *)(iVar12 + 8);
    if (((uVar10 & 1) != 0) && (*(int4 *)(iVar12 + 0x58) == 0)) {
      *(xunknown8 *)(iVar12 + 0x4c) = *(xunknown8 *)(iVar12 + 0xc);
      *(xunknown8 *)(iVar12 + 0x54) = *(xunknown8 *)(iVar12 + 0x14);
    }
    if (((uVar10 >> 1 & 1) != 0) && (*(int4 *)(iVar12 + 0x68) == 0)) {
      *(xunknown8 *)(iVar12 + 0x5c) = *(xunknown8 *)(iVar12 + 0x1c);
      *(xunknown8 *)(iVar12 + 100) = *(xunknown8 *)(iVar12 + 0x24);
    }
    if ((uVar10 >> 4 & 1) == 0) {
      if ((uVar10 >> 2 & 1) == 0) {
        if ((uVar10 >> 3 & 1) != 0) {
          iVar8 = *(int4 *)(iVar12 + 0x88);
          goto joined_r0x00011d7a4140;
        }
      }
      else if (*(int4 *)(iVar12 + 0x78) == 0) {
        *(xunknown8 *)(iVar12 + 0x6c) = *(xunknown8 *)(iVar12 + 0x2c);
        *(xunknown8 *)(iVar12 + 0x74) = *(xunknown8 *)(iVar12 + 0x34);
      }
    }
    else {
      if (*(int4 *)(iVar12 + 0x78) == 0) {
        *(xunknown8 *)(iVar12 + 0x6c) = *(xunknown8 *)(iVar12 + 0x2c);
        *(xunknown8 *)(iVar12 + 0x74) = *(xunknown8 *)(iVar12 + 0x34);
      }
      iVar8 = *(int4 *)(iVar12 + 0x88);
joined_r0x00011d7a4140:
      if (iVar8 == 0) {
        *(xunknown8 *)(iVar12 + 0x7c) = *(xunknown8 *)(iVar12 + 0x3c);
        *(xunknown8 *)(iVar12 + 0x84) = *(xunknown8 *)(iVar12 + 0x44);
      }
    }
    iVar12 = *(int8 *)(param_1 + 0xe6);
    xStack_40 = *(xunknown8 *)(iVar12 + 0x4c);
    xStack_38 = *(xunknown8 *)(iVar12 + 0x54);
    xStack_30 = *(xunknown8 *)(iVar12 + 0x5c);
    xStack_28 = *(xunknown8 *)(iVar12 + 100);
    xStack_20 = *(xunknown8 *)(iVar12 + 0x6c);
    xStack_18 = *(xunknown8 *)(iVar12 + 0x74);
    xStack_10 = *(xunknown8 *)(iVar12 + 0x7c);
    xStack_8 = *(xunknown8 *)(iVar12 + 0x84);
  }
  func_0x00011d72fe90(xVar2,&xStack_a0,&xStack_b0,&uStack_a8);
  if (cStack_bd == '\0') {
    *(uint8 *)(param_1 + 0x13a) = CONCAT26(uStack_a2,CONCAT24(uStack_a4,CONCAT22(uStack_a6,uStack_a8)));
    uVar3 = *(uint2 *)((int8)param_1 + 0x4ea);
    uVar4 = *(uint2 *)(param_1 + 0x13b);
    uVar5 = *(uint2 *)((int8)param_1 + 0x4ee);
    iVar12 = *(int8 *)(param_1 + 0xc6);
    param_1[0x136] = *(xunknown4 *)(iVar12 + 0xaf8);
    param_1[0x137] = *(xunknown4 *)(iVar12 + 0xafc);
    uVar6 = *(uint2 *)(param_1 + 0x13a);
    uVar9 = *(uint4 *)(iVar12 + 0xb00);
    param_1[0x138] = uVar9;
    uVar11 = *(uint4 *)(iVar12 + 0xb04);
    param_1[0x139] = uVar11;
  }
  else {
    uVar6 = uStack_a8 >> 1;
    *(uint2 *)(param_1 + 0x13a) = uVar6;
    uVar3 = uStack_a6 >> 1;
    *(uint2 *)((int8)param_1 + 0x4ea) = uVar3;
    uVar4 = uStack_a4 >> 1;
    *(uint2 *)(param_1 + 0x13b) = uVar4;
    uVar5 = uStack_a2 >> 1;
    *(uint2 *)((int8)param_1 + 0x4ee) = uVar5;
    iVar12 = *(int8 *)(param_1 + 0xc6);
    param_1[0x136] = *(int4 *)(iVar12 + 0xaf8) / 2;
    param_1[0x137] = *(int4 *)(iVar12 + 0xafc) / 2;
    uVar9 = *(uint4 *)(iVar12 + 0xb00) >> 1;
    param_1[0x138] = uVar9;
    uVar11 = *(uint4 *)(iVar12 + 0xb04) >> 1;
    param_1[0x139] = uVar11;
  }
  if (*(char *)((int8)param_1 + 0x9dd) != '\0') {
    uVar6 = uVar6 >> 1;
    *(uint2 *)(param_1 + 0x13a) = uVar6;
    uVar3 = uVar3 >> 1;
    *(uint2 *)((int8)param_1 + 0x4ea) = uVar3;
    uVar9 = uVar9 >> 1;
    param_1[0x136] = (int4)param_1[0x136] / 2;
    param_1[0x138] = uVar9;
  }
  param_1[0x130] = (uint4)uVar6 + (uint4)uVar3 + uVar9;
  param_1[0x131] = (uint4)uVar4 + (uint4)uVar5 + uVar11;
  *(uint4 *)(iVar16 + 0x30) = *(int4 *)(iVar12 + 0xaf8) - (uint4)uStack_a8;
  *(uint4 *)(iVar16 + 0x38) = *(int4 *)(*(int8 *)(param_1 + 0xc6) + 0xb00) + (uint4)uStack_a8 + (uint4)uStack_a6;
  *(uint4 *)(iVar16 + 0x34) = *(int4 *)(*(int8 *)(param_1 + 0xc6) + 0xafc) - (uint4)uStack_a4;
  *(uint4 *)(iVar16 + 0x3c) = *(int4 *)(*(int8 *)(param_1 + 0xc6) + 0xb04) + (uint4)uStack_a4 + (uint4)uStack_a2;
  if ((*(int8 *)(param_1 + 0xe6) != 0) && ((uVar10 & 0x1f) != 0)) {
    iVar12 = *(int8 *)(param_1 + 0xc6);
    xStack_60 = *(xunknown4 *)(iVar12 + 0x10);
    xStack_5c = (xunknown4)*(xunknown8 *)(iVar12 + 0xaf8);
    xStack_58 = (xunknown4)((uint8)*(xunknown8 *)(iVar12 + 0xaf8) >> 0x20);
    xStack_54 = (xunknown4)*(xunknown8 *)(iVar12 + 0xb00);
    xStack_50 = (xunknown4)((uint8)*(xunknown8 *)(iVar12 + 0xb00) >> 0x20);
    xStack_4c = CONCAT22(uStack_a6,uStack_a8);
    xStack_48 = (xunknown4)(CONCAT26(uStack_a2,CONCAT24(uStack_a4,xStack_4c)) >> 0x20);
    xStack_44 = CONCAT31(xStack_44._1_3_,cStack_bd);
    iVar8 = func_0x00011d741e50(&xStack_60,&uStack_b4);
    if (iVar8 != 0) {
      return 0xd;
    }
    iVar8 = *(int4 *)(iVar16 + 0x3c) + *(int4 *)(iVar16 + 0x34);
    *(uint4 *)(iVar16 + 0x34) = uStack_b4;
    *(uint4 *)(iVar16 + 0x3c) = iVar8 - uStack_b4;
    if (iVar16 != -0x30) {
      uVar9 = uStack_b4;
      if ((((uVar10 & 1) != 0) && (xStack_38._4_4_ != 0)) && (xStack_40._4_4_ < uStack_b4)) {
        *(uint4 *)(iVar16 + 0x34) = xStack_40._4_4_;
        uVar9 = xStack_40._4_4_;
      }
      uVar11 = xStack_20._4_4_;
      if ((uVar10 >> 4 & 1) == 0) {
        if (((uVar10 >> 2 & 1) == 0) || (xStack_18._4_4_ == 0)) goto code_r0x00011d7a4180;
joined_r0x00011d7a4194:
        if (uVar11 < uVar9) {
          *(uint4 *)(iVar16 + 0x34) = uVar11;
          uVar9 = uVar11;
        }
code_r0x00011d7a41a0:
        if (((uVar10 >> 1 & 1) != 0) && (xStack_28._4_4_ != 0)) {
code_r0x00011d7a3f9c:
          if (iVar8 < xStack_28._4_4_ + xStack_30._4_4_) {
            iVar8 = xStack_28._4_4_ + xStack_30._4_4_;
          }
        }
        if ((uVar10 & 0x10) == 0) {
          if (((uVar10 >> 2 & 1) == 0) || (xStack_18._4_4_ == 0)) goto code_r0x00011d7a41b4;
code_r0x00011d7a3fbc:
          if (iVar8 < (int4)(xStack_18._4_4_ + xStack_20._4_4_)) {
            iVar8 = xStack_18._4_4_ + xStack_20._4_4_;
          }
        }
        else {
code_r0x00011d7a420c:
          if (xStack_18._4_4_ != 0) goto code_r0x00011d7a4214;
code_r0x00011d7a41b4:
          if (((uVar10 >> 3 & 1) != 0) && (xStack_8._4_4_ != 0)) {
            if (iVar8 < (int4)(xStack_8._4_4_ + xStack_10._4_4_)) {
              iVar8 = xStack_8._4_4_ + xStack_10._4_4_;
            }
          }
        }
      }
      else {
        if (xStack_18._4_4_ == 0) {
code_r0x00011d7a4180:
          uVar11 = xStack_10._4_4_;
          uVar15 = xStack_8._4_4_;
          if ((uVar10 >> 3 & 1) != 0) goto joined_r0x00011d7a4188;
          goto code_r0x00011d7a41a0;
        }
        if (xStack_8._4_4_ == 0) {
          uVar15 = uVar10 >> 2 & 1;
joined_r0x00011d7a4188:
          if (uVar15 != 0) goto joined_r0x00011d7a4194;
          goto code_r0x00011d7a41a0;
        }
        if (xStack_20._4_4_ < uVar9) {
          *(uint4 *)(iVar16 + 0x34) = xStack_20._4_4_;
          uVar9 = xStack_20._4_4_;
        }
        if (xStack_10._4_4_ < uVar9) {
          *(uint4 *)(iVar16 + 0x34) = xStack_10._4_4_;
          uVar9 = xStack_10._4_4_;
        }
        if ((uVar10 >> 1 & 1) != 0) {
          if (xStack_28._4_4_ != 0) goto code_r0x00011d7a3f9c;
          goto code_r0x00011d7a420c;
        }
code_r0x00011d7a4214:
        if (xStack_8._4_4_ == 0) {
          if ((uVar10 >> 2 & 1) != 0) goto code_r0x00011d7a3fbc;
        }
        else {
          iVar14 = xStack_8._4_4_ + xStack_10._4_4_;
          if ((int4)(xStack_8._4_4_ + xStack_10._4_4_) < iVar8) {
            iVar14 = iVar8;
          }
          iVar8 = iVar14;
          if (iVar14 < (int4)(xStack_18._4_4_ + xStack_20._4_4_)) {
            iVar8 = xStack_18._4_4_ + xStack_20._4_4_;
          }
        }
      }
      uVar9 = iVar8 - uVar9;
      *(uint4 *)(iVar16 + 0x3c) = uVar9;
      if (((uVar10 & 1) == 0) || (xStack_38._4_4_ == 0)) {
        if (((uVar10 & 2) != 0) && (xStack_28._4_4_ != 0)) {
          iVar8 = (uint4)xStack_30 + (int4)xStack_28;
          uVar11 = (uint4)xStack_30;
          goto code_r0x00011d7a4018;
        }
        uVar11 = *(uint4 *)(iVar16 + 0x30);
        iVar14 = *(int4 *)(iVar16 + 0x38);
        if ((int4)uVar11 < 0) {
          *(xunknown4 *)(iVar16 + 0x30) = 0x7fffffff;
          goto code_r0x00011d7a3b3c;
        }
        iVar8 = 0;
        uVar15 = uVar11;
      }
      else {
        iVar8 = (uint4)xStack_40 + (int4)xStack_38;
        uVar11 = (uint4)xStack_40;
        if (((uVar10 & 2) != 0) && (xStack_28._4_4_ != 0)) {
          if (iVar8 < (int4)((uint4)xStack_30 + (int4)xStack_28)) {
            iVar8 = (uint4)xStack_30 + (int4)xStack_28;
          }
          if ((int4)(uint4)xStack_30 < (int4)(uint4)xStack_40) {
            uVar11 = (uint4)xStack_30;
          }
        }
code_r0x00011d7a4018:
        uVar15 = *(uint4 *)(iVar16 + 0x30);
        iVar14 = *(int4 *)(iVar16 + 0x38);
        if (uVar11 < uVar15) {
          *(uint4 *)(iVar16 + 0x30) = uVar11;
        }
        else {
          uVar11 = uVar15;
        }
      }
      if (uVar11 < 0x10000) {
        iVar1 = iVar8 - uVar11;
        if (iVar8 <= (int4)(iVar14 + uVar15)) {
          iVar1 = (iVar14 + uVar15) - uVar11;
        }
        *(int4 *)(iVar16 + 0x38) = iVar1;
        if ((cStack_bd != '\0') && ((uVar9 & 3) != 0)) {
          *(uint4 *)(iVar16 + 0x3c) = uVar9 + 3 & 0xfffffffc;
        }
      }
    }
  }
code_r0x00011d7a3b3c:
  iVar8 = func_0x00011d740fd0(param_1,&uStack_b8);
  if (iVar8 != 0) {
    return 0xd;
  }
  uVar11 = *(uint4 *)(iVar16 + 0x34);
  uVar9 = *(uint4 *)(iVar16 + 0x3c);
  if (uStack_b8 < uVar11) {
    uVar9 = (uVar11 + uVar9) - uStack_b8;
    *(uint4 *)(iVar16 + 0x34) = uStack_b8;
    *(uint4 *)(iVar16 + 0x3c) = uVar9;
    uVar11 = uStack_b8;
  }
  if ((uVar9 & 1) != 0) {
    *(uint4 *)(iVar16 + 0x3c) = uVar9 + 1;
  }
  if (((int4)xStack_18 != 0) || ((int4)xStack_8 != 0)) {
    xStack_78 = CONCAT35(xStack_78._5_3_,0x100000000);
  }
  xVar13 = xStack_78;
  iVar12 = *(int8 *)(param_1 + 0xc6);
  if (((((((*(char *)(iVar12 + 0xb44) == '\0') && (*(int4 *)(iVar12 + 0xb0c) != 2)) &&
         (*(int4 *)(iVar12 + 0xb08) != 2)) && ((*(int4 *)(iVar12 + 0xb20) != 2 && (*(int4 *)(iVar12 + 0xb24) != 2))))
       && ((*(int4 *)(iVar12 + 0xb28) != 2 && ((*(int4 *)(iVar12 + 0xb10) != 2 && (*(int4 *)(iVar12 + 0xb14) != 2)))))
       ) && (*(int4 *)(iVar12 + 0xb18) != 2)) && (*(int4 *)(iVar12 + 0xb1c) != 2)) {
    if (*(int4 *)(iVar12 + 0xb0c) == 1) {
      xStack_78._0_6_ = CONCAT15(1,(unkbyte5)xStack_78);
    }
    if (*(int4 *)(iVar12 + 0xb1c) == 1 ||
        ((*(int4 *)(iVar12 + 0xb18) == 1 || *(int4 *)(iVar12 + 0xb14) == 1) ||
        ((*(int4 *)(iVar12 + 0xb20) == 1 || *(int4 *)(iVar12 + 0xb08) == 1) ||
        (*(int4 *)(iVar12 + 0xb28) == 1 || *(int4 *)(iVar12 + 0xb24) == 1)))) {
      xStack_78._0_7_ = CONCAT16(1,(unkbyte6)xStack_78);
    }
  }
  else {
    xStack_78._0_6_ = CONCAT15(1,(unkbyte5)xStack_78);
    xStack_78._7_1_ = SUB81(xVar13,7);
    xStack_78._0_7_ = CONCAT16(1,(unkbyte6)xStack_78);
  }
  if (*(int4 *)(iVar12 + 0xb10) == 1) {
    xStack_78 = CONCAT17(1,(unkbyte7)xStack_78);
  }
  xStack_78 = CONCAT44(xStack_78._4_4_,*(xunknown4 *)(iVar12 + 0xb30));
  xStack_70._0_4_ = CONCAT22((int2)*(xunknown4 *)(iVar12 + 0xb00),(int2)*(xunknown4 *)(iVar12 + 0xaf8));
  if ((int4)xStack_18 == 0) {
    xStack_70 = (uint8)(uint4)xStack_70;
  }
  else {
    xStack_70 = CONCAT26((int2)xStack_18,CONCAT24((int2)xStack_20,(uint4)xStack_70));
  }
  if ((int4)xStack_8 == 0) {
    xStack_68._0_4_ = 0;
  }
  else {
    xStack_68._0_4_ = (xunknown4)CONCAT62((unkint6)xStack_8,(int2)xStack_10);
  }
  xStack_68 = CONCAT44(*(xunknown4 *)(iVar12 + 0x24),(xunknown4)xStack_68);
  if ((((uVar10 & 1) != 0) && ((int4)xStack_38 != 0)) || (((uVar10 >> 1 & 1) != 0 && ((int4)xStack_28 != 0)))) {
    if (*(uint2 *)(iVar16 + 0x30) < (uint2)xStack_70) {
      xStack_70 = CONCAT62(xStack_70._2_6_,*(uint2 *)(iVar16 + 0x30));
    }
    if (xStack_70._2_2_ < *(uint2 *)(iVar16 + 0x38)) {
      xStack_70._0_4_ = CONCAT22(*(uint2 *)(iVar16 + 0x38),(uint2)xStack_70);
    }
  }
  if (*(char *)(iVar12 + 0xb46) == '\0') {
    xStack_ba = (uint2)xStack_ba._1_1_ << 8;
  }
  else {
    xStack_ba = CONCAT11(xStack_ba._1_1_,1);
    if (*(char *)(iVar12 + 0xc00) != '\0') {
      xStack_ba = 0x101;
    }
  }
  func_0x00011d730a50(param_1,&uStack_bc);
  if (param_1[0x264] - 9 < 2 || param_1[0x264] == 5) {
    if (*(char *)(param_1 + 0x277) == '\0') {
      uVar10 = (xStack_a0._4_4_ - *(int4 *)(iVar16 + 0x34)) - (uint4)uStack_a4 & 0xffff;
      iVar8 = (int4)(uVar10 + 1) >> 1;
      goto code_r0x00011d7a40bc;
    }
    uVar9 = (int4)((xStack_a0._4_4_ - *(int4 *)(iVar16 + 0x34)) - (uint4)uStack_a4) / 2;
    uVar10 = uVar9 & 0xffff;
    iVar8 = (int4)((uVar9 & 0xffff) + 1) >> 1;
  }
  else {
    if (*(char *)(param_1 + 0x277) == '\0') {
      iVar8 = 0;
      uVar10 = 0;
code_r0x00011d7a40bc:
      iVar8 = (iVar8 + (uStack_bc + 1 >> 1)) * 2;
      goto code_r0x00011d7a3d70;
    }
    iVar8 = 0;
    uVar10 = 0;
  }
  iVar8 = (iVar8 + (uStack_bc + 1 >> 1)) * 4;
code_r0x00011d7a3d70:
  xVar7 = 0;
  iVar12 = *(int8 *)(param_1 + 0xca);
  if (iVar12 != 0) {
    if (*(char *)(param_1 + 0x1ff) == '\0') {
      xVar7 = func_0x00011d72fed0(param_1,&uStack_a8,uVar11 & 0xffff,uVar10,uStack_bc);
      iVar12 = *(int8 *)(param_1 + 0xca);
    }
    else {
      xVar7 = *(xunknown2 *)(*(int8 *)(iVar16 + 0x28) + 0x8e);
    }
    uVar10 = func_0x00011d7302f0(*(xunknown2 *)(iVar12 + 8));
    func_0x00011da32910(0x14,~uVar10);
  }
  *(xunknown2 *)(iVar16 + 0x48) = 0;
  F_CD6C60(param_1,&xStack_78,&cStack_bd,&xStack_ba,xVar7,(uVar11 & 0xffff) + iVar8 & 0xffff,
           *(xunknown8 *)(iVar16 + 0x28));
  if (param_4 == '\0') {
    return 0;
  }
  xStack_90 = *param_1;
  xStack_8c = *(xunknown1 *)(*(int8 *)(param_1 + 0xc6) + 0xb3c);
  xStack_8b = *(xunknown1 *)(*(int8 *)(param_1 + 0xc6) + 0xb3d);
  xStack_80 = param_1[0x265];
  pxStack_88 = param_1;
  xVar13 = func_0x00011d7fad70(&xStack_90);
  return xVar13;
}
