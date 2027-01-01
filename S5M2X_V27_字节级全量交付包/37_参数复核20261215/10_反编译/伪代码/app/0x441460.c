
void F_441460(uint4 *param_1,int8 param_2,uint2 *param_3,int8 param_4)

{
  int2 *piVar1;
  uint4 *puVar2;
  uint4 uVar3;
  int8 iVar4;
  int8 iVar5;
  uint2 uVar6;
  uint2 uVar7;
  int2 iVar8;
  int2 iVar9;
  xunknown4 xVar10;
  xunknown4 xVar11;
  xunknown4 xVar12;
  uint4 uVar13;
  int4 iVar14;
  uint4 uVar15;
  xunknown4 xVar16;
  xunknown4 xVar17;
  uint4 uVar18;
  int2 *piVar19;
  uint8 uVar20;
  int4 iVar21;
  int2 *piVar22;
  xunknown8 xVar23;
  xunknown8 xVar24;
  int4 iVar25;
  uint8 uVar26;
  xunknown2 xVar27;
  xunknown2 xVar28;
  int4 iVar29;
  int4 iVar30;
  int4 iStack_90;
  uint4 uStack_8c;
  int4 iStack_78;
  xunknown4 xStack_74;
  xunknown4 xStack_70;
  xunknown4 xStack_6c;
  xunknown4 xStack_68;
  xunknown4 xStack_64;
  xunknown4 xStack_60;
  xunknown4 xStack_5c;
  xunknown4 xStack_58;
  xunknown4 xStack_54;
  xunknown4 xStack_50;
  xunknown4 xStack_4c;
  xunknown4 xStack_38;
  uint2 uStack_34;
  uint2 uStack_32;
  xunknown4 xStack_30;
  int4 iStack_2c;
  uint2 uStack_28;
  uint2 uStack_26;
  int4 iStack_24;
  xunknown8 xStack_20;
  uint2 uStack_2;
  
  func_0x00011d3c1440(0x10 < *param_1 - 9,xRam000000011ce78778,0x55f);
  uVar13 = *param_1;
  if (uVar13 == 3) {
    uStack_34 = *(uint2 *)(iRam000000011ce78780 + 0x720);
    uStack_32 = *(uint2 *)(iRam000000011ce78780 + 0x722);
    if ((char)param_1[2] == '\0') {
code_r0x00011ce77eac:
      xStack_30 = *(xunknown4 *)(iRam000000011ce78780 + 0x724);
      xVar28 = *(xunknown2 *)(iRam000000011ce78780 + 0x910);
      xVar27 = *(xunknown2 *)(iRam000000011ce78780 + 0x912);
    }
    else if (param_1[3] < 9) {
      uVar20 = 1L << ((uint8)param_1[3] & 0x3f);
      if ((uVar20 & 0x1f6) != 0) goto code_r0x00011ce77eac;
      if (((uint4)uVar20 >> 3 & 1) == 0) goto code_r0x00011ce78118;
      xStack_30 = *(xunknown4 *)(iRam000000011ce78780 + 0x728);
      xVar28 = *(xunknown2 *)(iRam000000011ce78780 + 0x918);
      xVar27 = *(xunknown2 *)(iRam000000011ce78780 + 0x91a);
    }
    else {
code_r0x00011ce78118:
      xStack_30 = *(xunknown4 *)(iRam000000011ce78780 + 0x72c);
      xVar28 = *(xunknown2 *)(iRam000000011ce78780 + 0x914);
      xVar27 = *(xunknown2 *)(iRam000000011ce78780 + 0x916);
    }
    puVar2 = param_1 + 6;
    func_0x00011ce6b9a0(&uStack_34,puVar2,&uStack_28);
    func_0x00011ce6b9a0(&xStack_30,puVar2,&xStack_20);
    xVar10 = func_0x00011cf04910(xVar28,xVar27,CONCAT22(uStack_26,uStack_28),xStack_20 & 0xffffffff,
                                 *(xunknown2 *)((int8)param_1 + 0x16));
    xVar11 = func_0x00011cf04910(xVar28,xVar27,iStack_24,xStack_20._4_4_,*(xunknown2 *)((int8)param_1 + 0x16));
    iVar4 = iRam000000011ce78780;
    xVar10 = func_0x00011cf04910((int8)*(int2 *)(iRam000000011ce78780 + 0x812),
                                 (int8)*(int2 *)(iRam000000011ce78780 + 0x818),xVar10,0xb5d174,(int8)(int2)param_1[1])
    ;
    xStack_20 = CONCAT44(xStack_20._4_4_,xVar10);
    xVar10 = func_0x00011cf04910((int8)*(int2 *)(iVar4 + 0x812),(int8)*(int2 *)(iVar4 + 0x818),xVar11,0,
                                 (int8)(int2)param_1[1]);
    xStack_20 = CONCAT44(xVar10,(uint4)xStack_20);
    func_0x00011ce6b9b0(&xStack_20,puVar2,&xStack_38);
    func_0x00011ce6b690(*(xunknown2 *)(iVar4 + 0x622),&xStack_20);
    uVar7 = *(uint2 *)(iVar4 + 0x704);
    uVar6 = *(uint2 *)(iVar4 + 0x706);
    uStack_28 = *(uint2 *)(iVar4 + 0x730);
    uStack_26 = *(uint2 *)(iVar4 + 0x732);
    func_0x00011ce6f2a0(param_1 + 2,&uStack_28);
    if (uVar7 < uStack_28) {
      uStack_28 = uVar7;
    }
    if (uVar6 < uStack_26) {
      uStack_26 = uVar6;
    }
    uStack_28 = func_0x00011cf04910((int8)*(int2 *)(iVar4 + 0x812),(int8)*(int2 *)(iVar4 + 0x81a),uStack_28,
                                    xStack_20 & 0xffff,(int8)(int2)param_1[1]);
    uStack_26 = func_0x00011cf04910((int8)*(int2 *)(iVar4 + 0x812),(int8)*(int2 *)(iVar4 + 0x81a),uStack_26,
                                    xStack_20._2_2_,(int8)(int2)param_1[1]);
    xStack_30 = CONCAT22(uStack_26,uStack_28);
    goto code_r0x00011ce77588;
  }
  if (uVar13 == 7) {
    puVar2 = param_1 + 6;
    func_0x00011ce6b9a0(param_3,puVar2,&xStack_30);
    if (xStack_30 < 0x1652493) {
      if (xStack_30 < 0x107286d) {
        uStack_28 = 0x2492;
        uStack_26 = 0x165;
        iStack_24 = 0;
      }
      else {
        xVar10 = func_0x00011cf04910(0x1652492,0x11db6db,0x14d5555,0x115c71c);
        uStack_28 = (uint2)xVar10;
        uStack_26 = (uint2)((uint4)xVar10 >> 0x10);
        iStack_24 = iStack_2c;
      }
    }
    else {
      xVar10 = func_0x00011cf04910(0x1900000,0x1652492,0x1900000,0x14d5555);
      uStack_28 = (uint2)xVar10;
      uStack_26 = (uint2)((uint4)xVar10 >> 0x10);
      iStack_24 = iStack_2c;
    }
    if ((*pcRam000000011ce78788 != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce787a0,xRam000000011ce78798,0x14c,xStack_30,CONCAT22(uStack_26,uStack_28),
                          iStack_24);
    }
    func_0x00011ce6b9b0(&uStack_28,puVar2,param_4 + 0x163c);
    iVar4 = iRam000000011ce78780;
    uVar13 = func_0x00011cf04910((int8)*(int2 *)(iRam000000011ce78780 + 0x81e),
                                 (int8)*(int2 *)(iRam000000011ce78780 + 0x820),0x1900000,0xc80000,
                                 (int8)(int2)param_1[1]);
    xStack_20 = CONCAT44(xStack_20._4_4_,uVar13);
    if (*(int2 *)(iVar4 + 0x81e) < (int2)param_1[1]) {
      uVar7 = *(uint2 *)(param_4 + 4) | 0x20;
      if ((int2)param_1[1] < *(int2 *)(iVar4 + 0x820)) {
        uVar7 = *(uint2 *)(param_4 + 4) | 0x40;
      }
      *(uint2 *)(param_4 + 4) = uVar7;
    }
    else {
      *(uint2 *)(param_4 + 4) = *(uint2 *)(param_4 + 4) | 0x10;
    }
    uVar18 = CONCAT22(uStack_26,uStack_28);
    if ((*pcRam000000011ce78788 != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce787b0,xRam000000011ce787a8,0x111,uVar18,iStack_24,uVar13);
      uVar18 = CONCAT22(uStack_26,uStack_28);
      uVar13 = (uint4)xStack_20;
    }
    if (uVar13 < uVar18) {
      xVar10 = func_0x00011cf04910(uVar18,0xc80000,iStack_24,0,uVar13);
      xStack_20 = CONCAT44(xVar10,(uint4)xStack_20);
    }
    else {
      xStack_20 = CONCAT44(iStack_24,CONCAT22(uStack_26,uStack_28));
    }
    func_0x00011ce6b9b0(&xStack_20,puVar2,&xStack_38);
    if ((*pcRam000000011ce78788 != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce787b8,xRam000000011ce787a8,0x120,xStack_20 & 0xffffffff,xStack_20._4_4_,
                          (uint2)xStack_38,xStack_38._2_2_);
    }
    *(xunknown4 *)(param_4 + 0x1644) = xStack_38;
    uVar13 = *param_1;
    if (uVar13 != 5) goto code_r0x00011ce77518;
code_r0x00011ce778a0:
    iVar4 = iRam000000011ce78780;
    iVar9 = *(int2 *)(iRam000000011ce78780 + 0x812);
    iVar8 = *(int2 *)(iRam000000011ce78780 + 0x81a);
    iStack_90 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x62c));
    xVar28 = *(xunknown2 *)(iVar4 + 0x616);
code_r0x00011ce780d0:
    iStack_78 = (int4)iVar9;
    uStack_8c = (uint4)iVar8;
    xVar10 = func_0x00011ce6b300(xVar28);
    uVar13 = func_0x00011cf04910(iStack_78,uStack_8c,iStack_90,xVar10,(int8)(int2)param_1[1]);
  }
  else {
    if (uVar13 < 8) {
      if (1 < uVar13 - 4) goto code_r0x00011ce778d0;
code_r0x00011ce774d4:
      xStack_38 = *(xunknown4 *)(iRam000000011ce78780 + 0x32c);
      *(xunknown4 *)(param_4 + 0x163c) = xStack_38;
    }
    else {
      if (uVar13 == 8) goto code_r0x00011ce774d4;
code_r0x00011ce778d0:
      puVar2 = param_1 + 6;
      func_0x00011ce6b9a0(param_3,puVar2,&xStack_30);
      uVar13 = xStack_30;
      iVar4 = iRam000000011ce78780;
      iVar14 = (int4)(int2)param_1[1];
      if (*param_1 == 1) {
        xStack_68 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x664));
        uVar18 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x666));
        xStack_64 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x668));
        xStack_60 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x66a));
        iStack_78 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x66c));
        xStack_5c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x66e));
        xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x670));
        uVar15 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x672));
        xVar11 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x674));
        xStack_74 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x676));
        xVar12 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x678));
        xStack_70 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x67a));
        xStack_58 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x67c));
        uStack_8c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x67e));
        xStack_54 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x680));
        xStack_50 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x682));
        xStack_6c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x684));
        xStack_4c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x686));
      }
      else if (*param_1 == 2) {
        xStack_68 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x6a0));
        uVar18 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6a2));
        xStack_64 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6a4));
        xStack_60 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6a6));
        iStack_78 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6a8));
        xStack_5c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6aa));
        xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6ac));
        uVar15 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6ae));
        xVar11 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6b0));
        xStack_74 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6b2));
        xVar12 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6b4));
        xStack_70 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6b6));
        xStack_58 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6b8));
        uStack_8c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6ba));
        xStack_54 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6bc));
        xStack_50 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6be));
        xStack_6c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6c0));
        xStack_4c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x6c2));
      }
      else {
        xStack_68 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x640));
        uVar18 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x642));
        xStack_64 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x644));
        xStack_60 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x646));
        iStack_78 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x648));
        xStack_5c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x64a));
        xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x64c));
        uVar15 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x64e));
        xVar11 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x650));
        xStack_74 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x652));
        xVar12 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x654));
        xStack_70 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x656));
        xStack_58 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x658));
        uStack_8c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x65a));
        xStack_54 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x65c));
        xStack_50 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x65e));
        xStack_6c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x660));
        xStack_4c = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x662));
      }
      if (uVar15 < uVar13) {
        uVar15 = func_0x00011cf04910(xVar10,uVar15,xStack_74,xVar12,uVar13);
      }
      else {
        uVar15 = func_0x00011cf04910(uVar15,xVar11,xVar12,xStack_70,uVar13);
      }
      uVar3 = uVar13;
      if (uVar15 < uVar13) {
        uVar3 = uVar15;
      }
      if (iVar14 < *(int2 *)(iRam000000011ce78780 + 0x824)) {
        if (uVar18 < uVar13) {
          uVar18 = func_0x00011cf04910(xStack_68,uVar18,xStack_60,iStack_78,uVar13);
        }
        else {
          uVar18 = func_0x00011cf04910(uVar18,xStack_64,iStack_78,xStack_5c,uVar13);
        }
        uVar15 = uVar13;
        if (uVar18 < uVar13) {
          uVar15 = uVar18;
        }
        uVar20 = func_0x00011cf04910((int8)*(int2 *)(iRam000000011ce78780 + 0x822),
                                     (int8)*(int2 *)(iRam000000011ce78780 + 0x824),uVar15,uVar3,iVar14);
      }
      else {
        if (uStack_8c < uVar13) {
          uVar18 = func_0x00011cf04910(xStack_58,uStack_8c,xStack_50,xStack_6c,uVar13);
        }
        else {
          uVar18 = func_0x00011cf04910(uStack_8c,xStack_54,xStack_6c,xStack_4c,uVar13);
        }
        uVar15 = uVar13;
        if (uVar18 < uVar13) {
          uVar15 = uVar18;
        }
        uVar20 = func_0x00011cf04910((int8)*(int2 *)(iRam000000011ce78780 + 0x824),
                                     (int8)*(int2 *)(iRam000000011ce78780 + 0x826),uVar3,uVar15,iVar14);
      }
      if ((*pcRam000000011ce78788 != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce787c8,xRam000000011ce787c0,0x1f0,iVar14,uVar13,uVar20 & 0xffffffff);
      }
      uStack_28 = (uint2)uVar20;
      uStack_26 = (uint2)(uVar20 >> 0x10);
      iStack_24 = iStack_2c;
      func_0x00011ce6b9b0(&uStack_28,puVar2,param_4 + 0x163c);
      uVar13 = xStack_30;
      iVar4 = iRam000000011ce78780;
      xVar10 = *(xunknown4 *)(param_2 + 0x90);
      uStack_8c = CONCAT22(uStack_26,uStack_28);
      if (*param_1 != 1) {
        xVar11 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x68c));
        xVar12 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x68e));
        xVar16 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x688));
        xVar17 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x68a));
        uVar15 = func_0x00011cf04910(xVar11,xVar12,xVar16,xVar17,uVar13);
        uVar18 = uVar13;
        if (uVar15 < uVar13) {
          uVar18 = uVar15;
        }
        if (uVar18 < uStack_8c) {
          uStack_8c = func_0x00011cf04910(0x1e00,0x6400,uStack_8c,uVar18,xVar10);
        }
      }
      uVar18 = uStack_8c;
      if ((*pcRam000000011ce78788 != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce787d8,xRam000000011ce787d0,0x221,xVar10,uVar13,uStack_8c);
      }
      uVar20 = func_0x00011ce6b1a0(param_3[1]);
      uVar20 = uVar20 & 0xff;
      iVar5 = uVar20 * 2;
      iVar4 = iVar5 + 2;
      uVar7 = func_0x00011cf04910(*(xunknown2 *)(iRam000000011ce787e0 + iVar5),
                                  *(xunknown2 *)(iRam000000011ce787e0 + iVar4),
                                  (uint4)*(uint2 *)(iVar5 + iRam000000011ce787e0 + 0x20) +
                                  (uint4)(uint2)piRam000000011ce787e8[uVar20],
                                  (uint4)*(uint2 *)(iVar4 + iRam000000011ce787e0 + 0x20) +
                                  (uint4)(uint2)piRam000000011ce787e8[uVar20 + 1],param_3[1]);
      uVar6 = func_0x00011cf04910(*(xunknown2 *)(iRam000000011ce787e0 + iVar5),
                                  *(xunknown2 *)(iRam000000011ce787e0 + iVar4),
                                  (uint4)(uint2)piRam000000011ce787e8[uVar20] -
                                  (uint4)*(uint2 *)(iVar5 + iRam000000011ce787e0 + 0x40),
                                  (uint4)(uint2)piRam000000011ce787e8[uVar20 + 1] -
                                  (uint4)*(uint2 *)(iVar4 + iRam000000011ce787e0 + 0x40),param_3[1]);
      uVar13 = xStack_30;
      if (*param_3 < uVar6 || uVar7 < *param_3) {
code_r0x00011ce77bdc:
        iVar14 = iStack_2c;
      }
      else {
        uVar15 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x692));
        if (uVar15 < uVar13) {
          xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x690));
          xVar11 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x692));
          iStack_78 = func_0x00011cf04910(xVar10,xVar11,0x10000,0x4ccd,xStack_30);
          uStack_8c = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x690));
          xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x692));
          xVar24 = 0x3333;
          xVar23 = 0xcccd;
        }
        else {
          xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x692));
          xVar11 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x694));
          iStack_78 = func_0x00011cf04910(xVar10,xVar11,0x4ccd,0,xStack_30);
          uStack_8c = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x692));
          xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x694));
          xVar24 = 0;
          xVar23 = 0x3333;
        }
        xVar10 = func_0x00011cf04910(uStack_8c,xVar10,xVar23,xVar24,xStack_30);
        iVar14 = -iStack_2c;
        if (-1 < iStack_2c) {
          iVar14 = iStack_2c;
        }
        xVar11 = func_0x00011cf04910(iStack_78,xVar10,0,0x10000,iVar14);
        uStack_8c = func_0x00011cf04910(0,0x10000,xStack_30,uVar18,xVar11);
        if (*pcRam000000011ce78788 == '\0') goto code_r0x00011ce77bdc;
        iVar14 = iStack_2c;
        if ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0) {
          func_0x00011d130240(xRam000000011ce787f8,xRam000000011ce787f0,0x286,iStack_78,xVar10,xVar11,xStack_30,
                              iStack_2c,uVar18,uStack_8c);
          goto code_r0x00011ce77bdc;
        }
      }
      iStack_90 = (int4)*(int2 *)(iRam000000011ce78780 + 0x82c);
      if (*(int2 *)(iRam000000011ce78780 + 0x408) == 0) {
        iVar9 = *(int2 *)(iRam000000011ce78780 + 0x82e);
      }
      else {
        iVar8 = func_0x00011cf04910(0,0x10000,iStack_90,(int8)*(int2 *)(iRam000000011ce78780 + 0x830),
                                    *(xunknown4 *)(param_2 + 0x94));
        iVar9 = func_0x00011cf04910(0,0x10000,(int8)*(int2 *)(iRam000000011ce78780 + 0x82e),
                                    (int8)*(int2 *)(iRam000000011ce78780 + 0x832),*(xunknown4 *)(param_2 + 0x94));
        iStack_90 = (int4)iVar8;
      }
      iStack_78 = (int4)iVar9;
      xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x60c));
      xVar10 = func_0x00011cf04910(iStack_90,iStack_78,uStack_8c,xVar10,(int8)(int2)param_1[1]);
      xStack_20 = CONCAT44(xStack_20._4_4_,xVar10);
      xVar10 = func_0x00011cf04910((int8)*(int2 *)(iRam000000011ce78780 + 0x82c),
                                   (int8)*(int2 *)(iRam000000011ce78780 + 0x82e),iVar14,0,(int8)(int2)param_1[1]);
      uVar20 = xStack_20 & 0xffffffff;
      xStack_20 = CONCAT44(xVar10,(uint4)xStack_20);
      uVar13 = (uint4)xStack_20;
      if ((*pcRam000000011ce78788 != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce78808,xRam000000011ce78800,0x2bd,*(xunknown4 *)(param_2 + 0x94),iStack_90,
                            iStack_78,uVar20,xVar10);
        uVar13 = (uint4)xStack_20;
      }
      if (xStack_30 == uVar13) {
        uStack_34 = *param_3;
        uStack_32 = param_3[1];
      }
      else {
        func_0x00011ce6b9b0(&xStack_20,puVar2,&uStack_34);
      }
      uVar7 = *(uint2 *)(iRam000000011ce78780 + 0x32c);
      if (uStack_34 < *(uint2 *)(iRam000000011ce78780 + 0x32c)) {
        uVar7 = uStack_34;
      }
      uVar6 = *(uint2 *)(iRam000000011ce78780 + 0x32e);
      if (uStack_32 < *(uint2 *)(iRam000000011ce78780 + 0x32e)) {
        uVar6 = uStack_32;
      }
      xStack_38 = CONCAT22(uVar6,uVar7);
      *(xunknown4 *)(param_4 + 0x1640) = xStack_38;
    }
    uVar13 = *param_1;
    if (uVar13 == 5) goto code_r0x00011ce778a0;
code_r0x00011ce77518:
    iVar4 = iRam000000011ce78780;
    if (uVar13 == 8) {
      iVar9 = *(int2 *)(iRam000000011ce78780 + 0x812);
      iVar8 = *(int2 *)(iRam000000011ce78780 + 0x81c);
      iStack_90 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x628));
      xVar28 = *(xunknown2 *)(iVar4 + 0x61a);
      goto code_r0x00011ce780d0;
    }
    xVar10 = func_0x00011ce6b240(*(xunknown2 *)(iRam000000011ce78780 + 0x706));
    xVar11 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x624));
    xVar12 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x616));
    uVar13 = func_0x00011ce6b0c0((int8)*(int2 *)(iVar4 + 0x812),(int8)*(int2 *)(iVar4 + 0x814),
                                 (int8)*(int2 *)(iVar4 + 0x818),(int8)*(int2 *)(iVar4 + 0x81a),xVar10,xVar11,xVar12,
                                 (int8)(int2)param_1[1]);
    if ((*param_1 == 4) && (uVar18 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x620)), uVar13 <= uVar18)) {
      uVar13 = func_0x00011ce6b300(*(xunknown2 *)(iVar4 + 0x620));
    }
  }
  func_0x00011ce6b480(uVar13,&xStack_30);
code_r0x00011ce77588:
  uVar7 = (uint2)xStack_38;
  if ((uint2)xStack_30 <= (uint2)xStack_38) {
    uVar7 = (uint2)xStack_30 - 4;
    xStack_38 = CONCAT22(xStack_38._2_2_,(uint2)xStack_30 - 4);
    *(uint2 *)(param_4 + 4) = *(uint2 *)(param_4 + 4) | 1;
  }
  uVar6 = xStack_38._2_2_;
  if (xStack_30._2_2_ <= xStack_38._2_2_) {
    uVar6 = xStack_30._2_2_ - 4;
    xStack_38 = CONCAT22(uVar6,(uint2)xStack_38);
    *(uint2 *)(param_4 + 4) = *(uint2 *)(param_4 + 4) | 1;
  }
  if (*param_3 < uVar7) {
    *param_3 = uVar7;
    *(uint2 *)(param_4 + 4) = *(uint2 *)(param_4 + 4) | 0x100;
  }
  else if ((uint2)xStack_30 < *param_3) {
    *param_3 = (uint2)xStack_30;
    *(uint2 *)(param_4 + 4) = *(uint2 *)(param_4 + 4) | 0x400;
  }
  if (param_3[1] < uVar6) {
    param_3[1] = uVar6;
    *(uint2 *)(param_4 + 4) = *(uint2 *)(param_4 + 4) | 0x200;
  }
  else if (xStack_30._2_2_ < param_3[1]) {
    param_3[1] = xStack_30._2_2_;
    *(uint2 *)(param_4 + 4) = *(uint2 *)(param_4 + 4) | 0x800;
  }
  if ((*pcRam000000011ce78788 != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce78818,xRam000000011ce78810,0x3ef,(int8)(int2)param_1[1],
                        *(xunknown2 *)((int8)param_1 + 0x16));
  }
  piVar1 = (int2 *)(iRam000000011ce78780 + 0x220);
  *(xunknown4 *)(param_4 + 0x1634) = xStack_38;
  *(uint4 *)(param_4 + 0x1638) = xStack_30;
  piVar19 = piRam000000011ce787e8;
  piVar22 = (int2 *)&xStack_20;
  do {
    *piVar22 = *piVar19 - piVar19[0x30];
    piVar19 = piVar19 + 1;
    piVar22 = piVar22 + 1;
  } while (piVar1 != piVar19);
  uVar20 = func_0x00011ce6b1a0(param_3[1]);
  iVar4 = (uVar20 & 0xff) * 2;
  uVar13 = (uint4)uVar20 & 0xff;
  iVar14 = func_0x00011cf04a10(*(xunknown2 *)(iRam000000011ce787e0 + iVar4),
                               *(xunknown2 *)(iRam000000011ce78820 + iVar4),
                               *(int2 *)((int8)&xStack_20 + (uint8)uVar13 * 2),
                               *(int2 *)((int8)&xStack_20 + (uint8)(uVar13 + 1) * 2),param_3[1]);
  uVar13 = (uint4)*param_3;
  if ((*pcRam000000011ce78788 != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce78830,xRam000000011ce78828,0x468,*param_3,iVar14);
    uVar13 = (uint4)*param_3;
  }
  if (iVar14 <= (int4)uVar13) {
    return;
  }
  uVar18 = param_1[7];
  iVar14 = uVar13 - (int4)((uint8)((int8)(int4)uVar18 * (int8)(int4)(uint4)param_3[1] + 0x8000) >> 0x10);
  iVar29 = (uint4)(uint2)xStack_20 -
           (int4)((uint8)((int8)(int4)uVar18 * (int8)(int4)(uint4)*(uint2 *)(iRam000000011ce78780 + 0x220) + 0x8000)
                 >> 0x10);
  if (iVar14 < iVar29) {
    param_3[1] = *(uint2 *)(iRam000000011ce78780 + 0x220);
    *param_3 = (uint2)xStack_20;
  }
  else {
    iVar21 = (uint4)uStack_2 -
             (int4)((uint8)((int8)(int4)uVar18 * (int8)(int4)(uint4)*(uint2 *)(iRam000000011ce78780 + 0x23e) + 0x8000)
                   >> 0x10);
    if (iVar21 < iVar14) {
      param_3[1] = *(uint2 *)(iRam000000011ce78780 + 0x23e);
      *param_3 = uStack_2;
    }
    else {
      uVar20 = 0xf;
      uVar26 = 0;
      while( true ) {
        iVar25 = (int4)uVar26;
        if ((uint4)uVar20 <= iVar25 + 1U) break;
        uVar13 = iVar25 + (uint4)uVar20 >> 1;
        iVar30 = (uint4)*(uint2 *)((int8)&xStack_20 + (uint8)(uVar13 << 1)) -
                 (int4)((uint8)((int8)(int4)uVar18 *
                                (int8)(int4)(uint4)*(uint2 *)((uint8)(uVar13 << 1) + iRam000000011ce787e0) + 0x8000)
                       >> 0x10);
        if (iVar30 < iVar14) {
        }
        else {
          while( true ) {
            uVar20 = (uint8)uVar13;
            iVar21 = iVar30;
            if (uVar13 <= iVar25 + 1U) goto code_r0x00011ce77e00;
            uVar13 = uVar13 + iVar25 >> 1;
            iVar30 = (uint4)*(uint2 *)((int8)&xStack_20 + (uint8)(uVar13 << 1)) -
                     (int4)((uint8)((int8)(int4)uVar18 *
                                    (int8)(int4)(uint4)*(uint2 *)((uint8)(uVar13 << 1) + iRam000000011ce787e0) +
                                   0x8000) >> 0x10);
            if (iVar30 < iVar14) break;
          }
        }
        iVar29 = iVar30;
        uVar26 = (uint8)uVar13;
      }
code_r0x00011ce77e00:
      uVar7 = func_0x00011cf04910(iVar29,iVar21,*(xunknown2 *)(iRam000000011ce787e0 + uVar26 * 2),
                                  *(xunknown2 *)(iRam000000011ce787e0 + uVar20 * 2),iVar14);
      param_3[1] = uVar7;
      uVar7 = func_0x00011cf04910(iVar29,iVar21,*(int2 *)((int8)&xStack_20 + uVar26 * 2),
                                  *(int2 *)((int8)&xStack_20 + uVar20 * 2),iVar14);
      *param_3 = uVar7;
    }
  }
  if ((*pcRam000000011ce78788 != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce78830,xRam000000011ce78828,0x471,param_3[1],*param_3);
  }
  *(uint2 *)(param_4 + 2) = *(uint2 *)(param_4 + 2) | 0x1000;
  return;
}
