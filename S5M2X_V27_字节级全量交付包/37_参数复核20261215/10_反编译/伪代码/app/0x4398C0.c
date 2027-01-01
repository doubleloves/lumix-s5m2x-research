
void F_4398C0(int2 *param_1,int8 param_2,int4 *param_3,xunknown8 param_4,int8 param_5)

{
  char cVar1;
  uint2 uVar2;
  uint2 uVar3;
  int2 iVar4;
  xunknown2 xVar5;
  char *pcVar6;
  int8 iVar7;
  xunknown2 xVar8;
  uint2 uVar9;
  xunknown4 xVar10;
  uint4 uVar11;
  int4 iVar12;
  uint4 uVar13;
  xunknown4 xVar14;
  xunknown4 xVar15;
  xunknown4 xVar16;
  xunknown4 xVar17;
  uint8 uVar18;
  uint8 uVar19;
  uint8 uVar20;
  int4 iVar21;
  uint2 uVar22;
  uint4 uVar23;
  int4 iVar24;
  uint8 uVar25;
  int4 iVar26;
  xunknown8 *pxStack_100;
  xunknown2 xStack_d8;
  xunknown2 xStack_d4;
  uint2 uStack_c4;
  uint2 uStack_c2;
  uint4 uStack_c0;
  int4 iStack_bc;
  xunknown8 xStack_b8;
  int4 iStack_b0;
  xunknown8 xStack_a8;
  xunknown4 xStack_a0;
  xunknown8 xStack_98;
  xunknown4 xStack_90;
  xunknown8 xStack_88;
  xunknown4 xStack_80;
  xunknown8 xStack_78;
  xunknown4 xStack_70;
  int4 iStack_68;
  uint4 uStack_64;
  int4 iStack_60;
  uint4 uStack_5c;
  int4 iStack_58;
  xunknown4 xStack_54;
  xunknown4 xStack_50;
  uint4 uStack_4c;
  int4 iStack_48;
  xunknown1 axStack_44 [12];
  uint4 uStack_38;
  uint4 uStack_34;
  
  func_0x00011ca3625c(axStack_44,0,0x44);
  func_0x00011ce6e910(param_1,param_2,&uStack_c4,&iStack_68,param_4,axStack_44,param_5);
  pcVar6 = pcRam000000011ce70c00;
  *param_3 = iStack_68;
  param_3[1] = uStack_64;
  param_3[2] = iStack_60;
  if ((*pcVar6 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70c18,xRam000000011ce70c10,0x868);
  }
  iVar7 = iRam000000011ce70c20;
  xStack_50 = 0;
  uVar13 = *(uint4 *)(param_2 + 0x3c);
  uVar23 = *(uint4 *)(param_2 + 0x44);
  uVar18 = func_0x00011cf04910((int8)*(int2 *)(iRam000000011ce70c20 + 0x80c),
                               (int8)*(int2 *)(iRam000000011ce70c20 + 0x80e),0x1000,0x10000,(int8)*param_1);
  xVar10 = func_0x00011cf04910((int8)*(int2 *)(iVar7 + 0x808),(int8)*(int2 *)(iVar7 + 0x80a),0x1000,0x10000,
                               (int8)*param_1);
  uVar11 = func_0x00011cf04910(0x1e00,0x6400,0x10000,xVar10,*(xunknown4 *)(param_2 + 0x90));
  uVar18 = ((uint8)uVar13 * (uVar18 & 0xffffffff) + 0x8000 >> 0x10 & 0xffffffff) * (uint8)uVar11 + 0x8000;
  uVar13 = (uint4)((uint8)uVar23 * (uint8)uVar11 + 0x8000 >> 0x10);
  iVar24 = (int4)(uVar18 >> 0x10);
  if (uVar13 == 0) {
    if (iVar24 != 0) {
      iVar12 = 0;
      iVar21 = 0;
      uVar23 = 0;
code_r0x00011ce6f9f4:
      iVar21 = iVar21 + (uint4)*(uint2 *)(param_2 + 0x40) * iVar24;
      iVar12 = iVar12 + (uint4)*(uint2 *)(param_2 + 0x42) * iVar24;
      uVar23 = uVar23 + iVar24;
      xStack_b8 = CONCAT44(xStack_b8._4_4_,uVar23);
      if (uVar23 != 0) goto code_r0x00011ce6ff48;
    }
    xStack_b8 = uRam000000011ce70c28;
    iStack_b0 = 0;
    if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      iVar24 = 0;
code_r0x00011ce6ffe4:
      func_0x00011d130240(xRam000000011ce70c38,xRam000000011ce70c30,0x36a,(int8)*param_1,
                          *(xunknown4 *)(param_2 + 0x90),uVar11,uVar18 >> 0x10 & 0xffffffff,uVar13,xStack_b8._4_4_,
                          iVar24);
      iVar24 = (uint4)xStack_b8;
      goto code_r0x00011ce7001c;
    }
  }
  else {
    iVar21 = *(uint2 *)(param_2 + 0x48) * uVar13;
    iVar12 = *(uint2 *)(param_2 + 0x4a) * uVar13;
    xStack_b8 = CONCAT44(xStack_b8._4_4_,uVar13);
    uVar23 = uVar13;
    if (iVar24 != 0) goto code_r0x00011ce6f9f4;
code_r0x00011ce6ff48:
    xVar8 = 0;
    if (uVar23 != 0) {
      xVar8 = (xunknown2)((iVar21 + (uVar23 >> 1)) / uVar23);
    }
    xVar5 = 0;
    if (uVar23 != 0) {
      xVar5 = (xunknown2)((iVar12 + (uVar23 >> 1)) / uVar23);
    }
    xStack_50 = CONCAT22(xVar5,xVar8);
    func_0x00011ce6b990(&xStack_50,param_1 + 0xc,&uStack_5c);
    xVar10 = func_0x00011cf04910(0xfa0000,0x1388000,0xb0fdbc,0xc80000,uStack_5c);
    xStack_b8 = CONCAT44(xVar10,(uint4)xStack_b8);
    if (0 < iStack_60) {
      iStack_60 = 0;
    }
    if (iStack_60 < -0x199a) {
      iStack_60 = -0x199a;
    }
    iVar24 = (uint4)xStack_b8;
    iStack_b0 = iStack_60;
    if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0))
    goto code_r0x00011ce6ffe4;
code_r0x00011ce7001c:
    if (iVar24 != 0) {
      uVar18 = func_0x00011ce6b0c0((int8)*(int2 *)(iRam000000011ce70c20 + 0x80e),
                                   (int8)*(int2 *)(iRam000000011ce70c20 + 0x810),
                                   (int8)*(int2 *)(iRam000000011ce70c20 + 0x812),
                                   (int8)*(int2 *)(iRam000000011ce70c20 + 0x81a),0x4000,0x10000,0x8000,(int8)*param_1)
      ;
      uVar18 = uVar18 & 0xffffffff;
      xStack_b8 = CONCAT44(xStack_b8._4_4_,(int4)((xStack_b8 & 0xffffffff) * uVar18 + 0x8000 >> 0x10));
      if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce70c48,xRam000000011ce70c40,0x393,uVar18);
      }
      uVar19 = xStack_b8;
      if (uStack_64 < xStack_b8._4_4_) {
        uVar18 = func_0x00011cf04910(0,0xd0000,0x10000,0x8000,xStack_b8._4_4_ - uStack_64);
        uVar18 = uVar18 & 0xffffffff;
        uVar19 = (xStack_b8 & 0xffffffff) * uVar18 + 0x8000;
        xStack_b8 = CONCAT44(xStack_b8._4_4_,(int4)(uVar19 >> 0x10));
        uVar19 = uVar19 >> 0x10;
      }
      uVar25 = uVar19 & 0xffffffff;
      uVar13 = (uint4)uVar19;
      if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce70c48,xRam000000011ce70c40,0x39d,uVar18,uVar25);
        uVar25 = xStack_b8 & 0xffffffff;
        uVar13 = (uint4)xStack_b8;
      }
      if (uVar13 != 0) {
        uVar18 = 0;
        if ((uint8)uVar13 != 0) {
          uVar18 = ((uint8)(uVar13 >> 1) + (uint8)*(uint4 *)(param_2 + 0x24) * 0x10000) / (uint8)uVar13;
        }
        uVar18 = func_0x00011cf04910(0,0x80000,0x10000,0x2000,uVar18);
        uVar18 = uVar18 & 0xffffffff;
        uVar19 = (xStack_b8 & 0xffffffff) * uVar18 + 0x8000;
        uVar25 = uVar19 >> 0x10 & 0xffffffff;
        xStack_b8 = CONCAT44(xStack_b8._4_4_,(int4)(uVar19 >> 0x10));
      }
      if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce70c48,xRam000000011ce70c40,0x3a8,uVar18,uVar25);
      }
    }
  }
  *(uint4 *)(param_5 + 0x14a8) = (uint4)xStack_b8;
  *(uint4 *)(param_5 + 0x14ac) = xStack_b8._4_4_;
  *(int4 *)(param_5 + 0x14b0) = iStack_b0;
  func_0x00011ce6e790(param_3,&xStack_b8,param_3);
  *(int4 *)(param_5 + 0x1530) = param_3[1];
  *(int4 *)(param_5 + 0x1534) = param_3[2];
  if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70c50,xRam000000011ce70c10,0x87b,xStack_b8._4_4_,iStack_b0,
                        xStack_b8 & 0xffffffff,param_3[1],param_3[2],*param_3);
  }
  uStack_5c = *(uint4 *)(param_2 + 100);
  if (uStack_5c == 0) {
    xStack_a8 = uRam000000011ce70c28;
    xStack_a0 = 0;
    uStack_5c = 0;
  }
  else {
    func_0x00011ce6b990();
    iVar7 = iRam000000011ce70c20;
    if (*(int4 *)(param_1 + 10) == 1) {
      xVar10 = func_0x00011cf04910(0x800,0xa00,0xfa0000,0xc80000,(int8)*param_1);
      xVar14 = func_0x00011cf04910(0x800,0xa00,0xde38e4,0xb5d174,(int8)*param_1);
      iVar7 = iRam000000011ce70c20;
      xVar15 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce70c20 + 0x600));
      xVar16 = func_0x00011ce6b300(*(xunknown2 *)(iVar7 + 0x602));
      iStack_58 = func_0x00011cf04910(xVar15,xVar16,xVar10,xVar14,xStack_78 & 0xffffffff);
    }
    else {
      xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce70c20 + 0x600));
      xVar14 = func_0x00011ce6b300(*(xunknown2 *)(iVar7 + 0x602));
      xVar15 = func_0x00011ce6b300(*(xunknown2 *)(iVar7 + 0x60a));
      xVar16 = func_0x00011ce6b300(*(xunknown2 *)(iVar7 + 0x610));
      iStack_58 = func_0x00011cf04910(xVar10,xVar14,xVar15,xVar16,xStack_78 & 0xffffffff);
    }
    uVar13 = *(uint4 *)(param_2 + 0x98);
    xStack_54 = 0;
    uVar18 = (uint8)uStack_5c * (uint8)uVar13 + 0x8000;
    uStack_5c = uStack_5c - (int4)(uVar18 >> 0x10);
    xStack_50 = (uint4)((uVar18 >> 0x10 & 0xffffffff) * (uint8)uStack_38 + 0x8000 >> 0x10);
    func_0x00011ce6b9a0(param_2 + 0x68,param_1 + 0xc,&uStack_4c);
    func_0x00011ce6e790(&uStack_5c,&xStack_50,&xStack_a8);
    if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce70c60,xRam000000011ce70c58,0x471,iStack_58,xStack_54,uVar13,uStack_5c,
                          xStack_50,uStack_4c,iStack_48,xStack_a8._4_4_,xStack_a0,(xunknown4)xStack_a8);
    }
  }
  pxStack_100 = &xStack_78;
  *(xunknown4 *)(param_5 + 0x14d8) = (xunknown4)xStack_a8;
  *(xunknown4 *)(param_5 + 0x14dc) = xStack_a8._4_4_;
  *(xunknown4 *)(param_5 + 0x14e0) = xStack_a0;
  func_0x00011ce6e790(param_3,&xStack_a8,param_3);
  *(int4 *)(param_5 + 0x1538) = param_3[1];
  *(int4 *)(param_5 + 0x153c) = param_3[2];
  if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70c68,xRam000000011ce70c10,0x88e,xStack_a8._4_4_,xStack_a0,
                        xStack_a8 & 0xffffffff,param_3[1],param_3[2],*param_3);
  }
  iVar24 = *(int4 *)(param_2 + 0x54);
  if (iVar24 == 0) {
    xStack_98 = uRam000000011ce70c28;
    xStack_90 = 0;
  }
  else {
    xVar10 = func_0x00011ce6b240(*(xunknown2 *)(param_2 + 0x5a));
    uVar9 = func_0x00011ce6b3a0();
    uVar2 = *(uint2 *)(iRam000000011ce70c20 + 0x6e6);
    if (uVar2 < uVar9) {
      uVar22 = *(uint2 *)(iRam000000011ce70c20 + 0x6e8);
      xStack_d8 = *(xunknown2 *)(iRam000000011ce70c20 + 0x6f0);
      xStack_d4 = *(xunknown2 *)(iRam000000011ce70c20 + 0x6f2);
      uVar9 = uVar2;
    }
    else {
      uVar3 = *(uint2 *)(iRam000000011ce70c20 + 0x6e4);
      if (uVar3 < uVar9) {
        xStack_d8 = *(xunknown2 *)(iRam000000011ce70c20 + 0x6ee);
        xStack_d4 = *(xunknown2 *)(iRam000000011ce70c20 + 0x6f0);
        uVar9 = uVar3;
        uVar22 = uVar2;
      }
      else {
        uVar22 = *(uint2 *)(iRam000000011ce70c20 + 0x6e2);
        xStack_d4 = *(xunknown2 *)(iRam000000011ce70c20 + 0x6ec);
        if (uVar22 < uVar9) {
          xStack_d8 = xStack_d4;
          xStack_d4 = *(xunknown2 *)(iRam000000011ce70c20 + 0x6ee);
          uVar9 = uVar22;
          uVar22 = uVar3;
        }
        else {
          xStack_d8 = *(xunknown2 *)(iRam000000011ce70c20 + 0x6ea);
          uVar9 = *(uint2 *)(iRam000000011ce70c20 + 0x6e0);
        }
      }
    }
    xVar14 = func_0x00011ce6b300(uVar9);
    xVar15 = func_0x00011ce6b300(uVar22);
    xVar16 = func_0x00011ce6b300(xStack_d8);
    xVar17 = func_0x00011ce6b300(xStack_d4);
    xVar14 = func_0x00011cf04910(xVar14,xVar15,xVar16,xVar17,xVar10);
    xStack_98 = CONCAT44(xVar14,iVar24);
    xStack_90 = 0;
    if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce70c18,xRam000000011ce70c70,0x4e0,xVar10,xVar14,iVar24);
      if ((int4)xStack_98 == 0) goto code_r0x00011ce6fb28;
    }
    uVar13 = func_0x00011cf04910((int8)*(int2 *)(iRam000000011ce70c20 + 0x828),
                                 (int8)*(int2 *)(iRam000000011ce70c20 + 0x82a),0x10000,0x4000,(int8)*param_1);
    xStack_98 = CONCAT44(xStack_98._4_4_,(int4)((xStack_98 & 0xffffffff) * (uint8)uVar13 + 0x8000 >> 0x10));
    if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce70c80,xRam000000011ce70c78,0x50d,(int8)*param_1,uVar13);
    }
    if (uStack_64 < xStack_98._4_4_) {
      uVar13 = func_0x00011cf04910(0,0xd0000,0x10000,0x8000,xStack_98._4_4_ - uStack_64);
      xStack_98 = CONCAT44(xStack_98._4_4_,(int4)((xStack_98 & 0xffffffff) * (uint8)uVar13 + 0x8000 >> 0x10));
      if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce70c18,xRam000000011ce70c78,0x516,uStack_64,uVar13);
      }
    }
    if ((iStack_68 != 0) && (func_0x00011ce6b990(param_2 + 0x58,param_1 + 0xc,&xStack_50), xStack_50 < uStack_64)) {
      xVar10 = func_0x00011cf04910(0x71c,0xe39,0x10000,0x4000,iStack_68);
      uVar13 = func_0x00011cf04910(0x960000,0xc80000,0x10000,xVar10,uStack_64 - xStack_50);
      xStack_98 = CONCAT44(xStack_98._4_4_,(int4)((xStack_98 & 0xffffffff) * (uint8)uVar13 + 0x8000 >> 0x10));
      if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce70c88,xRam000000011ce70c78,0x52f,xStack_50,uStack_64,uVar13);
      }
    }
  }
code_r0x00011ce6fb28:
  *(int4 *)(param_5 + 0x14b4) = (int4)xStack_98;
  *(uint4 *)(param_5 + 0x14b8) = xStack_98._4_4_;
  *(xunknown4 *)(param_5 + 0x14bc) = xStack_90;
  func_0x00011ce6e790(param_3,&xStack_98,param_3);
  *(int4 *)(param_5 + 0x1540) = param_3[1];
  *(int4 *)(param_5 + 0x1544) = param_3[2];
  if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70c90,xRam000000011ce70c10,0x8a1,xStack_98._4_4_,xStack_90,
                        xStack_98 & 0xffffffff,param_3[1],param_3[2],*param_3);
  }
  iVar4 = *param_1;
  xStack_88 = uRam000000011ce70c28;
  xStack_80 = 0;
  iVar24 = (int4)iVar4;
  if (iVar4 < *(int2 *)(iRam000000011ce70c20 + 0x806)) {
    uVar13 = *(uint4 *)(param_2 + 0x7c);
    uVar18 = func_0x00011cf04910((int8)*(int2 *)(iRam000000011ce70c20 + 0x804),
                                 (int8)*(int2 *)(iRam000000011ce70c20 + 0x806),0x10000,0,iVar24);
    uVar19 = uVar18 & 0xffffffff;
    if (uVar13 == 0) {
code_r0x00011ce70130:
      uVar18 = xStack_88 & 0xffffffff;
    }
    else {
      xStack_88 = CONCAT44(xStack_88._4_4_,(int4)(uVar13 * uVar19 + 0x8000 >> 0x10) + 2U >> 2);
      xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce70c20 + 0x61c));
      uVar19 = uVar18 & 0xffffffff;
      uVar18 = xStack_88 & 0xffffffff;
      xStack_88 = CONCAT44(xVar10,(xunknown4)xStack_88);
      xStack_80 = 0;
    }
code_r0x00011ce70134:
    iVar24 = (int4)uVar18;
    if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      iVar4 = *param_1;
code_r0x00011ce708f8:
      func_0x00011d130240(xRam000000011ce70ca0,xRam000000011ce70c98,0x579,(int8)iVar4,uVar19,xStack_88._4_4_,uVar18);
      iVar24 = (int4)xStack_88;
    }
    if (iVar24 != 0) {
      uVar13 = func_0x00011cf04910(0xe39,0x1c72,0x10000,0,iStack_68);
      xStack_88 = CONCAT44(xStack_88._4_4_,(int4)((xStack_88 & 0xffffffff) * (uint8)uVar13 + 0x8000 >> 0x10));
      if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce70c48,xRam000000011ce70ca8,0x59d,uVar13);
      }
    }
  }
  else {
    if (*(int2 *)(iRam000000011ce70c20 + 0x816) < iVar24) {
      uVar13 = *(int4 *)(param_2 + 0x7c) + *(int4 *)(param_2 + 0x84);
      uVar18 = func_0x00011cf04910((int8)*(int2 *)(iRam000000011ce70c20 + 0x816),
                                   (int8)*(int2 *)(iRam000000011ce70c20 + 0x818),0,0x10000,iVar24);
      uVar19 = uVar18 & 0xffffffff;
      if (uVar13 == 0) goto code_r0x00011ce70130;
      uVar13 = (int4)((uint8)uVar13 * (uVar18 & 0xffffffff) + 0x8000 >> 0x10) + 2U >> 2;
      uVar18 = (uint8)uVar13;
      xStack_88 = CONCAT44(0xc80000,uVar13);
      xStack_80 = 0;
      goto code_r0x00011ce70134;
    }
    if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      uVar18 = 0;
      uVar19 = 0;
      goto code_r0x00011ce708f8;
    }
  }
  *(xunknown4 *)(param_5 + 0x14c0) = (xunknown4)xStack_88;
  *(xunknown4 *)(param_5 + 0x14c4) = xStack_88._4_4_;
  *(xunknown4 *)(param_5 + 0x14c8) = xStack_80;
  func_0x00011ce6e790(param_3,&xStack_88,param_3);
  *(int4 *)(param_5 + 0x1548) = param_3[1];
  *(int4 *)(param_5 + 0x154c) = param_3[2];
  if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70cb0,xRam000000011ce70c10,0x8b4,xStack_88._4_4_,xStack_80,
                        xStack_88 & 0xffffffff,param_3[1],param_3[2],*param_3);
  }
  xStack_78 = uRam000000011ce70c28;
  xStack_70 = 0;
  uVar18 = func_0x00011cf04910((int8)*(int2 *)(iRam000000011ce70c20 + 0x810),
                               (int8)*(int2 *)(iRam000000011ce70c20 + 0x812),0x10000,0,(int8)*param_1);
  uStack_5c = (uint4)((uint8)*(uint4 *)(param_2 + 0x5c) * (uVar18 & 0xffffffff) + 0x8000 >> 0x10);
  if ((uStack_5c == 0) || (func_0x00011ce6b9a0(param_2 + 0x60,param_1 + 0xc,&uStack_c0), uStack_c0 < 0x500001)) {
code_r0x00011ce6fc60:
  }
  else {
    iStack_58 = uStack_c0 - 0x500000;
    xStack_54 = (xunknown4)((uint8)((int8)iStack_bc * 0xc000 + 0x8000) >> 0x10);
    if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce70cc0,xRam000000011ce70cb8,0x63a);
    }
    uVar18 = (uint8)uStack_5c * (uint8)*(uint4 *)(param_2 + 0x98) + 0x8000;
    uStack_5c = (uStack_5c - (int4)(uVar18 >> 0x10)) * 2;
    xStack_50 = (uint4)((uVar18 >> 0x10 & 0xffffffff) * (uint8)uStack_34 + 0x8000 >> 0x10);
    uStack_4c = uStack_c0;
    iStack_48 = iStack_bc;
    func_0x00011ce6e790(&uStack_5c,&xStack_50,pxStack_100);
    if (*pcRam000000011ce70c00 == '\0') goto code_r0x00011ce6fc60;
    if ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0) {
      func_0x00011d130240(xRam000000011ce70cc8,xRam000000011ce70cb8,0x657,iStack_58,xStack_54,uStack_5c,uStack_4c,
                          iStack_48,xStack_50,xStack_78._4_4_,xStack_70,(int4)xStack_78);
    }
  }
  if (((int4)xStack_78 != 0) && (iStack_68 != 0)) {
    uVar18 = func_0x00011cf04910(0xfff80000,0x100000,0x10000,0x4000,xStack_78._4_4_ - uStack_64);
    xStack_78 = CONCAT44(xStack_78._4_4_,(int4)((xStack_78 & 0xffffffff) * (uVar18 & 0xffffffff) + 0x8000 >> 0x10));
  }
  *(int4 *)(param_5 + 0x14cc) = (int4)xStack_78;
  *(int4 *)(param_5 + 0x14d0) = xStack_78._4_4_;
  *(xunknown4 *)(param_5 + 0x14d4) = xStack_70;
  func_0x00011ce6e790(param_3,pxStack_100,param_3);
  *(int4 *)(param_5 + 0x1550) = param_3[1];
  *(int4 *)(param_5 + 0x1554) = param_3[2];
  if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70cd0,xRam000000011ce70c10,0x8c7,xStack_78._4_4_,xStack_70,
                        xStack_78 & 0xffffffff,param_3[1],param_3[2],*param_3);
  }
  if (*(int4 *)(param_1 + 10) == 3) {
    func_0x00011ce6f630(param_1,param_3,param_5);
    pcVar6 = pcRam000000011ce70c00;
    if (*pcRam000000011ce70c00 != '\0') {
      if ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0) {
        func_0x00011d130240(xRam000000011ce70c18,xRam000000011ce70c10,0x8d5,param_3[1],param_3[2],*param_3);
        cVar1 = *pcVar6;
        goto code_r0x00011ce6fd10;
      }
      *(int4 *)(param_5 + 0x14e4) = param_3[1];
      *(int4 *)(param_5 + 0x14e8) = param_3[2];
      goto code_r0x00011ce6fd28;
    }
    *(int4 *)(param_5 + 0x14e4) = param_3[1];
    *(int4 *)(param_5 + 0x14e8) = param_3[2];
    uVar18 = (uint8)*param_1;
  }
  else {
    cVar1 = *pcRam000000011ce70c00;
code_r0x00011ce6fd10:
    *(int4 *)(param_5 + 0x14e4) = param_3[1];
    *(int4 *)(param_5 + 0x14e8) = param_3[2];
    if (cVar1 != '\0') {
code_r0x00011ce6fd28:
      uVar18 = (uint8)*param_1;
      if ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) == 0) goto code_r0x00011ce6fd38;
      func_0x00011d130240(xRam000000011ce70cd8,xRam000000011ce70c10,0x8e2,uVar18,param_3[1],
                          *(xunknown2 *)(param_2 + 0x8c),*(xunknown2 *)(param_2 + 0x8e),uStack_c4,uStack_c2);
    }
    uVar18 = (uint8)*param_1;
  }
code_r0x00011ce6fd38:
  if ((((int4)uVar18 < (int4)*(int2 *)(iRam000000011ce70c20 + 0x81a)) || ((uint4)param_3[1] < 0xc80001)) &&
     (*(int4 *)(param_1 + 10) == 3)) {
    return;
  }
  uVar2 = *(uint2 *)(iRam000000011ce70c20 + 0x780);
  if (((int4)((int4)(int2)*(uint2 *)(param_2 + 0x8c) - (uint4)uVar2) <= (int4)(uint4)uStack_c4) &&
     ((uint4)uStack_c4 <= (uint4)*(uint2 *)(param_2 + 0x8c) + (uint4)uVar2)) {
    if (((int4)((int4)(int2)*(uint2 *)(param_2 + 0x8e) - (uint4)uVar2) <= (int4)(uint4)uStack_c2) &&
       ((uint4)uStack_c2 <= (uint4)*(uint2 *)(param_2 + 0x8e) + (uint4)uVar2)) {
      *(uint2 *)(param_5 + 2) = *(uint2 *)(param_5 + 2) | 0x100;
      return;
    }
  }
  uVar18 = func_0x00011cf04910(0xa80,0xb80,0,0x10000,uVar18 & 0xffffffff);
  uVar18 = uVar18 & 0xffffffff;
  if ((uint4)param_3[1] < 0x9ebaed) {
    uVar19 = func_0x00011cf04910(0x88fc7e,0x855555,0x10000,0);
    uVar19 = uVar19 & 0xffffffff;
    uVar25 = uVar18 * uVar19 + 0x8000;
    xVar10 = (xunknown4)(uVar25 >> 0x10);
    uVar25 = uVar25 >> 0x10 & 0xffffffff;
    iVar24 = param_3[1];
    iVar21 = param_3[2];
    if (iVar21 < 1) goto code_r0x00011ce70350;
code_r0x00011ce6fe10:
    uVar20 = func_0x00011cf04910(0x1ec0,0x3340,0x1ec0,0);
    uVar20 = uVar20 & 0xffffffff;
    iVar12 = param_3[2];
    iVar21 = iVar12 - (int4)(uVar20 * uVar25 + 0x8000 >> 0x10);
    if (iVar21 < 0) {
      iVar26 = 0;
    }
    else {
      if (0x1fff < iVar21) {
code_r0x00011ce7039c:
        iVar26 = iVar12;
        goto code_r0x00011ce6fe74;
      }
code_r0x00011ce6fe50:
      iVar26 = iVar21;
    }
  }
  else {
    uVar19 = func_0x00011cf04910(0xd05555,0xc80000,0,0x10000);
    uVar19 = uVar19 & 0xffffffff;
    uVar25 = uVar18 * uVar19 + 0x8000;
    xVar10 = (xunknown4)(uVar25 >> 0x10);
    uVar25 = uVar25 >> 0x10 & 0xffffffff;
    iVar24 = param_3[1];
    iVar21 = param_3[2];
    if (0 < iVar21) goto code_r0x00011ce6fe10;
code_r0x00011ce70350:
    uVar20 = func_0x00011cf04910(0x1ec0,0x3340,0x1ec0,0,-iVar21);
    uVar20 = uVar20 & 0xffffffff;
    iVar26 = 0;
    iVar12 = param_3[2];
    iVar21 = iVar12 + (int4)(uVar20 * uVar25 + 0x8000 >> 0x10);
    if (iVar21 < 1) {
      if (iVar21 < -0x1fff) goto code_r0x00011ce7039c;
      goto code_r0x00011ce6fe50;
    }
  }
  if (iVar26 != iVar12) {
    uVar2 = *(uint2 *)(param_5 + 2) | 0x400;
    if (iVar12 < 1) {
      uVar2 = *(uint2 *)(param_5 + 2) | 0x200;
    }
    *(uint2 *)(param_5 + 2) = uVar2;
  }
code_r0x00011ce6fe74:
  iVar12 = param_3[1];
  if ((*pcRam000000011ce70c00 != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70ce8,xRam000000011ce70ce0,0x818,uVar19,uVar18,iVar12,param_3[2],uVar20,iVar21,
                        iVar26);
    iVar12 = param_3[1];
  }
  xVar8 = func_0x00011ce6b3a0(iVar12);
  *(xunknown2 *)(param_5 + 0x151c) = xVar8;
  *(int4 *)(param_5 + 0x1520) = param_3[2];
  *(int4 *)(param_5 + 0x1524) = iVar26;
  *(int4 *)(param_5 + 0x1528) = (int4)uVar20;
  *(xunknown4 *)(param_5 + 0x152c) = xVar10;
  cVar1 = *pcRam000000011ce70c00;
  param_3[1] = iVar24;
  param_3[2] = iVar26;
  if ((cVar1 == '\0') || ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) == 0)) {
    return;
  }
  func_0x00011d130240(xRam000000011ce70cf0,xRam000000011ce70c10,0x8f1,iVar24,iVar26);
  return;
}
