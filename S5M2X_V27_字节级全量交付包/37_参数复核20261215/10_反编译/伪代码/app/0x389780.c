
xunknown4 F_389780(int8 param_1)

{
  bool bVar1;
  uint1 uVar2;
  uint2 uVar3;
  int4 iVar4;
  bool bVar5;
  char cVar6;
  char cVar7;
  int4 iVar8;
  uint4 uVar9;
  xunknown4 xVar10;
  xunknown8 xVar11;
  int4 *piVar12;
  int8 iVar13;
  int8 iVar14;
  uint8 uVar15;
  uint1 uVar16;
  uint4 uVar17;
  int8 unaff_x19;
  uint4 unaff_w20;
  uint4 unaff_w21;
  int8 unaff_x22;
  int8 unaff_x23;
  int8 unaff_x24;
  int8 unaff_x25;
  xunknown4 unaff_w26;
  xunknown1 xStack000000000000006d;
  xunknown1 xStack000000000000006e;
  
  if (*pcRam000000011cdbff28 == '\0') {
    *pcRam000000011cdbff28 = '\x01';
code_r0x00011cdbf798:
    func_0x00011cdbdd00(*(xunknown8 *)(unaff_x19 + 0xef8));
  }
  else if (*(char *)(param_1 + 0xe7c) != '\0') goto code_r0x00011cdbf798;
  xVar11 = func_0x00011cdb3e40();
  iVar13 = *(int8 *)(unaff_x19 + 0xef8);
  *(xunknown8 *)(iVar13 + 0xc0) = xVar11;
  if (((*(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x706) >> 2 & 1) == 0) || (*(int4 *)(iVar13 + 0xb8) != 5)) {
    func_0x00011cdac8d0(unaff_w26);
  }
  iVar13 = *(int8 *)(unaff_x24 + 0xf20);
  uVar17 = (uint4)*(uint2 *)(iVar13 + 0xd9c);
  uVar9 = 0;
  if (uVar17 + 1 != 0) {
    uVar9 = (uint4)*(uint2 *)(iRam000000011cdbff30 + 0x1e) / (uVar17 + 1);
  }
  iVar14 = *(int8 *)(unaff_x19 + 0xef8);
  *(uint4 *)(iVar14 + 200) = uVar9;
  if (uVar9 == 0) {
    bVar1 = false;
    *(xunknown4 *)(iVar14 + 200) = 1;
  }
  else {
    bVar5 = *(char *)(iVar13 + 0xaa0) == '\b';
    bVar1 = uVar17 == 0 && bVar5;
    if (uVar17 == 0 && bVar5) {
      if (uVar9 < 0x1f) {
        bVar1 = false;
      }
      else {
        *(uint4 *)(iVar14 + 200) = uVar9 >> 1;
      }
    }
  }
  iVar8 = func_0x00011d1eb3c0(*(xunknown4 *)(*(int8 *)(unaff_x24 + 0xf20) + 0x16b0));
  if (iVar8 == 0) {
    *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xcc) = 0x3c;
  }
  else {
    *(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xcc) = iVar8;
  }
  cVar6 = func_0x00011d1e73a0();
  if (cVar6 != '\0') {
    *(uint4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xcc) = *(uint4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xcc) >> 1;
  }
  iVar13 = *(int8 *)(unaff_x19 + 0xef8);
  uVar9 = *(uint4 *)(iVar13 + 0x98);
  if (uVar9 < 3) {
    func_0x00011cdbf010();
    bVar5 = unaff_w20 != 0;
    uVar9 = *(uint4 *)(iVar13 + 0x98);
    unaff_w20 = (uint4)(uint1)(&xStack000000000000006d)[(uint8)uVar9 * 8];
    if (bVar5) {
      unaff_w20 = 1;
    }
    bVar5 = unaff_w21 != 0;
    unaff_w21 = (uint4)(uint1)(&xStack000000000000006e)[(uint8)uVar9 * 8];
    if (bVar5) {
      unaff_w21 = 1;
    }
  }
  if ((uVar9 == 7) && (*(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x20) != 3)) {
    unaff_w20 = 1;
  }
  uVar16 = *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fb);
  if ((uVar16 & 2) != 0) {
    unaff_w21 = 0;
  }
  if ((uVar16 & 2) != 0) {
    unaff_w20 = 0;
  }
  if ((bVar1) && (*pcRam000000011cdbff38 != '\0')) {
    unaff_w21 = 0;
    unaff_w20 = 0;
  }
  cVar6 = func_0x00011d1e73a0();
  if ((cVar6 != '\0') && (*(char *)(*(int8 *)(unaff_x24 + 0xf20) + 0xb7c) == '\0')) {
    unaff_w21 = 0;
  }
  iVar13 = *(int8 *)(unaff_x19 + 0xef8);
  iVar8 = *(int4 *)(iVar13 + 0x20);
  if (iVar8 == 2) {
    cVar6 = func_0x00011d1ccd70();
    if (cVar6 != '\x01') {
      iVar8 = *(int4 *)(iVar13 + 0x20);
      goto joined_r0x00011cdbf9d0;
    }
code_r0x00011cdbf9e8:
    unaff_w21 = 0;
  }
  else {
joined_r0x00011cdbf9d0:
    if ((iVar8 == 3) && (cVar6 = func_0x00011d1cccf0(), cVar6 == '\x01')) goto code_r0x00011cdbf9e8;
  }
  iVar8 = *(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xb8);
  if ((iVar8 == 5) && (unaff_w21 = 1, (*(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x706) >> 2 & 1) != 0)) {
    unaff_w20 = 1;
  }
  if (*(int8 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xc0) == 0) {
    unaff_w21 = 0;
    unaff_w20 = 0;
  }
  if (((unaff_x22 != 0) && (*(int4 *)(unaff_x22 + 0xac) == *piRam000000011cdbff40)) && (unaff_w20 = 0, iVar8 == 5)) {
    unaff_w21 = 0;
  }
  if ((**(uint1 **)(*(int8 *)(unaff_x23 + 0xf00) + 0x818) & 2) != 0) {
    unaff_w21 = 0;
  }
  func_0x00011cd8b540();
  iVar13 = *(int8 *)(unaff_x19 + 0xef8);
  cVar6 = *(char *)(iVar13 + 0x89);
  if (cVar6 == '\0') {
    uVar16 = *(uint1 *)(iRam000000011cdbff48 + 0x249);
    if (uVar16 == 2) {
      *(xunknown4 *)(iVar13 + 0x60) = 0x30c;
    }
    else if (uVar16 < 3) {
      if (uVar16 != 1) goto code_r0x00011cdbfe84;
      *(xunknown4 *)(iVar13 + 0x60) = 0x410;
      cVar6 = '\x01';
    }
    else if (uVar16 == 4) {
      *(xunknown4 *)(iVar13 + 0x60) = 0x104;
    }
    else {
      if (uVar16 == 5) goto code_r0x00011cdbf6ec;
code_r0x00011cdbfe84:
      *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60) = 0x208;
    }
code_r0x00011cdbf7e0:
    uVar3 = *(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5ca4);
    if (uVar3 == 0) goto code_r0x00011cdbf7f0;
code_r0x00011cdbf708:
    uVar15 = (uint8)uVar3;
    *(uint4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60) = (uint4)uVar3;
    cVar6 = '\0';
  }
  else {
    uVar16 = *(uint1 *)(iRam000000011cdbff48 + 0x24d);
    if (uVar16 == 2) {
      *(xunknown4 *)(iVar13 + 0x60) = 1000;
      cVar6 = '\0';
      goto code_r0x00011cdbf7e0;
    }
    if (uVar16 < 3) {
      if (uVar16 == 0) {
        *(xunknown4 *)(iVar13 + 0x60) = 0xdac;
      }
      else if (uVar16 == 1) {
        *(xunknown4 *)(iVar13 + 0x60) = 2000;
        cVar6 = '\0';
      }
      else {
code_r0x00011cdbf7cc:
        *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60) = 500;
        cVar6 = '\0';
      }
      goto code_r0x00011cdbf7e0;
    }
    if (uVar16 == 5) {
      *(xunknown4 *)(iVar13 + 0x60) = 0x96;
      cVar6 = '\0';
      goto code_r0x00011cdbf7e0;
    }
    if (uVar16 != 6) {
      if (uVar16 != 4) goto code_r0x00011cdbf7cc;
      *(xunknown4 *)(iVar13 + 0x60) = 300;
      cVar6 = '\0';
      goto code_r0x00011cdbf7e0;
    }
code_r0x00011cdbf6ec:
    *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60) = 0;
    cVar6 = '\0';
    uVar3 = *(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5ca4);
    if (uVar3 != 0) goto code_r0x00011cdbf708;
code_r0x00011cdbf7f0:
    uVar15 = (uint8)*(uint4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60);
  }
  if (*(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xb8) == 6) {
    *(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x60) = (int4)(uVar15 >> 1);
  }
  func_0x00011cdb7d20(cVar6);
  iVar14 = *(int8 *)(unaff_x19 + 0xef8);
  iVar13 = *(int8 *)(unaff_x25 + 0xf08);
  *(xunknown2 *)(iVar14 + 100) = *(xunknown2 *)(iVar13 + 0x5c2e);
  *(xunknown2 *)(iVar14 + 0x66) = *(xunknown2 *)(iVar13 + 0x5c30);
  if (*(char *)(iVar14 + 0x89) == '\0') {
    uVar9 = (uint4)*(uint2 *)(iVar13 + 0x5ca2);
    if (*(uint2 *)(iVar13 + 0x5ca2) != 0) goto code_r0x00011cdbf840;
code_r0x00011cdbfac0:
    *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x44) = 0x7fffffff;
    if (unaff_w20 == 0) goto code_r0x00011cdbf868;
code_r0x00011cdbfad0:
    func_0x00011cdbe310();
    func_0x00011cdbdd80();
    iVar13 = *(int8 *)(unaff_x19 + 0xef8);
    func_0x00011cdb4340(iVar13,xRam000000011cdbff58);
    if (*(uint4 *)(iVar13 + 0x78) == 6) {
      unaff_w21 = 0;
code_r0x00011cdbfdd8:
      cVar6 = func_0x00011cdba1f0();
      if (cVar6 == '\0') {
        unaff_w21 = 0;
        *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x54) = 0;
      }
    }
    else {
      *(xunknown1 *)(iVar13 + 0xb4) = 0;
      if (1 < *(uint4 *)(iVar13 + 0x78)) goto code_r0x00011cdbfdd8;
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
      iVar8 = *(int4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec);
      if (bVar1) {
        if ((uint4)*(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5c2a) <
            (uint4)(iVar8 - *(int4 *)(iRam000000011cdbfef8 + 0xd4))) {
          *(xunknown8 *)(iRam000000011cdbfef8 + 0x98) = xRam000000011cdbff60;
        }
      }
      else {
        *(int4 *)(iRam000000011cdbfef8 + 0xd4) = iVar8;
      }
    }
    iVar13 = *(int8 *)(unaff_x19 + 0xef8);
    if (*(char *)(iVar13 + 0x6d) == '\0') {
      *(xunknown1 *)(iVar13 + 0xb5) = 0;
      if (*(int4 *)(iVar13 + 0x98) == 6) goto code_r0x00011cdbfc68;
      *(xunknown1 *)(iVar13 + 0x6c) = 1;
      if (unaff_w21 != 0) goto code_r0x00011cdbfbb8;
    }
    else {
      *(xunknown1 *)(iVar13 + 0xb5) = 0;
      *(xunknown4 *)(iVar13 + 0x98) = 6;
code_r0x00011cdbfc68:
      *(xunknown1 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x6c) = 1;
    }
    uVar2 = *(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xddc);
    unaff_w20 = 0;
    uVar16 = uVar2 & 1;
    if ((uVar2 & 1) == 0) {
      uVar9 = *(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xb8) - 4;
code_r0x00011cdbfc94:
      uVar16 = 0;
      if (uVar9 < 3) {
        *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) = *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) | 0x40;
      }
    }
code_r0x00011cdbfcb0:
    cVar6 = (char)unaff_w20;
    iVar13 = *(int8 *)(unaff_x19 + 0xef8);
    if (*(char *)(iVar13 + 0x88) == '\0') {
      if ((*(int4 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xca8) != 5) &&
         (*(char *)(iRam000000011cdbff48 + 0x10a) != '\x01')) {
        xVar11 = func_0x00011cdb40b0(*(xunknown8 *)(iVar13 + 0xc0));
        func_0x00011cdbd550(*(xunknown4 *)(iVar13 + 0xd0),*(xunknown4 *)(iVar13 + 0x80),*(xunknown1 *)(iVar13 + 0x7c),
                            *(xunknown4 *)(iVar13 + 0x78),*(xunknown2 *)(iVar13 + 0xbc),iVar13 + 0x70,xVar11,
                            xRam000000011cdbff58);
      }
code_r0x00011cdbfdcc:
      iVar8 = *(int4 *)(iVar13 + 0xb8);
code_r0x00011cdbf87c:
      cVar6 = (char)unaff_w20;
      goto joined_r0x00011cdbf880;
    }
    uVar9 = *(uint4 *)(iVar13 + 0x94);
    if ((int4)uVar9 < 0) goto code_r0x00011cdbfdcc;
    if ((uVar9 == 0) || (uVar9 < (uint4)(*(int4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec) - *piRam000000011cdbff68))) {
code_r0x00011cdbfd10:
      iVar13 = *(int8 *)(unaff_x19 + 0xef8);
      xVar11 = func_0x00011cdb40b0(*(xunknown8 *)(iVar13 + 0xc0));
      func_0x00011cdbd550(*(xunknown4 *)(iVar13 + 0xd0),*(xunknown4 *)(iVar13 + 0x80),*(xunknown1 *)(iVar13 + 0x7c),
                          *(xunknown4 *)(iVar13 + 0x78),*(xunknown2 *)(iVar13 + 0xbc),iVar13 + 0x70,xVar11,
                          xRam000000011cdbff58);
      func_0x00011cda88c0(0);
      *piRam000000011cdbff68 = *(int4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec);
      iVar8 = *(int4 *)(iVar13 + 0xb8);
      goto code_r0x00011cdbf87c;
    }
    iVar8 = *(int4 *)(iVar13 + 0xb8);
    if (iVar8 != 4) goto code_r0x00011cdbf87c;
    if (((uVar16 ^ 1) & *(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xd54)) != 0) goto code_r0x00011cdbfd10;
  }
  else {
    uVar3 = *(uint2 *)(iVar13 + 0x5ca2);
    uVar9 = (uint4)uVar3;
    if (*(uint1 *)(iRam000000011cdbff48 + 0x24c) < 0xb) {
      iVar8 = *(int4 *)(iRam000000011cdbff50 + (uint8)*(uint1 *)(iRam000000011cdbff48 + 0x24c) * 4);
      if (uVar3 != 0) goto code_r0x00011cdbf840;
      if (iVar8 == 0x7fffffff) goto code_r0x00011cdbfac0;
      iVar8 = iVar8 * 10000;
    }
    else if (uVar3 == 0) {
      iVar8 = 0x334500;
    }
    else {
code_r0x00011cdbf840:
      iVar8 = uVar9 * 10000;
    }
    uVar9 = func_0x00011cd8cac0(*(xunknown2 *)(*(int8 *)(unaff_x24 + 0xf20) + 0x144a));
    iVar4 = 0;
    if ((uVar9 & 0xffff) != 0) {
      iVar4 = iVar8 / (int4)(uVar9 & 0xffff);
    }
    *(int4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0x44) = iVar4;
    if (unaff_w20 != 0) goto code_r0x00011cdbfad0;
code_r0x00011cdbf868:
    piVar12 = *(int4 **)(unaff_x19 + 0xef8);
    if (*piVar12 == 0) {
      *(xunknown1 *)(piVar12 + 0x1b) = 0;
code_r0x00011cdbf878:
      iVar8 = piVar12[0x2e];
      goto code_r0x00011cdbf87c;
    }
    *(xunknown1 *)(piVar12 + 0x1b) = 0;
    if (unaff_w21 == 0) goto code_r0x00011cdbf878;
code_r0x00011cdbfbb8:
    uVar9 = (uint4)*(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5c06);
    if (uVar9 != 0) {
      *(uint4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xb0) = uVar9;
    }
    iVar13 = *(int8 *)(unaff_x19 + 0xef8);
    func_0x00011cdb90a0();
    uVar2 = *(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xddc);
    uVar16 = uVar2 & 1;
    if ((uVar2 & 1) == 0) {
      iVar8 = *(int4 *)(iVar13 + 0xb8);
      uVar9 = iVar8 - 4;
      if (uVar9 < 2) {
        *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) = *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6fa) | 0x20;
      }
      if (unaff_w20 == 0) goto code_r0x00011cdbfc08;
      goto code_r0x00011cdbfc94;
    }
    if (unaff_w20 != 0) goto code_r0x00011cdbfcb0;
    iVar8 = *(int4 *)(iVar13 + 0xb8);
code_r0x00011cdbfc08:
    cVar6 = '\x01';
joined_r0x00011cdbf880:
    if (iVar8 == 6) {
      func_0x00011cdb4120();
      func_0x00011cdb4c50(*(xunknown8 *)(unaff_x19 + 0xef8));
      uVar16 = *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6f8);
      *(uint1 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6f8) =
           uVar16 & 0xfc | uVar16 & 1 | (*(uint1 *)(*(int8 *)(unaff_x24 + 0xf20) + 0xddc) & 1) << 1;
      func_0x00011cda3320();
    }
  }
  func_0x00011cdbf010();
  iVar13 = *(int8 *)(unaff_x19 + 0xef8);
  if (*(int4 *)(iVar13 + 0x78) == 6) {
    uVar9 = *(uint4 *)(iVar13 + 0xa0);
  }
  else {
    cVar7 = func_0x00011cdba1f0();
    uVar9 = 0;
    if ((((cVar7 == '\0') && (*(uint4 *)(iVar13 + 0x78) != 2)) && (uVar9 = 1, *(uint4 *)(iVar13 + 0x78) < 2)) &&
       (uVar9 = 0, *(int4 *)(iVar13 + 0x80) != 1)) {
      uVar9 = *(uint4 *)(iVar13 + 0xa4);
    }
  }
  uVar3 = *(uint2 *)(*(int8 *)(unaff_x25 + 0xf08) + 0x5ca6);
  if (uVar3 == 0) goto code_r0x00011cdbf8e0;
  uVar17 = (uint4)uVar3;
  if (uVar3 != 5) {
    if (uVar3 < 6) {
      if (uVar17 != 2) {
        if (uVar17 < 3) {
          if (uVar17 == 1) {
            uVar9 = 0;
          }
          goto code_r0x00011cdbf8e0;
        }
        if (uVar17 != 3) {
          if (uVar17 == 4) {
            uVar9 = 4;
          }
          goto code_r0x00011cdbf8e0;
        }
      }
    }
    else if (uVar3 != 7) {
      if (uVar3 < 7) {
        uVar9 = 6;
        goto code_r0x00011cdbf8e0;
      }
      if (uVar3 != 8) {
        if (uVar17 == 9) {
          uVar9 = 9;
        }
        goto code_r0x00011cdbf8e0;
      }
    }
  }
  uVar9 = uVar17;
code_r0x00011cdbf8e0:
  iVar13 = *(int8 *)(unaff_x19 + 0xef8);
  xVar10 = 0x12;
  *(uint4 *)(iVar13 + 0xa0) = uVar9;
  if ((*(char *)(iVar13 + 0x8a) != '\0') && (xVar10 = 0x12, *(char *)(iVar13 + 0xbe) != '\0')) {
    xVar10 = 4;
  }
  *pcRam000000011cdbff38 = cVar6;
  *(xunknown4 *)(*(int8 *)(unaff_x19 + 0xef8) + 0xdc) = *(xunknown4 *)(*(int8 *)(unaff_x23 + 0xf00) + 0x6ec);
  return xVar10;
}
