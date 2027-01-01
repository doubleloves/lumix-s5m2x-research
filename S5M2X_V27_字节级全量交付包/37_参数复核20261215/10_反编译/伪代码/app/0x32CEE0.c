
int4 F_32CEE0(void)

{
  uint1 uVar1;
  uint1 uVar2;
  uint1 uVar3;
  uint2 uVar4;
  uint8 *puVar5;
  char cVar6;
  char cVar7;
  uint1 uVar8;
  int4 iVar9;
  uint4 uVar10;
  int4 iVar11;
  int8 iVar12;
  xunknown8 xVar13;
  char *pcVar14;
  int8 iVar15;
  uint4 uVar16;
  uint2 uVar17;
  xunknown2 xVar18;
  uint4 uVar19;
  int8 iVar20;
  uint4 uVar21;
  uint8 uVar22;
  uint8 uVar23;
  char cVar24;
  
  uVar1 = *(uint1 *)(iRam000000011cd63bf8 + 0x8e);
  uVar22 = (uint8)uVar1;
  func_0x00011cd8d800();
  func_0x00011cd89c10(uVar22,uVar22);
  func_0x00011cd8a980(uVar22,uVar22);
  func_0x00011cd8ad10(uVar22,uVar22);
  cVar6 = func_0x00011cdaa360();
  iVar15 = iRam000000011cd63c08;
  uVar21 = (uint4)uVar1;
  if (cVar6 == '\0') {
    *(xunknown1 *)(iRam000000011cd63c08 + 0xce) = 0;
    *(xunknown4 *)(iVar15 + 0xd0) = 0;
  }
  else {
    func_0x00011cda9e70();
    iVar15 = iRam000000011cd63c08;
    uVar10 = (*(int4 *)(iRam000000011cd63c00 + (int8)(int4)uVar21 * 0x3cc + 0x388) + 100U) / 200;
    *(bool *)(iRam000000011cd63c08 + 0xce) = *(uint1 *)(iRam000000011cd63c10 + 0x62a9) <= uVar10;
    *(uint4 *)(iVar15 + 0xd0) = uVar10;
  }
  iVar15 = iRam000000011cd63c00;
  uVar2 = *(uint1 *)(iRam000000011cd63c18 + 10);
  uVar23 = (uint8)uVar2;
  if (*(int2 *)(iRam000000011cd63c18 + 8) == 0x2001) {
    if (uVar2 != 0) {
      cVar6 = '\0';
      pcVar14 = pcRam000000011cd63c20;
      do {
        if ((*pcVar14 != '\0') && (pcVar14[0x31] == '\0')) {
          cVar6 = *pcVar14;
        }
        pcVar14 = pcVar14 + 0x3cc;
      } while (pcVar14 != (char *)(iRam000000011cd63c00 + 0x730 + (uint8)(uint1)(uVar2 - 1) * 0x3cc));
      goto code_r0x00011cd62f78;
    }
code_r0x00011cd639ec:
    cVar24 = '\x01';
  }
  else {
    if (uVar2 == 0) goto code_r0x00011cd639ec;
    cVar6 = '\0';
code_r0x00011cd62f78:
    cVar24 = '\x01';
    uVar23 = 0;
    do {
      func_0x00011cd591a0(iVar15 + uVar23 * 0x3cc + 0x20);
      func_0x00011cd591a0(iVar15 + uVar23 * 0x3cc + 0xe8);
      uVar10 = (uint4)uVar23;
      iVar20 = (int8)(int4)uVar10;
      iVar12 = iVar15 + iVar20 * 0x3cc;
      iVar9 = *(int4 *)(iVar12 + 0xb8);
      uVar4 = *(int2 *)(iVar12 + 0x378) << 1;
      if (iVar9 - 1U < 2) {
        if (*(int2 *)(iRam000000011cd63c18 + 8) == 0x2001) {
          if (cVar6 == '\0') goto code_r0x00011cd63294;
          *(uint2 *)(iVar12 + 0x378) = uVar4;
          uVar17 = *(int2 *)(iVar12 + 0x37a) << 1;
          *(uint2 *)(iVar12 + 0x37a) = uVar17;
          goto code_r0x00011cd62ff8;
        }
        if (*(char *)(iVar12 + 0x364) == '\0') {
code_r0x00011cd63294:
          iVar9 = *(int4 *)(iRam000000011cd63c00 + iVar20 * 0x3cc + 0x180);
          if (uVar21 == uVar10) {
            cVar24 = '\x02';
          }
          goto code_r0x00011cd62fd8;
        }
        *(uint2 *)(iVar12 + 0x378) = uVar4;
        *(int2 *)(iVar12 + 0x37a) = *(int2 *)(iVar12 + 0x37a) << 1;
      }
      else {
code_r0x00011cd62fd8:
        iVar12 = iRam000000011cd63c00 + iVar20 * 0x3cc;
        *(uint2 *)(iVar12 + 0x378) = uVar4;
        uVar17 = *(int2 *)(iVar12 + 0x37a) << 1;
        *(uint2 *)(iVar12 + 0x37a) = uVar17;
        if (iVar9 == 4) {
          *(uint2 *)(iVar12 + 0x378) = uVar4 | 1;
        }
        else {
code_r0x00011cd62ff8:
          if (iVar9 == 5) {
            *(uint2 *)(iRam000000011cd63c00 + iVar20 * 0x3cc + 0x37a) = uVar17 | 1;
          }
        }
      }
      iVar12 = iVar20 * 0x3cc;
      *(xunknown4 *)(iVar12 + iRam000000011cd63c28 + 0xc) = 0;
      uVar19 = (uint4)*(uint2 *)(iRam000000011cd63c00 + iVar12 + 0x378);
      uVar16 = (uint4)*(uint2 *)(iRam000000011cd63c00 + iVar12 + 0x37a);
      cVar7 = '\b';
      do {
        if ((uVar19 >> 7 & 1) != 0) {
          *(int2 *)(iRam000000011cd63c00 + iVar12 + 0x37c) = *(int2 *)(iRam000000011cd63c00 + iVar12 + 0x37c) + 1;
        }
        uVar19 = (uVar19 & 0x7fff) << 1;
        cVar7 = cVar7 + -1;
      } while (cVar7 != '\0');
      cVar7 = '\b';
      do {
        if ((uVar16 >> 7 & 1) != 0) {
          iVar12 = iRam000000011cd63c00 + iVar20 * 0x3cc;
          *(int2 *)(iVar12 + 0x37e) = *(int2 *)(iVar12 + 0x37e) + 1;
        }
        uVar16 = (uVar16 & 0x7fff) << 1;
        cVar7 = cVar7 + -1;
      } while (cVar7 != '\0');
      uVar10 = uVar10 + 1 & 0xff;
      uVar23 = (uint8)uVar10;
    } while (uVar10 < *(uint1 *)(iRam000000011cd63c18 + 10));
    uVar23 = 0;
    if (*(uint1 *)(iRam000000011cd63c18 + 10) == 6) {
      xVar13 = func_0x00011cd5a730();
      uVar10 = (uint4)xVar13 & 0xff;
      uVar23 = (uint8)uVar10;
      if (uVar21 != uVar10) {
        func_0x00011cd89c10(xVar13,uVar10);
        func_0x00011cd8a980(uVar10,uVar23);
        func_0x00011cd8ad10(uVar10,uVar10);
      }
    }
  }
  iVar15 = iRam000000011cd63bf8;
  *(char *)(iRam000000011cd63bf8 + 0x8f) = (char)uVar23;
  iVar12 = iRam000000011cd63c00;
  if (((((((*(uint1 *)(*(int8 *)(iVar15 + 0x800) + 1) >> 6 & 1) != 0) &&
         (*(char *)(iRam000000011cd63c18 + 10) == '\x06')) && (*(int2 *)(iRam000000011cd63c18 + 8) == 0x2004)) &&
       ((*(int4 *)(iRam000000011cd63c30 + 0x2e28) == 0 && (*(char *)(iRam000000011cd63c30 + 0x1485) == '\x01')))) &&
      (*(char *)(iRam000000011cd63c30 + 0x2794) == '\0')) &&
     ((*(char *)(iRam000000011cd63c18 + 0x10e) == '\0' &&
      (func_0x00011cd591a0(iRam000000011cd63c00 + uVar23 * 0x3cc + 0x1b0),
      1 < *(int4 *)(iVar12 + (int8)(int4)uVar23 * 0x3cc + 0x248) - 1U)))) {
    cVar24 = '\x04';
  }
  iVar15 = iRam000000011cd63c08;
  *(xunknown1 *)(iRam000000011cd63c08 + 0x5c) = *(xunknown1 *)(iRam000000011cd63c08 + 0x5b);
  *(char *)(iVar15 + 0x5b) = cVar24;
  iVar20 = iRam000000011cd63c00;
  iVar15 = uVar22 * 0x3cc + 0x20 + iRam000000011cd63c00;
  func_0x00011cd5a9d0(iVar15);
  iVar12 = uVar22 * 0x3cc + 0xe8 + iVar20;
  func_0x00011cd5a9d0(iVar12);
  if (*(char *)(iRam000000011cd63c18 + 10) == '\x06') {
    func_0x00011cd5a9d0(iVar20 + uVar23 * 0x3cc + 0x1b0);
  }
  uVar4 = *(uint2 *)(iRam000000011cd63c18 + 8);
  if (uVar4 == 0x2001) {
    if (*(int2 *)((int8)puRam000000011cd63c38 + 0x36) == 0) {
      if (*(char *)(iRam000000011cd63c18 + 10) == '5') {
        func_0x00011cd55ac0();
      }
      else {
        func_0x00011cd56180(*(xunknown2 *)(iRam000000011cd63c10 + 0x63c4),
                            *(xunknown2 *)(iRam000000011cd63c10 + 0x63c6),
                            *(xunknown2 *)(iRam000000011cd63c10 + 0x63c8),
                            *(xunknown2 *)(iRam000000011cd63c10 + 0x63ca));
      }
    }
  }
  else if ((uVar4 & 0xfffd) == 0x2004) {
    if (*(int2 *)((int8)puRam000000011cd63c38 + 0x36) == 0) {
      func_0x00011cd57090(*(xunknown2 *)(iRam000000011cd63c10 + 0x63c4),*(xunknown2 *)(iRam000000011cd63c10 + 0x63c6),
                          *(xunknown2 *)(iRam000000011cd63c10 + 0x63c8),*(xunknown2 *)(iRam000000011cd63c10 + 0x63ca))
      ;
    }
  }
  else if ((uVar4 == 0x2005) && (*(int2 *)((int8)puRam000000011cd63c38 + 0x36) == 0)) {
    func_0x00011cd57750(*(xunknown2 *)(iRam000000011cd63c10 + 0x63c4),*(xunknown2 *)(iRam000000011cd63c10 + 0x63c6),
                        *(xunknown2 *)(iRam000000011cd63c10 + 0x63c8),*(xunknown2 *)(iRam000000011cd63c10 + 0x63ca));
  }
  if (((**(uint1 **)(iRam000000011cd63bf8 + 0x800) & 1) != 0) && (*(char *)(iRam000000011cd63c18 + 0xf0) == '\0')) {
    iVar20 = iRam000000011cd63c00 + (uint8)*(uint1 *)(iRam000000011cd63bf8 + 0x8e) * 0x3cc;
    if ((*(uint4 *)(iVar20 + 0xec) <
         *(int4 *)(iVar20 + 0x16c) + (uint4)*(uint2 *)(iRam000000011cd63c10 + 0x6398) * *(int4 *)(iVar20 + 0x174)) &&
       ((((int4)*(int2 *)(iRam000000011cd63bf8 + 0x710) < (int4)(uint4)*(uint2 *)(iRam000000011cd63c10 + 0x6364) &&
         (*(uint2 *)(iRam000000011cd63c10 + 0x6360) < *(uint2 *)(iVar20 + 0x35c))) &&
        ((int4)(uint4)*(uint2 *)(iRam000000011cd63c10 + 0x6362) <
         (int4)((uint4)*(uint2 *)(iVar20 + 0x35e) - (uint4)*(uint2 *)(iVar20 + 0x360)))))) {
      uVar4 = *(uint2 *)(iRam000000011cd63c10 + 0x6394);
    }
    else {
      uVar4 = *(uint2 *)(iRam000000011cd63c10 + 0x58a4);
    }
    if (*(uint2 *)(iRam000000011cd63c18 + 0x1c) < 0x30) {
      *(uint2 *)(iRam000000011cd63c08 + 0x14) = uVar4 >> 8;
    }
    else {
      *(uint2 *)(iRam000000011cd63c08 + 0x14) = uVar4 & 0xff;
    }
  }
  if (cVar24 == '\x01') {
    xVar18 = 0;
    if ((*(uint4 *)(iVar15 + 0x84) <= *(uint4 *)(iVar15 + 4)) && (uVar10 = *(uint4 *)(iVar15 + 0x8c), uVar10 != 0)) {
      uVar19 = 0;
      if (uVar10 != 0) {
        uVar19 = (*(uint4 *)(iVar15 + 4) - *(uint4 *)(iVar15 + 0x84)) / uVar10;
      }
      if (0xffff < uVar19) {
        uVar19 = 0xffff;
      }
      xVar18 = (xunknown2)uVar19;
    }
    *(xunknown2 *)(iRam000000011cd63c08 + 0x80) = xVar18;
    iVar9 = func_0x00011cd5f400(iVar15);
  }
  else if (cVar24 == '\x02') {
    xVar18 = 0;
    if ((*(uint4 *)(iVar12 + 0x84) <= *(uint4 *)(iVar12 + 4)) && (uVar10 = *(uint4 *)(iVar12 + 0x8c), uVar10 != 0)) {
      uVar19 = 0;
      if (uVar10 != 0) {
        uVar19 = (*(uint4 *)(iVar12 + 4) - *(uint4 *)(iVar12 + 0x84)) / uVar10;
      }
      if (0xffff < uVar19) {
        uVar19 = 0xffff;
      }
      xVar18 = (xunknown2)uVar19;
    }
    *(xunknown2 *)(iRam000000011cd63c08 + 0x80) = xVar18;
    iVar9 = func_0x00011cd5f400(iVar12);
  }
  else {
    xVar18 = 0;
    iVar12 = uVar23 * 0x3cc + 0x1b0 + iRam000000011cd63c00;
    if ((*(uint4 *)(iVar12 + 0x84) <= *(uint4 *)(iVar12 + 4)) && (uVar10 = *(uint4 *)(iVar12 + 0x8c), uVar10 != 0)) {
      uVar19 = 0;
      if (uVar10 != 0) {
        uVar19 = (*(uint4 *)(iVar12 + 4) - *(uint4 *)(iVar12 + 0x84)) / uVar10;
      }
      if (0xffff < uVar19) {
        uVar19 = 0xffff;
      }
      xVar18 = (xunknown2)uVar19;
    }
    *(xunknown2 *)(iRam000000011cd63c08 + 0x80) = xVar18;
    iVar9 = func_0x00011cd5f400();
  }
  if ((**(uint1 **)(iRam000000011cd63bf8 + 0x800) >> 2 & 1) == 0) {
    if ((**(uint1 **)(iRam000000011cd63bf8 + 0x800) >> 4 & 1) != 0) goto code_r0x00011cd63340;
code_r0x00011cd631f4:
    cVar6 = func_0x00011cd5dce0();
  }
  else {
    iVar12 = iRam000000011cd63bf8;
    func_0x00011cd580f0();
    if ((**(uint1 **)(iVar12 + 0x800) >> 4 & 1) == 0) goto code_r0x00011cd631f4;
code_r0x00011cd63340:
    func_0x00011cd58790();
    cVar6 = func_0x00011cd5dce0();
  }
  if (cVar6 == '\x01') {
    uVar2 = *(uint1 *)(iRam000000011cd63bf8 + 0x8e);
    uVar10 = (uint4)uVar2;
    if (cVar24 != '\x04') {
      iVar20 = (int8)(int4)uVar21;
      iVar12 = iRam000000011cd63c00 + iVar20 * 0x3cc;
      uVar21 = *(uint4 *)(iVar12 + 0x188);
      uVar19 = *(uint4 *)(iVar12 + 0x184);
      if (*(char *)(iRam000000011cd63c08 + 0x70) != '\0') {
        uVar21 = *(uint4 *)(iVar12 + 0x184);
        uVar19 = *(uint4 *)(iVar12 + 0x188);
      }
      if ((((*(uint4 *)(iVar12 + 0x1ac) < uVar19) && (*(uint4 *)(iVar12 + 0x1ac) < uVar21)) &&
          ((*(int4 *)(iVar15 + 0xac) < (int4)(uint4)*(uint2 *)(iRam000000011cd63c10 + 0x6280) ||
           ((**(uint1 **)(iRam000000011cd63bf8 + 0x800) >> 1 & 1) != 0)))) &&
         ((int4)(uint4)*(uint2 *)(iRam000000011cd63c10 + 0x6282) < *(int4 *)(iVar12 + 0x194))) {
        iVar12 = iRam000000011cd63c00 + (int8)(int4)uVar10 * 0x3cc;
        uVar4 = *(uint2 *)(iVar12 + 0x35c);
        uVar16 = 0;
        if (uVar4 != 0) {
          uVar16 = 0;
          if (uVar4 != 0) {
            uVar16 = ((uint4)*(uint2 *)(iRam000000011cd63c10 + 0x623c) * *(int4 *)(iVar12 + 0x24)) / (uint4)uVar4;
          }
        }
        if ((*(uint2 *)(iRam000000011cd63c00 + (int8)(int4)uVar10 * 0x3cc + 0x392) <= uVar16) ||
           (*(char *)(iRam000000011cd63c08 + 0xce) != '\0')) goto code_r0x00011cd6376c;
        uVar8 = *puRam000000011cd63c40;
        if (uVar8 != 0xff) {
          uVar3 = uVar8 + 1;
          uVar8 = uVar8 + 1;
          *puRam000000011cd63c40 = uVar3;
        }
      }
      else {
code_r0x00011cd6376c:
        uVar8 = *puRam000000011cd63c48;
        if (uVar8 != 0xff) {
          uVar8 = uVar8 + 1;
          *puRam000000011cd63c48 = uVar8;
        }
        if (*(uint2 *)(iRam000000011cd63c10 + 0x6288) < (uint2)uVar8) {
          *puRam000000011cd63c40 = 0;
        }
        else {
          uVar8 = *puRam000000011cd63c40;
          if (uVar8 != 0) goto code_r0x00011cd637b8;
        }
        *puRam000000011cd63c48 = 0;
        uVar8 = 0;
      }
code_r0x00011cd637b8:
      puVar5 = puRam000000011cd63c38;
      iVar12 = iRam000000011cd63c00;
      if (*(uint2 *)(iRam000000011cd63c18 + 0x1c) < 0x30) {
        uVar3 = *(uint1 *)(iRam000000011cd63c10 + 0x6286);
      }
      else {
        uVar3 = *(uint1 *)(iRam000000011cd63c10 + 0x6284);
      }
      if (((uVar3 < uVar8) &&
          (*(uint2 *)(iRam000000011cd63c10 + 0x627e) <
           *(uint2 *)(iRam000000011cd63c00 + (int8)(int4)uVar10 * 0x3cc + 0x35c))) && (*pcRam000000011cd63c50 == '\0')
         ) {
        if (uVar21 < uVar19) {
          if ((*puRam000000011cd63c38 & 0xffff000000) == 0) {
            iVar12 = iRam000000011cd63c00 + iVar20 * 0x3cc;
            iVar11 = 9;
            *(xunknown4 *)(iVar15 + 0x98) = 9;
            *(xunknown4 *)(iVar12 + 0x180) = 9;
          }
          else {
            *(xunknown1 *)((int8)puRam000000011cd63c38 + 3) = 0;
            *(xunknown1 *)((int8)puVar5 + 4) = 0;
            *(uint1 *)(iRam000000011cd63bf8 + 0x6fc) = *(uint1 *)(iRam000000011cd63bf8 + 0x6fc) & 0xbf;
            iVar11 = 0xc;
            *(xunknown4 *)(iVar15 + 0x98) = 0xc;
            *(xunknown4 *)(iVar12 + iVar20 * 0x3cc + 0x180) = 0xc;
          }
        }
        else {
          iVar12 = iRam000000011cd63c00 + iVar20 * 0x3cc;
          iVar11 = 8;
          *(xunknown4 *)(iVar15 + 0x98) = 8;
          *(xunknown4 *)(iVar12 + 0x180) = 8;
        }
        if (iVar9 - 4U < 3) {
          iVar9 = iVar11;
        }
      }
    }
    if ((uint4)uVar2 <= (uint4)*(uint1 *)(iRam000000011cd63c18 + 10) &&
        *(uint1 *)(iRam000000011cd63c18 + 10) != uVar10) {
      cVar6 = func_0x00011cd5ac40(uVar2,3);
      if (cVar6 != '\0') {
        *pcRam000000011cd63c50 = '\0';
      }
      if (*(uint1 *)(iRam000000011cd63bf8 + 0x8e) < *(uint1 *)(iRam000000011cd63c18 + 10)) {
        cVar6 = func_0x00011cd5af60(*(uint1 *)(iRam000000011cd63bf8 + 0x8e),3);
        iVar15 = iRam000000011cd63c08;
        if (cVar6 != '\0') {
          cVar6 = *pcRam000000011cd63c50;
          *(xunknown2 *)(iRam000000011cd63c08 + 0x24) = 0;
          *(xunknown2 *)(iVar15 + 0x22) = 0;
          *(xunknown2 *)(iVar15 + 0x26) = 0;
          if (cVar6 == '\0') {
            *(xunknown2 *)(iVar15 + 0x28) = 0;
          }
        }
      }
    }
    cVar6 = func_0x00011cd55010();
    iVar15 = iRam000000011cd63c08;
    if (cVar6 != '\0') {
      cVar6 = *pcRam000000011cd63c50;
      *(xunknown2 *)(iRam000000011cd63c08 + 0x24) = 0;
      *(xunknown2 *)(iVar15 + 0x22) = 0;
      *(xunknown2 *)(iVar15 + 0x26) = 0;
      if (cVar6 == '\0') {
        *(xunknown2 *)(iVar15 + 0x28) = 0;
      }
    }
    if ((uint2)(*(int2 *)(iRam000000011cd63c18 + 8) + 0xdffcU) < 3) {
      if (*(int4 *)(iRam000000011cd63c30 + 0x2e74) == 4) {
        *puRam000000011cd63c40 = 0;
        *puRam000000011cd63c48 = 0;
        *pcRam000000011cd63c50 = '\0';
        iVar15 = iRam000000011cd63c08;
        *(xunknown2 *)(iRam000000011cd63c08 + 0x56) = 0;
        *(xunknown2 *)(iVar15 + 0x1e) = 0;
        *(xunknown2 *)(iVar15 + 0x20) = 0;
        *(xunknown2 *)(iVar15 + 0x24) = 0;
        *(xunknown2 *)(iVar15 + 0x40) = 0;
        *(xunknown2 *)(iVar15 + 0x3c) = 0;
        *(xunknown2 *)(iVar15 + 8) = 0;
      }
      if (*(char *)(iRam000000011cd63c08 + 0x2a) != '\0') {
        iVar15 = iRam000000011cd63c08;
        cVar6 = func_0x00011cd5dd40();
        if (cVar6 == '\x01') {
          *(xunknown2 *)(iVar15 + 0x1e) = 0;
          *(xunknown2 *)(iVar15 + 0x20) = 0;
          *(xunknown2 *)(iVar15 + 0x24) = 0;
          *(xunknown2 *)(iVar15 + 0x22) = 0;
          *(xunknown2 *)(iVar15 + 0x26) = 0;
          if (*pcRam000000011cd63c50 == '\0') {
            *(xunknown2 *)(iVar15 + 0x28) = 0;
          }
        }
      }
    }
    if ((((*(uint4 *)(iRam000000011cd63c18 + 8) & 0xffffff) == 0x352001) &&
        ((uint1)(*(char *)(iRam000000011cd63c08 + 0x5b) - 1U) < 2)) &&
       (*(char *)(iRam000000011cd63c08 + 0xce) != '\0')) {
      iVar15 = iRam000000011cd63c08;
      cVar6 = func_0x00011cd5dd40();
      if (cVar6 == '\x01') {
        *(xunknown2 *)(iVar15 + 0x1e) = 0;
        *(xunknown2 *)(iVar15 + 0x20) = 0;
        *(xunknown2 *)(iVar15 + 0x24) = 0;
        *(xunknown2 *)(iVar15 + 0x22) = 0;
        *(xunknown2 *)(iVar15 + 0x26) = 0;
        if (*pcRam000000011cd63c50 == '\0') {
          *(xunknown2 *)(iVar15 + 0x28) = 0;
        }
      }
    }
  }
  if (iVar9 == 3) {
    if (cVar24 == '\x01') {
      iVar15 = iRam000000011cd63c00 + (int8)(int4)(uint4)uVar1 * 0x3cc;
      xVar18 = *(xunknown2 *)(iVar15 + 0xb4);
      *(xunknown2 *)(iVar15 + 0x374) = xVar18;
      *(xunknown2 *)(iRam000000011cd63bf8 + 0x5a0) = xVar18;
    }
    else {
      if (cVar24 != '\x02') {
        iVar15 = iRam000000011cd63c00 + (int8)(int4)uVar23 * 0x3cc;
        xVar18 = *(xunknown2 *)(iVar15 + 0x244);
        *(xunknown2 *)(iVar15 + 0x374) = xVar18;
        *(xunknown2 *)(iRam000000011cd63bf8 + 0x5a0) = xVar18;
        uVar1 = **(uint1 **)(iRam000000011cd63bf8 + 0x808);
        goto joined_r0x00011cd635ec;
      }
      iVar15 = iRam000000011cd63c00 + (int8)(int4)(uint4)uVar1 * 0x3cc;
      xVar18 = *(xunknown2 *)(iVar15 + 0x17c);
      *(xunknown2 *)(iVar15 + 0x374) = xVar18;
      *(xunknown2 *)(iRam000000011cd63bf8 + 0x5a0) = xVar18;
    }
  }
  uVar1 = **(uint1 **)(iRam000000011cd63bf8 + 0x808);
joined_r0x00011cd635ec:
  if ((uVar1 >> 2 & 1) == 0) {
    cVar6 = func_0x00011cdaf430();
  }
  else {
    func_0x00011cd59450();
    cVar6 = func_0x00011cdaf430();
  }
  if ((cVar6 == '\0') || (cVar6 = func_0x00011cdc0020(1), cVar6 == '\0')) {
    *puRam000000011cd63c58 = 0;
  }
  else {
    if (*puRam000000011cd63c58 < 4) {
      *puRam000000011cd63c58 = *puRam000000011cd63c58 + 1;
      return iVar9;
    }
    func_0x00011cdc0130(0);
    *(uint1 *)(iRam000000011cd63bf8 + 0x706) = *(uint1 *)(iRam000000011cd63bf8 + 0x706) & 0xdd;
  }
  return iVar9;
}
