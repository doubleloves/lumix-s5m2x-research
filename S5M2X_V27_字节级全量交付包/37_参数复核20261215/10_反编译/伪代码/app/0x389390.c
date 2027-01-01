
xunknown4 F_389390(uint4 param_1)

{
  bool bVar1;
  int8 iVar2;
  uint2 uVar3;
  int4 iVar4;
  int4 *piVar5;
  bool bVar6;
  char cVar7;
  char cVar8;
  char cVar9;
  char cVar10;
  xunknown2 xVar11;
  int4 iVar12;
  uint4 uVar13;
  xunknown4 xVar14;
  xunknown8 xVar15;
  uint8 uVar16;
  uint1 uVar17;
  uint4 uVar18;
  int8 iVar19;
  xunknown1 axStack_48 [4];
  char acStack_44 [68];
  
  func_0x00011ca370a4(axStack_48,xRam000000011cdbfee0,0x48);
  xVar14 = 0;
  if (param_1 - 1 < 6) {
    xVar14 = *(xunknown4 *)(iRam000000011cdbfee8 + (uint8)(param_1 - 1) * 4);
  }
  iVar19 = *piRam000000011cdbfef0;
  iVar12 = func_0x00011cdb8ff0(iVar19);
  piVar5 = piRam000000011cdbfef8;
  piRam000000011cdbfef8[7] = iVar12;
  iVar12 = func_0x00011cdb9070();
  piVar5[8] = iVar12;
  func_0x00011cdba020(piVar5);
  piVar5[0x38] = *(int4 *)(iRam000000011cdbff00 + 0x6ec) - piVar5[0x37];
  if (iVar19 != 0) {
    if (*(int2 *)(iRam000000011cdbff08 + 0x5ca6) == 0) {
      uVar13 = (uint4)(*(int4 *)(iVar19 + 0xb0) != 0);
    }
    else {
      uVar13 = *(uint4 *)(iRam000000011cdbff10 + (uint8)(uint4)piVar5[0x28] * 0x14);
    }
    piRam000000011cdbfef8[0x29] = uVar13;
  }
  piVar5 = piRam000000011cdbfef8;
  iVar2 = iRam000000011cdbff18 + (uint8)param_1 * 0x14;
  piRam000000011cdbfef8[0x21] = *(int4 *)(iRam000000011cdbff18 + (uint8)param_1 * 0x14);
  piVar5[0x2e] = param_1;
  piVar5[0x22] = *(int4 *)(iVar2 + 4);
  piVar5[0x23] = *(int4 *)(iVar2 + 8);
  iVar12 = *(int4 *)(iVar2 + 0x10);
  piVar5[0x24] = *(int4 *)(iVar2 + 0xc);
  piVar5[0x25] = iVar12;
  if ((param_1 == 0) && ((*(uint1 *)(iRam000000011cdbff00 + 0x6fe) >> 4 & 1) != 0)) {
    if ((1 < piVar5[7] - 1U) || (cVar9 = func_0x00011cdaf5b0(), cVar9 != '\x01')) {
      piRam000000011cdbfef8[0x23] = 1;
    }
  }
  else if ((piVar5[7] - 1U < 2) && (iVar12 = piRam000000011cdbfef8[0x23], iVar12 != -1)) {
    if (iVar12 < 3) {
      iVar12 = 3;
    }
    piRam000000011cdbfef8[0x23] = iVar12;
  }
  xVar11 = func_0x00011cdbdfe0(iVar19);
  piVar5 = piRam000000011cdbfef8;
  *(xunknown2 *)(piRam000000011cdbfef8 + 0x2f) = xVar11;
  iVar12 = func_0x00011cdb3cb0();
  piVar5[0x34] = iVar12;
  F_382CF0(piVar5);
  iVar2 = (uint8)(uint4)piVar5[0x26] * 8;
  cVar8 = acStack_44[iVar2];
  cVar9 = acStack_44[iVar2 + 1];
  cVar10 = acStack_44[iVar2 + 2];
  cVar7 = func_0x00011d1cccf0();
  if (cVar7 == '\0') {
    *(xunknown1 *)(piVar5 + 0x16) = 0;
  }
  if (cVar8 != '\0') {
    func_0x00011cdbe070(piRam000000011cdbfef8);
  }
  if (*(char *)(iRam000000011cdbff20 + 0x2e24) == '\0') {
    *pcRam000000011cdbff28 = '\0';
  }
  else {
    if (*pcRam000000011cdbff28 == '\0') {
      *pcRam000000011cdbff28 = '\x01';
    }
    else if (*(char *)(iRam000000011cdbff20 + 0x2e7c) == '\0') goto code_r0x00011cdbf538;
    func_0x00011cdbdd00(piRam000000011cdbfef8);
  }
code_r0x00011cdbf538:
  xVar15 = F_37DE40(iVar19);
  piVar5 = piRam000000011cdbfef8;
  *(xunknown8 *)(piRam000000011cdbfef8 + 0x30) = xVar15;
  if (((*(uint1 *)(iRam000000011cdbff00 + 0x706) >> 2 & 1) == 0) || (piVar5[0x2e] != 5)) {
    func_0x00011cdac8d0(xVar14);
  }
  iVar2 = iRam000000011cdbff20;
  piVar5 = piRam000000011cdbfef8;
  uVar18 = (uint4)*(uint2 *)(iRam000000011cdbff20 + 0xd9c);
  uVar13 = 0;
  if (uVar18 + 1 != 0) {
    uVar13 = (uint4)*(uint2 *)(iRam000000011cdbff30 + 0x1e) / (uVar18 + 1);
  }
  piRam000000011cdbfef8[0x32] = uVar13;
  if (uVar13 == 0) {
    bVar1 = false;
    piVar5[0x32] = 1;
  }
  else {
    bVar6 = *(char *)(iVar2 + 0xaa0) == '\b';
    bVar1 = uVar18 == 0 && bVar6;
    if (uVar18 == 0 && bVar6) {
      if (uVar13 < 0x1f) {
        bVar1 = false;
      }
      else {
        piVar5[0x32] = uVar13 >> 1;
      }
    }
  }
  iVar12 = func_0x00011d1eb3c0(*(xunknown4 *)(iRam000000011cdbff20 + 0x16b0));
  if (iVar12 == 0) {
    piRam000000011cdbfef8[0x33] = 0x3c;
  }
  else {
    piRam000000011cdbfef8[0x33] = iVar12;
  }
  cVar8 = func_0x00011d1e73a0();
  if (cVar8 != '\0') {
    piRam000000011cdbfef8[0x33] = (uint4)piRam000000011cdbfef8[0x33] >> 1;
  }
  piVar5 = piRam000000011cdbfef8;
  uVar13 = piRam000000011cdbfef8[0x26];
  if (uVar13 < 3) {
    F_389010(iVar19);
    bVar6 = cVar9 != '\0';
    uVar13 = piVar5[0x26];
    cVar9 = acStack_44[(uint8)uVar13 * 8 + 1];
    if (bVar6) {
      cVar9 = '\x01';
    }
    bVar6 = cVar10 != '\0';
    cVar10 = acStack_44[(uint8)uVar13 * 8 + 2];
    if (bVar6) {
      cVar10 = '\x01';
    }
  }
  if ((uVar13 == 7) && (piRam000000011cdbfef8[8] != 3)) {
    cVar9 = '\x01';
  }
  if ((*(uint1 *)(iRam000000011cdbff00 + 0x6fb) & 2) != 0) {
    cVar10 = '\0';
  }
  if ((*(uint1 *)(iRam000000011cdbff00 + 0x6fb) & 2) != 0) {
    cVar9 = '\0';
  }
  if ((bVar1) && (*pcRam000000011cdbff38 != '\0')) {
    cVar10 = '\0';
    cVar9 = '\0';
  }
  cVar8 = func_0x00011d1e73a0();
  piVar5 = piRam000000011cdbfef8;
  if ((cVar8 != '\0') && (*(char *)(iRam000000011cdbff20 + 0xb7c) == '\0')) {
    cVar10 = '\0';
  }
  iVar12 = piRam000000011cdbfef8[8];
  if (iVar12 == 2) {
    cVar8 = func_0x00011d1ccd70();
    if (cVar8 != '\x01') {
      iVar12 = piVar5[8];
      goto joined_r0x00011cdbf9d0;
    }
code_r0x00011cdbf9e8:
    cVar10 = '\0';
  }
  else {
joined_r0x00011cdbf9d0:
    if ((iVar12 == 3) && (cVar8 = func_0x00011d1cccf0(), cVar8 == '\x01')) goto code_r0x00011cdbf9e8;
  }
  if ((piRam000000011cdbfef8[0x2e] == 5) &&
     (cVar10 = '\x01', (*(uint1 *)(iRam000000011cdbff00 + 0x706) >> 2 & 1) != 0)) {
    cVar9 = '\x01';
  }
  if (*(int8 *)(piRam000000011cdbfef8 + 0x30) == 0) {
    cVar10 = '\0';
    cVar9 = '\0';
  }
  if (((iVar19 != 0) && (*(int4 *)(iVar19 + 0xac) == *piRam000000011cdbff40)) &&
     (cVar9 = '\0', piRam000000011cdbfef8[0x2e] == 5)) {
    cVar10 = '\0';
  }
  if ((**(uint1 **)(iRam000000011cdbff00 + 0x818) & 2) != 0) {
    cVar10 = '\0';
  }
  func_0x00011cd8b540();
  cVar8 = *(char *)((int8)piRam000000011cdbfef8 + 0x89);
  if (cVar8 == '\0') {
    uVar17 = *(uint1 *)(iRam000000011cdbff48 + 0x249);
    if (uVar17 == 2) {
      piRam000000011cdbfef8[0x18] = 0x30c;
    }
    else if (uVar17 < 3) {
      if (uVar17 != 1) goto code_r0x00011cdbfe84;
      piRam000000011cdbfef8[0x18] = 0x410;
      cVar8 = '\x01';
    }
    else if (uVar17 == 4) {
      piRam000000011cdbfef8[0x18] = 0x104;
    }
    else {
      if (uVar17 == 5) goto code_r0x00011cdbf6ec;
code_r0x00011cdbfe84:
      piRam000000011cdbfef8[0x18] = 0x208;
    }
code_r0x00011cdbf7e0:
    uVar3 = *(uint2 *)(iRam000000011cdbff08 + 0x5ca4);
    if (uVar3 == 0) goto code_r0x00011cdbf7f0;
code_r0x00011cdbf708:
    uVar16 = (uint8)uVar3;
    piRam000000011cdbfef8[0x18] = (uint4)uVar3;
    cVar8 = '\0';
  }
  else {
    uVar17 = *(uint1 *)(iRam000000011cdbff48 + 0x24d);
    if (uVar17 == 2) {
      piRam000000011cdbfef8[0x18] = 1000;
      cVar8 = '\0';
      goto code_r0x00011cdbf7e0;
    }
    if (uVar17 < 3) {
      if (uVar17 == 0) {
        piRam000000011cdbfef8[0x18] = 0xdac;
      }
      else if (uVar17 == 1) {
        piRam000000011cdbfef8[0x18] = 2000;
        cVar8 = '\0';
      }
      else {
code_r0x00011cdbf7cc:
        piRam000000011cdbfef8[0x18] = 500;
        cVar8 = '\0';
      }
      goto code_r0x00011cdbf7e0;
    }
    if (uVar17 == 5) {
      piRam000000011cdbfef8[0x18] = 0x96;
      cVar8 = '\0';
      goto code_r0x00011cdbf7e0;
    }
    if (uVar17 != 6) {
      if (uVar17 != 4) goto code_r0x00011cdbf7cc;
      piRam000000011cdbfef8[0x18] = 300;
      cVar8 = '\0';
      goto code_r0x00011cdbf7e0;
    }
code_r0x00011cdbf6ec:
    piRam000000011cdbfef8[0x18] = 0;
    cVar8 = '\0';
    uVar3 = *(uint2 *)(iRam000000011cdbff08 + 0x5ca4);
    if (uVar3 != 0) goto code_r0x00011cdbf708;
code_r0x00011cdbf7f0:
    uVar16 = (uint8)(uint4)piRam000000011cdbfef8[0x18];
  }
  if (piRam000000011cdbfef8[0x2e] == 6) {
    piRam000000011cdbfef8[0x18] = (int4)(uVar16 >> 1);
  }
  func_0x00011cdb7d20(cVar8);
  iVar2 = iRam000000011cdbff08;
  piVar5 = piRam000000011cdbfef8;
  *(xunknown2 *)(piRam000000011cdbfef8 + 0x19) = *(xunknown2 *)(iRam000000011cdbff08 + 0x5c2e);
  *(xunknown2 *)((int8)piVar5 + 0x66) = *(xunknown2 *)(iVar2 + 0x5c30);
  if (*(char *)((int8)piVar5 + 0x89) == '\0') {
    uVar13 = (uint4)*(uint2 *)(iVar2 + 0x5ca2);
    if (*(uint2 *)(iVar2 + 0x5ca2) != 0) goto code_r0x00011cdbf840;
code_r0x00011cdbfac0:
    piRam000000011cdbfef8[0x11] = 0x7fffffff;
    if (cVar9 == '\0') goto code_r0x00011cdbf868;
code_r0x00011cdbfad0:
    F_388310(iVar19);
    func_0x00011cdbdd80();
    piVar5 = piRam000000011cdbfef8;
    func_0x00011cdb4340(piRam000000011cdbfef8,xRam000000011cdbff58);
    uVar13 = piVar5[0x1e];
    if (uVar13 == 6) {
      cVar10 = '\0';
code_r0x00011cdbfdd8:
      cVar8 = func_0x00011cdba1f0();
      if (cVar8 == '\0') {
        cVar10 = '\0';
        piRam000000011cdbfef8[0x15] = 0;
      }
    }
    else {
      *(xunknown1 *)(piVar5 + 0x2d) = 0;
      if (1 < uVar13) goto code_r0x00011cdbfdd8;
    }
    if (iVar19 != 0) {
      *piRam000000011cdbff40 = *(int4 *)(iVar19 + 0xac);
    }
    bVar1 = false;
    if (piRam000000011cdbfef8[0x29] == 1) {
      bVar1 = 1 < (uint4)piRam000000011cdbfef8[0x1e];
    }
    func_0x00011cda7750(0);
    if (((piRam000000011cdbfef8[0x2e] == 6) || (*(char *)(iRam000000011cdbff20 + 0xaa0) == '\b')) ||
       (cVar8 = func_0x00011cdba1f0(), cVar8 != '\0')) {
      piRam000000011cdbfef8[0x35] = *(int4 *)(iRam000000011cdbff00 + 0x6ec);
    }
    else if (bVar1) {
      if ((uint4)*(uint2 *)(iRam000000011cdbff08 + 0x5c2a) <
          (uint4)(*(int4 *)(iRam000000011cdbff00 + 0x6ec) - piRam000000011cdbfef8[0x35])) {
        *(xunknown8 *)(piRam000000011cdbfef8 + 0x26) = xRam000000011cdbff60;
      }
    }
    else {
      piRam000000011cdbfef8[0x35] = *(int4 *)(iRam000000011cdbff00 + 0x6ec);
    }
    piVar5 = piRam000000011cdbfef8;
    if (*(char *)((int8)piRam000000011cdbfef8 + 0x6d) == '\0') {
      *(xunknown1 *)((int8)piRam000000011cdbfef8 + 0xb5) = 0;
      if (piVar5[0x26] == 6) goto code_r0x00011cdbfc68;
      *(xunknown1 *)(piVar5 + 0x1b) = 1;
      if (cVar10 != '\0') goto code_r0x00011cdbfbb8;
    }
    else {
      *(xunknown1 *)((int8)piRam000000011cdbfef8 + 0xb5) = 0;
      piVar5[0x26] = 6;
code_r0x00011cdbfc68:
      *(xunknown1 *)(piRam000000011cdbfef8 + 0x1b) = 1;
    }
    cVar9 = '\0';
    uVar17 = *(uint1 *)(iRam000000011cdbff20 + 0xddc) & 1;
    if ((*(uint1 *)(iRam000000011cdbff20 + 0xddc) & 1) == 0) {
      uVar13 = piRam000000011cdbfef8[0x2e] - 4;
code_r0x00011cdbfc94:
      uVar17 = 0;
      if (uVar13 < 3) {
        *(uint1 *)(iRam000000011cdbff00 + 0x6fa) = *(uint1 *)(iRam000000011cdbff00 + 0x6fa) | 0x40;
      }
    }
code_r0x00011cdbfcb0:
    piVar5 = piRam000000011cdbfef8;
    if ((char)piRam000000011cdbfef8[0x22] == '\0') {
      if ((*(int4 *)(iRam000000011cdbff20 + 0xca8) != 5) && (*(char *)(iRam000000011cdbff48 + 0x10a) != '\x01')) {
        xVar15 = func_0x00011cdb40b0(*(xunknown8 *)(piRam000000011cdbfef8 + 0x30));
        func_0x00011cdbd550(piVar5[0x34],piVar5[0x20],(char)piVar5[0x1f],piVar5[0x1e],(int2)piVar5[0x2f],piVar5 + 0x1c
                            ,xVar15,xRam000000011cdbff58);
      }
code_r0x00011cdbfdcc:
      iVar12 = piVar5[0x2e];
      goto joined_r0x00011cdbf880;
    }
    uVar13 = piRam000000011cdbfef8[0x25];
    if ((int4)uVar13 < 0) goto code_r0x00011cdbfdcc;
    if ((uVar13 == 0) || (uVar13 < (uint4)(*(int4 *)(iRam000000011cdbff00 + 0x6ec) - *piRam000000011cdbff68))) {
code_r0x00011cdbfd10:
      xVar15 = func_0x00011cdb40b0(*(xunknown8 *)(piRam000000011cdbfef8 + 0x30));
      func_0x00011cdbd550(piVar5[0x34],piVar5[0x20],(char)piVar5[0x1f],piVar5[0x1e],(int2)piVar5[0x2f],piVar5 + 0x1c,
                          xVar15,xRam000000011cdbff58);
      func_0x00011cda88c0(0);
      *piRam000000011cdbff68 = *(int4 *)(iRam000000011cdbff00 + 0x6ec);
      iVar12 = piVar5[0x2e];
      goto joined_r0x00011cdbf880;
    }
    iVar12 = piRam000000011cdbfef8[0x2e];
    if (iVar12 != 4) goto joined_r0x00011cdbf880;
    if (((uVar17 ^ 1) & *(uint1 *)(iRam000000011cdbff20 + 0xd54)) != 0) goto code_r0x00011cdbfd10;
  }
  else {
    uVar3 = *(uint2 *)(iVar2 + 0x5ca2);
    uVar13 = (uint4)uVar3;
    if (*(uint1 *)(iRam000000011cdbff48 + 0x24c) < 0xb) {
      iVar12 = *(int4 *)(iRam000000011cdbff50 + (uint8)*(uint1 *)(iRam000000011cdbff48 + 0x24c) * 4);
      if (uVar3 != 0) goto code_r0x00011cdbf840;
      if (iVar12 == 0x7fffffff) goto code_r0x00011cdbfac0;
      iVar12 = iVar12 * 10000;
    }
    else if (uVar3 == 0) {
      iVar12 = 0x334500;
    }
    else {
code_r0x00011cdbf840:
      iVar12 = uVar13 * 10000;
    }
    uVar13 = func_0x00011cd8cac0(*(xunknown2 *)(iRam000000011cdbff20 + 0x144a));
    iVar4 = 0;
    if ((uVar13 & 0xffff) != 0) {
      iVar4 = iVar12 / (int4)(uVar13 & 0xffff);
    }
    piRam000000011cdbfef8[0x11] = iVar4;
    if (cVar9 != '\0') goto code_r0x00011cdbfad0;
code_r0x00011cdbf868:
    piVar5 = piRam000000011cdbfef8;
    if (*piRam000000011cdbfef8 != 0) {
      *(xunknown1 *)(piRam000000011cdbfef8 + 0x1b) = 0;
      if (cVar10 == '\0') goto code_r0x00011cdbf878;
code_r0x00011cdbfbb8:
      if (*(uint2 *)(iRam000000011cdbff08 + 0x5c06) != 0) {
        piRam000000011cdbfef8[0x2c] = (uint4)*(uint2 *)(iRam000000011cdbff08 + 0x5c06);
      }
      piVar5 = piRam000000011cdbfef8;
      func_0x00011cdb90a0(iVar19,piRam000000011cdbfef8);
      uVar17 = *(uint1 *)(iRam000000011cdbff20 + 0xddc) & 1;
      if ((*(uint1 *)(iRam000000011cdbff20 + 0xddc) & 1) == 0) {
        iVar12 = piVar5[0x2e];
        uVar13 = iVar12 - 4;
        if (uVar13 < 2) {
          *(uint1 *)(iRam000000011cdbff00 + 0x6fa) = *(uint1 *)(iRam000000011cdbff00 + 0x6fa) | 0x20;
        }
        if (cVar9 == '\0') goto code_r0x00011cdbfc08;
        goto code_r0x00011cdbfc94;
      }
      if (cVar9 == '\0') {
        iVar12 = piVar5[0x2e];
code_r0x00011cdbfc08:
        cVar9 = '\x01';
        goto joined_r0x00011cdbf880;
      }
      goto code_r0x00011cdbfcb0;
    }
    *(xunknown1 *)(piRam000000011cdbfef8 + 0x1b) = 0;
code_r0x00011cdbf878:
    iVar12 = piVar5[0x2e];
joined_r0x00011cdbf880:
    if (iVar12 == 6) {
      func_0x00011cdb4120();
      func_0x00011cdb4c50(piRam000000011cdbfef8,iVar19);
      *(uint1 *)(iRam000000011cdbff00 + 0x6f8) =
           *(uint1 *)(iRam000000011cdbff00 + 0x6f8) & 0xfc |
           *(uint1 *)(iRam000000011cdbff00 + 0x6f8) & 1 | (*(uint1 *)(iRam000000011cdbff20 + 0xddc) & 1) << 1;
      func_0x00011cda3320();
    }
  }
  F_389010(iVar19);
  piVar5 = piRam000000011cdbfef8;
  if (piRam000000011cdbfef8[0x1e] == 6) {
    uVar13 = piRam000000011cdbfef8[0x28];
  }
  else {
    cVar10 = func_0x00011cdba1f0();
    uVar13 = 0;
    if ((((cVar10 == '\0') && (piVar5[0x1e] != 2)) && (uVar13 = 1, (uint4)piVar5[0x1e] < 2)) &&
       (uVar13 = 0, piVar5[0x20] != 1)) {
      uVar13 = piVar5[0x29];
    }
  }
  piVar5 = piRam000000011cdbfef8;
  uVar3 = *(uint2 *)(iRam000000011cdbff08 + 0x5ca6);
  if (uVar3 == 0) goto code_r0x00011cdbf8e0;
  uVar18 = (uint4)uVar3;
  if (uVar3 != 5) {
    if (uVar3 < 6) {
      if (uVar18 != 2) {
        if (uVar18 < 3) {
          if (uVar18 == 1) {
            uVar13 = 0;
          }
          goto code_r0x00011cdbf8e0;
        }
        if (uVar18 != 3) {
          if (uVar18 == 4) {
            uVar13 = 4;
          }
          goto code_r0x00011cdbf8e0;
        }
      }
    }
    else if (uVar3 != 7) {
      if (uVar3 < 7) {
        uVar13 = 6;
        goto code_r0x00011cdbf8e0;
      }
      if (uVar3 != 8) {
        if (uVar18 == 9) {
          uVar13 = 9;
        }
        goto code_r0x00011cdbf8e0;
      }
    }
  }
  uVar13 = uVar18;
code_r0x00011cdbf8e0:
  xVar14 = 0x12;
  piRam000000011cdbfef8[0x28] = uVar13;
  if ((*(char *)((int8)piVar5 + 0x8a) != '\0') && (xVar14 = 0x12, *(char *)((int8)piVar5 + 0xbe) != '\0')) {
    xVar14 = 4;
  }
  *pcRam000000011cdbff38 = cVar9;
  piRam000000011cdbfef8[0x37] = *(int4 *)(iRam000000011cdbff00 + 0x6ec);
  return xVar14;
}
