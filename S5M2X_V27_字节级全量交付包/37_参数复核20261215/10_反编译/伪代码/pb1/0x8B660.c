
uint4 F_8B660(int8 param_1,xunknown4 param_2,int4 param_3,uint1 param_4,uint4 *param_5,int4 *param_6,int4 *param_7)

{
  xunknown8 xVar1;
  xunknown1 xVar2;
  bool bVar3;
  char cVar4;
  uint1 uVar5;
  uint1 uVar6;
  xunknown4 xVar7;
  int4 iVar8;
  uint4 uVar9;
  xunknown4 xVar10;
  int4 iVar11;
  int4 iVar12;
  xunknown8 xVar13;
  int8 iVar14;
  int8 iVar15;
  int8 iVar16;
  xunknown8 *pxVar17;
  uint8 uVar18;
  uint8 uVar19;
  xunknown8 xVar20;
  xunknown4 *pxVar21;
  xunknown8 in_stack_fffffffffffffcf0;
  xunknown4 xVar22;
  xunknown4 xStack_248;
  xunknown4 xStack_244;
  xunknown1 xStack_211;
  xunknown8 xStack_210;
  xunknown8 xStack_208;
  uint8 uStack_200;
  xunknown8 xStack_1f8;
  xunknown8 xStack_1f0;
  xunknown8 xStack_1e8;
  uint8 uStack_1e0;
  int8 iStack_1d8;
  uint4 uStack_1d0;
  xunknown1 axStack_f0 [4];
  int4 iStack_ec;
  int4 iStack_c0;
  
  xVar22 = (xunknown4)((uint8)in_stack_fffffffffffffcf0 >> 0x20);
  xStack_211 = 1;
  xStack_210 = 0;
  func_0x00011d3c1440(param_1 != 0,xRam000000011ee42988,0x3dd);
  func_0x00011edb61dc(axStack_f0,0,0xf0);
  xVar13 = func_0x00011ee4a170(param_1,param_2);
  func_0x00011ee4a340(param_1);
  xVar7 = func_0x00011ee4ab60();
  iVar8 = func_0x00011ee4a340(param_1);
  xVar10 = 0x90;
  if (iVar8 != 0) {
    xVar10 = 0x300;
  }
  func_0x00011ee4a860(xVar13,xVar7,xVar10,&xStack_208);
  *param_6 = 0;
  func_0x00011ee43d40();
  *param_7 = 0;
  if (*(int4 *)(param_1 + 0x1d5fc) == 1) {
    xVar10 = 18000000;
    param_3 = 0;
    *(xunknown4 *)(param_1 + 0x1bb6c) = 0;
code_r0x00011ee41784:
    bVar3 = false;
    *(xunknown8 *)(param_1 + 0x1bb78) = *(xunknown8 *)(param_1 + 0xc0);
    *(xunknown4 *)(param_1 + 0x1bb80) = xVar10;
    *(int8 *)(param_1 + 0x1bb98) = param_1 + 0x1bc48;
  }
  else {
    if (param_3 == 1) {
      xVar10 = 0x40000;
      *(xunknown4 *)(param_1 + 0x1bb6c) = 1;
      goto code_r0x00011ee41784;
    }
    if (*(int4 *)(param_1 + 0x1bbfc) == 1) {
code_r0x00011ee42148:
      param_3 = 1;
      bVar3 = true;
code_r0x00011ee41b80:
      *(int4 *)(param_1 + 0x1bb6c) = param_3;
    }
    else {
      if (*(int4 *)(param_1 + 0x1bbfc) != 0) {
        bVar3 = false;
        goto code_r0x00011ee41b80;
      }
      if (*(int4 *)(param_1 + 0x1bc4c) - 3U < 2) goto code_r0x00011ee42148;
      bVar3 = false;
      *(int4 *)(param_1 + 0x1bb6c) = param_3;
    }
    *(xunknown8 *)(param_1 + 0x1bb78) = *(xunknown8 *)(param_1 + 0xe8);
    *(xunknown4 *)(param_1 + 0x1bb80) = 18000000;
    *(xunknown8 *)(param_1 + 0x1bb98) = xRam000000011ee42990;
  }
  *(xunknown4 *)(param_1 + 0x1bba0) = *(xunknown4 *)(param_1 + 0xa8);
  if (*(int4 *)(param_1 + 0xc) == 1) {
    *(xunknown4 *)(param_1 + 0x1bb68) = 2;
    *(xunknown8 *)(param_1 + 0x1bc38) = *(xunknown8 *)(param_1 + 0x1b450);
    *(xunknown4 *)(param_1 + 0x1bc40) = *(xunknown4 *)(param_1 + 0x1b458);
    iVar14 = func_0x00011ee4a0f0(param_1,param_2);
    *(char *)(param_1 + 0x1bc3b) = (char)*(xunknown4 *)(iVar14 + 0x10);
    uVar9 = func_0x00011f862a60(*(xunknown8 *)(param_1 + 0x18),*(xunknown8 *)(param_1 + 0x1bc38),
                                *(xunknown4 *)(param_1 + 0x1bc40),param_1 + 0x1bb68,param_1 + 0x1bba8);
    *param_5 = uVar9;
    xStack_248 = 0;
    xStack_244 = 0;
    if (!bVar3) goto code_r0x00011ee41988;
    goto code_r0x00011ee41878;
  }
  if (*(int4 *)(param_1 + 0x1d5fc) == 1 || param_3 == 1) {
    xVar10 = 3;
    if ((*(int4 *)(param_1 + 0x20) - 4U & 0xfffffffb) != 0) {
      xVar10 = 1;
    }
    *(xunknown4 *)(param_1 + 0x1bb68) = xVar10;
  }
  else {
    *(xunknown4 *)(param_1 + 0x1bb68) = 0;
  }
  iVar14 = func_0x00011ee4a0f0(param_1,param_2);
  func_0x00011ee415c0(param_1,*(xunknown4 *)(iVar14 + 0x10));
  *(xunknown4 *)(param_1 + 0x1bcac) = 0;
  uVar9 = func_0x00011ee4a410(param_1,&xStack_210,param_4);
  *param_5 = uVar9;
  if (uVar9 == 0x24) {
    iVar14 = func_0x00011ee4a0f0(param_1,param_2);
    func_0x00011ee4a720(iVar14 + 0x104,1,param_1 + 0x19c60);
    *param_5 = 0;
code_r0x00011ee418a0:
    uVar9 = (uint4)(*param_7 != 0);
  }
  else {
    xStack_248 = 0;
    xStack_244 = 0;
    if ((param_4 & *(uint1 *)(param_1 + 0x1d603)) != 0) {
      xStack_248 = (xunknown4)xStack_210;
      xStack_244 = xStack_210._4_4_;
    }
    if ((*(int4 *)(param_1 + 0xc) == 1) || (1 < *(int4 *)(param_1 + 0x1d1a0) - 1U)) {
      if ((*(int4 *)(param_1 + 0x1bbfc) == 0) &&
         ((*(int4 *)(param_1 + 0x1bc4c) - 3U < 2 && (*(int4 *)(*(int8 *)(param_1 + 0x1bb98) + 0x2c) == 1)))) {
        *param_6 = 0x25;
      }
    }
    else {
      *(xunknown4 *)(param_1 + 0x1bbfc) = 0;
      *(xunknown4 *)(param_1 + 0x1bc4c) = 0;
    }
    if (*(int4 *)(param_1 + 0x1bcac) == 1) {
      *param_6 = 0x25;
    }
    if ((*param_5 == 0) || (*(int4 *)(param_1 + 0x1bbfc) != 0)) {
      if (bVar3) goto code_r0x00011ee41878;
code_r0x00011ee41988:
      if (*(int4 *)(param_1 + 0x1d5fc) == 1) {
        uVar6 = 0;
code_r0x00011ee41ce8:
        iVar14 = func_0x00011ee4a0f0(param_1,param_2);
        func_0x00011edb61dc(iVar14 + 0x18,0,0xe0);
        iVar14 = func_0x00011ee4a0f0(param_1,param_2);
        *(xunknown4 *)(iVar14 + 0x18) = 0;
        iVar14 = func_0x00011ee4a0f0(param_1,param_2);
        *(xunknown8 *)(iVar14 + 0xa0) = 0xffffffffffffffff;
        iVar14 = func_0x00011ee4a0f0(param_1,param_2);
        *(xunknown4 *)(iVar14 + 0x9c) = 0;
        iVar14 = func_0x00011ee4a0f0(param_1,param_2);
        *(xunknown4 *)(iVar14 + 0x98) = 0;
        iVar14 = func_0x00011ee4a0f0(param_1,param_2);
        iVar15 = func_0x00011ee4a0f0(param_1,param_2);
        *(xunknown4 *)(iVar15 + 0xbc) = *(xunknown4 *)(iVar14 + 0x10);
        iVar14 = func_0x00011ee4a0f0(param_1,param_2);
        iVar15 = func_0x00011ee4a0f0(param_1,param_2);
        *(xunknown4 *)(iVar15 + 0xc0) = *(xunknown4 *)(iVar14 + 0x10);
code_r0x00011ee41d90:
        iVar8 = 0;
        goto code_r0x00011ee41d94;
      }
      iVar14 = *(int8 *)(param_1 + 0x1bbe0);
      uVar6 = 0;
      if ((*(int4 *)(param_1 + 0x1bb68) != 0) || (iVar14 != 0)) {
code_r0x00011ee419a8:
        if (iVar14 != 0 && param_3 != 1) {
          xStack_1e8 = 0;
          cVar4 = func_0x00011d1f8310(iVar14,0xffffffff);
          if (cVar4 == '\0') {
            iVar14 = func_0x00011d1f8330(iVar14);
            func_0x00011d18e390(iVar14 + (uint8)*(uint4 *)(param_1 + 0x1bbbc),&xStack_1e8,&uStack_1e0,&xStack_1f8);
          }
          else {
            iVar15 = func_0x00011d1f8330(iVar14);
            func_0x00011d18e390(iVar15 + (uint8)*(uint4 *)(param_1 + 0x1bbbc),&xStack_1e8,&uStack_1e0,&xStack_1f8);
            func_0x00011d1f8320(iVar14);
          }
          iVar8 = 0;
          xStack_210 = xStack_1e8;
          goto code_r0x00011ee41d94;
        }
        xVar10 = *(xunknown4 *)(param_1 + 0x1bbfc);
        xVar20 = *(xunknown8 *)(param_1 + 0x18);
        iVar15 = func_0x00011ee4a0f0(param_1,param_2);
        xVar1 = xStack_208;
        xVar2 = *(xunknown1 *)(param_1 + 0x1d603);
        iVar16 = func_0x00011ee4a0f0(param_1,param_2);
        iVar14 = param_1 + 0x1d41c;
        iVar8 = func_0x00011ee41210(param_1,xVar20,xVar10,param_1 + 0x1bc48,param_1 + 0x1bc00,iVar15 + 0x18,
                                    &xStack_210,param_1 + 0x1d418,iVar14,0,param_2,xVar13,xVar1,xVar2,
                                    *(xunknown4 *)(iVar16 + 0x10),param_4);
        xVar22 = (xunknown4)((uint8)iVar14 >> 0x20);
        if (iVar8 == 1) {
          if ((*(int4 *)(param_1 + 0x1bbfc) != 0) || (1 < *(int4 *)(param_1 + 0x1bc4c) - 3U))
          goto code_r0x00011ee41d90;
code_r0x00011ee423cc:
          iVar8 = 0;
          if (*(int4 *)(*(int8 *)(param_1 + 0x1bb98) + 0x2c) == 1) {
            iVar14 = func_0x00011ee4a0f0(param_1,param_2);
            *(uint1 *)(iVar14 + 0x21) = *(uint1 *)(iVar14 + 0x21) | 8;
          }
          goto code_r0x00011ee41d94;
        }
        *param_5 = 1;
        if (*(int4 *)(param_1 + 0x1bbfc) == 0) {
          if (*(int4 *)(param_1 + 0x1bc4c) - 3U < 2) goto code_r0x00011ee423cc;
          uVar9 = 1;
          uVar5 = *(uint1 *)(param_1 + 0x1d603);
          param_4 = param_4 & uVar5;
          iVar8 = 0;
        }
        else {
          uVar5 = *(uint1 *)(param_1 + 0x1d603);
          param_4 = param_4 & uVar5;
          uVar9 = 1;
          iVar8 = 0;
        }
        goto code_r0x00011ee41a88;
      }
      uVar19 = func_0x00011ee98b90(*(xunknown8 *)(param_1 + 0x1bb98));
      xStack_1f0._4_4_ = (xunknown4)(uVar19 >> 0x20);
      xVar10 = xStack_1f0._4_4_;
      xStack_1f0 = uVar19;
      uVar5 = func_0x00011ee1e140(uVar19,xVar10);
      uVar6 = func_0x00011ee1e5b0(uVar19 & 0xffffffff,xVar10);
      uVar6 = uVar6 & (uVar5 ^ 1);
      if (uVar6 == 0) {
code_r0x00011ee42888:
        if (*(int4 *)(param_1 + 0x1d5fc) == 1) goto code_r0x00011ee41ce8;
        iVar14 = *(int8 *)(param_1 + 0x1bbe0);
        if ((*(int4 *)(param_1 + 0x1bb68) != 0) || (iVar14 != 0)) goto code_r0x00011ee419a8;
        xStack_210 = func_0x00011ee98b90(*(xunknown8 *)(param_1 + 0x1bb98));
        iVar8 = 0;
        uStack_200 = xStack_210;
        goto code_r0x00011ee41d94;
      }
      iVar8 = func_0x00011d3123f0();
      if ((iVar8 == 0) && (iVar8 = func_0x00011ee118b0(), iVar8 == 0)) {
        func_0x00011ee4a9f0(param_1);
        uVar9 = func_0x00011ee4a410(param_1,&xStack_210,param_4);
        *param_5 = uVar9;
        if (uVar9 != 0) {
          func_0x00011ee4a8b0(param_1);
          uVar6 = 0;
        }
        goto code_r0x00011ee42888;
      }
code_r0x00011ee41880:
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      func_0x00011ee4a720(iVar14 + 0x104,1,param_1 + 0x19c60);
      goto code_r0x00011ee418a0;
    }
    if (!bVar3 && 1 < *(int4 *)(param_1 + 0x1bc4c) - 3U) goto code_r0x00011ee41988;
code_r0x00011ee41878:
    iVar8 = func_0x00011d3123f0();
    if ((iVar8 != 0) || (iVar8 = func_0x00011ee118b0(), iVar8 != 0)) goto code_r0x00011ee41880;
    func_0x00011d3148e0();
    func_0x00011ee49380(*(xunknown4 *)(param_1 + 0x1d5c4),*(xunknown1 *)(param_1 + 0x1d603));
    func_0x00011ee4a7a0(param_1,&uStack_1e0,&xStack_1e8);
    uVar9 = func_0x00011ee13380(*(xunknown8 *)(param_1 + 0x18),param_1 + 0x1d418,&uStack_1e0,&xStack_1e8,0,&xStack_211
                                ,&xStack_1f0);
    *param_5 = uVar9;
    if ((uVar9 != 0) ||
       ((((iVar8 = 1, *(int8 *)(param_1 + 0x1d418) == 0 && (*(int8 *)(param_1 + 0x1d420) == 0)) &&
         (*(int4 *)(param_1 + 0x1d428) == 0)) &&
        ((*(int8 *)(param_1 + 0x1d430) == 0 && (*(int4 *)(param_1 + 0x1d438) == 0)))))) {
      func_0x00011ee493b0(*(xunknown4 *)(param_1 + 0x1d5c4),*(xunknown1 *)(param_1 + 0x1d603));
      iVar8 = 0;
    }
    xVar10 = *(xunknown4 *)(param_1 + 0x1bbfc);
    xVar20 = *(xunknown8 *)(param_1 + 0x18);
    iVar15 = func_0x00011ee4a0f0(param_1,param_2);
    xVar1 = xStack_208;
    xVar2 = *(xunknown1 *)(param_1 + 0x1d603);
    iVar16 = func_0x00011ee4a0f0(param_1,param_2);
    iVar14 = param_1 + 0x1d41c;
    func_0x00011ee41210(param_1,xVar20,xVar10,param_1 + 0x1bc48,param_1 + 0x1bc00,iVar15 + 0x18,&xStack_210,
                        param_1 + 0x1d418,iVar14,iVar8,param_2,xVar13,xVar1,xVar2,*(xunknown4 *)(iVar16 + 0x10),
                        param_4);
    xVar22 = (xunknown4)((uint8)iVar14 >> 0x20);
    uVar6 = 0;
code_r0x00011ee41d94:
    uVar5 = *(uint1 *)(param_1 + 0x1d603);
    param_4 = param_4 & uVar5;
    uVar9 = *param_5;
    if (uVar9 == 0) {
      if (param_4 == 0) goto code_r0x00011ee41da8;
code_r0x00011ee41a90:
      xStack_210 = CONCAT44(xStack_244,xStack_248);
      if (*(int8 *)(param_1 + 0x1bbe0) != 0 && param_3 != 1) goto code_r0x00011ee41ac0;
code_r0x00011ee41dc8:
      iVar11 = *(int4 *)(param_1 + 0x1bbfc);
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      iVar15 = func_0x00011ee4a0f0(param_1,param_2);
      uStack_1e0 = 0;
      func_0x00011d3c1440(iVar14 != -0x18,xRam000000011ee42988,0x259);
      func_0x00011d3c1440(1,xRam000000011ee42988,0x25a);
      if (iVar11 == 0) {
        uStack_1e0 = (uint8)CONCAT24(*(xunknown2 *)(iVar14 + 0x3a),(uint4)*(uint2 *)(iVar14 + 0x38));
        if (*(int4 *)(iVar14 + 0x18) == 4 || *(int4 *)(iVar14 + 0x18) == 9) {
          uStack_1e0 = *(uint8 *)(iVar14 + 0x58);
        }
      }
      else {
        uStack_1e0 = xStack_210;
      }
      xVar10 = func_0x00011ee406d0(&uStack_1e0);
      *(xunknown4 *)(iVar15 + 0x14) = xVar10;
      if (iVar8 == 0) goto code_r0x00011ee41e78;
code_r0x00011ee41ae4:
      *(int4 *)(param_1 + 0x1b600) = iVar8;
      *(xunknown8 *)(param_1 + 0x1b608) = *(xunknown8 *)(param_1 + 0x1d420);
      *(xunknown8 *)(param_1 + 0x1b610) = *(xunknown8 *)(param_1 + 0x1d430);
      *(xunknown4 *)(param_1 + 0x1b618) = *(xunknown4 *)(param_1 + 0x1d418);
      *(xunknown4 *)(param_1 + 0x1b61c) = *(xunknown4 *)(param_1 + 0x1d41c);
      *(xunknown4 *)(param_1 + 0x1b620) = *(xunknown4 *)(param_1 + 0x1d428);
      *(xunknown4 *)(param_1 + 0x1b624) = *(xunknown4 *)(param_1 + 0x1d41c);
      *(xunknown4 *)(param_1 + 0x1b628) = *(xunknown4 *)(param_1 + 0x1d464);
      *(xunknown4 *)(param_1 + 0x1b62c) = 0;
      if (*(int4 *)(param_1 + 0x1d46c) == 1) {
        xVar10 = 5;
        if (*(int4 *)(param_1 + 0x1d468) != 1) {
          xVar10 = 4;
        }
        *(xunknown4 *)(param_1 + 0x1b630) = xVar10;
      }
      else {
        xVar10 = 6;
        if (*(int4 *)(param_1 + 0x1d468) != 1) {
          xVar10 = 3;
        }
        *(xunknown4 *)(param_1 + 0x1b630) = xVar10;
      }
      *(xunknown4 *)(param_1 + 0x1b634) = 0x10001;
      *(xunknown1 *)(param_1 + 0x1b638) = 0;
      iVar11 = *(int4 *)(param_1 + 0x1d5fc);
    }
    else {
code_r0x00011ee41a88:
      if (param_4 == 0) goto code_r0x00011ee418c8;
      if (uVar5 != 0) goto code_r0x00011ee41a90;
code_r0x00011ee41da8:
      if (*(int8 *)(param_1 + 0x1bbe0) == 0 || param_3 == 1) goto code_r0x00011ee41dc8;
code_r0x00011ee41ac0:
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      xVar10 = func_0x00011ee406d0(&xStack_210);
      *(xunknown4 *)(iVar14 + 0x14) = xVar10;
      if (iVar8 != 0) goto code_r0x00011ee41ae4;
code_r0x00011ee41e78:
      if (((*(int4 *)(param_1 + 0x1bba8) == 1) &&
          (iVar14 = func_0x00011ee4a0f0(param_1,param_2), *(int4 *)(iVar14 + 0x18) != 4)) &&
         (iVar14 = func_0x00011ee4a0f0(param_1,param_2), *(int4 *)(iVar14 + 0x18) != 9)) {
        iVar14 = func_0x00011ee4a0f0(param_1,param_2);
        xVar10 = 4;
        if (*(int4 *)(iVar14 + 0x1c) == 0xb) goto code_r0x00011ee41e84;
      }
      else {
code_r0x00011ee41e84:
        xVar10 = 3;
      }
      *(xunknown4 *)(param_1 + 0x1b600) = xVar10;
      iVar11 = *(int4 *)(param_1 + 0x1d5fc);
      uVar19 = (uint8)*(uint4 *)(param_1 + 0x1bbbc);
      if (*(int8 *)(param_1 + 0x1bbe0) == 0) {
        if (param_3 == 1 || iVar11 == 1) {
          *(uint8 *)(param_1 + 0x1b608) = *(int8 *)(param_1 + 0xc0) + uVar19;
        }
        else {
          *(uint8 *)(param_1 + 0x1b608) = *(int8 *)(param_1 + 0xe8) + uVar19;
          uVar19 = func_0x00011ee98ba0(*(xunknown8 *)(param_1 + 0x1bb98));
          *(uint8 *)(param_1 + 0x1b608) = *(int8 *)(param_1 + 0x1b608) + (uVar19 & 0xffffffff);
          iVar11 = *(int4 *)(param_1 + 0x1d5fc);
        }
      }
      else {
        *(uint8 *)(param_1 + 0x1b608) = *(int8 *)(param_1 + 0x1bbe0) + uVar19;
        *(xunknown4 *)(param_1 + 0x1b600) = 3;
      }
      *(xunknown8 *)(param_1 + 0x1b610) = *(xunknown8 *)(param_1 + 200);
      *(xunknown8 *)(param_1 + 0x1b618) = *(xunknown8 *)(param_1 + 0x19c68);
      *(uint8 *)(param_1 + 0x1b620) = xStack_210;
      *(xunknown1 *)(param_1 + 0x1b641) = 0;
      *(xunknown4 *)(param_1 + 0x1b638) = *(xunknown4 *)(param_1 + 0x1bbb8);
    }
    if (((iVar11 != 1) && (*(int4 *)(param_1 + 0xc) != 1)) &&
       (func_0x00011ee43d80(iVar8,*(xunknown8 *)(param_1 + 0xd8),*(xunknown8 *)(param_1 + 200),
                            *(xunknown8 *)(param_1 + 0x19c68),param_1 + 0x1b7c0), uVar6 != 0)) {
      *(int8 *)(param_1 + 0x1b7c0) = *(int8 *)(param_1 + 0xd8);
      *(int8 *)(param_1 + 0x1b7e0) = *(int8 *)(param_1 + 0xe0);
      uVar18 = *(int8 *)(param_1 + 0xd8) + 25600000U & 0xfffffffffffffff0;
      uVar19 = *(int8 *)(param_1 + 0xe0) + 25600000U & 0xfffffffffffffff0;
      *(uint8 *)(param_1 + 0x1b7c8) = uVar18;
      *(uint8 *)(param_1 + 0x1b7d0) = uVar18 + 25600000;
      *(uint8 *)(param_1 + 0x1b7e8) = uVar19;
      *(uint8 *)(param_1 + 0x1b7f0) = uVar19 + 25600000;
      *(uint8 *)(param_1 + 0x1b7d8) = uVar18 + 32000000;
      *(uint8 *)(param_1 + 0x1b7f8) = uVar19 + 32000000;
      *(xunknown2 *)(param_1 + 0x1b804) = 0x510;
    }
    *(xunknown4 *)(param_1 + 0x1b648) = 1;
    *(xunknown8 *)(param_1 + 0x1b650) = xVar13;
    *(xunknown8 *)(param_1 + 0x1b658) = xStack_208;
    iVar11 = func_0x00011ee4a340(param_1);
    xVar10 = 0xa0;
    if (iVar11 != 0) {
      xVar10 = 0x270;
    }
    *(xunknown4 *)(param_1 + 0x1b660) = xVar10;
    iVar11 = func_0x00011ee4a340(param_1);
    xVar10 = 0x78;
    if (iVar11 != 0) {
      xVar10 = 0x1d4;
    }
    *(xunknown4 *)(param_1 + 0x1b664) = xVar10;
    func_0x00011ee4a340(param_1);
    xVar10 = func_0x00011ee4ab60();
    *(xunknown4 *)(param_1 + 0x1b668) = xVar10;
    iVar11 = func_0x00011ee4a340(param_1);
    xVar10 = 0x90;
    if (iVar11 != 0) {
      xVar10 = 0x300;
    }
    *(xunknown1 *)(param_1 + 0x1b67c) = 1;
    *(xunknown4 *)(param_1 + 0x1b66c) = xVar10;
    *(xunknown4 *)(param_1 + 0x1b678) = 6;
    *(xunknown1 *)(param_1 + 0x1b868) = 0;
    if (param_3 == 1) {
      uVar9 = func_0x00011ee406d0(&xStack_210);
      func_0x00011d3c1440(1,xRam000000011ee42988,0x2b1);
      if (uVar9 == 2) {
        xVar10 = 9;
        xVar7 = 0x10;
      }
      else if (uVar9 < 3) {
        xVar10 = 2;
        xVar7 = 3;
        if (uVar9 != 1) {
code_r0x00011ee42364:
          xVar10 = 3;
          xVar7 = 4;
        }
      }
      else {
        xVar7 = 1;
        xVar10 = 1;
        if (uVar9 != 3) {
          xVar10 = 9;
          xVar7 = 0x11;
          if (uVar9 != 5) goto code_r0x00011ee42364;
        }
      }
    }
    else {
      xVar7 = (xunknown4)xStack_210;
      xVar10 = xStack_210._4_4_;
    }
    *(xunknown4 *)(param_1 + 0x1b680) = xVar7;
    *(xunknown4 *)(param_1 + 0x1b684) = xVar10;
    *(xunknown8 *)(param_1 + 0x1b688) = 0x300000004;
    if (*(int4 *)(param_1 + 0x1d5fc) == 1) {
      xVar13 = func_0x00011ee1e160();
      *(xunknown8 *)(param_1 + 0x1b838) = xVar13;
      *(xunknown2 *)(param_1 + 0x1b840) = *(xunknown2 *)(param_1 + 0x1b4d0);
      *(xunknown2 *)(param_1 + 0x1b842) = *(xunknown2 *)(param_1 + 0x1b4d2);
    }
    if (*(int4 *)(param_1 + 0xc) == 1) {
      func_0x00011edb61dc(&uStack_1e0,0,0xf0);
      uVar9 = 0;
      *param_7 = 0;
      uStack_1e0 = uStack_1e0 & 0xffffffff;
    }
    else if (*(int4 *)(param_1 + 0x1d1a0) == 1) {
      iVar11 = func_0x00011ee4a340(param_1);
      xVar10 = 0xa0;
      if (iVar11 != 0) {
        xVar10 = 0x270;
      }
      xStack_1e8 = CONCAT44(xStack_1e8._4_4_,xVar10);
      iVar11 = func_0x00011ee4a340(param_1);
      xVar10 = 0x78;
      if (iVar11 != 0) {
        xVar10 = 0x1d4;
      }
      xStack_1e8 = CONCAT44(xVar10,(xunknown4)xStack_1e8);
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      *(xunknown4 *)(iVar14 + 0xf8) = 2;
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      *(xunknown4 *)(iVar14 + 0xfc) = 2;
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      pxVar21 = *(xunknown4 **)(param_1 + 0x1d1a8);
      xVar13 = *(xunknown8 *)(param_1 + 0x18);
      *(xunknown4 *)(iVar14 + 0x20) = *pxVar21;
      *(xunknown4 *)(iVar14 + 0x24) = 0;
      *(xunknown2 *)(iVar14 + 0x28) = *(xunknown2 *)(pxVar21 + 0x11);
      *(xunknown1 *)(iVar14 + 0x2a) = *(xunknown1 *)((int8)pxVar21 + 0x46);
      *(xunknown1 *)(iVar14 + 0x2b) = *(xunknown1 *)((int8)pxVar21 + 0x47);
      *(xunknown1 *)(iVar14 + 0x2c) = *(xunknown1 *)(pxVar21 + 0x12);
      *(xunknown1 *)(iVar14 + 0x2d) = *(xunknown1 *)((int8)pxVar21 + 0x49);
      *(xunknown2 *)(iVar14 + 0x30) = *(xunknown2 *)(pxVar21 + 0xf5);
      *(xunknown1 *)(iVar14 + 0x32) = *(xunknown1 *)((int8)pxVar21 + 0x3d6);
      *(xunknown1 *)(iVar14 + 0x33) = *(xunknown1 *)((int8)pxVar21 + 0x3d7);
      *(xunknown2 *)(iVar14 + 0x38) = *(xunknown2 *)(pxVar21 + 0x19);
      *(xunknown2 *)(iVar14 + 0x3a) = *(xunknown2 *)((int8)pxVar21 + 0x66);
      *(xunknown2 *)(iVar14 + 0x3c) = *(xunknown2 *)(pxVar21 + 0xf8);
      *(xunknown2 *)(iVar14 + 0x3e) = *(xunknown2 *)(pxVar21 + 0xef);
      *(xunknown4 *)(iVar14 + 0x18) = 0;
      *(xunknown4 *)(iVar14 + 0x1c) = 0;
      *(xunknown4 *)(iVar14 + 0xc4) = *(xunknown4 *)(param_1 + 0x1d298);
      *(xunknown4 *)(iVar14 + 200) = *(xunknown4 *)(param_1 + 0x1d29c);
      *(xunknown4 *)(iVar14 + 0xcc) = *(xunknown4 *)(param_1 + 0x1d2a0);
      *(xunknown4 *)(iVar14 + 0xd0) = *(xunknown4 *)(param_1 + 0x1d2a4);
      func_0x00011f861960(xVar13,iVar14 + 0xc4,iVar14 + 0xd4);
      *(xunknown2 *)(iVar14 + 0x92) = *(xunknown2 *)(pxVar21 + 0x423);
      *(xunknown2 *)(iVar14 + 0x80) = *(xunknown2 *)((int8)pxVar21 + 0x22);
      *(xunknown8 *)(iVar14 + 0x98) = xRam000000011ee42998;
      *(xunknown8 *)(iVar14 + 0xa0) = *(xunknown8 *)(*(int8 *)(param_1 + 0x1d290) + 0x130);
      *(xunknown8 *)(iVar14 + 0xa8) = *(xunknown8 *)(param_1 + 0x1d1b8);
      *(xunknown8 *)(iVar14 + 0xb0) = *(xunknown8 *)(param_1 + 0x1d1c0);
      *(xunknown4 *)(iVar14 + 0xb8) = *(xunknown4 *)(param_1 + 0x1d1c8);
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      *(xunknown4 *)(iVar14 + 0xc4) = *(xunknown4 *)(param_1 + 0x1d298);
      *(xunknown4 *)(iVar14 + 200) = *(xunknown4 *)(param_1 + 0x1d29c);
      *(xunknown4 *)(iVar14 + 0xcc) = *(xunknown4 *)(param_1 + 0x1d2a0);
      *(xunknown4 *)(iVar14 + 0xd0) = *(xunknown4 *)(param_1 + 0x1d2a4);
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      iVar15 = func_0x00011ee4a0f0(param_1,param_2);
      func_0x00011ee49cd0(iVar14 + 0xbc,iVar15 + 0xc0);
      xVar13 = *(xunknown8 *)(param_1 + 0x1b650);
      xVar1 = *(xunknown8 *)(param_1 + 0x1b658);
      func_0x00011ee4a340(param_1);
      xVar10 = func_0x00011ee4ab60();
      iStack_ec = func_0x00011ee12500(xVar13,xVar1,xStack_1e8,xVar10,param_1 + 0x1d238,param_1 + 0x1d160);
      xStack_1f8 = *(xunknown8 *)(param_1 + 0x1d238);
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      xVar10 = func_0x00011ee406d0(&xStack_1f8);
      *(xunknown4 *)(iVar14 + 0x14) = xVar10;
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      uStack_1e0 = CONCAT44(uStack_1e0._4_4_,(uint4)*(uint2 *)(iVar14 + 0x38));
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      uStack_1e0 = (uint8)CONCAT24(*(xunknown2 *)(iVar14 + 0x3a),(xunknown4)uStack_1e0);
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      xVar10 = *(xunknown4 *)(param_1 + 0x1bbfc);
      xVar13 = *(xunknown8 *)(param_1 + 0x1b650);
      xVar1 = *(xunknown8 *)(param_1 + 0x1b658);
      iVar15 = func_0x00011ee4a0f0(param_1,param_2);
      iVar11 = *(int4 *)(iVar15 + 0xc0);
      iVar15 = func_0x00011ee4a0f0(param_1,param_2);
      func_0x00011ee40760(param_1,iVar14 + 0x18,xVar10,param_2,xVar13,xVar1,&uStack_1e0,iVar11 + -1,
                          CONCAT44(xVar22,*(xunknown4 *)(iVar15 + 0xbc)));
      func_0x00011ee11810(param_1 + 0x1d298,&uStack_1e0);
      func_0x00011ee11990(uStack_1e0 & 0xffffffff);
      uVar9 = (uint4)(*param_7 != 0);
    }
    else if (*(int4 *)(param_1 + 0x1d1a0) == 2) {
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      *(xunknown4 *)(iVar14 + 0xf8) = 1;
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      *(xunknown4 *)(iVar14 + 0xfc) = 1;
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      *(xunknown4 *)(iVar14 + 0xc4) = *(xunknown4 *)(param_1 + 0x1d298);
      *(xunknown4 *)(iVar14 + 200) = *(xunknown4 *)(param_1 + 0x1d29c);
      *(xunknown4 *)(iVar14 + 0xcc) = *(xunknown4 *)(param_1 + 0x1d2a0);
      *(xunknown4 *)(iVar14 + 0xd0) = *(xunknown4 *)(param_1 + 0x1d2a4);
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      iVar11 = *(int4 *)(iVar14 + 0x10);
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      *(int4 *)(iVar14 + 0xc0) = iVar11 + 1;
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      iVar11 = *(int4 *)(iVar14 + 0x10);
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      *(int4 *)(iVar14 + 0xbc) = iVar11 + 1;
      *param_5 = 0;
      uVar9 = (uint4)(*param_7 != 0);
    }
    else {
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      *(xunknown4 *)(iVar14 + 0xf8) = 0;
      iVar14 = func_0x00011ee4a0f0(param_1,param_2);
      *(xunknown4 *)(iVar14 + 0xfc) = 0;
      if (((iVar8 == 0) && (*(int4 *)(param_1 + 0x1b600) - 3U < 2)) &&
         (*(uint4 *)(param_1 + 0x1b620) < *(uint4 *)(param_1 + 0x1b668))) {
        *(xunknown8 *)(param_1 + 0x1b628) = *(xunknown8 *)(param_1 + 0x1b668);
      }
      if (*(char *)(param_1 + 0x1d603) != '\0') {
        iVar15 = func_0x00011ee4a270(param_1,param_2);
        iVar11 = func_0x00011ee4a340(param_1);
        iVar14 = 0xa0;
        if (iVar11 != 0) {
          iVar14 = 0x270;
        }
        iVar12 = func_0x00011ee4a340(param_1);
        iVar11 = 0x3a8;
        if (iVar12 == 0) {
          iVar11 = 0xf0;
        }
        func_0x00011ee4a340(param_1);
        uVar19 = func_0x00011ee4ab60();
        pxVar17 = (xunknown8 *)func_0x00011d1feb10(iVar14 + *(int8 *)(param_1 + 0x1b650),1);
        iVar12 = 0;
        do {
          iVar12 = iVar12 + 1;
          *pxVar17 = 0;
          pxVar17 = (xunknown8 *)((int8)pxVar17 + (uVar19 & 0xfffffff8));
        } while (iVar12 != iVar11);
        cVar4 = *(char *)(iVar15 + 0xe);
        if ((cVar4 != '\0') && (*param_6 == 0x25)) {
          xVar10 = *(xunknown4 *)(param_1 + 0x1b680);
          if (cVar4 == '\x01') {
            *(xunknown4 *)(param_1 + 0x1b680) = *(xunknown4 *)(param_1 + 0x1b684);
            *(xunknown4 *)(param_1 + 0x1b684) = xVar10;
            *(xunknown2 *)(param_1 + 0x1b828) = 900;
          }
          else if (cVar4 == '\x02') {
            *(xunknown2 *)(param_1 + 0x1b828) = 0x708;
          }
          else {
            *(xunknown4 *)(param_1 + 0x1b680) = *(xunknown4 *)(param_1 + 0x1b684);
            *(xunknown4 *)(param_1 + 0x1b684) = xVar10;
            *(xunknown2 *)(param_1 + 0x1b828) = 0xa8c;
          }
          *(xunknown1 *)(iVar15 + 0xe) = 0;
          *(float4 *)(iVar15 + 0x28) = (float4)*(uint4 *)(param_1 + 0x1b684) / (float4)*(uint4 *)(param_1 + 0x1b680);
          func_0x00011d20cd00(0x23,&uStack_1e0,0);
          *(int8 *)(param_1 + 0x1b808) = iStack_1d8;
          *(uint8 *)(param_1 + 0x1b810) = (uint8)(uStack_1d0 >> 1) + iStack_1d8;
        }
      }
      *(xunknown1 *)(param_1 + 0x1b5fe) = 1;
      func_0x00011ee27a20(param_1 + 0x1b5f8,axStack_f0,*(xunknown4 *)(param_1 + 8),0);
      *param_7 = iStack_ec;
      func_0x00011d20cd70(0x23);
      if (uVar6 == 0) {
        uVar9 = (uint4)(*param_7 != 0);
      }
      else {
        func_0x00011ee4a8b0(param_1);
        uVar9 = (uint4)(*param_7 != 0);
      }
    }
    if (iVar8 != 0) {
      func_0x00011ee15b10(xStack_211);
      func_0x00011ee493b0(*(xunknown4 *)(param_1 + 0x1d5c4),*(xunknown1 *)(param_1 + 0x1d603));
    }
  }
  if (((*(char *)(param_1 + 0x1d603) != '\0') && (*param_6 == 0x25)) && (iStack_c0 != 0)) {
    func_0x00011ee49dd0(param_1,axStack_f0);
  }
code_r0x00011ee418c8:
  func_0x00011d314a30();
  return uVar9;
}
