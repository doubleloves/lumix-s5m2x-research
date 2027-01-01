
void F_43A5E0(void)

{
  char cVar1;
  uint2 uVar2;
  uint2 uVar3;
  int2 iVar4;
  xunknown2 xVar5;
  uint2 uVar6;
  uint4 uVar7;
  uint4 uVar8;
  xunknown4 xVar9;
  xunknown4 xVar10;
  xunknown4 xVar11;
  uint8 uVar12;
  uint8 uVar13;
  uint8 uVar14;
  int4 iVar15;
  int4 iVar16;
  uint8 uVar17;
  int8 unaff_x19;
  int8 unaff_x20;
  int8 unaff_x21;
  int2 *unaff_x22;
  int8 unaff_x23;
  int8 unaff_x24;
  int8 unaff_x25;
  int4 iVar18;
  int8 unaff_x26;
  char *pcVar19;
  xunknown4 *unaff_x27;
  int8 iVar20;
  xunknown8 *pxStack0000000000000090;
  uint8 uStack0000000000000098;
  int2 *piStack00000000000000a0;
  uint4 uStack00000000000000b4;
  xunknown2 xStack00000000000000b8;
  xunknown2 xStack00000000000000bc;
  xunknown8 in_stack_000000c8;
  xunknown8 xStack00000000000000d0;
  xunknown8 xStack00000000000000e8;
  xunknown4 in_stack_000000f0;
  int4 iStack00000000000000f8;
  uint4 uStack00000000000000fc;
  xunknown4 in_stack_00000100;
  xunknown4 xStack0000000000000108;
  xunknown4 xStack000000000000010c;
  xunknown4 in_stack_00000110;
  xunknown8 xStack0000000000000118;
  xunknown4 in_stack_00000120;
  int4 iStack0000000000000128;
  uint4 uStack000000000000012c;
  xunknown8 xStack0000000000000130;
  int4 in_stack_00000138;
  xunknown4 xStack000000000000013c;
  xunknown8 xStack0000000000000140;
  int4 in_stack_00000148;
  uint4 uStack0000000000000158;
  uint4 uStack000000000000015c;
  
  uStack0000000000000098 = unaff_x21 + 0x68;
  piStack00000000000000a0 = unaff_x22 + 0xc;
  pxStack0000000000000090 = &xStack0000000000000118;
  func_0x00011ce6b990();
  if (*(int4 *)(unaff_x22 + 10) == 1) {
    xVar9 = func_0x00011cf04910(0x800,0xa00,0xfa0000,0xc80000,(int8)*unaff_x22);
    uStack00000000000000b4 = func_0x00011cf04910(0x800,0xa00,0xde38e4,0xb5d174,(int8)*unaff_x22);
    iVar20 = *(int8 *)(unaff_x24 + 0xc20);
    xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iVar20 + 0x600));
    xVar11 = func_0x00011ce6b300(*(xunknown2 *)(iVar20 + 0x602));
    in_stack_00000138 =
         func_0x00011cf04910(xVar10,xVar11,xVar9,uStack00000000000000b4,xStack0000000000000118 & 0xffffffff);
  }
  else {
    iVar20 = *(int8 *)(unaff_x24 + 0xc20);
    xVar9 = func_0x00011ce6b300(*(xunknown2 *)(iVar20 + 0x600));
    uStack00000000000000b4 = func_0x00011ce6b300(*(xunknown2 *)(iVar20 + 0x602));
    xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iVar20 + 0x60a));
    xVar11 = func_0x00011ce6b300(*(xunknown2 *)(iVar20 + 0x610));
    in_stack_00000138 =
         func_0x00011cf04910(xVar9,uStack00000000000000b4,xVar10,xVar11,xStack0000000000000118 & 0xffffffff);
  }
  uStack00000000000000b4 = *(uint4 *)(unaff_x21 + 0x98);
  xStack000000000000013c = 0;
  uVar14 = (uint8)xStack0000000000000130._4_4_ * (uint8)uStack00000000000000b4 + 0x8000;
  xStack0000000000000130._4_4_ = xStack0000000000000130._4_4_ - (int4)(uVar14 >> 0x10);
  xStack0000000000000140._0_4_ =
       (uint4)((uVar14 >> 0x10 & 0xffffffff) * (uint8)uStack0000000000000158 + 0x8000 >> 0x10);
  func_0x00011ce6b9a0(uStack0000000000000098,piStack00000000000000a0,(int8)&xStack0000000000000140 + 4);
  func_0x00011ce6e790((int8)&xStack0000000000000130 + 4,&xStack0000000000000140,&xStack00000000000000e8);
  if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70c60,xRam000000011ce70c58,0x471,in_stack_00000138,xStack000000000000013c,
                        uStack00000000000000b4,xStack0000000000000130._4_4_,(uint4)xStack0000000000000140);
  }
  *(xunknown4 *)(unaff_x19 + 0xd8) = (xunknown4)xStack00000000000000e8;
  *(xunknown4 *)(unaff_x19 + 0xdc) = xStack00000000000000e8._4_4_;
  *(xunknown4 *)(unaff_x19 + 0xe0) = in_stack_000000f0;
  func_0x00011ce6e790();
  *(xunknown4 *)(unaff_x19 + 0x138) = unaff_x27[1];
  *(xunknown4 *)(unaff_x19 + 0x13c) = *(xunknown4 *)(unaff_x25 + 4);
  if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70c68,xRam000000011ce70c10,0x88e,xStack00000000000000e8._4_4_,in_stack_000000f0
                        ,(xunknown4)xStack00000000000000e8,unaff_x27[1],unaff_x27[2]);
  }
  iVar16 = *(int4 *)(unaff_x21 + 0x54);
  if (iVar16 == 0) {
    _iStack00000000000000f8 = *(uint8 *)(unaff_x26 + 0xc28);
    in_stack_00000100 = 0;
  }
  else {
    xVar9 = func_0x00011ce6b240(*(xunknown2 *)(unaff_x21 + 0x5a));
    uStack0000000000000098 = CONCAT44(uStack0000000000000098._4_4_,xVar9);
    uVar6 = func_0x00011ce6b3a0();
    iVar20 = *(int8 *)(unaff_x24 + 0xc20);
    uVar7 = (uint4)*(uint2 *)(iVar20 + 0x6e6);
    if (*(uint2 *)(iVar20 + 0x6e6) < uVar6) {
      uVar8 = (uint4)*(uint2 *)(iVar20 + 0x6e8);
      xStack00000000000000b8 = *(xunknown2 *)(iVar20 + 0x6f0);
      xStack00000000000000bc = *(xunknown2 *)(iVar20 + 0x6f2);
    }
    else {
      uVar2 = *(uint2 *)(iVar20 + 0x6e4);
      if (uVar2 < uVar6) {
        uVar8 = uVar7;
        uVar7 = (uint4)uVar2;
        xStack00000000000000b8 = *(xunknown2 *)(iVar20 + 0x6ee);
        xStack00000000000000bc = *(xunknown2 *)(iVar20 + 0x6f0);
      }
      else {
        uVar3 = *(uint2 *)(iVar20 + 0x6e2);
        xStack00000000000000bc = *(xunknown2 *)(iVar20 + 0x6ec);
        if (uVar3 < uVar6) {
          uVar8 = (uint4)uVar2;
          uVar7 = (uint4)uVar3;
          xStack00000000000000b8 = xStack00000000000000bc;
          xStack00000000000000bc = *(xunknown2 *)(iVar20 + 0x6ee);
        }
        else {
          uVar7 = (uint4)*(uint2 *)(iVar20 + 0x6e0);
          xStack00000000000000b8 = *(xunknown2 *)(iVar20 + 0x6ea);
          uVar8 = (uint4)uVar3;
        }
      }
    }
    piStack00000000000000a0 = (int2 *)CONCAT44(piStack00000000000000a0._4_4_,uVar8);
    uStack00000000000000b4 = func_0x00011ce6b300(uVar7);
    xVar9 = func_0x00011ce6b300((uint8)piStack00000000000000a0 & 0xffffffff);
    xVar10 = func_0x00011ce6b300(xStack00000000000000b8);
    piStack00000000000000a0 = (int2 *)CONCAT44(piStack00000000000000a0._4_4_,xVar10);
    xVar10 = func_0x00011ce6b300(xStack00000000000000bc);
    xVar9 = func_0x00011cf04910(uStack00000000000000b4,xVar9,(uint8)piStack00000000000000a0 & 0xffffffff,xVar10,
                                uStack0000000000000098 & 0xffffffff);
    _iStack00000000000000f8 = CONCAT44(xVar9,iVar16);
    in_stack_00000100 = 0;
    if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce70c18,xRam000000011ce70c70,0x4e0,uStack0000000000000098 & 0xffffffff,xVar9,
                          iVar16);
      if (iStack00000000000000f8 == 0) goto code_r0x00011ce6fb28;
    }
    uVar7 = func_0x00011cf04910((int8)*(int2 *)(*(int8 *)(unaff_x24 + 0xc20) + 0x828),
                                (int8)*(int2 *)(*(int8 *)(unaff_x24 + 0xc20) + 0x82a),0x10000,0x4000,(int8)*unaff_x22)
    ;
    _iStack00000000000000f8 =
         CONCAT44(uStack00000000000000fc,
                  (int4)((_iStack00000000000000f8 & 0xffffffff) * (uint8)uVar7 + 0x8000 >> 0x10));
    if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce70c80,xRam000000011ce70c78,0x50d,(int8)*unaff_x22,uVar7);
    }
    if (uStack000000000000012c < uStack00000000000000fc) {
      uVar7 = func_0x00011cf04910(0,0xd0000,0x10000,0x8000,uStack00000000000000fc - uStack000000000000012c);
      _iStack00000000000000f8 =
           CONCAT44(uStack00000000000000fc,
                    (int4)((_iStack00000000000000f8 & 0xffffffff) * (uint8)uVar7 + 0x8000 >> 0x10));
      if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce70c18,xRam000000011ce70c78,0x516,uStack000000000000012c,uVar7);
      }
    }
    if ((iStack0000000000000128 != 0) &&
       (func_0x00011ce6b990(unaff_x21 + 0x58,unaff_x22 + 0xc,&xStack0000000000000140),
       (uint4)xStack0000000000000140 < uStack000000000000012c)) {
      xVar9 = func_0x00011cf04910(0x71c,0xe39,0x10000,0x4000,iStack0000000000000128);
      uVar7 = func_0x00011cf04910(0x960000,0xc80000,0x10000,xVar9,
                                  uStack000000000000012c - (uint4)xStack0000000000000140);
      _iStack00000000000000f8 =
           CONCAT44(uStack00000000000000fc,
                    (int4)((_iStack00000000000000f8 & 0xffffffff) * (uint8)uVar7 + 0x8000 >> 0x10));
      if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce70c88,xRam000000011ce70c78,0x52f,(uint4)xStack0000000000000140,
                            uStack000000000000012c,uVar7);
      }
    }
  }
code_r0x00011ce6fb28:
  *(int4 *)(unaff_x19 + 0xb4) = iStack00000000000000f8;
  *(uint4 *)(unaff_x19 + 0xb8) = uStack00000000000000fc;
  *(xunknown4 *)(unaff_x19 + 0xbc) = in_stack_00000100;
  func_0x00011ce6e790();
  *(xunknown4 *)(unaff_x19 + 0x140) = unaff_x27[1];
  *(xunknown4 *)(unaff_x19 + 0x144) = *(xunknown4 *)(unaff_x25 + 4);
  if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70c90,xRam000000011ce70c10,0x8a1,uStack00000000000000fc,in_stack_00000100,
                        _iStack00000000000000f8 & 0xffffffff,unaff_x27[1],unaff_x27[2]);
  }
  _xStack0000000000000108 = *(uint8 *)(unaff_x26 + 0xc28);
  iVar4 = *unaff_x22;
  iVar20 = *(int8 *)(unaff_x24 + 0xc20);
  in_stack_00000110 = 0;
  iVar16 = (int4)iVar4;
  if (iVar4 < *(int2 *)(iVar20 + 0x806)) {
    uVar7 = *(uint4 *)(unaff_x21 + 0x7c);
    uVar8 = func_0x00011cf04910((int8)*(int2 *)(iVar20 + 0x804),(int8)*(int2 *)(iVar20 + 0x806),0x10000,0,iVar16);
    uVar14 = (uint8)uVar8;
    if (uVar7 == 0) {
code_r0x00011ce70130:
      uVar12 = _xStack0000000000000108 & 0xffffffff;
    }
    else {
      uStack0000000000000098 = CONCAT44(uStack0000000000000098._4_4_,uVar8);
      _xStack0000000000000108 = CONCAT44(xStack000000000000010c,(int4)(uVar7 * uVar14 + 0x8000 >> 0x10) + 2U >> 2);
      xVar9 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce70c20 + 0x61c));
      uVar14 = uStack0000000000000098 & 0xffffffff;
      uVar12 = _xStack0000000000000108 & 0xffffffff;
      _xStack0000000000000108 = CONCAT44(xVar9,xStack0000000000000108);
      in_stack_00000110 = 0;
    }
code_r0x00011ce70134:
    iVar16 = (int4)uVar12;
    if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      iVar4 = *unaff_x22;
code_r0x00011ce708f8:
      func_0x00011d130240(xRam000000011ce70ca0,xRam000000011ce70c98,0x579,(int8)iVar4,uVar14,xStack000000000000010c,
                          uVar12);
      iVar16 = (int4)_xStack0000000000000108;
    }
    if (iVar16 != 0) {
      uVar7 = func_0x00011cf04910(0xe39,0x1c72,0x10000,0,iStack0000000000000128);
      _xStack0000000000000108 =
           CONCAT44(xStack000000000000010c,
                    (int4)((_xStack0000000000000108 & 0xffffffff) * (uint8)uVar7 + 0x8000 >> 0x10));
      if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
        func_0x00011d130240(xRam000000011ce70c48,xRam000000011ce70ca8,0x59d,uVar7);
      }
    }
  }
  else {
    if (*(int2 *)(iVar20 + 0x816) < iVar16) {
      uVar7 = *(int4 *)(unaff_x21 + 0x7c) + *(int4 *)(unaff_x21 + 0x84);
      uVar12 = func_0x00011cf04910((int8)*(int2 *)(iVar20 + 0x816),(int8)*(int2 *)(iVar20 + 0x818),0,0x10000,iVar16);
      uVar14 = uVar12 & 0xffffffff;
      if (uVar7 == 0) goto code_r0x00011ce70130;
      uVar7 = (int4)((uint8)uVar7 * (uVar12 & 0xffffffff) + 0x8000 >> 0x10) + 2U >> 2;
      uVar12 = (uint8)uVar7;
      _xStack0000000000000108 = CONCAT44(0xc80000,uVar7);
      in_stack_00000110 = 0;
      goto code_r0x00011ce70134;
    }
    if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      uVar12 = 0;
      uVar14 = 0;
      goto code_r0x00011ce708f8;
    }
  }
  *(xunknown4 *)(unaff_x19 + 0xc0) = xStack0000000000000108;
  *(xunknown4 *)(unaff_x19 + 0xc4) = xStack000000000000010c;
  *(xunknown4 *)(unaff_x19 + 200) = in_stack_00000110;
  func_0x00011ce6e790();
  *(xunknown4 *)(unaff_x19 + 0x148) = unaff_x27[1];
  *(xunknown4 *)(unaff_x19 + 0x14c) = *(xunknown4 *)(unaff_x25 + 4);
  if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70cb0,xRam000000011ce70c10,0x8b4,xStack000000000000010c,in_stack_00000110,
                        _xStack0000000000000108 & 0xffffffff,unaff_x27[1],unaff_x27[2]);
  }
  xStack0000000000000118 = *(uint8 *)(unaff_x26 + 0xc28);
  in_stack_00000120 = 0;
  uVar14 = func_0x00011cf04910((int8)*(int2 *)(*(int8 *)(unaff_x24 + 0xc20) + 0x810),
                               (int8)*(int2 *)(*(int8 *)(unaff_x24 + 0xc20) + 0x812),0x10000,0,(int8)*unaff_x22);
  xStack0000000000000130._4_4_ = (uint4)((uint8)*(uint4 *)(unaff_x21 + 0x5c) * (uVar14 & 0xffffffff) + 0x8000 >> 0x10)
  ;
  if ((xStack0000000000000130._4_4_ == 0) ||
     (func_0x00011ce6b9a0(unaff_x21 + 0x60,unaff_x22 + 0xc,&xStack00000000000000d0),
     (uint4)xStack00000000000000d0 < 0x500001)) {
code_r0x00011ce6fc60:
  }
  else {
    in_stack_00000138 = (uint4)xStack00000000000000d0 - 0x500000;
    xStack000000000000013c = (xunknown4)((uint8)((int8)xStack00000000000000d0._4_4_ * 0xc000 + 0x8000) >> 0x10);
    if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce70cc0,xRam000000011ce70cb8,0x63a);
    }
    uVar14 = (uint8)xStack0000000000000130._4_4_ * (uint8)*(uint4 *)(unaff_x21 + 0x98) + 0x8000;
    xStack0000000000000130._4_4_ = (xStack0000000000000130._4_4_ - (int4)(uVar14 >> 0x10)) * 2;
    xStack0000000000000140._0_4_ =
         (uint4)((uVar14 >> 0x10 & 0xffffffff) * (uint8)uStack000000000000015c + 0x8000 >> 0x10);
    xStack0000000000000140._4_4_ = (uint4)xStack00000000000000d0;
    in_stack_00000148 = xStack00000000000000d0._4_4_;
    func_0x00011ce6e790((int8)&xStack0000000000000130 + 4,&xStack0000000000000140,pxStack0000000000000090);
    if (**(char **)(unaff_x20 + 0xc00) == '\0') goto code_r0x00011ce6fc60;
    if ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0) {
      func_0x00011d130240(xRam000000011ce70cc8,xRam000000011ce70cb8,0x657,in_stack_00000138,xStack000000000000013c,
                          xStack0000000000000130._4_4_,xStack0000000000000140._4_4_,in_stack_00000148);
    }
  }
  if (((int4)xStack0000000000000118 != 0) && (iStack0000000000000128 != 0)) {
    uVar14 = func_0x00011cf04910(0xfff80000,0x100000,0x10000,0x4000,
                                 xStack0000000000000118._4_4_ - uStack000000000000012c);
    xStack0000000000000118 =
         CONCAT44(xStack0000000000000118._4_4_,
                  (int4)((xStack0000000000000118 & 0xffffffff) * (uVar14 & 0xffffffff) + 0x8000 >> 0x10));
  }
  *(int4 *)(unaff_x19 + 0xcc) = (int4)xStack0000000000000118;
  *(int4 *)(unaff_x19 + 0xd0) = xStack0000000000000118._4_4_;
  *(xunknown4 *)(unaff_x19 + 0xd4) = in_stack_00000120;
  func_0x00011ce6e790();
  *(xunknown4 *)(unaff_x19 + 0x150) = unaff_x27[1];
  *(xunknown4 *)(unaff_x19 + 0x154) = *(xunknown4 *)(unaff_x25 + 4);
  if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70cd0,xRam000000011ce70c10,0x8c7,xStack0000000000000118._4_4_,in_stack_00000120
                        ,xStack0000000000000118 & 0xffffffff,unaff_x27[1],unaff_x27[2]);
  }
  if (*(int4 *)(unaff_x22 + 10) == 3) {
    func_0x00011ce6f630();
    pcVar19 = *(char **)(unaff_x20 + 0xc00);
    if (*pcVar19 != '\0') {
      if ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0) {
        func_0x00011d130240(xRam000000011ce70c18,xRam000000011ce70c10,0x8d5,unaff_x27[1],unaff_x27[2],*unaff_x27);
        cVar1 = *pcVar19;
        goto code_r0x00011ce6fd10;
      }
      *(xunknown4 *)(unaff_x19 + 0xe4) = unaff_x27[1];
      *(xunknown4 *)(unaff_x19 + 0xe8) = *(xunknown4 *)(unaff_x25 + 4);
      goto code_r0x00011ce6fd28;
    }
    *(xunknown4 *)(unaff_x19 + 0xe4) = unaff_x27[1];
    *(xunknown4 *)(unaff_x19 + 0xe8) = *(xunknown4 *)(unaff_x25 + 4);
    uVar14 = (uint8)*unaff_x22;
  }
  else {
    cVar1 = **(char **)(unaff_x20 + 0xc00);
code_r0x00011ce6fd10:
    *(xunknown4 *)(unaff_x19 + 0xe4) = unaff_x27[1];
    *(xunknown4 *)(unaff_x19 + 0xe8) = *(xunknown4 *)(unaff_x25 + 4);
    if (cVar1 != '\0') {
code_r0x00011ce6fd28:
      uVar14 = (uint8)*unaff_x22;
      if ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) == 0) goto code_r0x00011ce6fd38;
      func_0x00011d130240(xRam000000011ce70cd8,xRam000000011ce70c10,0x8e2,uVar14,unaff_x27[1],
                          *(xunknown2 *)(unaff_x21 + 0x8c),*(xunknown2 *)(unaff_x21 + 0x8e),in_stack_000000c8._4_2_);
    }
    uVar14 = (uint8)*unaff_x22;
  }
code_r0x00011ce6fd38:
  if ((((int4)uVar14 < (int4)*(int2 *)(*(int8 *)(unaff_x24 + 0xc20) + 0x81a)) || ((uint4)unaff_x27[1] < 0xc80001)) &&
     (*(int4 *)(unaff_x22 + 10) == 3)) {
    return;
  }
  uVar6 = *(uint2 *)(*(int8 *)(unaff_x24 + 0xc20) + 0x780);
  if (((int4)((int4)(int2)*(uint2 *)(unaff_x21 + 0x8c) - (uint4)uVar6) <= (int4)(uint4)in_stack_000000c8._4_2_) &&
     ((uint4)in_stack_000000c8._4_2_ <= (uint4)*(uint2 *)(unaff_x21 + 0x8c) + (uint4)uVar6)) {
    if (((int4)((int4)(int2)*(uint2 *)(unaff_x21 + 0x8e) - (uint4)uVar6) <= (int4)(uint4)in_stack_000000c8._6_2_) &&
       ((uint4)in_stack_000000c8._6_2_ <= (uint4)*(uint2 *)(unaff_x21 + 0x8e) + (uint4)uVar6)) {
      *(uint2 *)(unaff_x23 + 2) = *(uint2 *)(unaff_x23 + 2) | 0x100;
      return;
    }
  }
  uVar14 = func_0x00011cf04910(0xa80,0xb80,0,0x10000,uVar14 & 0xffffffff);
  uVar14 = uVar14 & 0xffffffff;
  if ((uint4)unaff_x27[1] < 0x9ebaed) {
    uVar12 = func_0x00011cf04910(0x88fc7e,0x855555,0x10000,0);
    uVar12 = uVar12 & 0xffffffff;
    uVar17 = uVar14 * uVar12 + 0x8000;
    xVar10 = (xunknown4)(uVar17 >> 0x10);
    uVar17 = uVar17 >> 0x10 & 0xffffffff;
    xVar9 = unaff_x27[1];
    iVar16 = unaff_x27[2];
    if (iVar16 < 1) goto code_r0x00011ce70350;
code_r0x00011ce6fe10:
    uVar13 = func_0x00011cf04910(0x1ec0,0x3340,0x1ec0,0);
    uVar13 = uVar13 & 0xffffffff;
    iVar15 = unaff_x27[2];
    iVar16 = iVar15 - (int4)(uVar13 * uVar17 + 0x8000 >> 0x10);
    if (iVar16 < 0) {
      iVar18 = 0;
    }
    else {
      if (0x1fff < iVar16) {
code_r0x00011ce7039c:
        iVar18 = iVar15;
        goto code_r0x00011ce6fe74;
      }
code_r0x00011ce6fe50:
      iVar18 = iVar16;
    }
  }
  else {
    uVar12 = func_0x00011cf04910(0xd05555,0xc80000,0,0x10000);
    uVar12 = uVar12 & 0xffffffff;
    uVar17 = uVar14 * uVar12 + 0x8000;
    xVar10 = (xunknown4)(uVar17 >> 0x10);
    uVar17 = uVar17 >> 0x10 & 0xffffffff;
    xVar9 = unaff_x27[1];
    iVar16 = unaff_x27[2];
    if (0 < iVar16) goto code_r0x00011ce6fe10;
code_r0x00011ce70350:
    uVar13 = func_0x00011cf04910(0x1ec0,0x3340,0x1ec0,0,-iVar16);
    uVar13 = uVar13 & 0xffffffff;
    iVar18 = 0;
    iVar15 = unaff_x27[2];
    iVar16 = iVar15 + (int4)(uVar13 * uVar17 + 0x8000 >> 0x10);
    if (iVar16 < 1) {
      if (iVar16 < -0x1fff) goto code_r0x00011ce7039c;
      goto code_r0x00011ce6fe50;
    }
  }
  if (iVar18 != iVar15) {
    uVar6 = *(uint2 *)(unaff_x23 + 2) | 0x400;
    if (iVar15 < 1) {
      uVar6 = *(uint2 *)(unaff_x23 + 2) | 0x200;
    }
    *(uint2 *)(unaff_x23 + 2) = uVar6;
  }
code_r0x00011ce6fe74:
  xVar11 = unaff_x27[1];
  if ((**(char **)(unaff_x20 + 0xc00) != '\0') && ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce70ce8,xRam000000011ce70ce0,0x818,uVar12,uVar14,xVar11,unaff_x27[2],uVar13);
    xVar11 = unaff_x27[1];
  }
  xVar5 = func_0x00011ce6b3a0(xVar11);
  *(xunknown2 *)(unaff_x23 + 0x151c) = xVar5;
  *(xunknown4 *)(unaff_x23 + 0x1520) = unaff_x27[2];
  *(int4 *)(unaff_x23 + 0x1524) = iVar18;
  *(int4 *)(unaff_x23 + 0x1528) = (int4)uVar13;
  *(xunknown4 *)(unaff_x23 + 0x152c) = xVar10;
  cVar1 = **(char **)(unaff_x20 + 0xc00);
  unaff_x27[1] = xVar9;
  unaff_x27[2] = iVar18;
  if ((cVar1 == '\0') || ((*(uint2 *)(iRam000000011ce70c08 + 2) >> 7 & 1) == 0)) {
    return;
  }
  func_0x00011d130240(xRam000000011ce70cf0,xRam000000011ce70c10,0x8f1,xVar9,iVar18);
  return;
}
