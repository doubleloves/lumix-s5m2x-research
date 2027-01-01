
int4 F_32C010(void)

{
  int4 iVar1;
  int4 iVar2;
  uint1 uVar3;
  uint1 uVar4;
  uint2 uVar5;
  xunknown2 xVar6;
  uint1 uVar7;
  uint8 *puVar8;
  char cVar9;
  char cVar10;
  uint1 uVar11;
  int4 iVar12;
  uint4 uVar13;
  int4 iVar14;
  xunknown8 xVar15;
  int8 iVar16;
  uint4 uVar17;
  int8 iVar18;
  uint2 uVar19;
  xunknown2 xVar20;
  uint4 uVar21;
  int8 iVar22;
  xunknown1 **ppxVar23;
  int4 extraout_w8;
  uint1 uVar24;
  uint4 extraout_w9;
  int8 *extraout_x10;
  uint4 extraout_w11;
  int8 iVar25;
  int8 extraout_x12;
  int8 extraout_x13;
  int8 iVar26;
  uint4 uVar27;
  uint8 uVar28;
  uint8 uVar29;
  
  uVar3 = *(uint1 *)(iRam000000011cd62e78 + 0x8e);
  uVar28 = (uint8)uVar3;
  func_0x00011cd8d800();
  func_0x00011cd89c10(uVar28,uVar28);
  func_0x00011cd8a980(uVar28,uVar28);
  func_0x00011cd8afa0(uVar28,uVar28);
  cVar9 = func_0x00011cdaa360();
  iVar16 = iRam000000011cd62e88;
  uVar27 = (uint4)uVar3;
  if (cVar9 == '\0') {
    *(xunknown1 *)(iRam000000011cd62e88 + 0xce) = 0;
    *(xunknown4 *)(iVar16 + 0xd0) = 0;
  }
  else {
    func_0x00011cda9e70();
    iVar16 = iRam000000011cd62e88;
    uVar21 = (*(int4 *)(iRam000000011cd62e80 + (int8)(int4)uVar27 * 0x3cc + 0x388) + 100U) / 200;
    *(bool *)(iRam000000011cd62e88 + 0xce) = *(uint1 *)(iRam000000011cd62e90 + 0x62a8) <= uVar21;
    *(uint4 *)(iVar16 + 0xd0) = uVar21;
  }
  uVar4 = *(uint1 *)(iRam000000011cd62e98 + 10);
  uVar29 = (uint8)uVar4;
  if (*(int2 *)(iRam000000011cd62e98 + 8) == 0x2001) {
    if (uVar4 == 0) goto code_r0x00011cd62a60;
    iVar16 = iRam000000011cd62ea0;
    do {
      iVar16 = iVar16 + 0x3cc;
    } while (iRam000000011cd62e80 + 0x730 + (uint8)(uint1)(uVar4 - 1) * 0x3cc != iVar16);
code_r0x00011cd620a0:
    cVar9 = '\x01';
    uVar29 = 0;
    ppxVar23 = &pxRam000000011cd62000;
    iVar25 = 0x3cc;
    iVar16 = iRam000000011cd62e80;
    do {
      func_0x00011cd54e30(iVar16 + uVar29 * iVar25 + 0x20);
      func_0x00011cd54e30(iVar16 + extraout_x13 + 0xe8);
      iVar26 = (int8)(int4)extraout_w11;
      iVar25 = iVar16 + iVar26 * extraout_x12;
      iVar12 = *(int4 *)(iVar25 + 0xb8);
      uVar5 = *(int2 *)(iVar25 + 0x378) << 1;
      if (iVar12 - 1U < 2) {
        if (*(uint2 *)(iRam000000011cd62e98 + 8) == extraout_w9) {
          if (extraout_w8 == 0) goto code_r0x00011cd623c0;
          *(uint2 *)(iVar25 + 0x378) = uVar5;
          uVar19 = *(int2 *)(iVar25 + 0x37a) << 1;
          *(uint2 *)(iVar25 + 0x37a) = uVar19;
          goto code_r0x00011cd62120;
        }
        if (*(char *)(iVar25 + 0x364) == '\0') {
code_r0x00011cd623c0:
          iVar12 = *(int4 *)(*extraout_x10 + iVar26 * extraout_x12 + 0x180);
          if (uVar27 == extraout_w11) {
            cVar9 = '\x02';
          }
          goto code_r0x00011cd62100;
        }
        *(uint2 *)(iVar25 + 0x378) = uVar5;
        *(int2 *)(iVar25 + 0x37a) = *(int2 *)(iVar25 + 0x37a) << 1;
      }
      else {
code_r0x00011cd62100:
        iVar25 = *extraout_x10 + iVar26 * extraout_x12;
        *(uint2 *)(iVar25 + 0x378) = uVar5;
        uVar19 = *(int2 *)(iVar25 + 0x37a) << 1;
        *(uint2 *)(iVar25 + 0x37a) = uVar19;
        if (iVar12 == 4) {
          *(uint2 *)(iVar25 + 0x378) = uVar5 | 1;
        }
        else {
code_r0x00011cd62120:
          if (iVar12 == 5) {
            *(uint2 *)(*extraout_x10 + iVar26 * extraout_x12 + 0x37a) = uVar19 | 1;
          }
        }
      }
      iVar25 = iVar26 * extraout_x12;
      *(xunknown4 *)(ppxVar23[0x1d5] + iVar25 + 0xc) = 0;
      uVar21 = (uint4)*(uint2 *)(*extraout_x10 + iVar25 + 0x378);
      uVar17 = (uint4)*(uint2 *)(*extraout_x10 + iVar25 + 0x37a);
      cVar10 = '\b';
      do {
        if ((uVar21 >> 7 & 1) != 0) {
          *(int2 *)(*extraout_x10 + iVar25 + 0x37c) = *(int2 *)(*extraout_x10 + iVar25 + 0x37c) + 1;
        }
        uVar21 = (uVar21 & 0x7fff) << 1;
        cVar10 = cVar10 + -1;
      } while (cVar10 != '\0');
      cVar10 = '\b';
      do {
        if ((uVar17 >> 7 & 1) != 0) {
          iVar25 = *extraout_x10 + iVar26 * extraout_x12;
          *(int2 *)(iVar25 + 0x37e) = *(int2 *)(iVar25 + 0x37e) + 1;
        }
        uVar17 = (uVar17 & 0x7fff) << 1;
        cVar10 = cVar10 + -1;
      } while (cVar10 != '\0');
      uVar21 = extraout_w11 + 1 & 0xff;
      uVar29 = (uint8)uVar21;
      iVar25 = extraout_x12;
    } while (uVar21 < *(uint1 *)(iRam000000011cd62e98 + 10));
    uVar29 = 0;
    if (*(uint1 *)(iRam000000011cd62e98 + 10) == 6) {
      xVar15 = func_0x00011cd5a730();
      uVar21 = (uint4)xVar15 & 0xff;
      uVar29 = (uint8)uVar21;
      if (uVar27 != uVar21) {
        func_0x00011cd89c10(xVar15,uVar21);
        func_0x00011cd8a980(uVar21,uVar29);
        func_0x00011cd8afa0(uVar21,uVar21);
      }
    }
  }
  else {
    if (uVar4 != 0) goto code_r0x00011cd620a0;
code_r0x00011cd62a60:
    cVar9 = '\x01';
  }
  iVar16 = iRam000000011cd62e78;
  *(char *)(iRam000000011cd62e78 + 0x8f) = (char)uVar29;
  if ((((((*(char *)(*(int8 *)(iVar16 + 0x800) + 1) < '\0') && (*(char *)(iRam000000011cd62e98 + 10) == '\x06')) &&
        (*(int2 *)(iRam000000011cd62e98 + 8) == 0x2004)) &&
       ((*(int4 *)(iRam000000011cd62eb0 + 0x2e28) == 0 && (*(char *)(iRam000000011cd62eb0 + 0x1485) == '\x01')))) &&
      (*(char *)(iRam000000011cd62eb0 + 0x2794) == '\0')) && (*(char *)(iRam000000011cd62e98 + 0x10e) == '\0')) {
    iVar25 = 0x3cc;
    iVar16 = iRam000000011cd62e80;
    func_0x00011cd54e30(iRam000000011cd62e80 + uVar29 * 0x3cc + 0x1b0);
    if (1 < *(int4 *)(iVar16 + (int4)uVar29 * iVar25 + 0x248) - 1U) {
      cVar9 = '\x04';
    }
  }
  iVar16 = iRam000000011cd62e88;
  *(xunknown1 *)(iRam000000011cd62e88 + 0x5c) = *(xunknown1 *)(iRam000000011cd62e88 + 0x5b);
  if (((*(char *)(iVar16 + 0x5d) == cVar9) && (*(char *)(iVar16 + 0xc4) == '\0')) ||
     ((*(uint1 *)(*(int8 *)(iRam000000011cd62e78 + 0x800) + 1) >> 3 & 1) != 0)) {
    *(char *)(iRam000000011cd62e88 + 0x5b) = cVar9;
  }
  *(char *)(iRam000000011cd62e88 + 0x5d) = cVar9;
  iVar26 = iRam000000011cd62e80;
  iVar16 = uVar28 * 0x3cc + 0x20 + iRam000000011cd62e80;
  func_0x00011cd5a9d0(iVar16);
  iVar25 = uVar28 * 0x3cc + 0xe8 + iVar26;
  func_0x00011cd5a9d0(iVar25);
  if (*(char *)(iRam000000011cd62e98 + 10) == '\x06') {
    func_0x00011cd5a9d0(iVar26 + uVar29 * 0x3cc + 0x1b0);
  }
  uVar5 = *(uint2 *)(iRam000000011cd62e98 + 8);
  if (uVar5 == 0x2001) {
    if (*(int2 *)((int8)puRam000000011cd62eb8 + 0x36) == 0) {
      if ((*(uint1 *)(iRam000000011cd62eb0 + 0xddc) >> 4 & 1) == 0) {
        xVar20 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63cc);
        xVar6 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63d0);
      }
      else {
        xVar20 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63ce);
        xVar6 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63d2);
      }
      if (*(char *)(iRam000000011cd62e98 + 10) == '5') {
        func_0x00011cd55ac0(xVar20,xVar6);
      }
      else {
        func_0x00011cd56180(xVar20,xVar6,*(xunknown2 *)(iRam000000011cd62e90 + 0x63d4),
                            *(xunknown2 *)(iRam000000011cd62e90 + 0x63d6));
      }
    }
code_r0x00011cd62290:
    uVar4 = **(uint1 **)(iRam000000011cd62e78 + 0x800);
    iVar26 = iRam000000011cd62e78;
    iVar22 = iRam000000011cd62e88;
  }
  else {
    if ((uVar5 & 0xfffd) != 0x2004) {
      if ((uVar5 == 0x2005) && (*(int2 *)((int8)puRam000000011cd62eb8 + 0x36) == 0)) {
        if ((*(uint1 *)(iRam000000011cd62eb0 + 0xddc) >> 4 & 1) == 0) {
          xVar20 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63cc);
          xVar6 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63d0);
        }
        else {
          xVar20 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63ce);
          xVar6 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63d2);
        }
        func_0x00011cd57750(xVar20,xVar6,*(xunknown2 *)(iRam000000011cd62e90 + 0x63d4),
                            *(xunknown2 *)(iRam000000011cd62e90 + 0x63d6));
      }
      goto code_r0x00011cd62290;
    }
    if (*(int2 *)((int8)puRam000000011cd62eb8 + 0x36) != 0) goto code_r0x00011cd62290;
    if ((*(uint1 *)(iRam000000011cd62eb0 + 0xddc) >> 4 & 1) == 0) {
      xVar20 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63cc);
      xVar6 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63d0);
    }
    else {
      xVar20 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63ce);
      xVar6 = *(xunknown2 *)(iRam000000011cd62e90 + 0x63d2);
    }
    func_0x00011cd57090(xVar20,xVar6,*(xunknown2 *)(iRam000000011cd62e90 + 0x63d4),
                        *(xunknown2 *)(iRam000000011cd62e90 + 0x63d6));
    uVar4 = **(uint1 **)(iRam000000011cd62e78 + 0x800);
    iVar26 = iRam000000011cd62e78;
    iVar22 = iRam000000011cd62e88;
  }
  iRam000000011cd62e78 = iVar26;
  iRam000000011cd62e88 = iVar22;
  if ((uVar4 & 1) != 0) {
    iVar18 = iRam000000011cd62e80 + (uint8)*(uint1 *)(iVar26 + 0x8e) * 0x3cc;
    if ((((*(uint4 *)(iVar18 + 0xec) <
           *(int4 *)(iVar18 + 0x16c) + (uint4)*(uint2 *)(iRam000000011cd62e90 + 0x6398) * *(int4 *)(iVar18 + 0x174))
         && ((int4)*(int2 *)(iVar26 + 0x710) < (int4)(uint4)*(uint2 *)(iRam000000011cd62e90 + 0x6364))) &&
        (*(uint2 *)(iRam000000011cd62e90 + 0x6360) < *(uint2 *)(iVar18 + 0x35c))) &&
       ((int4)(uint4)*(uint2 *)(iRam000000011cd62e90 + 0x6362) <
        (int4)((uint4)*(uint2 *)(iVar18 + 0x35e) - (uint4)*(uint2 *)(iVar18 + 0x360)))) {
      uVar19 = *(uint2 *)(iRam000000011cd62e90 + 0x6396) >> 8;
      uVar5 = *(uint2 *)(iRam000000011cd62e90 + 0x6396) & 0xff;
      if (*(uint2 *)(iRam000000011cd62e98 + 0x1c) < 0x30) {
        uVar5 = uVar19;
      }
      *(uint2 *)(iVar22 + 0x14) = uVar5;
      if ((1 < *(uint2 *)(iVar26 + 0x71a)) && (*(char *)(iVar22 + 0xdc) == '\0')) {
        *(uint2 *)(iVar22 + 0x14) = uVar19;
      }
    }
    else {
      uVar19 = *(uint2 *)(iRam000000011cd62e90 + 0x58e4) >> 8;
      uVar5 = *(uint2 *)(iRam000000011cd62e90 + 0x58e4) & 0xff;
      if (*(uint2 *)(iRam000000011cd62e98 + 0x1c) < 0x30) {
        uVar5 = uVar19;
      }
      *(uint2 *)(iVar22 + 0x14) = uVar5;
      if ((1 < *(uint2 *)(iRam000000011cd62e78 + 0x71a)) && (*(char *)(iVar22 + 0xdc) == '\0')) {
        *(uint2 *)(iVar22 + 0x14) = uVar19;
      }
    }
  }
  if (*(char *)(iRam000000011cd62e88 + 0x5b) == '\x01') {
    xVar20 = 0;
    if ((*(uint4 *)(iVar16 + 0x84) <= *(uint4 *)(iVar16 + 4)) && (uVar21 = *(uint4 *)(iVar16 + 0x8c), uVar21 != 0)) {
      uVar17 = 0;
      if (uVar21 != 0) {
        uVar17 = (*(uint4 *)(iVar16 + 4) - *(uint4 *)(iVar16 + 0x84)) / uVar21;
      }
      if (0xffff < uVar17) {
        uVar17 = 0xffff;
      }
      xVar20 = (xunknown2)uVar17;
    }
    *(xunknown2 *)(iRam000000011cd62e88 + 0x80) = xVar20;
    iVar12 = func_0x00011cd5de70(iVar16);
  }
  else if (*(char *)(iRam000000011cd62e88 + 0x5b) == '\x02') {
    xVar20 = 0;
    if ((*(uint4 *)(iVar25 + 0x84) <= *(uint4 *)(iVar25 + 4)) && (uVar21 = *(uint4 *)(iVar25 + 0x8c), uVar21 != 0)) {
      uVar17 = 0;
      if (uVar21 != 0) {
        uVar17 = (*(uint4 *)(iVar25 + 4) - *(uint4 *)(iVar25 + 0x84)) / uVar21;
      }
      if (0xffff < uVar17) {
        uVar17 = 0xffff;
      }
      xVar20 = (xunknown2)uVar17;
    }
    *(xunknown2 *)(iRam000000011cd62e88 + 0x80) = xVar20;
    iVar12 = func_0x00011cd5de70(iVar25);
  }
  else {
    iVar25 = uVar29 * 0x3cc + 0x1b0 + iRam000000011cd62e80;
    xVar20 = 0;
    if ((*(uint4 *)(iVar25 + 0x84) <= *(uint4 *)(iVar25 + 4)) && (uVar21 = *(uint4 *)(iVar25 + 0x8c), uVar21 != 0)) {
      uVar17 = 0;
      if (uVar21 != 0) {
        uVar17 = (*(uint4 *)(iVar25 + 4) - *(uint4 *)(iVar25 + 0x84)) / uVar21;
      }
      if (0xffff < uVar17) {
        uVar17 = 0xffff;
      }
      xVar20 = (xunknown2)uVar17;
    }
    *(xunknown2 *)(iRam000000011cd62e88 + 0x80) = xVar20;
    iVar12 = func_0x00011cd5de70();
  }
  if ((**(uint1 **)(iRam000000011cd62e78 + 0x800) >> 2 & 1) == 0) {
    if ((**(uint1 **)(iRam000000011cd62e78 + 0x800) >> 4 & 1) == 0) goto code_r0x00011cd62310;
code_r0x00011cd62508:
    func_0x00011cd58790();
    cVar9 = func_0x00011cd5dce0();
  }
  else {
    iVar25 = iRam000000011cd62e78;
    func_0x00011cd580f0();
    if ((**(uint1 **)(iVar25 + 0x800) >> 4 & 1) != 0) goto code_r0x00011cd62508;
code_r0x00011cd62310:
    cVar9 = func_0x00011cd5dce0();
  }
  if (cVar9 == '\x01') {
    uVar4 = *(uint1 *)(iRam000000011cd62e78 + 0x8e);
    uVar21 = (uint4)uVar4;
    if (*(char *)(iRam000000011cd62e88 + 0x5b) != '\x04') {
      iVar14 = *(int4 *)(iRam000000011cd62e88 + 100);
      if (iVar14 == -0x800000) {
        uVar17 = 0;
        uVar24 = 0;
        uVar11 = 0;
      }
      else {
        iVar1 = *(int4 *)(iRam000000011cd62e88 + 0x60);
        iVar2 = *(int4 *)(iRam000000011cd62e88 + 0x68);
        if (iVar2 == -0x800000) {
          uVar17 = (uint4)(iVar1 < iVar14);
          uVar24 = 0;
          uVar11 = iVar14 <= iVar1;
        }
        else {
          uVar7 = 1;
          uVar24 = uVar7;
          if (iVar1 < iVar14) {
            if (iVar14 < iVar2) {
              uVar17 = 2;
              uVar11 = 0;
            }
            else {
              uVar24 = 0;
              if (iVar1 < iVar2) {
                uVar24 = 2;
              }
              uVar11 = 2;
              if (iVar1 < iVar2) {
                uVar11 = 0;
              }
              uVar17 = 1;
            }
          }
          else if (iVar1 < iVar2) {
            uVar17 = 2;
            uVar24 = 0;
            uVar11 = uVar7;
          }
          else {
            uVar17 = 0;
            if (iVar14 < iVar2) {
              uVar24 = 2;
            }
            uVar11 = 2;
            if (iVar14 < iVar2) {
              uVar11 = uVar7;
            }
          }
        }
      }
      iVar22 = (int8)(int4)uVar27;
      iVar26 = iVar22 * 0xf3;
      uVar27 = *(uint4 *)(iRam000000011cd62e80 + (iVar26 + (uint8)uVar11) * 4 + 0x184);
      uVar17 = *(uint4 *)(iRam000000011cd62e80 + (iVar26 + (int4)uVar17) * 4 + 0x184);
      iVar25 = iRam000000011cd62e80 + iVar22 * 0x3cc;
      uVar13 = *(uint4 *)(iVar25 + 0x1ac);
      if ((((uVar13 < uVar27) && (uVar13 < uVar17)) &&
          (uVar13 < *(uint4 *)(iRam000000011cd62e80 + (iVar26 + (uint8)uVar24) * 4 + 0x184))) &&
         (((*(int4 *)(iVar16 + 0xac) < (int4)(uint4)*(uint2 *)(iRam000000011cd62e90 + 0x628a) ||
           ((**(uint1 **)(iRam000000011cd62e78 + 0x800) >> 1 & 1) != 0)) &&
          ((int4)(uint4)*(uint2 *)(iRam000000011cd62e90 + 0x628c) < *(int4 *)(iVar25 + 0x194))))) {
        iVar25 = iRam000000011cd62e80 + (int8)(int4)uVar21 * 0x3cc;
        uVar5 = *(uint2 *)(iVar25 + 0x35c);
        uVar13 = 0;
        if (uVar5 != 0) {
          uVar13 = 0;
          if (uVar5 != 0) {
            uVar13 = ((uint4)*(uint2 *)(iRam000000011cd62e90 + 0x623c) * *(int4 *)(iVar25 + 0x24)) / (uint4)uVar5;
          }
        }
        if ((*(uint2 *)(iRam000000011cd62e80 + (int8)(int4)uVar21 * 0x3cc + 0x392) <= uVar13) ||
           (*(char *)(iRam000000011cd62e88 + 0xce) != '\0')) goto code_r0x00011cd62c88;
        uVar11 = *puRam000000011cd62ec0;
        if (uVar11 != 0xff) {
          uVar11 = uVar11 + 1;
          *puRam000000011cd62ec0 = uVar11;
        }
      }
      else {
code_r0x00011cd62c88:
        uVar11 = *puRam000000011cd62ec8;
        if (uVar11 != 0xff) {
          uVar11 = uVar11 + 1;
          *puRam000000011cd62ec8 = uVar11;
        }
        if (*(uint2 *)(iRam000000011cd62e90 + 0x6292) < (uint2)uVar11) {
          *puRam000000011cd62ec0 = 0;
        }
        else {
          uVar11 = *puRam000000011cd62ec0;
          if (uVar11 != 0) goto code_r0x00011cd62cd4;
        }
        *puRam000000011cd62ec8 = 0;
        uVar11 = 0;
      }
code_r0x00011cd62cd4:
      puVar8 = puRam000000011cd62eb8;
      iVar25 = iRam000000011cd62e80;
      if (*(uint2 *)(iRam000000011cd62e98 + 0x1c) < 0x30) {
        uVar24 = *(uint1 *)(iRam000000011cd62e90 + 0x6290);
      }
      else {
        uVar24 = *(uint1 *)(iRam000000011cd62e90 + 0x628e);
      }
      if (((uVar24 < uVar11) &&
          (*(uint2 *)(iRam000000011cd62e90 + 0x627e) <
           *(uint2 *)(iRam000000011cd62e80 + (int8)(int4)uVar21 * 0x3cc + 0x35c))) && (*pcRam000000011cd62ed0 == '\0')
         ) {
        if (uVar27 < uVar17) {
          iVar14 = 8;
          iVar25 = iRam000000011cd62e80 + iVar22 * 0x3cc;
          *(xunknown4 *)(iVar16 + 0x98) = 8;
          *(xunknown4 *)(iVar25 + 0x180) = 8;
        }
        else if ((*puRam000000011cd62eb8 & 0xffff000000) == 0) {
          if (uVar17 < uVar27) {
            iVar25 = iRam000000011cd62e80 + iVar22 * 0x3cc;
            iVar14 = 9;
            *(xunknown4 *)(iVar16 + 0x98) = 9;
            *(xunknown4 *)(iVar25 + 0x180) = 9;
          }
          else {
            iVar25 = iRam000000011cd62e80 + iVar22 * 0x3cc;
            iVar14 = 7;
            *(xunknown4 *)(iVar16 + 0x98) = 7;
            *(xunknown4 *)(iVar25 + 0x180) = 7;
          }
        }
        else {
          *(xunknown1 *)((int8)puRam000000011cd62eb8 + 3) = 0;
          *(xunknown1 *)((int8)puVar8 + 4) = 0;
          *(uint1 *)(iRam000000011cd62e78 + 0x6fc) = *(uint1 *)(iRam000000011cd62e78 + 0x6fc) & 0xbf;
          iVar14 = 0xc;
          *(xunknown4 *)(iVar16 + 0x98) = 0xc;
          *(xunknown4 *)(iVar25 + iVar22 * 0x3cc + 0x180) = 0xc;
        }
        if (iVar12 - 4U < 3) {
          iVar12 = iVar14;
        }
      }
    }
    if ((uint4)uVar4 <= (uint4)*(uint1 *)(iRam000000011cd62e98 + 10) &&
        *(uint1 *)(iRam000000011cd62e98 + 10) != uVar21) {
      cVar9 = func_0x00011cd5ac40(uVar4,2);
      if (cVar9 != '\0') {
        *pcRam000000011cd62ed0 = '\0';
      }
      if (*(uint1 *)(iRam000000011cd62e78 + 0x8e) < *(uint1 *)(iRam000000011cd62e98 + 10)) {
        cVar9 = func_0x00011cd5af60(*(uint1 *)(iRam000000011cd62e78 + 0x8e),2);
        iVar16 = iRam000000011cd62e88;
        if (cVar9 != '\0') {
          *(xunknown2 *)(iRam000000011cd62e88 + 0x24) = 0;
          *(xunknown2 *)(iVar16 + 0x22) = 0;
          *(xunknown2 *)(iVar16 + 0x26) = 0;
          if (*pcRam000000011cd62ed0 == '\0') {
            *(xunknown2 *)(iVar16 + 0x28) = 0;
          }
        }
      }
    }
    cVar9 = func_0x00011cd55010();
    iVar16 = iRam000000011cd62e88;
    if (cVar9 != '\0') {
      *(xunknown2 *)(iRam000000011cd62e88 + 0x24) = 0;
      *(xunknown2 *)(iVar16 + 0x22) = 0;
      *(xunknown2 *)(iVar16 + 0x26) = 0;
      if (*pcRam000000011cd62ed0 == '\0') {
        *(xunknown2 *)(iVar16 + 0x28) = 0;
      }
    }
    iVar16 = iRam000000011cd62e88;
    if ((uint2)(*(int2 *)(iRam000000011cd62e98 + 8) + 0xdffcU) < 3) {
      if (*(int4 *)(iRam000000011cd62eb0 + 0x2e74) == 4) {
        *(xunknown2 *)(iRam000000011cd62e88 + 0x56) = 0;
        *(xunknown2 *)(iVar16 + 0x1e) = 0;
        *(xunknown2 *)(iVar16 + 0x20) = 0;
        *(xunknown2 *)(iVar16 + 0x24) = 0;
        *(xunknown2 *)(iVar16 + 0x40) = 0;
        *(xunknown2 *)(iVar16 + 0x3c) = 0;
        *puRam000000011cd62ec0 = 0;
        *puRam000000011cd62ec8 = 0;
        *pcRam000000011cd62ed0 = '\0';
        *(xunknown2 *)(iVar16 + 8) = 0;
      }
      if (*(char *)(iRam000000011cd62e88 + 0x2a) != '\0') {
        iVar16 = iRam000000011cd62e88;
        cVar9 = func_0x00011cd5dd40();
        if (cVar9 == '\x01') {
          *(xunknown2 *)(iVar16 + 0x1e) = 0;
          *(xunknown2 *)(iVar16 + 0x20) = 0;
          *(xunknown2 *)(iVar16 + 0x24) = 0;
          *(xunknown2 *)(iVar16 + 0x22) = 0;
          *(xunknown2 *)(iVar16 + 0x26) = 0;
          if (*pcRam000000011cd62ed0 == '\0') {
            *(xunknown2 *)(iVar16 + 0x28) = 0;
          }
        }
      }
    }
    if ((((*(uint4 *)(iRam000000011cd62e98 + 8) & 0xffffff) == 0x352001) &&
        ((uint1)(*(char *)(iRam000000011cd62e88 + 0x5b) - 1U) < 2)) &&
       (*(char *)(iRam000000011cd62e88 + 0xce) != '\0')) {
      iVar16 = iRam000000011cd62e88;
      cVar9 = func_0x00011cd5dd40();
      if (cVar9 == '\x01') {
        *(xunknown2 *)(iVar16 + 0x1e) = 0;
        *(xunknown2 *)(iVar16 + 0x20) = 0;
        *(xunknown2 *)(iVar16 + 0x24) = 0;
        *(xunknown2 *)(iVar16 + 0x22) = 0;
        *(xunknown2 *)(iVar16 + 0x26) = 0;
        if (*pcRam000000011cd62ed0 == '\0') {
          *(xunknown2 *)(iVar16 + 0x28) = 0;
        }
      }
    }
  }
  if (iVar12 == 3) {
    if (*(char *)(iRam000000011cd62e88 + 0x5b) == '\x01') {
      iVar16 = iRam000000011cd62e80 + (int8)(int4)(uint4)uVar3 * 0x3cc;
      xVar20 = *(xunknown2 *)(iVar16 + 0xb4);
      *(xunknown2 *)(iVar16 + 0x374) = xVar20;
      *(xunknown2 *)(iRam000000011cd62e78 + 0x5a0) = xVar20;
    }
    else {
      if (*(char *)(iRam000000011cd62e88 + 0x5b) != '\x02') {
        iVar16 = iRam000000011cd62e80 + (int8)(int4)uVar29 * 0x3cc;
        xVar20 = *(xunknown2 *)(iVar16 + 0x244);
        *(xunknown2 *)(iVar16 + 0x374) = xVar20;
        *(xunknown2 *)(iRam000000011cd62e78 + 0x5a0) = xVar20;
        uVar3 = **(uint1 **)(iRam000000011cd62e78 + 0x808);
        goto joined_r0x00011cd6287c;
      }
      iVar16 = iRam000000011cd62e80 + (int8)(int4)(uint4)uVar3 * 0x3cc;
      xVar20 = *(xunknown2 *)(iVar16 + 0x17c);
      *(xunknown2 *)(iVar16 + 0x374) = xVar20;
      *(xunknown2 *)(iRam000000011cd62e78 + 0x5a0) = xVar20;
    }
  }
  uVar3 = **(uint1 **)(iRam000000011cd62e78 + 0x808);
joined_r0x00011cd6287c:
  if ((uVar3 >> 2 & 1) == 0) {
    cVar9 = func_0x00011cdaf430();
  }
  else {
    func_0x00011cd59450();
    cVar9 = func_0x00011cdaf430();
  }
  if ((cVar9 == '\0') || (cVar9 = func_0x00011cdc0020(1), cVar9 == '\0')) {
    *puRam000000011cd62ed8 = 0;
  }
  else {
    if (*puRam000000011cd62ed8 < 4) {
      *puRam000000011cd62ed8 = *puRam000000011cd62ed8 + 1;
      return iVar12;
    }
    func_0x00011cdc0130(0);
    *(uint1 *)(iRam000000011cd62e78 + 0x706) = *(uint1 *)(iRam000000011cd62e78 + 0x706) & 0xdd;
  }
  return iVar12;
}
