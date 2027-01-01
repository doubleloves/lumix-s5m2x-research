
xunknown4 F_389AA0(int4 param_1,uint8 param_2)

{
  bool bVar1;
  uint1 uVar2;
  uint2 uVar3;
  xunknown1 xVar4;
  char cVar5;
  uint4 uVar6;
  int4 iVar7;
  uint4 uVar8;
  xunknown4 xVar9;
  int4 *piVar10;
  xunknown8 xVar11;
  uint1 uVar12;
  int8 unaff_x19;
  xunknown1 xVar13;
  int4 unaff_w20;
  int4 unaff_w21;
  int8 unaff_x22;
  int8 unaff_x23;
  int8 unaff_x24;
  int8 unaff_x25;
  int8 unaff_x26;
  int8 unaff_x27;
  int8 iVar14;
  
  iVar7 = *(int4 *)(iRam000000011cdbff50 + (param_2 & 0xff) * 4);
  if ((param_1 == 0) && (param_1 = iVar7, iVar7 == 0x7fffffff)) {
    *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x44) = 0x7fffffff;
    if (unaff_w20 == 0) goto code_r0x00011cdbf868;
code_r0x00011cdbfad0:
    func_0x00011cdbe310();
    func_0x00011cdbdd80();
    iVar14 = *(int8 *)(unaff_x19 + 0xef8);
    func_0x00011cdb4340(iVar14,xRam000000011cdbff58);
    if (*(uint4 *)(iVar14 + 0x78) == 6) {
      unaff_w21 = 0;
code_r0x00011cdbfdd8:
      cVar5 = func_0x00011cdba1f0();
      if (cVar5 == '\0') {
        unaff_w21 = 0;
        *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x54) = 0;
      }
    }
    else {
      *(xunknown1 *)(iVar14 + 0xb4) = 0;
      if (1 < *(uint4 *)(iVar14 + 0x78)) goto code_r0x00011cdbfdd8;
    }
    if (unaff_x22 != 0) {
      *piRam000000011cdbff40 = *(xunknown4 *)(unaff_x22 + 0xac);
    }
    bVar1 = false;
    if (*(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xa4) == 1) {
      bVar1 = 1 < *(uint4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x78);
    }
    func_0x00011cda7750(0);
    if (((*(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xb8) == 6) ||
        (*(char *)(*(int8 *)(unaff_x24 + 0xf20) + 0xaa0) == '\b')) || (cVar5 = func_0x00011cdba1f0(), cVar5 != '\0'))
    {
      *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xd4) = *(xunknown4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec);
    }
    else {
      iVar7 = *(int4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec);
      if (bVar1) {
        if ((uint4)*(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5c2a) <
            (uint4)(iVar7 - *(int4 *)(iRam000000011cdbfef8 + 0xd4))) {
          *(xunknown8 *)(iRam000000011cdbfef8 + 0x98) = xRam000000011cdbff60;
        }
      }
      else {
        *(int4 *)(iRam000000011cdbfef8 + 0xd4) = iVar7;
      }
    }
    iVar14 = *(int8 *)(unaff_x19 + 0xef8);
    if (*(char *)(iVar14 + 0x6d) == '\0') {
      *(xunknown1 *)(iVar14 + 0xb5) = 0;
      if (*(int4 *)(iVar14 + 0x98) == 6) goto code_r0x00011cdbfc68;
      *(xunknown1 *)(iVar14 + 0x6c) = 1;
      if (unaff_w21 != 0) goto code_r0x00011cdbfbb8;
    }
    else {
      *(xunknown1 *)(iVar14 + 0xb5) = 0;
      *(xunknown4 *)(iVar14 + 0x98) = 6;
code_r0x00011cdbfc68:
      *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x6c) = 1;
    }
    uVar2 = *(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xddc);
    unaff_w20 = 0;
    uVar12 = uVar2 & 1;
    if ((uVar2 & 1) == 0) {
      uVar6 = *(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xb8) - 4;
code_r0x00011cdbfc94:
      uVar12 = 0;
      if (uVar6 < 3) {
        *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) = *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) | 0x40;
      }
    }
code_r0x00011cdbfcb0:
    xVar13 = (xunknown1)unaff_w20;
    iVar14 = *(int8 *)(unaff_x19 + 0xef8);
    if (*(char *)(iVar14 + 0x88) == '\0') {
      if ((*(int4 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xca8) != 5) &&
         (*(char *)(*(int8 *)(unaff_x27 + 0xf48) + 0x10a) != '\x01')) {
        xVar11 = func_0x00011cdb40b0(*(xunknown8 *)(iVar14 + 0xc0));
        func_0x00011cdbd550(*(xunknown4 *)(iVar14 + 0xd0),*(xunknown4 *)(iVar14 + 0x80),*(xunknown1 *)(iVar14 + 0x7c),
                            *(xunknown4 *)(iVar14 + 0x78),*(xunknown2 *)(iVar14 + 0xbc),iVar14 + 0x70,xVar11,
                            xRam000000011cdbff58);
      }
code_r0x00011cdbfdcc:
      iVar7 = *(int4 *)(iVar14 + 0xb8);
code_r0x00011cdbf87c:
      xVar13 = (xunknown1)unaff_w20;
      xVar4 = xVar13;
      if (iVar7 == 6) goto code_r0x00011cdbfc10;
    }
    else {
      uVar6 = *(uint4 *)(iVar14 + 0x94);
      if ((int4)uVar6 < 0) goto code_r0x00011cdbfdcc;
      if ((uVar6 == 0) || (uVar6 < (uint4)(*(int4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec) - *piRam000000011cdbff68)))
      {
code_r0x00011cdbfd10:
        iVar14 = *(int8 *)(unaff_x19 + 0xef8);
        xVar11 = func_0x00011cdb40b0(*(xunknown8 *)(iVar14 + 0xc0));
        func_0x00011cdbd550(*(xunknown4 *)(iVar14 + 0xd0),*(xunknown4 *)(iVar14 + 0x80),*(xunknown1 *)(iVar14 + 0x7c),
                            *(xunknown4 *)(iVar14 + 0x78),*(xunknown2 *)(iVar14 + 0xbc),iVar14 + 0x70,xVar11,
                            xRam000000011cdbff58);
        func_0x00011cda88c0(0);
        *piRam000000011cdbff68 = *(int4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec);
        iVar7 = *(int4 *)(iVar14 + 0xb8);
        goto code_r0x00011cdbf87c;
      }
      iVar7 = *(int4 *)(iVar14 + 0xb8);
      if (iVar7 != 4) goto code_r0x00011cdbf87c;
      if (((uVar12 ^ 1) & *(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xd54)) != 0) goto code_r0x00011cdbfd10;
    }
  }
  else {
    uVar6 = func_0x00011cd8cac0(*(xunknown2 *)(*(int8 *)(unaff_x24 + 0xf20) + 0x144a));
    iVar7 = 0;
    if ((uVar6 & 0xffff) != 0) {
      iVar7 = (param_1 * 10000) / (int4)(uVar6 & 0xffff);
    }
    *(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x44) = iVar7;
    if (unaff_w20 != 0) goto code_r0x00011cdbfad0;
code_r0x00011cdbf868:
    piVar10 = *(int4 **)(unaff_x19 + 0xef8);
    if (*piVar10 == 0) {
      *(xunknown1 *)(piVar10 + 0x1b) = 0;
code_r0x00011cdbf878:
      iVar7 = piVar10[0x2e];
      goto code_r0x00011cdbf87c;
    }
    *(xunknown1 *)(piVar10 + 0x1b) = 0;
    if (unaff_w21 == 0) goto code_r0x00011cdbf878;
code_r0x00011cdbfbb8:
    uVar6 = (uint4)*(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5c06);
    if (uVar6 != 0) {
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xb0) = uVar6;
    }
    iVar14 = *(int8 *)(unaff_x19 + 0xef8);
    func_0x00011cdb90a0();
    uVar2 = *(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xddc);
    uVar12 = uVar2 & 1;
    if ((uVar2 & 1) != 0) {
      if (unaff_w20 == 0) {
        iVar7 = *(int4 *)(iVar14 + 0xb8);
        goto code_r0x00011cdbfc08;
      }
      goto code_r0x00011cdbfcb0;
    }
    iVar7 = *(int4 *)(iVar14 + 0xb8);
    uVar6 = iVar7 - 4;
    if (uVar6 < 2) {
      *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) = *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) | 0x20;
      if (unaff_w20 == 0) goto code_r0x00011cdbfc08;
      goto code_r0x00011cdbfc94;
    }
    if (unaff_w20 != 0) goto code_r0x00011cdbfc94;
code_r0x00011cdbfc08:
    xVar13 = 1;
    xVar4 = 1;
    if (iVar7 != 6) goto code_r0x00011cdbf884;
code_r0x00011cdbfc10:
    xVar13 = xVar4;
    func_0x00011cdb4120();
    func_0x00011cdb4c50(*(xunknown8 *)(unaff_x19 + 0xef8));
    uVar12 = *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6f8);
    *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6f8) =
         uVar12 & 0xfc | uVar12 & 1 | (*(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xddc) & 1) << 1;
    func_0x00011cda3320();
  }
code_r0x00011cdbf884:
  func_0x00011cdbf010();
  iVar14 = *(int8 *)(unaff_x19 + 0xef8);
  if (*(int4 *)(iVar14 + 0x78) == 6) {
    uVar6 = *(uint4 *)(iVar14 + 0xa0);
  }
  else {
    cVar5 = func_0x00011cdba1f0();
    uVar6 = 0;
    if ((((cVar5 == '\0') && (*(uint4 *)(iVar14 + 0x78) != 2)) && (uVar6 = 1, *(uint4 *)(iVar14 + 0x78) < 2)) &&
       (uVar6 = 0, *(int4 *)(iVar14 + 0x80) != 1)) {
      uVar6 = *(uint4 *)(iVar14 + 0xa4);
    }
  }
  uVar3 = *(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5ca6);
  if (uVar3 == 0) goto code_r0x00011cdbf8e0;
  uVar8 = (uint4)uVar3;
  if (uVar3 != 5) {
    if (uVar3 < 6) {
      if (uVar8 != 2) {
        if (uVar8 < 3) {
          if (uVar8 == 1) {
            uVar6 = 0;
          }
          goto code_r0x00011cdbf8e0;
        }
        if (uVar8 != 3) {
          if (uVar8 == 4) {
            uVar6 = 4;
          }
          goto code_r0x00011cdbf8e0;
        }
      }
    }
    else if (uVar3 != 7) {
      if (uVar3 < 7) {
        uVar6 = 6;
        goto code_r0x00011cdbf8e0;
      }
      if (uVar3 != 8) {
        if (uVar8 == 9) {
          uVar6 = 9;
        }
        goto code_r0x00011cdbf8e0;
      }
    }
  }
  uVar6 = uVar8;
code_r0x00011cdbf8e0:
  iVar14 = *(int8 *)(unaff_x19 + 0xef8);
  xVar9 = 0x12;
  *(uint4 *)(iVar14 + 0xa0) = uVar6;
  if ((*(char *)(iVar14 + 0x8a) != '\0') && (xVar9 = 0x12, *(char *)(iVar14 + 0xbe) != '\0')) {
    xVar9 = 4;
  }
  **(xunknown1 **)(unaff_x26 + 0xf38) = xVar13;
  *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xdc) = *(xunknown4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec);
  return xVar9;
}
