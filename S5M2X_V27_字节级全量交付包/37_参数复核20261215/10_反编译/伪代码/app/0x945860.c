
void F_945860(void)

{
  uint1 *puVar1;
  uint1 *puVar2;
  xunknown1 xVar3;
  bool bVar4;
  bool bVar5;
  int4 *piVar6;
  int2 *piVar7;
  char *pcVar8;
  bool bVar9;
  uint1 uVar10;
  char cVar11;
  uint1 uVar12;
  uint1 uVar13;
  uint1 uVar14;
  uint1 uVar15;
  char cVar16;
  char cVar17;
  int2 iVar18;
  int4 iVar19;
  xunknown4 xVar20;
  uint4 uVar21;
  xunknown8 xVar22;
  uint8 uVar23;
  int8 iVar24;
  uint8 uVar25;
  xunknown1 axStack_18 [24];
  
  iVar19 = *piRam000000011d37dd38;
  uVar10 = func_0x00011d38d080();
  piVar6 = piRam000000011d37dd48;
  if ((((iVar19 == 2 & (uVar10 ^ 1)) == 0) && (*piRam000000011d37dd40 != 2)) && (*piRam000000011d37dd40 != 4)) {
    return;
  }
  if (*piRam000000011d37dd48 != 0) {
    uVar21 = *piRam000000011d37dd48 - 1;
    if (uVar21 < 0x30) {
                    /* WARNING: Could not recover jumptable at 0x00011d37b8ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int8)*(int2 *)(iRam000000011d37df40 + (uint8)uVar21 * 2) * 4 + 0x11d37b8f0))();
      return;
    }
    return;
  }
  cVar11 = func_0x00011d388090();
  if (cVar11 != '\0') {
    return;
  }
  cVar11 = func_0x00011d1f6610();
  if (cVar11 != '\0') {
    return;
  }
  if (*(char *)(iRam000000011d37dd50 + 0xbae) != '\0') {
    return;
  }
  cVar11 = func_0x00011d3786d0();
  if (cVar11 != '\0') {
    return;
  }
  cVar11 = func_0x00011d1ec100();
  if ((cVar11 != '\0') && (*pcRam000000011d37dd58 != '\0')) {
    *piRam000000011d37dd60 = 0;
    *piRam000000011d37dd68 = 0;
    *puRam000000011d37dd70 = 0;
    *piRam000000011d37dd78 = 0;
    *(xunknown1 *)(piRam000000011d37dd80 + 1) = 1;
    xVar20 = func_0x00011d1fd5b0();
    *pxRam000000011d37dd88 = xVar20;
    *piVar6 = 0x29;
    if (*piRam000000011d37dd90 == 0) {
      func_0x00011d37fcc0(*pxRam000000011d37de10);
      iVar19 = func_0x00011d1f19e0(0x15,xRam000000011d37df00);
      if (iVar19 != 1) {
        return;
      }
      if (*piVar6 != 0x29) {
        func_0x00011d269dc0(0x1281);
      }
    }
    *piRam000000011d37dd48 = 0;
    *pcRam000000011d37dd58 = '\0';
    return;
  }
  cVar11 = func_0x00011d1ec100();
  if ((((cVar11 == '\0') && (*pcRam000000011d37dd58 == '\0')) &&
      ((cVar11 = func_0x00011d1e69f0(), cVar11 != '\0' || (cVar11 = func_0x00011d1e6a10(), cVar11 != '\0')))) &&
     ((cVar11 = func_0x00011d1e69d0(), cVar11 == '\0' && (cVar11 = func_0x00011d1ec0f0(), cVar11 == '\0')))) {
    *puRam000000011d37dd98 = 0;
    *puRam000000011d37dda0 = 0;
    xVar20 = func_0x00011d1fd5b0();
    piVar6 = piRam000000011d37dd48;
    *pxRam000000011d37dd88 = xVar20;
    *piVar6 = 0x28;
    iVar19 = func_0x00011d1f19e0(0x16,xRam000000011d37dda8);
    if (iVar19 != 1) {
      return;
    }
    if (*piVar6 != 0x28) {
      func_0x00011d269dc0(0x1282);
    }
    *piRam000000011d37dd48 = 0;
    *pcRam000000011d37dd58 = '\x01';
    return;
  }
  cVar11 = func_0x00011d1e69d0();
  if ((cVar11 == '\0') && (cVar11 = func_0x00011d1ec0f0(), cVar11 == '\0')) {
    *puRam000000011d37dd98 = 0;
    *puRam000000011d37dda0 = 0;
  }
  else {
    cVar11 = func_0x00011d1ec100();
    if (cVar11 == '\0') {
      if (0xb4 < *puRam000000011d37dd98 + 1) {
        *puRam000000011d37dd98 = 0;
        if (2 < *puRam000000011d37dda0) {
          return;
        }
        uVar21 = *puRam000000011d37dda0 + 1;
        *puRam000000011d37dda0 = uVar21;
        if (uVar21 == 3) {
          *pxRam000000011d37ddb0 = 1;
          *pxRam000000011d37ddb8 = 1;
          return;
        }
        cVar11 = func_0x00011d1e6a10();
        if (cVar11 == '\0') {
          func_0x00011d1b6bd0(0x3a);
          return;
        }
        func_0x00011d1b6bd0(0x70);
        return;
      }
      *puRam000000011d37dd98 = *puRam000000011d37dd98 + 1;
    }
  }
  if ((((*(char *)(iRam000000011d37dd50 + 0xb92) == '\x01') && (cVar11 = func_0x00011d1ebe20(), cVar11 == '\x01')) &&
      (*pcRam000000011d37ddc0 == '\0')) && ((*(uint2 *)(iRam000000011d37ddc8 + 0x189ba) & 1) == 0)) {
    xVar20 = func_0x00011d1fd5b0();
    *pxRam000000011d37dd88 = xVar20;
    *piRam000000011d37dd48 = 0x2b;
    iVar19 = func_0x00011d1f19e0(10,xRam000000011d37df08);
    if (iVar19 == 1) {
      func_0x00011d377e00();
      return;
    }
    return;
  }
  iVar19 = func_0x00011d381340();
  if (iVar19 == 0) {
    uVar10 = 0;
    iVar19 = func_0x00011d36e3e0();
    if (iVar19 == 1) {
      uVar10 = func_0x00011d26da70();
      uVar10 = uVar10 ^ 1;
    }
    cVar11 = func_0x00011d26da70();
    cVar16 = '\0';
    if (cVar11 != '\0') {
      cVar11 = func_0x00011d26de30();
      if (cVar11 == '\0') {
        cVar16 = '\x01';
      }
      else {
        cVar16 = func_0x00011d26e970();
      }
    }
    iVar19 = func_0x00011d36e3e0();
    if ((iVar19 == 5) || (iVar19 = func_0x00011d36e3e0(), iVar19 == 6)) {
      uVar13 = func_0x00011d26da40();
      uVar13 = uVar13 ^ 1;
    }
    else {
      uVar13 = 0;
    }
    cVar11 = func_0x00011d26da40();
    cVar17 = '\0';
    if (cVar11 != '\0') {
      cVar11 = func_0x00011d26de30();
      if (cVar11 == '\0') {
        cVar17 = '\x01';
      }
      else {
        cVar17 = func_0x00011d26e970();
      }
    }
    iVar19 = *(int4 *)(iRam000000011d37dd50 + 0xd64);
    uVar12 = func_0x00011d26daa0();
    cVar11 = func_0x00011d26d9e0(7);
    if (((cVar11 == '\0') || (cVar11 = func_0x00011d26dde0(7), cVar11 != '\0')) &&
       ((cVar11 = func_0x00011d26d9e0(8), cVar11 == '\0' || (cVar11 = func_0x00011d26dde0(8), cVar11 != '\0')))) {
      cVar11 = func_0x00011d26d9e0(9);
      if (cVar11 == '\0') {
        uVar15 = 0;
      }
      else {
        uVar15 = func_0x00011d26dde0(9);
        uVar15 = uVar15 ^ 1;
      }
    }
    else {
      uVar15 = 1;
    }
    uVar14 = 0;
    if (*(int4 *)(iRam000000011d37dd50 + 0xd64) == 0 && uVar12 != 0) {
      uVar14 = func_0x00011d26de30();
      uVar14 = uVar14 ^ 1 | uVar15 & 1;
    }
    cVar11 = func_0x00011d3812c0();
    if (cVar11 == '\0') {
      if (*(char *)(iRam000000011d37dd50 + 0xa66) != '\0') {
        *pxRam000000011d37dde0 = 0;
      }
      if ((*(char *)(iRam000000011d37dd50 + 0xcd3) == '\0') ||
         (iVar24 = iRam000000011d37dd50, cVar11 = func_0x00011d379100(), cVar11 != '\0')) {
        iVar24 = iRam000000011d37dd50;
        *(xunknown1 *)(iRam000000011d37dd50 + 0xa66) = 0;
        if (*(char *)(iVar24 + 0xa67) == '\x01') {
          *(xunknown1 *)(iVar24 + 0xa67) = 0;
          xVar22 = 2;
          goto code_r0x00011d37c89c;
        }
      }
      else if (*(int2 *)(iVar24 + 0xa66) != 0) {
        return;
      }
    }
    else {
      uVar21 = func_0x00011d3719e0();
      *puRam000000011d37ddd0 = uVar21 & 0xff;
      if ((((((((iVar19 - 2U < 3 & (uVar12 ^ 1)) == 0) || (cVar11 = func_0x00011d26d9e0(0x14), cVar11 != '\0')) &&
             (uVar14 == 0)) && ((uVar13 == 0 && cVar17 == '\0' && (uVar10 == 0 && cVar16 == '\0')))) &&
           (((cVar11 = func_0x00011d26c180(), cVar11 == '\0' &&
             ((cVar11 = func_0x00011d37fc40(), cVar11 != '\0' && (cVar11 = func_0x00011d26e9b0(0xd), cVar11 == '\0')))
             ) && (cVar11 = func_0x00011d26ea50(0xd), cVar11 == '\0')))) &&
          (((cVar11 = func_0x00011d26e9b0(0xe), cVar11 == '\0' && (cVar11 = func_0x00011d26ea50(0xe), cVar11 == '\0'))
           && (cVar11 = func_0x00011d26e9b0(0xf), cVar11 == '\0')))) &&
         (cVar11 = func_0x00011d26ea50(0xf), cVar11 == '\0')) {
        *pxRam000000011d37ddd8 = 1;
        *pxRam000000011d37dde0 = 1;
        xVar22 = 1;
        goto code_r0x00011d37c89c;
      }
    }
  }
  else if (iVar19 == 1) {
    cVar11 = func_0x00011d3812e0();
    if (cVar11 == '\0') {
      return;
    }
    xVar22 = func_0x00011cf20340();
    func_0x00011ca370a4(axStack_18,xVar22,0x18);
    iVar24 = iRam000000011d37dd50;
    if (((*(char *)(iRam000000011d37dd50 + 0xcd3) != '\0') && (*(char *)(iRam000000011d37dd50 + 0xcd8) == '\0')) &&
       ((*(char *)(iRam000000011d37dd50 + 0xcda) == '\0' &&
        ((cVar11 = func_0x00011d280490(axStack_18), cVar11 == '\0' && (*puRam000000011d37ddd0 == 1)))))) {
      *(xunknown1 *)(iVar24 + 0xa66) = 1;
    }
    cVar11 = func_0x00011d3792f0(axStack_18);
    if (cVar11 != '\0') {
      *(xunknown1 *)(iRam000000011d37dd50 + 0xa67) = 1;
      *pxRam000000011d37dde8 = 1;
    }
    *pxRam000000011d37ddd8 = 0;
    xVar22 = 2;
code_r0x00011d37c89c:
    func_0x00011d381080(xVar22,*pcRam000000011d37dd58);
    return;
  }
  uVar21 = *puRam000000011d37ddf0;
  if (uVar21 == 2) {
    xVar22 = 0x14;
    goto code_r0x00011d37c664;
  }
  if (uVar21 < 3) {
    if (uVar21 == 1) {
      xVar22 = 0x13;
      goto code_r0x00011d37c664;
    }
  }
  else {
    if (uVar21 == 3) {
      xVar22 = 0x15;
code_r0x00011d37c664:
      func_0x00011d381a90(xVar22,*pcRam000000011d37dd58);
      return;
    }
    if (uVar21 == 4) {
      xVar22 = 0x16;
      goto code_r0x00011d37c664;
    }
  }
  cVar11 = func_0x00011d37f190();
  if ((cVar11 != '\0') || (cVar11 = func_0x00011d37f210(), piVar6 = piRam000000011d37dd48, cVar11 != '\0')) {
    func_0x00011d37f090(0x10);
    return;
  }
  if (*pcRam000000011d37ddf8 != '\0') {
    if (*pcRam000000011d37de00 == '\0') {
      *piRam000000011d37dd48 = 0x16;
      xVar20 = func_0x00011d1fd5b0();
      *pxRam000000011d37dd88 = xVar20;
      iVar19 = func_0x00011d1f19e0(0x14,xRam000000011d37deb8);
      if (iVar19 != 1) {
        return;
      }
      if (*piVar6 != 0x16) {
        func_0x00011d269dc0(0x1276);
      }
      *piRam000000011d37dd48 = 0;
      *pcRam000000011d37ddf8 = '\0';
      return;
    }
    xVar20 = func_0x00011d1fd5b0();
    *pxRam000000011d37dd88 = xVar20;
    if (((*(uint1 *)(iRam000000011d37dd50 + 0xaa1) & 1) != 0) || (*(char *)(iRam000000011d37dd50 + 0x16ac) != '\0')) {
      *piRam000000011d37dd48 = 0x14;
      return;
    }
    *piRam000000011d37dd48 = 0x15;
    iVar19 = func_0x00011d1f19e0(0x13,xRam000000011d37deb0);
    if (iVar19 == 1) {
      func_0x00011d377940();
      return;
    }
    return;
  }
  xVar22 = func_0x00011d37fc00();
  uVar21 = (uint4)xVar22;
  if (uVar21 == 8) {
code_r0x00011d37cca8:
    func_0x00011d37fcc0(xVar22);
    xVar22 = 3;
code_r0x00011d37cc88:
    func_0x00011d3804c0(xVar22,*pcRam000000011d37dd58);
    return;
  }
  if (uVar21 < 9) {
    if (uVar21 == 5) {
      func_0x00011d37fcc0(0xb);
      xVar22 = 6;
      goto code_r0x00011d37cc88;
    }
    if (uVar21 < 6) {
      if (uVar21 == 1) {
        func_0x00011d37fcc0(0x10);
        xVar22 = 8;
        goto code_r0x00011d37cc88;
      }
      if (uVar21 == 4) {
        func_0x00011d37fcc0(0xd);
        xVar22 = 7;
        goto code_r0x00011d37cc88;
      }
    }
    else {
      if (uVar21 == 6) {
        func_0x00011d37fcc0(10);
        xVar22 = 4;
        goto code_r0x00011d37cc88;
      }
      if (uVar21 == 7) {
        func_0x00011d37fcc0(9);
        xVar22 = 5;
        goto code_r0x00011d37cc88;
      }
    }
  }
  else {
    if (uVar21 == 0xb) {
      xVar22 = 6;
      goto code_r0x00011d37cca8;
    }
    if (uVar21 < 0xc) {
      if (uVar21 == 9) {
        func_0x00011d37fcc0(3);
        xVar22 = 3;
        goto code_r0x00011d37cc88;
      }
      if (uVar21 == 10) {
        func_0x00011d37fcc0(7);
        xVar22 = 3;
        goto code_r0x00011d37cc88;
      }
    }
    else {
      if (uVar21 == 0xd) {
        func_0x00011d37fcc0(1);
        xVar22 = 3;
        goto code_r0x00011d37cc88;
      }
      if (uVar21 < 0xd) {
        func_0x00011d37fcc0(2);
        xVar22 = 3;
        goto code_r0x00011d37cc88;
      }
      if (uVar21 == 0xe) {
        xVar22 = 9;
        goto code_r0x00011d37cc88;
      }
    }
  }
  uVar23 = func_0x00011d37fc20();
  pcVar8 = pcRam000000011d37de20;
  uVar25 = uVar23 & 0xffffffff;
  uVar21 = (uint4)uVar23;
  if (uVar21 == 8) {
code_r0x00011d37dccc:
    func_0x00011d37fcc0(uVar23);
    uVar25 = 10;
code_r0x00011d37ccec:
    func_0x00011d3806f0(uVar25,*pcRam000000011d37dd58);
    return;
  }
  if (uVar21 < 9) {
    if (uVar21 == 4) {
      func_0x00011d37fcc0(0xd);
      uVar25 = 10;
      goto code_r0x00011d37ccec;
    }
    if (4 < uVar21) {
      if (uVar21 == 6) {
        func_0x00011d37fcc0(10);
        uVar25 = 10;
      }
      else if (uVar21 < 7) {
        func_0x00011d37fcc0(0xb);
        uVar25 = 10;
      }
      else {
        func_0x00011d37fcc0(9);
        uVar25 = 10;
      }
      goto code_r0x00011d37ccec;
    }
    if (uVar21 == 2) {
      func_0x00011d37fcc0(0xf);
      uVar25 = 10;
      goto code_r0x00011d37ccec;
    }
    if (uVar21 == 3) {
      func_0x00011d37fcc0(0xe);
      uVar25 = 10;
      goto code_r0x00011d37ccec;
    }
  }
  else {
    if (uVar21 == 0xb) {
      func_0x00011d37fcc0(6);
      uVar25 = 10;
      goto code_r0x00011d37ccec;
    }
    if (uVar21 < 0xc) {
      if (uVar21 == 9) {
        func_0x00011d37fcc0(3);
        uVar25 = 10;
        goto code_r0x00011d37ccec;
      }
      if (uVar21 == 10) {
        func_0x00011d37fcc0(7);
        goto code_r0x00011d37ccec;
      }
    }
    else {
      if (uVar21 == 0xd) {
        uVar23 = 1;
        goto code_r0x00011d37dccc;
      }
      if (uVar21 < 0xd) {
        func_0x00011d37fcc0(2);
        uVar25 = 10;
        goto code_r0x00011d37ccec;
      }
      if (uVar21 == 0xe) {
        uVar25 = 0xb;
        goto code_r0x00011d37ccec;
      }
    }
  }
  if ((((*pcRam000000011d37de08 != '\0') && (*piRam000000011d37dd68 != 0)) && (*piRam000000011d37dd60 != 0)) &&
     ((char)piRam000000011d37dd80[1] == '\0')) {
    func_0x00011d37fcc0(*pxRam000000011d37de10);
    uVar25 = 10;
    goto code_r0x00011d37ccec;
  }
  if (*piRam000000011d37dd38 == 1) {
    *piRam000000011d37dd48 = 0x17;
    *puRam000000011d37dec0 = (uint4)*(uint2 *)(iRam000000011d37ddc8 + 0x189aa);
    return;
  }
  if (*piRam000000011d37dd38 == 2) {
    if ((*(int4 *)(iRam000000011d37dd50 + 0x14f8) == 2) && (0x1014 < *(uint2 *)(iRam000000011d37dd50 + 0xba4))) {
      *piRam000000011d37dd48 = 0x1e;
      return;
    }
    *piRam000000011d37dd48 = 0x20;
    return;
  }
  iVar19 = *piRam000000011d37de18;
  if (iVar19 == 1) {
code_r0x00011d37cf20:
    *piRam000000011d37dd48 = 0x22;
    xVar20 = func_0x00011d1fd5b0();
    *pxRam000000011d37dd88 = xVar20;
    if ((*piRam000000011d37dd90 != 1) && (*pcRam000000011d37dec8 == '\0')) {
      *pxRam000000011d37ded0 = 1;
      *pxRam000000011d37ded8 = 1;
      *pxRam000000011d37dee0 = 1;
      iVar18 = func_0x00011cf19d90();
      if (iVar18 == 0) {
        func_0x00011d276500(1);
      }
      func_0x00011d278eb0(0);
      iVar19 = func_0x00011d1f19e0(0x36,xRam000000011d37dee8);
      if (iVar19 != 1) {
        return;
      }
    }
    func_0x00011d377c10();
    return;
  }
  if (iVar19 == 0) {
    if (*pcRam000000011d37de20 != '\0') {
      func_0x00011d378af0(0);
      *pcVar8 = '\0';
      goto code_r0x00011d37cecc;
    }
  }
  else if (iVar19 == 2) {
code_r0x00011d37cecc:
    piVar6 = piRam000000011d37dd48;
    *piRam000000011d37dd48 = 0x23;
    xVar20 = func_0x00011d1fd5b0();
    *pxRam000000011d37dd88 = xVar20;
    if (((*piRam000000011d37dd90 != 1) && (*pcRam000000011d37dec8 == '\0')) &&
       (iVar19 = func_0x00011d1f19e0(0x37,xRam000000011d37def0), iVar19 != 1)) {
      return;
    }
    if (*piVar6 != 0x23) {
      func_0x00011d269dc0(0x127c);
    }
    *piRam000000011d37dd48 = 0x24;
    return;
  }
  if (*pcRam000000011d37de28 != '\0') goto code_r0x00011d37cf20;
  cVar11 = func_0x00011d3739f0();
  if (cVar11 == '\0') {
    if (*piRam000000011d37de30 == 0) {
      if (*(char *)(iRam000000011d37de38 + 0x224) == '\x01') {
        if (*(int4 *)(iRam000000011d37dd50 + 0xa74) == 1) goto code_r0x00011d37d074;
        *(xunknown4 *)(iRam000000011d37dd50 + 0xa74) = 1;
      }
      else {
        if (*(int4 *)(iRam000000011d37dd50 + 0xa74) == 3) goto code_r0x00011d37d074;
        *(xunknown4 *)(iRam000000011d37dd50 + 0xa74) = 3;
      }
      piVar6 = piRam000000011d37dd48;
      *piRam000000011d37dd48 = 0x25;
      xVar20 = func_0x00011d1fd5b0();
      *pxRam000000011d37dd88 = xVar20;
      iVar19 = func_0x00011d1f19e0(0x35,xRam000000011d37df80);
      if (iVar19 != 1) {
        return;
      }
      if (*piVar6 != 0x25) {
        func_0x00011d269dc0(0x127d);
      }
      goto code_r0x00011d37c074;
    }
    *piRam000000011d37de30 = *piRam000000011d37de30 + -1;
  }
code_r0x00011d37d074:
  cVar11 = func_0x00011d383f50();
  piVar6 = piRam000000011d37dd48;
  if ((cVar11 != '\0') && (*piRam000000011d37de40 == 0)) {
    cVar11 = func_0x00011d385360();
    cVar11 = (cVar11 == '\0') + '\f';
    goto code_r0x00011d37d1d0;
  }
  if (*pcRam000000011d37de48 != '\0') {
    cVar11 = '\x0f';
    goto code_r0x00011d37d1d0;
  }
  if (*piRam000000011d37de40 == 1) {
    *piRam000000011d37de40 = 2;
    cVar11 = '\f';
    goto code_r0x00011d37d1d0;
  }
  if (*piRam000000011d37de40 == 3) {
    *piRam000000011d37de40 = 0;
    cVar11 = '\r';
    goto code_r0x00011d37d1d0;
  }
  if (*pcRam000000011d37de50 != '\0') {
    *piRam000000011d37dd48 = 0x26;
    xVar20 = func_0x00011d1fd5b0();
    *pxRam000000011d37dd88 = xVar20;
    iVar19 = func_0x00011d1f19e0(0x4b,xRam000000011d37def8);
    if (iVar19 != 1) {
      return;
    }
    if (*piVar6 != 0x26) {
      func_0x00011d269dc0(0x127e);
    }
    *piRam000000011d37dd48 = 0;
    *pcRam000000011d37de50 = '\0';
    return;
  }
  if (*pcRam000000011d37de58 != '\0') {
    xVar20 = func_0x00011d1fd5b0();
    piVar6 = piRam000000011d37dd48;
    *pxRam000000011d37dd88 = xVar20;
    *piVar6 = 0x2a;
    iVar19 = func_0x00011d1f19e0(0x4c,xRam000000011d37df18,xRam000000011d37df10);
    if (iVar19 != 1) {
      return;
    }
    if (*piVar6 != 0x2a) {
      func_0x00011d269dc0(0x1284);
    }
    *piRam000000011d37dd48 = 0;
    *pcRam000000011d37de58 = '\0';
    *pxRam000000011d37df20 = 1;
    return;
  }
  if (*piRam000000011d37dd40 != 4) {
    return;
  }
  cVar11 = func_0x00011d378e70();
  if (cVar11 != '\0') {
    return;
  }
  cVar11 = func_0x00011d370d00();
  if ((cVar11 != '\0') && (cVar11 = func_0x00011d370ce0(), cVar11 == '\0')) {
    return;
  }
  cVar11 = func_0x00011d37b830();
  piVar6 = piRam000000011d37dd68;
  iVar24 = iRam000000011d37dd50;
  if (cVar11 != '\0') {
    return;
  }
  uVar10 = *(uint1 *)(iRam000000011d37de38 + 0x1e);
  if (uVar10 < 4) {
    if (uVar10 < 2) {
      if (uVar10 == 0) {
code_r0x00011d37db9c:
        if ((*piRam000000011d37dd68 == 5) || (*(char *)(iRam000000011d37dd50 + 0x1518) == -1))
        goto code_r0x00011d37dae4;
        bVar5 = true;
        *(xunknown4 *)(iRam000000011d37dd50 + 0xa80) = 1;
        *piVar6 = 5;
      }
      else {
        if (uVar10 != 1) goto code_r0x00011d37dacc;
        if (*piRam000000011d37dd68 == 1) goto code_r0x00011d37db94;
        *piRam000000011d37dd68 = 1;
        *(xunknown4 *)(iRam000000011d37dd50 + 0xa80) = 1;
        bVar5 = true;
      }
    }
    else if (*piRam000000011d37dd68 == 2) {
      if (*pcRam000000011d37de60 == *(char *)(iRam000000011d37dd50 + 0x8c0)) goto code_r0x00011d37db94;
      *pcRam000000011d37de60 = *(char *)(iRam000000011d37dd50 + 0x8c0);
      bVar5 = true;
      *(xunknown4 *)(iVar24 + 0xa80) = 1;
    }
    else {
      *piRam000000011d37dd68 = 2;
      bVar5 = true;
      *(xunknown4 *)(iRam000000011d37dd50 + 0xa80) = 1;
    }
  }
  else if (uVar10 == 4) {
    if (*piRam000000011d37dd68 == 3) {
code_r0x00011d37db94:
      bVar5 = false;
    }
    else {
      *piRam000000011d37dd68 = 3;
      bVar5 = true;
      *(xunknown4 *)(iRam000000011d37dd50 + 0xa80) = 1;
    }
  }
  else {
    if (uVar10 < 9) goto code_r0x00011d37db9c;
code_r0x00011d37dacc:
    if (*(char *)(iRam000000011d37dd50 + 0x1518) == '\x02') goto code_r0x00011d37db94;
code_r0x00011d37dae4:
    bVar5 = false;
    *piRam000000011d37dd68 = 5;
  }
  iVar24 = iRam000000011d37de38;
  piVar6 = piRam000000011d37dd60;
  uVar10 = *(uint1 *)(iRam000000011d37de38 + 0xcc);
  if (uVar10 == 4) {
    iVar19 = *piRam000000011d37dd60;
    if (*(int4 *)(iRam000000011d37dd50 + 0x1504) != 0) goto code_r0x00011d37d364;
    if ((*(char *)(iRam000000011d37de38 + 199) != '\x01') || (*(char *)(iRam000000011d37de38 + 0x27a) != '\0')) {
joined_r0x00011d37da6c:
      if (iVar19 != 1) goto code_r0x00011d37d968;
code_r0x00011d37d9e8:
      iVar19 = *piRam000000011d37dd60;
code_r0x00011d37d9f0:
      if (*(char *)(iRam000000011d37de38 + 0x27a) == '\x01') {
        bVar9 = false;
      }
      else {
        bVar9 = *(char *)(iRam000000011d37de38 + 0x505) != '\0';
      }
      if ((bool)*(char *)(iRam000000011d37dd50 + 0xa8a) == bVar9) goto code_r0x00011d37d378;
      goto code_r0x00011d37d968;
    }
    if (iVar19 == 2) {
code_r0x00011d37dc14:
      cVar11 = func_0x00011d370b60();
      goto joined_r0x00011d37dc1c;
    }
    cVar11 = func_0x00011d370b60();
    if (cVar11 == '\0') {
      if (*piVar6 == 1) goto code_r0x00011d37d9e8;
      goto code_r0x00011d37dc14;
    }
code_r0x00011d37d3b0:
    func_0x00011d378988();
    bVar9 = true;
  }
  else if (uVar10 < 5) {
    if (uVar10 == 3) {
      cVar11 = func_0x00011d3721f0();
      if (cVar11 == '\0') {
        if (*(char *)(iVar24 + 0x27a) == '\x01') {
          if (*piRam000000011d37dd60 == 1) goto code_r0x00011d37d9a4;
          goto code_r0x00011d37d968;
        }
        if (*piRam000000011d37dd60 != 2) {
          if (*(char *)(iVar24 + 0xe7) != '\b') goto code_r0x00011d37d3b0;
          goto code_r0x00011d37d364;
        }
        iVar19 = 2;
        if ((*(int4 *)(iRam000000011d37dd50 + 0x1500) - 3U < 2) && (*(char *)(iVar24 + 0xe7) == '\b'))
        goto code_r0x00011d37d968;
        goto code_r0x00011d37d378;
      }
    }
    else {
code_r0x00011d37d364:
      iVar19 = *piRam000000011d37dd60;
      if (iVar19 != 0) {
        if (iVar19 == 1) goto code_r0x00011d37d9f0;
code_r0x00011d37d378:
        if (*(char *)(iRam000000011d37de38 + 0x50d) == '\0') {
          uVar10 = 0;
        }
        else {
          uVar10 = *(uint1 *)(iRam000000011d37dd50 + 0x15bb) ^ 1;
        }
        if (*(uint1 *)(iRam000000011d37dd50 + 0xa8b) != uVar10) {
          if (iVar19 == 1) goto code_r0x00011d37d968;
          if (iVar19 == 2) goto code_r0x00011d37d3b0;
        }
      }
    }
code_r0x00011d37d9a4:
    bVar9 = false;
  }
  else {
    if ((6 < uVar10) || (iVar19 = *piRam000000011d37dd60, *(int4 *)(iRam000000011d37dd50 + 0x1504) != 0))
    goto code_r0x00011d37d364;
    if ((*(char *)(iRam000000011d37de38 + 199) != '\x01') || (*(char *)(iRam000000011d37de38 + 0x27a) != '\0'))
    goto joined_r0x00011d37da6c;
    if (iVar19 != 2) {
      cVar11 = func_0x00011d370b60();
      if ((cVar11 != '\0') &&
         ((*pcRam000000011d37de68 != '\0' ||
          (((cVar11 = func_0x00011d26e0a0(), cVar11 == '\0' && (cVar11 = func_0x00011d388bc0(), cVar11 != '\0')) &&
           (*(char *)(iRam000000011d37de38 + 0x111) == '\x01')))))) goto code_r0x00011d37d3b0;
      if (*piRam000000011d37dd60 == 1) goto code_r0x00011d37d9e8;
    }
    cVar11 = func_0x00011d370b60();
joined_r0x00011d37dc1c:
    if (cVar11 != '\0') goto code_r0x00011d37d364;
code_r0x00011d37d968:
    func_0x00011d378908(1);
    bVar9 = true;
  }
  cVar11 = func_0x00011d385c80();
  cVar16 = func_0x00011d385610();
  cVar17 = func_0x00011d388bc0();
  if ((cVar17 == '\0') || (cVar17 = func_0x00011d26dcf0(), cVar17 == '\0')) {
    puVar1 = puRam000000011d37df78;
    puRam000000011d37df78[1] = 0;
    uVar10 = *puVar1;
  }
  else {
    puRam000000011d37df78[1] = 1;
    uVar10 = 1;
  }
  iVar24 = iRam000000011d37dd50;
  *(uint1 *)(iRam000000011d37dd50 + 0x1484) =
       *(uint1 *)(iRam000000011d37dd50 + 0x1484) & 0xf8 |
       *(uint1 *)(iRam000000011d37dd50 + 0x1484) & 3 | (uVar10 & 1) << 2;
  uVar13 = *puRam000000011d37de70;
  if (uVar13 != uVar10) {
    *puRam000000011d37de70 = uVar10;
    *(xunknown4 *)(iVar24 + 0xa80) = 1;
  }
  iVar18 = func_0x00011d388640();
  piVar7 = piRam000000011d37dd80;
  if (((char)piRam000000011d37dd80[1] != '\0') || (bVar4 = false, *piRam000000011d37dd80 != iVar18)) {
    *piRam000000011d37dd80 = iVar18;
    *(int2 *)(iRam000000011d37dd50 + 0xa88) = iVar18;
    *(xunknown1 *)(piVar7 + 1) = 0;
    *(xunknown1 *)((int8)piVar7 + 3) = 1;
    bVar4 = true;
  }
  cVar17 = *pcRam000000011d37de78;
  if (cVar17 != '\0') {
    *pcRam000000011d37de78 = '\0';
  }
  iVar24 = iRam000000011d37dd50;
  if ((*piRam000000011d37dd60 == 0) && (*(int4 *)(iRam000000011d37dd50 + 0xa7c) == 0)) {
    return;
  }
  iVar19 = *piRam000000011d37dd68;
  if (iVar19 == 0) {
    return;
  }
  uVar21 = *puRam000000011d37dd70;
  if (uVar21 == 0) {
    return;
  }
  if (*piRam000000011d37dd78 == 0) {
    return;
  }
  if (cVar17 != '\0' || (((cVar11 != '\0' || bVar9) || (cVar16 != '\0' || bVar5)) || (bVar4 || uVar13 != uVar10))) {
    if (iVar19 == 2) {
      puVar1 = (uint1 *)(iRam000000011d37dd50 + 0x16aa);
      puVar2 = (uint1 *)(iRam000000011d37dd50 + 0x8c0);
      *(xunknown1 *)(iRam000000011d37dd50 + 0x1479) = 2;
      *(uint1 *)(iVar24 + 0x16aa) = *puVar1 & 0xf0 | *puVar1 & 7 | 4 | (*puVar2 & 1) << 3 | 1;
      *(uint1 *)(iVar24 + 0x1484) = *(uint1 *)(iVar24 + 0x1484) | 8;
      *(xunknown1 *)(iVar24 + 0xa8c) = 0;
      *(xunknown1 *)(iVar24 + 0xa8d) = 0;
    }
    else if (iVar19 == 3) {
      puVar1 = (uint1 *)(iRam000000011d37dd50 + 0x16aa);
      *(xunknown1 *)(iRam000000011d37dd50 + 0x1479) = 2;
      *(uint1 *)(iVar24 + 0x16aa) = *puVar1 & 0xf7 | 5;
      *(uint1 *)(iVar24 + 0x1484) = *(uint1 *)(iVar24 + 0x1484) | 8;
      *(xunknown1 *)(iVar24 + 0xa8c) = 1;
      *(xunknown1 *)(iVar24 + 0xa8d) = 0;
    }
    else {
      puVar1 = (uint1 *)(iRam000000011d37dd50 + 0x16aa);
      if (iVar19 == 1) {
        *(xunknown1 *)(iRam000000011d37dd50 + 0x1479) = 0;
        *(uint1 *)(iVar24 + 0x16aa) = *puVar1 & 0xf3 | 1;
        *(uint1 *)(iVar24 + 0x1484) = *(uint1 *)(iVar24 + 0x1484) | 8;
        *(xunknown1 *)(iVar24 + 0xa8c) = 0;
        *(xunknown1 *)(iVar24 + 0xa8d) = 0;
      }
      else {
        *(xunknown1 *)(iRam000000011d37dd50 + 0x1479) = 3;
        *(uint1 *)(iVar24 + 0x16aa) = *puVar1 & 0xf2;
        *(uint1 *)(iVar24 + 0x1484) = *(uint1 *)(iVar24 + 0x1484) & 0xf7;
        *(xunknown1 *)(iVar24 + 0xa8c) = 0;
        *(xunknown1 *)(iVar24 + 0xa8d) = 0;
      }
    }
    if (uVar21 == 3) {
      *(uint1 *)(iRam000000011d37dd50 + 0x16ab) = *(uint1 *)(iRam000000011d37dd50 + 0x16ab) | 0xc0;
    }
    else if (uVar21 < 4) {
      if (uVar21 == 2) {
        *(uint1 *)(iRam000000011d37dd50 + 0x16ab) = *(uint1 *)(iRam000000011d37dd50 + 0x16ab) & 0x7f | 0x40;
      }
    }
    else if (uVar21 == 4) {
      *(uint1 *)(iRam000000011d37dd50 + 0x16ab) = *(uint1 *)(iRam000000011d37dd50 + 0x16ab) & 0x3f;
    }
    else if (uVar21 == 5) {
      *(uint1 *)(iRam000000011d37dd50 + 0x16ab) = *(uint1 *)(iRam000000011d37dd50 + 0x16ab) & 0xbf | 0x80;
    }
    func_0x00011d385810();
    piVar6 = piRam000000011d37dd48;
    *piRam000000011d37dd48 = 0x11;
    xVar20 = func_0x00011d1fd5b0();
    *pxRam000000011d37dd88 = xVar20;
    iVar19 = func_0x00011d1f19e0(0xc,xRam000000011d37dea0,xRam000000011d37de98);
    if (iVar19 != 1) {
      return;
    }
    iVar19 = func_0x00011d1ea300();
    if (iVar19 == 0) {
      func_0x00011d377720();
      return;
    }
    if (*piVar6 != 0x11) {
      func_0x00011d269dc0(0x1271);
    }
    iVar19 = *(int4 *)(iRam000000011d37dd50 + 0xa7c);
    if ((iVar19 == 1) || (iVar19 == 2)) {
      *piRam000000011d37dd60 = iVar19;
    }
    iVar24 = iRam000000011d37dd50;
    *(xunknown4 *)(iRam000000011d37dd50 + 0xa84) = 0;
    *pxRam000000011d37dea8 = 0;
    *piRam000000011d37dd48 = 0;
    *(xunknown1 *)((int8)piRam000000011d37dd80 + 3) = 0;
    *(xunknown8 *)(iVar24 + 0xa7c) = 0;
    return;
  }
  cVar11 = func_0x00011d385c10();
  if (cVar11 == '\0') {
    cVar11 = func_0x00011d378530();
    if (cVar11 == '\0') {
      if ((*pcRam000000011d37de80 == '\0') || (*pcRam000000011d37de80 = '\0', *piRam000000011d37de88 != 1)) {
        cVar11 = func_0x00011d381840();
        if (cVar11 != '\0') {
          func_0x00011d381700();
          return;
        }
        if (*pcRam000000011d37de68 == '\0') {
          return;
        }
        *pcRam000000011d37de68 = '\0';
        xVar20 = func_0x00011d1fd5b0();
        *pxRam000000011d37dd88 = xVar20;
        *piRam000000011d37dd48 = 0x2f;
        iVar19 = func_0x00011d1f19e0(0xd,xRam000000011d37de90);
        if (iVar19 == 1) {
          func_0x00011d378210();
          return;
        }
        return;
      }
      xVar20 = func_0x00011d1fd5b0();
      piVar6 = piRam000000011d37dd48;
      *pxRam000000011d37dd88 = xVar20;
      xVar3 = *pxRam000000011d37df30;
      *piVar6 = 0x2d;
      iVar24 = iRam000000011d37dd50;
      *(xunknown1 *)(iRam000000011d37dd50 + 0xa4c) = xVar3;
      *(xunknown1 *)(iVar24 + 0xa4d) = *pxRam000000011d37df38;
      iVar19 = func_0x00011d1f19e0(0xe,xRam000000011d37df28);
    }
    else {
      xVar20 = func_0x00011d1fd5b0();
      piVar6 = piRam000000011d37dd48;
      *pxRam000000011d37dd88 = xVar20;
      *piVar6 = 0x2c;
      cVar11 = func_0x00011d378450();
      if (cVar11 == '\0') {
        iVar19 = func_0x00011d1f19e0(0x10,xRam000000011d37df28);
      }
      else {
        iVar19 = func_0x00011d1f19e0(0xf,xRam000000011d37df28);
      }
    }
    if (iVar19 != 1) {
      return;
    }
    if (1 < *piVar6 - 0x2cU) {
      func_0x00011d269dc0(0x129f);
    }
code_r0x00011d37c074:
    *piRam000000011d37dd48 = 0;
    return;
  }
  cVar11 = '\x0e';
code_r0x00011d37d1d0:
  func_0x00011d3858e0(cVar11,*pcRam000000011d37dd58);
  return;
}
