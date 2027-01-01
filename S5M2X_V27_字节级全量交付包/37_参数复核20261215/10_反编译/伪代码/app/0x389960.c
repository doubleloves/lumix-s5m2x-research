
xunknown4 F_389960(xunknown8 param_1,int4 param_2)

{
  bool bVar1;
  uint1 uVar2;
  uint2 uVar3;
  int4 iVar4;
  bool bVar5;
  char cVar6;
  uint4 uVar7;
  uint4 uVar8;
  xunknown4 xVar9;
  int4 *piVar10;
  xunknown8 xVar11;
  int8 iVar12;
  uint8 uVar13;
  int8 iVar14;
  uint1 uVar15;
  int8 unaff_x19;
  xunknown1 xVar16;
  int4 unaff_w20;
  int8 unaff_x22;
  int8 unaff_x23;
  int8 unaff_x24;
  int8 unaff_x25;
  int8 unaff_x26;
  int4 iVar17;
  
  if ((*(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x706) >> 2 & 1) != 0) {
    unaff_w20 = 1;
  }
  bVar5 = *(int8 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xc0) != 0;
  if (!bVar5) {
    unaff_w20 = 0;
  }
  if ((unaff_x22 != 0) && (*(int4 *)(unaff_x22 + 0xac) == *piRam000000011cdbff40)) {
    unaff_w20 = 0;
    bVar5 = param_2 != 5 && bVar5;
  }
  if ((**(uint1 **)(*(int8 *)(unaff_x23 + 0xf00) + 0x818) & 2) != 0) {
    bVar5 = false;
  }
  func_0x00011cd8b540();
  iVar12 = *(int8 *)(unaff_x19 + 0xef8);
  cVar6 = *(char *)(iVar12 + 0x89);
  if (cVar6 == '\0') {
    uVar15 = *(uint1 *)(iRam000000011cdbff48 + 0x249);
    if (uVar15 == 2) {
      *(xunknown4 *)(iVar12 + 0x60) = 0x30c;
    }
    else if (uVar15 < 3) {
      if (uVar15 != 1) goto code_r0x00011cdbfe84;
      *(xunknown4 *)(iVar12 + 0x60) = 0x410;
      cVar6 = '\x01';
    }
    else if (uVar15 == 4) {
      *(xunknown4 *)(iVar12 + 0x60) = 0x104;
    }
    else {
      if (uVar15 == 5) goto code_r0x00011cdbf6ec;
code_r0x00011cdbfe84:
      *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60) = 0x208;
    }
code_r0x00011cdbf7e0:
    uVar3 = *(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5ca4);
    if (uVar3 == 0) goto code_r0x00011cdbf7f0;
code_r0x00011cdbf708:
    uVar13 = (uint8)uVar3;
    *(uint4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60) = (uint4)uVar3;
    cVar6 = '\0';
  }
  else {
    uVar15 = *(uint1 *)(iRam000000011cdbff48 + 0x24d);
    if (uVar15 == 2) {
      *(xunknown4 *)(iVar12 + 0x60) = 1000;
      cVar6 = '\0';
      goto code_r0x00011cdbf7e0;
    }
    if (uVar15 < 3) {
      if (uVar15 == 0) {
        *(xunknown4 *)(iVar12 + 0x60) = 0xdac;
      }
      else if (uVar15 == 1) {
        *(xunknown4 *)(iVar12 + 0x60) = 2000;
        cVar6 = '\0';
      }
      else {
code_r0x00011cdbf7cc:
        *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60) = 500;
        cVar6 = '\0';
      }
      goto code_r0x00011cdbf7e0;
    }
    if (uVar15 == 5) {
      *(xunknown4 *)(iVar12 + 0x60) = 0x96;
      cVar6 = '\0';
      goto code_r0x00011cdbf7e0;
    }
    if (uVar15 != 6) {
      if (uVar15 != 4) goto code_r0x00011cdbf7cc;
      *(xunknown4 *)(iVar12 + 0x60) = 300;
      cVar6 = '\0';
      goto code_r0x00011cdbf7e0;
    }
code_r0x00011cdbf6ec:
    *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60) = 0;
    cVar6 = '\0';
    uVar3 = *(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5ca4);
    if (uVar3 != 0) goto code_r0x00011cdbf708;
code_r0x00011cdbf7f0:
    uVar13 = (uint8)*(uint4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60);
  }
  if (*(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xb8) == 6) {
    *(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60) = (int4)(uVar13 >> 1);
  }
  func_0x00011cdb7d20(cVar6);
  iVar14 = *(int8 *)(unaff_x19 + 0xef8);
  iVar12 = *(int8 *)(unaff_x25 + 0xf08);
  *(xunknown2 *)(iVar14 + 100) = *(xunknown2 *)(iVar12 + 0x5c2e);
  *(xunknown2 *)(iVar14 + 0x66) = *(xunknown2 *)(iVar12 + 0x5c30);
  if (*(char *)(iVar14 + 0x89) == '\0') {
    uVar7 = (uint4)*(uint2 *)(iVar12 + 0x5ca2);
    if (*(uint2 *)(iVar12 + 0x5ca2) != 0) goto code_r0x00011cdbf840;
code_r0x00011cdbfac0:
    *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x44) = 0x7fffffff;
    if (unaff_w20 == 0) goto code_r0x00011cdbf868;
code_r0x00011cdbfad0:
    func_0x00011cdbe310();
    func_0x00011cdbdd80();
    iVar12 = *(int8 *)(unaff_x19 + 0xef8);
    func_0x00011cdb4340(iVar12,xRam000000011cdbff58);
    if (*(uint4 *)(iVar12 + 0x78) == 6) {
      bVar5 = false;
code_r0x00011cdbfdd8:
      cVar6 = func_0x00011cdba1f0();
      if (cVar6 == '\0') {
        bVar5 = false;
        *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x54) = 0;
      }
    }
    else {
      *(xunknown1 *)(iVar12 + 0xb4) = 0;
      if (1 < *(uint4 *)(iVar12 + 0x78)) goto code_r0x00011cdbfdd8;
    }
    if (unaff_x22 != 0) {
      *piRam000000011cdbff40 = *(int4 *)(unaff_x22 + 0xac);
    }
    bVar1 = false;
    if (*(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xa4) == 1) {
      bVar1 = 1 < *(uint4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x78);
    }
    func_0x00011cda7750(0);
    if (((*(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xb8) == 6) ||
        (*(char *)(*(int8 *)(unaff_x24 + 0xf20) + 0xaa0) == '\b')) || (cVar6 = func_0x00011cdba1f0(), cVar6 != '\0'))
    {
      *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xd4) = *(xunknown4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec);
    }
    else {
      iVar17 = *(int4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec);
      if (bVar1) {
        if ((uint4)*(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5c2a) <
            (uint4)(iVar17 - *(int4 *)(iRam000000011cdbfef8 + 0xd4))) {
          *(xunknown8 *)(iRam000000011cdbfef8 + 0x98) = xRam000000011cdbff60;
        }
      }
      else {
        *(int4 *)(iRam000000011cdbfef8 + 0xd4) = iVar17;
      }
    }
    iVar12 = *(int8 *)(unaff_x19 + 0xef8);
    if (*(char *)(iVar12 + 0x6d) == '\0') {
      *(xunknown1 *)(iVar12 + 0xb5) = 0;
      if (*(int4 *)(iVar12 + 0x98) == 6) goto code_r0x00011cdbfc68;
      *(xunknown1 *)(iVar12 + 0x6c) = 1;
      if (bVar5) goto code_r0x00011cdbfbb8;
    }
    else {
      *(xunknown1 *)(iVar12 + 0xb5) = 0;
      *(xunknown4 *)(iVar12 + 0x98) = 6;
code_r0x00011cdbfc68:
      *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x6c) = 1;
    }
    uVar2 = *(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xddc);
    unaff_w20 = 0;
    uVar15 = uVar2 & 1;
    if ((uVar2 & 1) == 0) {
      uVar7 = *(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xb8) - 4;
code_r0x00011cdbfc94:
      uVar15 = 0;
      if (uVar7 < 3) {
        *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) = *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) | 0x40;
      }
    }
code_r0x00011cdbfcb0:
    xVar16 = (xunknown1)unaff_w20;
    iVar12 = *(int8 *)(unaff_x19 + 0xef8);
    if (*(char *)(iVar12 + 0x88) == '\0') {
      if ((*(int4 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xca8) != 5) &&
         (*(char *)(iRam000000011cdbff48 + 0x10a) != '\x01')) {
        xVar11 = func_0x00011cdb40b0(*(xunknown8 *)(iVar12 + 0xc0));
        func_0x00011cdbd550(*(xunknown4 *)(iVar12 + 0xd0),*(xunknown4 *)(iVar12 + 0x80),*(xunknown1 *)(iVar12 + 0x7c),
                            *(xunknown4 *)(iVar12 + 0x78),*(xunknown2 *)(iVar12 + 0xbc),iVar12 + 0x70,xVar11,
                            xRam000000011cdbff58);
      }
code_r0x00011cdbfdcc:
      iVar17 = *(int4 *)(iVar12 + 0xb8);
code_r0x00011cdbf87c:
      xVar16 = (xunknown1)unaff_w20;
      goto joined_r0x00011cdbf880;
    }
    uVar7 = *(uint4 *)(iVar12 + 0x94);
    if ((int4)uVar7 < 0) goto code_r0x00011cdbfdcc;
    if ((uVar7 == 0) || (uVar7 < (uint4)(*(int4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec) - *piRam000000011cdbff68))) {
code_r0x00011cdbfd10:
      iVar12 = *(int8 *)(unaff_x19 + 0xef8);
      xVar11 = func_0x00011cdb40b0(*(xunknown8 *)(iVar12 + 0xc0));
      func_0x00011cdbd550(*(xunknown4 *)(iVar12 + 0xd0),*(xunknown4 *)(iVar12 + 0x80),*(xunknown1 *)(iVar12 + 0x7c),
                          *(xunknown4 *)(iVar12 + 0x78),*(xunknown2 *)(iVar12 + 0xbc),iVar12 + 0x70,xVar11,
                          xRam000000011cdbff58);
      func_0x00011cda88c0(0);
      *piRam000000011cdbff68 = *(int4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec);
      iVar17 = *(int4 *)(iVar12 + 0xb8);
      goto code_r0x00011cdbf87c;
    }
    iVar17 = *(int4 *)(iVar12 + 0xb8);
    if (iVar17 != 4) goto code_r0x00011cdbf87c;
    if (((uVar15 ^ 1) & *(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xd54)) != 0) goto code_r0x00011cdbfd10;
  }
  else {
    uVar3 = *(uint2 *)(iVar12 + 0x5ca2);
    uVar7 = (uint4)uVar3;
    if (*(uint1 *)(iRam000000011cdbff48 + 0x24c) < 0xb) {
      iVar17 = *(int4 *)(iRam000000011cdbff50 + (uint8)*(uint1 *)(iRam000000011cdbff48 + 0x24c) * 4);
      if (uVar3 != 0) goto code_r0x00011cdbf840;
      if (iVar17 == 0x7fffffff) goto code_r0x00011cdbfac0;
      iVar17 = iVar17 * 10000;
    }
    else if (uVar3 == 0) {
      iVar17 = 0x334500;
    }
    else {
code_r0x00011cdbf840:
      iVar17 = uVar7 * 10000;
    }
    uVar7 = func_0x00011cd8cac0(*(xunknown2 *)(*(int8 *)(unaff_x24 + 0xf20) + 0x144a));
    iVar4 = 0;
    if ((uVar7 & 0xffff) != 0) {
      iVar4 = iVar17 / (int4)(uVar7 & 0xffff);
    }
    *(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x44) = iVar4;
    if (unaff_w20 != 0) goto code_r0x00011cdbfad0;
code_r0x00011cdbf868:
    piVar10 = *(int4 **)(unaff_x19 + 0xef8);
    if (*piVar10 == 0) {
      *(xunknown1 *)(piVar10 + 0x1b) = 0;
code_r0x00011cdbf878:
      iVar17 = piVar10[0x2e];
      goto code_r0x00011cdbf87c;
    }
    *(xunknown1 *)(piVar10 + 0x1b) = 0;
    if (!bVar5) goto code_r0x00011cdbf878;
code_r0x00011cdbfbb8:
    uVar7 = (uint4)*(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5c06);
    if (uVar7 != 0) {
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xb0) = uVar7;
    }
    iVar12 = *(int8 *)(unaff_x19 + 0xef8);
    func_0x00011cdb90a0();
    uVar2 = *(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xddc);
    uVar15 = uVar2 & 1;
    if ((uVar2 & 1) == 0) {
      iVar17 = *(int4 *)(iVar12 + 0xb8);
      uVar7 = iVar17 - 4;
      if (uVar7 < 2) {
        *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) = *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) | 0x20;
      }
      if (unaff_w20 == 0) goto code_r0x00011cdbfc08;
      goto code_r0x00011cdbfc94;
    }
    if (unaff_w20 != 0) goto code_r0x00011cdbfcb0;
    iVar17 = *(int4 *)(iVar12 + 0xb8);
code_r0x00011cdbfc08:
    xVar16 = 1;
joined_r0x00011cdbf880:
    if (iVar17 == 6) {
      func_0x00011cdb4120();
      func_0x00011cdb4c50(*(xunknown8 *)(unaff_x19 + 0xef8));
      uVar15 = *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6f8);
      *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6f8) =
           uVar15 & 0xfc | uVar15 & 1 | (*(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xddc) & 1) << 1;
      func_0x00011cda3320();
    }
  }
  func_0x00011cdbf010();
  iVar12 = *(int8 *)(unaff_x19 + 0xef8);
  if (*(int4 *)(iVar12 + 0x78) == 6) {
    uVar7 = *(uint4 *)(iVar12 + 0xa0);
  }
  else {
    cVar6 = func_0x00011cdba1f0();
    uVar7 = 0;
    if ((((cVar6 == '\0') && (*(uint4 *)(iVar12 + 0x78) != 2)) && (uVar7 = 1, *(uint4 *)(iVar12 + 0x78) < 2)) &&
       (uVar7 = 0, *(int4 *)(iVar12 + 0x80) != 1)) {
      uVar7 = *(uint4 *)(iVar12 + 0xa4);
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
            uVar7 = 0;
          }
          goto code_r0x00011cdbf8e0;
        }
        if (uVar8 != 3) {
          if (uVar8 == 4) {
            uVar7 = 4;
          }
          goto code_r0x00011cdbf8e0;
        }
      }
    }
    else if (uVar3 != 7) {
      if (uVar3 < 7) {
        uVar7 = 6;
        goto code_r0x00011cdbf8e0;
      }
      if (uVar3 != 8) {
        if (uVar8 == 9) {
          uVar7 = 9;
        }
        goto code_r0x00011cdbf8e0;
      }
    }
  }
  uVar7 = uVar8;
code_r0x00011cdbf8e0:
  iVar12 = *(int8 *)(unaff_x19 + 0xef8);
  xVar9 = 0x12;
  *(uint4 *)(iVar12 + 0xa0) = uVar7;
  if ((*(char *)(iVar12 + 0x8a) != '\0') && (xVar9 = 0x12, *(char *)(iVar12 + 0xbe) != '\0')) {
    xVar9 = 4;
  }
  **(xunknown1 **)(unaff_x26 + 0xf38) = xVar16;
  *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xdc) = *(xunknown4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec);
  return xVar9;
}
