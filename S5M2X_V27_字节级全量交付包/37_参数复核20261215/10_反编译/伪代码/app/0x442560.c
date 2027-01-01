
void F_442560(void)

{
  uint2 uVar1;
  xunknown2 xVar2;
  int4 iVar3;
  uint2 uVar4;
  int2 iVar5;
  int2 iVar6;
  int4 iVar7;
  uint4 uVar8;
  uint4 uVar9;
  xunknown4 xVar10;
  xunknown4 xVar11;
  int2 *piVar12;
  uint8 uVar13;
  uint4 uVar14;
  int4 iVar15;
  int2 *piVar16;
  xunknown8 xVar17;
  xunknown8 xVar18;
  int8 iVar19;
  uint2 *unaff_x19;
  int4 *unaff_x20;
  int8 unaff_x21;
  int4 iVar20;
  uint8 uVar21;
  int8 unaff_x22;
  int8 unaff_x23;
  int8 unaff_x24;
  int8 unaff_x25;
  int4 iVar22;
  int8 unaff_x27;
  int4 iVar23;
  int4 in_stack_00000080;
  uint4 uStack0000000000000084;
  int4 iStack0000000000000098;
  xunknown2 xStack00000000000000d8;
  uint2 uStack00000000000000da;
  uint2 uStack00000000000000dc;
  uint2 uStack00000000000000de;
  uint2 uStack00000000000000e0;
  uint2 uStack00000000000000e2;
  int4 iStack00000000000000e4;
  xunknown4 xStack00000000000000f0;
  xunknown4 xStack00000000000000f4;
  xunknown8 in_stack_00000108;
  
  uVar14 = _uStack00000000000000e0;
  uStack0000000000000084 = _uStack00000000000000e0;
  uVar9 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x692));
  if (uVar9 < uStack0000000000000084) {
    uStack0000000000000084 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x690));
    xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x692));
    iStack0000000000000098 = func_0x00011cf04910(uStack0000000000000084,xVar10,0x10000,0x4ccd,_uStack00000000000000e0)
    ;
    uStack0000000000000084 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x690));
    xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x692));
    xVar18 = 0x3333;
    xVar17 = 0xcccd;
  }
  else {
    uStack0000000000000084 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x692));
    xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x694));
    iStack0000000000000098 = func_0x00011cf04910(uStack0000000000000084,xVar10,0x4ccd,0,_uStack00000000000000e0);
    uStack0000000000000084 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x692));
    xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iRam000000011ce78780 + 0x694));
    xVar18 = 0;
    xVar17 = 0x3333;
  }
  xVar10 = func_0x00011cf04910(uStack0000000000000084,xVar10,xVar17,xVar18,_uStack00000000000000e0);
  iVar7 = -iStack00000000000000e4;
  if (-1 < _uStack00000000000000e0) {
    iVar7 = iStack00000000000000e4;
  }
  xVar11 = func_0x00011cf04910(iStack0000000000000098,xVar10,0,0x10000,iVar7);
  uStack0000000000000084 = func_0x00011cf04910(0,0x10000,_uStack00000000000000e0,in_stack_00000080,xVar11);
  if ((**(char **)(unaff_x23 + 0x788) != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce787f8,xRam000000011ce787f0,0x286,iStack0000000000000098,xVar10,xVar11,
                        _uStack00000000000000e0,iStack00000000000000e4);
  }
  iVar19 = *(int8 *)(unaff_x22 + 0x780);
  in_stack_00000080 = (int4)*(int2 *)(iVar19 + 0x82c);
  if (*(int2 *)(iVar19 + 0x408) == 0) {
    iVar6 = *(int2 *)(iVar19 + 0x82e);
  }
  else {
    iVar5 = func_0x00011cf04910(0,0x10000,in_stack_00000080,(int8)*(int2 *)(iVar19 + 0x830),
                                *(xunknown4 *)(unaff_x27 + 0x94));
    iVar6 = func_0x00011cf04910(0,0x10000,(int8)*(int2 *)(iRam000000011ce78780 + 0x82e),
                                (int8)*(int2 *)(iRam000000011ce78780 + 0x832),*(xunknown4 *)(unaff_x27 + 0x94));
    in_stack_00000080 = (int4)iVar5;
  }
  iStack0000000000000098 = (int4)iVar6;
  xVar10 = func_0x00011ce6b300(*(xunknown2 *)(*(int8 *)(unaff_x22 + 0x780) + 0x60c));
  xStack00000000000000f0 =
       func_0x00011cf04910(in_stack_00000080,iStack0000000000000098,uStack0000000000000084,xVar10,
                           (int8)(int2)unaff_x20[1]);
  xStack00000000000000f4 =
       func_0x00011cf04910((int8)*(int2 *)(iRam000000011ce78780 + 0x82c),(int8)*(int2 *)(iRam000000011ce78780 + 0x82e)
                           ,iStack00000000000000e4,0,(int8)(int2)unaff_x20[1]);
  if ((**(char **)(unaff_x23 + 0x788) != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce78808,xRam000000011ce78800,0x2bd,*(xunknown4 *)(unaff_x27 + 0x94),
                        in_stack_00000080,iStack0000000000000098,xStack00000000000000f0,xStack00000000000000f4);
  }
  if (_uStack00000000000000e0 == xStack00000000000000f0) {
    uStack00000000000000dc = *unaff_x19;
    uStack00000000000000de = unaff_x19[1];
  }
  else {
    func_0x00011ce6b9b0(&xStack00000000000000f0);
  }
  uVar4 = *(uint2 *)(*(int8 *)(unaff_x22 + 0x780) + 0x32c);
  if (uStack00000000000000dc < uVar4) {
    uVar4 = uStack00000000000000dc;
  }
  uVar1 = *(uint2 *)(*(int8 *)(unaff_x22 + 0x780) + 0x32e);
  if (uStack00000000000000de < uVar1) {
    uVar1 = uStack00000000000000de;
  }
  _xStack00000000000000d8 = CONCAT22(uVar1,uVar4);
  *(xunknown4 *)(unaff_x21 + 0x1640) = _xStack00000000000000d8;
  iVar19 = *(int8 *)(unaff_x22 + 0x780);
  if (*unaff_x20 == 5) {
    iVar6 = *(int2 *)(iVar19 + 0x812);
    uStack0000000000000084 = (uint4)*(int2 *)(iVar19 + 0x81a);
    in_stack_00000080 = func_0x00011ce6b300(*(xunknown2 *)(iVar19 + 0x62c));
    xVar2 = *(xunknown2 *)(iVar19 + 0x616);
  }
  else {
    if (*unaff_x20 != 8) {
      uStack0000000000000084 = func_0x00011ce6b240(*(xunknown2 *)(iVar19 + 0x706));
      xVar10 = func_0x00011ce6b300(*(xunknown2 *)(iVar19 + 0x624));
      xVar11 = func_0x00011ce6b300(*(xunknown2 *)(iVar19 + 0x616));
      uVar9 = func_0x00011ce6b0c0((int8)*(int2 *)(iVar19 + 0x812),(int8)*(int2 *)(iVar19 + 0x814),
                                  (int8)*(int2 *)(iVar19 + 0x818),(int8)*(int2 *)(iVar19 + 0x81a),
                                  uStack0000000000000084,xVar10,xVar11,(int8)(int2)unaff_x20[1]);
      if ((*unaff_x20 == 4) && (uVar8 = func_0x00011ce6b300(*(xunknown2 *)(iVar19 + 0x620)), uVar9 <= uVar8)) {
        uVar9 = func_0x00011ce6b300(*(xunknown2 *)(iVar19 + 0x620));
      }
      goto code_r0x00011ce77578;
    }
    iVar6 = *(int2 *)(iVar19 + 0x812);
    uStack0000000000000084 = (uint4)*(int2 *)(iVar19 + 0x81c);
    in_stack_00000080 = func_0x00011ce6b300(*(xunknown2 *)(iVar19 + 0x628));
    xVar2 = *(xunknown2 *)(iVar19 + 0x61a);
  }
  iStack0000000000000098 = (int4)iVar6;
  xVar10 = func_0x00011ce6b300(xVar2);
  uVar9 = func_0x00011cf04910(iStack0000000000000098,uStack0000000000000084,in_stack_00000080,xVar10,
                              (int8)(int2)unaff_x20[1]);
code_r0x00011ce77578:
  func_0x00011ce6b480(uVar9);
  if (uStack00000000000000e0 <= uVar4) {
    uVar4 = uStack00000000000000e0 - 4;
    _xStack00000000000000d8 = CONCAT22(uVar1,uStack00000000000000e0 - 4);
    *(uint2 *)(unaff_x21 + 4) = *(uint2 *)(unaff_x21 + 4) | 1;
  }
  uVar1 = uStack00000000000000da;
  if (uStack00000000000000e2 <= uStack00000000000000da) {
    uVar1 = uStack00000000000000e2 - 4;
    _xStack00000000000000d8 = CONCAT22(uVar1,xStack00000000000000d8);
    *(uint2 *)(unaff_x21 + 4) = *(uint2 *)(unaff_x21 + 4) | 1;
  }
  if (*unaff_x19 < uVar4) {
    *unaff_x19 = uVar4;
    *(uint2 *)(unaff_x21 + 4) = *(uint2 *)(unaff_x21 + 4) | 0x100;
  }
  else if (uStack00000000000000e0 < *unaff_x19) {
    *unaff_x19 = uStack00000000000000e0;
    *(uint2 *)(unaff_x21 + 4) = *(uint2 *)(unaff_x21 + 4) | 0x400;
  }
  if (unaff_x19[1] < uVar1) {
    unaff_x19[1] = uVar1;
    *(uint2 *)(unaff_x21 + 4) = *(uint2 *)(unaff_x21 + 4) | 0x200;
  }
  else if (uStack00000000000000e2 < unaff_x19[1]) {
    unaff_x19[1] = uStack00000000000000e2;
    *(uint2 *)(unaff_x21 + 4) = *(uint2 *)(unaff_x21 + 4) | 0x800;
  }
  if ((**(char **)(unaff_x23 + 0x788) != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce78818,xRam000000011ce78810,0x3ef,(int8)(int2)unaff_x20[1],
                        *(xunknown2 *)((int8)unaff_x20 + 0x16));
  }
  iVar19 = *(int8 *)(unaff_x22 + 0x780);
  *(xunknown4 *)(unaff_x21 + 0x1634) = _xStack00000000000000d8;
  *(uint4 *)(unaff_x21 + 0x1638) = uVar14;
  piVar12 = *(int2 **)(unaff_x25 + 0x7e8);
  piVar16 = (int2 *)&xStack00000000000000f0;
  do {
    *piVar16 = *piVar12 - piVar12[0x30];
    piVar12 = piVar12 + 1;
    piVar16 = piVar16 + 1;
  } while ((int2 *)(iVar19 + 0x220) != piVar12);
  uVar13 = func_0x00011ce6b1a0(unaff_x19[1]);
  iVar19 = (uVar13 & 0xff) * 2;
  uVar14 = (uint4)uVar13 & 0xff;
  iVar7 = func_0x00011cf04a10(*(xunknown2 *)(*(int8 *)(unaff_x24 + 0x7e0) + iVar19),
                              *(xunknown2 *)(iRam000000011ce78820 + iVar19),
                              *(int2 *)((int8)&xStack00000000000000f0 + (uint8)uVar14 * 2),
                              *(int2 *)((int8)&xStack00000000000000f0 + (uint8)(uVar14 + 1) * 2),unaff_x19[1]);
  uVar14 = (uint4)*unaff_x19;
  if ((**(char **)(unaff_x23 + 0x788) != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce78830,xRam000000011ce78828,0x468,*unaff_x19,iVar7);
    uVar14 = (uint4)*unaff_x19;
  }
  if (iVar7 <= (int4)uVar14) {
    return;
  }
  iVar7 = unaff_x20[7];
  iVar3 = uVar14 - (int4)((uint8)((int8)iVar7 * (int8)(int4)(uint4)unaff_x19[1] + 0x8000) >> 0x10);
  uVar4 = *(uint2 *)(*(int8 *)(unaff_x22 + 0x780) + 0x220);
  iVar22 = (xStack00000000000000f0 & 0xffff) -
           (int4)((uint8)((int8)iVar7 * (int8)(int4)(uint4)uVar4 + 0x8000) >> 0x10);
  if (iVar3 < iVar22) {
    unaff_x19[1] = uVar4;
    *unaff_x19 = (uint2)xStack00000000000000f0;
  }
  else {
    uVar4 = *(uint2 *)(*(int8 *)(unaff_x22 + 0x780) + 0x23e);
    iVar15 = (uint4)in_stack_00000108._6_2_ - (int4)((uint8)((int8)iVar7 * (int8)(int4)(uint4)uVar4 + 0x8000) >> 0x10)
    ;
    if (iVar15 < iVar3) {
      unaff_x19[1] = uVar4;
      *unaff_x19 = in_stack_00000108._6_2_;
    }
    else {
      uVar13 = 0xf;
      uVar21 = 0;
      while( true ) {
        iVar20 = (int4)uVar21;
        if ((uint4)uVar13 <= iVar20 + 1U) break;
        uVar14 = iVar20 + (uint4)uVar13 >> 1;
        iVar23 = (uint4)*(uint2 *)((int8)&xStack00000000000000f0 + (uint8)(uVar14 << 1)) -
                 (int4)((uint8)((int8)iVar7 *
                                (int8)(int4)(uint4)*(uint2 *)((uint8)(uVar14 << 1) + *(int8 *)(unaff_x24 + 0x7e0)) +
                               0x8000) >> 0x10);
        if (iVar23 < iVar3) {
        }
        else {
          while( true ) {
            uVar13 = (uint8)uVar14;
            iVar15 = iVar23;
            if (uVar14 <= iVar20 + 1U) goto code_r0x00011ce77e00;
            uVar14 = uVar14 + iVar20 >> 1;
            iVar23 = (uint4)*(uint2 *)((int8)&xStack00000000000000f0 + (uint8)(uVar14 << 1)) -
                     (int4)((uint8)((int8)iVar7 *
                                    (int8)(int4)(uint4)*(uint2 *)((uint8)(uVar14 << 1) + *(int8 *)(unaff_x24 + 0x7e0))
                                   + 0x8000) >> 0x10);
            if (iVar23 < iVar3) break;
          }
        }
        iVar22 = iVar23;
        uVar21 = (uint8)uVar14;
      }
code_r0x00011ce77e00:
      uVar4 = func_0x00011cf04910(iVar22,iVar15,*(xunknown2 *)(*(int8 *)(unaff_x24 + 0x7e0) + uVar21 * 2),
                                  *(xunknown2 *)(*(int8 *)(unaff_x24 + 0x7e0) + uVar13 * 2),iVar3);
      unaff_x19[1] = uVar4;
      uVar4 = func_0x00011cf04910(iVar22,iVar15,*(int2 *)((int8)&xStack00000000000000f0 + uVar21 * 2),
                                  *(int2 *)((int8)&xStack00000000000000f0 + uVar13 * 2),iVar3);
      *unaff_x19 = uVar4;
    }
  }
  if ((**(char **)(unaff_x23 + 0x788) != '\0') && ((*(uint2 *)(iRam000000011ce78790 + 2) >> 8 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce78830,xRam000000011ce78828,0x471,unaff_x19[1],*unaff_x19);
  }
  *(uint2 *)(unaff_x21 + 2) = *(uint2 *)(unaff_x21 + 2) | 0x1000;
  return;
}
