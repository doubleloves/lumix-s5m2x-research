
uint1 * F_89F2A0(uint1 *param_1)

{
  xunknown8 xVar1;
  uint2 uVar2;
  int4 iVar3;
  uint1 *puVar4;
  uint1 *puVar5;
  uint1 *puVar6;
  uint1 *puVar7;
  uint1 *puVar8;
  uint1 *puVar9;
  uint1 *puVar10;
  int4 *piVar11;
  uint4 *puVar12;
  xunknown8 *pxVar13;
  uint2 *puVar14;
  xunknown1 *pxVar15;
  int2 iVar16;
  bool bVar17;
  bool bVar18;
  bool bVar19;
  bool bVar20;
  uint1 uVar21;
  char cVar22;
  uint1 uVar23;
  uint1 uVar24;
  xunknown1 xVar25;
  uint2 uVar26;
  xunknown4 xVar27;
  uint4 uVar28;
  uint4 uVar29;
  int4 iVar30;
  xunknown4 *pxVar31;
  int8 iVar32;
  xunknown8 xVar33;
  xunknown2 *pxVar34;
  int8 iVar35;
  uint1 uVar36;
  int4 iStack_16d4;
  int4 iStack_16d0;
  int4 iStack_16cc;
  int4 iStack_16c8;
  int4 aiStack_16c4 [2];
  xunknown4 xStack_16bc;
  xunknown4 xStack_16b8;
  xunknown4 xStack_16b4;
  xunknown8 xStack_16b0;
  uint8 uStack_16a8;
  xunknown8 xStack_16a0;
  xunknown8 xStack_1698;
  xunknown8 xStack_1690;
  xunknown8 xStack_1688;
  xunknown8 xStack_1680;
  xunknown8 xStack_1678;
  xunknown8 xStack_1670;
  xunknown8 xStack_1668;
  xunknown8 xStack_1660;
  xunknown8 xStack_1658;
  xunknown8 xStack_1650;
  int8 iStack_1648;
  xunknown8 xStack_1640;
  uint1 auStack_1638 [2];
  xunknown2 xStack_1636;
  uint2 uStack_1634;
  int4 iStack_162c;
  uint4 uStack_1628;
  int4 iStack_1624;
  uint1 uStack_1620;
  uint1 uStack_161f;
  uint1 uStack_161e;
  uint1 uStack_161d;
  uint1 uStack_161c;
  int4 *piStack_1618;
  int4 *piStack_1610;
  uint1 uStack_1608;
  uint1 uStack_1607;
  xunknown1 xStack_1606;
  uint1 uStack_1605;
  uint1 uStack_1604;
  xunknown1 xStack_1603;
  uint1 uStack_1602;
  xunknown8 xStack_1601;
  uint1 uStack_15f9;
  uint1 uStack_15f8;
  uint1 uStack_15f7;
  uint1 uStack_15f6;
  uint1 uStack_15f5;
  uint1 uStack_15f4;
  uint1 uStack_15f3;
  xunknown1 *pxStack_15f0;
  uint1 *puStack_15e8;
  uint1 *puStack_15e0;
  xunknown8 xStack_15d8;
  xunknown8 *pxStack_15d0;
  xunknown4 *pxStack_15c8;
  xunknown4 *pxStack_15c0;
  xunknown4 *pxStack_15b8;
  xunknown8 xStack_15b0;
  xunknown4 *pxStack_15a8;
  xunknown8 xStack_15a0;
  xunknown4 *pxStack_1598;
  int4 *piStack_1590;
  uint1 uStack_1588;
  uint1 uStack_1587;
  uint1 uStack_1586;
  uint1 uStack_1585;
  uint1 uStack_1584;
  xunknown8 xStack_1580;
  xunknown8 xStack_1578;
  xunknown8 xStack_1570;
  xunknown4 xStack_1568;
  int4 iStack_1564;
  char cStack_1560;
  xunknown4 xStack_155c;
  xunknown1 axStack_1558 [208];
  int8 aiStack_1488 [3];
  xunknown8 xStack_1470;
  xunknown8 xStack_1468;
  xunknown8 xStack_1410;
  int4 aiStack_13b0 [1254];
  xunknown4 *pxStack_18;
  uint1 uStack_10;
  uint1 uStack_f;
  xunknown4 xStack_c;
  uint1 uStack_8;
  
  func_0x00011ca3625c(auStack_1638,0,0x1638);
  xStack_16a0 = 0;
  xStack_1698 = 0;
  iStack_16cc = *piRam000000011d2d6408;
  iStack_16c8 = piRam000000011d2d6408[1];
  xStack_16bc = 0;
  xStack_16b8 = 0;
  xStack_16b4 = 0;
  xStack_1690 = 0;
  xStack_1688 = 0;
  xStack_1680 = 0;
  xStack_1678 = 0;
  xStack_1670 = 0;
  xStack_1668 = 0;
  xStack_1660 = 0;
  xStack_1658 = 0;
  xStack_1650 = 0;
  xStack_1640 = 0;
  iStack_1648 = iRam000000011d2d6410;
  func_0x00011d2dcf20(pxRam000000011d2d6418);
  if (*(int4 *)(param_1 + 8) == 0x65) {
    uVar23 = 1;
    uVar36 = 1;
  }
  else {
    uVar36 = param_1[0x30];
    if (uVar36 == 0) {
      uVar23 = 0;
    }
    else if (*puRam000000011d2d6420 == 0) {
      uVar23 = 0;
      if (*puRam000000011d2d6428 != 0) {
        uVar23 = param_1[0x32] ^ 1;
        uVar36 = *puRam000000011d2d6428;
      }
    }
    else {
      uVar23 = 0;
      uVar36 = 0;
    }
  }
  func_0x00011d274cb0(*(xunknown8 *)(param_1 + 0x20),axStack_1558);
  func_0x00011d274c90(*(xunknown8 *)(param_1 + 0x20),aiStack_1488);
  uVar21 = func_0x00011cf15aa0(aiStack_16c4,*(int8 *)(param_1 + 0x70) + 8,*(xunknown8 *)(param_1 + 0x20),
                               *(xunknown4 *)(param_1 + 0xac),param_1[0x3a],param_1[100],
                               *(xunknown4 *)(param_1 + 0xb4),param_1[0xb8],param_1[0xc4],
                               *(xunknown4 *)(param_1 + 200),param_1[0x5f]);
  func_0x00011cf04bf0(*(xunknown8 *)(param_1 + 0x20),aiStack_1488[0],param_1 + 0xa0,param_1[0x61],param_1[0x62],
                      param_1[0x38],aiStack_16c4,&xStack_16a0,&xStack_16bc,*(xunknown4 *)(param_1 + 0x2c));
  if (*param_1 == 0) {
    iStack_16d4 = iStack_16cc;
    if (iStack_16cc == -1) {
      iStack_16d4 = func_0x00011d26c650(0);
    }
    iStack_16d0 = iStack_16c8;
    if (iStack_16c8 == -1) {
      iStack_16d0 = func_0x00011d26cab0();
    }
  }
  else {
    iStack_16d4 = func_0x00011d26c650(0);
    iStack_16d0 = func_0x00011d26cab0();
    piVar11 = piRam000000011d2d6408;
    *piRam000000011d2d6408 = iStack_16d4;
    piVar11[1] = iStack_16d0;
  }
  uVar26 = func_0x00011d2bd6f0();
  xStack_1636 = func_0x00011d2bd750();
  iStack_1624 = *(int4 *)(param_1 + 8);
  if (iStack_1624 - 100U < 4) {
    uStack_1608 = *param_1;
    uVar24 = uStack_1608;
  }
  else {
    uStack_1608 = *param_1;
    uVar24 = 0;
  }
  auStack_1638[0] = param_1[0xb0];
  pxStack_15c0 = *(xunknown4 **)(param_1 + 0x68);
  uStack_1620 = param_1[0x5e];
  uStack_161f = param_1[0x5f];
  uStack_161c = param_1[0x60];
  pxStack_15b8 = *(xunknown4 **)(param_1 + 0x70);
  xStack_15b0 = *(xunknown8 *)(param_1 + 0x78);
  pxStack_15a8 = *(xunknown4 **)(param_1 + 0x80);
  xStack_15a0 = *(xunknown8 *)(param_1 + 0x90);
  pxStack_1598 = *(xunknown4 **)(param_1 + 0x98);
  piStack_1618 = &iStack_16d4;
  piStack_1610 = &iStack_16cc;
  iStack_162c = *(int4 *)(param_1 + 0x28);
  uStack_1628 = *(uint4 *)(param_1 + 4);
  uStack_1634 = uVar26;
  pxStack_15d0 = &xStack_16a0;
  pxStack_15c8 = &xStack_16bc;
  piStack_1590 = aiStack_16c4;
  cVar22 = func_0x00011d2dcef0(pxRam000000011d2d6418);
  if ((cVar22 != '\0') && (uStack_1608 != 0)) {
    uStack_1608 = 0;
  }
  uStack_161e = param_1[0x3a];
  if (param_1[0x39] == 0) {
    if ((uStack_161e != 0) && (cVar22 = func_0x00011d26e870(), cVar22 != '\0')) {
      uStack_161e = param_1[0x3a];
      goto code_r0x00011d2d5ce0;
    }
    uStack_161d = param_1[100];
    if ((uStack_161d == 0) || ((uStack_1584 = param_1[0x38], param_1[0x65] == 0 && (uStack_1584 == 0)))) {
      uStack_1607 = func_0x00011cf32d00();
      uStack_161d = param_1[100];
      uStack_161e = param_1[0x3a];
      uStack_1584 = param_1[0x38];
    }
    else {
      uStack_1607 = 1;
      uStack_161e = param_1[0x3a];
    }
  }
  else {
code_r0x00011d2d5ce0:
    uStack_1607 = uStack_1608;
    uStack_161d = param_1[100];
    uStack_1584 = param_1[0x38];
  }
  uStack_1588 = param_1[0x3b];
  uStack_1587 = 0;
  if (uVar36 == 0) {
    uStack_1587 = param_1[0x30];
  }
  xStack_1568 = *(xunknown4 *)(param_1 + 0x58);
  xStack_1580 = *(xunknown8 *)(param_1 + 0x10);
  uStack_1605 = 0;
  xStack_1578 = *(xunknown8 *)(param_1 + 0x18);
  xStack_1570 = *(xunknown8 *)(param_1 + 0x20);
  if (*(int4 *)(param_1 + 0x48) != 0) {
    uStack_1605 = (uint1)((*(uint2 *)(iRam000000011d2d6430 + 0x188d8) ^ 0x40) >> 6) & 1;
  }
  uStack_1586 = uVar36;
  uStack_1585 = uVar23;
  uVar23 = func_0x00011d272180();
  if ((((uVar23 & uStack_1607) == 0) || (*(int4 *)(param_1 + 0x48) == 0)) ||
     (cVar22 = func_0x00011cf32d60(), cVar22 == '\0')) {
    uStack_1604 = 0;
  }
  else {
    uStack_1604 = (uint1)((*(uint2 *)(iRam000000011d2d6430 + 0x188da) ^ 0x200) >> 9) & 1;
  }
  iStack_1564 = *(int4 *)(param_1 + 0x2c);
  cStack_1560 = iStack_1564 == 1;
  xStack_155c = *(xunknown4 *)(param_1 + 0x40);
  func_0x00011ca370a4(aiStack_13b0,iRam000000011d2d6410,0x1398);
  pxVar31 = (xunknown4 *)func_0x00011d2cc1f0();
  *pxVar31 = 0;
  pxVar31[1] = 0;
  pxStack_18 = pxVar31;
  xVar27 = F_896BF0(0);
  pxVar31[3] = xVar27;
  pxStack_18[4] = 0;
  uStack_10 = param_1[0x3c];
  uStack_f = param_1[0x3d];
  xStack_16b0 = 0;
  uStack_16a8 = 0;
  if (*piStack_1610 == -1) {
    uStack_16a8._0_1_ = '\0';
    bVar20 = false;
  }
  else {
    func_0x00011d300d50(*piStack_1610,&xStack_16b0);
    iVar32 = func_0x00011d300e10(*piStack_1610);
    iVar32 = iVar32 + (uStack_16a8 >> 0x20) * 0x58;
    iVar30 = *(int4 *)(iVar32 + 0x60) - ((uint4)*(uint2 *)(iVar32 + 0x6a) + (uint4)*(uint2 *)(iVar32 + 0x68));
    iVar3 = *(int4 *)(iVar32 + 100) - ((uint4)*(uint2 *)(iVar32 + 0x6c) + (uint4)*(uint2 *)(iVar32 + 0x6e));
    if (cStack_1560 == '\0') {
      bVar20 = piStack_1590[1] != iVar3 || *piStack_1590 != iVar30;
    }
    else {
      bVar20 = iVar3 != 0x8d4 || iVar30 != 0x12c0;
    }
  }
  bVar17 = false;
  if (puRam000000011d2d6438[1] != 2) {
    bVar17 = *puRam000000011d2d6438 == 2;
  }
  bVar18 = true;
  if (pxStack_15c0[2] == *(int4 *)(pxRam000000011d2d6440 + 1)) {
    bVar18 = pxStack_15c0[3] != *(int4 *)((int8)pxRam000000011d2d6440 + 0xc);
  }
  bVar19 = true;
  if (pxStack_15b8[2] == *(int4 *)(pxRam000000011d2d6448 + 1)) {
    bVar19 = pxStack_15b8[3] != *(int4 *)((int8)pxRam000000011d2d6448 + 0xc);
  }
  uVar23 = 0;
  if ((char)uStack_16a8 != '\0') {
    uVar23 = *puRam000000011d2d6450 ^ 1;
  }
  uVar28 = func_0x00011cf04b40(iStack_162c);
  puVar12 = puRam000000011d2d6438;
  uVar29 = uVar28 & 0xff;
  if ((((uVar28 & 0xff) != 0) && (uVar29 = (uint4)uStack_1608, uStack_1608 != 0)) &&
     ((uVar29 = 0, (*puRam000000011d2d6458 & 0xfffffffd) != 1 && (iStack_162c == *piRam000000011d2d6460)))) {
    if ((aiStack_13b0[0] == 0 || bVar17) || bVar18) {
      bVar19 = true;
    }
    if (bVar19) {
      uVar29 = 0;
    }
    else {
      uVar29 = 0;
      if (uVar23 == 1 && !bVar20) {
        uVar29 = ~(uint4)*(uint2 *)(iRam000000011d2d6430 + 0x188d8) >> 0xf & 1;
      }
    }
  }
  puRam000000011d2d6438[1] = *puRam000000011d2d6438;
  uVar28 = func_0x00011d276230();
  *puVar12 = uVar28 & 0xffff;
  puVar12 = puRam000000011d2d6458;
  if (uStack_1608 != 0) {
    puRam000000011d2d6458[1] = *puRam000000011d2d6458;
    *puVar12 = uStack_1628;
    piVar11 = piRam000000011d2d6460;
    piRam000000011d2d6460[1] = *piRam000000011d2d6460;
    *piVar11 = iStack_162c;
    pxVar13 = pxRam000000011d2d6440;
    pxRam000000011d2d6440[2] = *pxRam000000011d2d6440;
    pxVar13[3] = pxVar13[1];
    *(xunknown4 *)pxVar13 = *pxStack_15c0;
    *(xunknown4 *)((int8)pxVar13 + 4) = pxStack_15c0[1];
    xVar27 = pxStack_15c0[3];
    *(xunknown4 *)(pxVar13 + 1) = pxStack_15c0[2];
    *(xunknown4 *)((int8)pxVar13 + 0xc) = xVar27;
    pxVar13 = pxRam000000011d2d6448;
    pxRam000000011d2d6448[2] = *pxRam000000011d2d6448;
    pxVar13[3] = pxVar13[1];
    *(xunknown4 *)pxVar13 = *pxStack_15b8;
    *(xunknown4 *)((int8)pxVar13 + 4) = pxStack_15b8[1];
    xVar27 = pxStack_15b8[3];
    *(xunknown4 *)(pxVar13 + 1) = pxStack_15b8[2];
    *(xunknown4 *)((int8)pxVar13 + 0xc) = xVar27;
  }
  uVar23 = func_0x00011d2dcf00(pxRam000000011d2d6418);
  *puRam000000011d2d6450 = uVar23;
  iVar32 = iRam000000011d2d6430;
  if (uStack_1608 == 0) {
    xStack_1606 = 0;
    uStack_15f9 = 0;
    uStack_15f8 = 0;
    uStack_15f7 = 0;
    uStack_15f6 = 0;
    uStack_15f5 = 0;
    uStack_15f4 = 0;
    uStack_15f3 = 0;
    xStack_1601 = 0;
  }
  else {
    xStack_1606 = 1;
    uVar26 = *(uint2 *)(iRam000000011d2d6430 + 0x188d8);
    uStack_1602 = (uint1)((uVar26 ^ 0x80) >> 7) & 1;
    if (uVar29 == 0) {
      uStack_1602 = 0;
    }
    xStack_1601 = (CONCAT62(xStack_1601._2_6_,CONCAT11((char)(uVar26 >> 8),(uVar26 & 2) != 0 && uVar24 != 0)) ^ 0x100)
                  & 0xffffffffffff01ff;
    xStack_1601 = CONCAT53(xStack_1601._3_5_,CONCAT12((char)(((uint8)uVar26 ^ 0x200) >> 9),(xunknown2)xStack_1601)) &
                  0xffffffffff01ffff;
    uVar23 = (uint1)((uVar26 ^ 0x2000) >> 0xd);
    uStack_15f9 = uVar23 & 1;
    xStack_1601 = CONCAT17(uVar23,CONCAT16(uVar23,CONCAT15(uVar23,(unkint5)CONCAT44(xStack_1601._4_4_,
                                                                                    CONCAT13((char)(((uint8)uVar26 ^
                                                                                                    0x800) >> 0xb),
                                                                                             (unkbyte3)xStack_1601))))
                          ) & 0x10101ff01ffffff;
    uStack_15f8 = (uint1)uVar26 & 1;
    uStack_15f6 = (*(uint1 *)(iRam000000011d2d6430 + 0x188db) ^ 1) & 1;
    uStack_15f7 = uStack_15f8;
    uStack_15f5 = uStack_15f6;
    cVar22 = func_0x00011d2d0ef0(xStack_1578);
    uVar23 = 0;
    if (cVar22 == '\0') {
      uVar23 = (uint1)((*(uint2 *)(iVar32 + 0x188d8) ^ 0x1000) >> 0xc) & 1;
    }
    xStack_1601._0_5_ = CONCAT14(uVar23,(xunknown4)xStack_1601);
    cVar22 = func_0x00011d2d0ef0(xStack_1578);
    uStack_15f4 = 0;
    if (cVar22 == '\0') {
      uStack_15f4 = (uint1)((*(uint2 *)(iRam000000011d2d6430 + 0x188d8) ^ 0x4000) >> 0xe) & 1;
    }
    uStack_15f3 = ~(uint1)*(xunknown2 *)(iRam000000011d2d6430 + 0x188da) & 1;
    pxStack_15f0 = (xunknown1 *)func_0x00011d26ccb0();
    puStack_15e8 = (uint1 *)func_0x00011d26cd30();
    puStack_15e0 = (uint1 *)func_0x00011d26cd90();
    xStack_15d8 = func_0x00011d26cdf0();
  }
  xStack_1603 = (xunknown1)uVar29;
  xStack_c = *(xunknown4 *)(param_1 + 0xbc);
  uStack_8 = param_1[0xc0];
  cVar22 = func_0x00011d272180(xStack_1570);
  uVar29 = func_0x00011d272ca0(xStack_1570);
  uVar23 = uStack_161e;
  func_0x00011d2ddce0(xStack_1570);
  if ((uStack_1607 == 0) && (uStack_161e == 0)) {
    cVar22 = func_0x00011d2dd960();
    if (cVar22 != '\0') {
      xStack_1603 = 0;
    }
  }
  else if (cVar22 == '\0') {
    func_0x00011d2dd740(0x3c < uVar29 && uVar23 != 0);
  }
  func_0x00011d2dddd0();
  func_0x00011d2dde90();
  func_0x00011d2ddf50();
  func_0x00011d2de010();
  func_0x00011d2de0d0();
  func_0x00011d2de250();
  func_0x00011d2de190();
  func_0x00011d2de310();
  puVar14 = puRam000000011d2d6468;
  uVar29 = *(uint4 *)(param_1 + 8);
  if (uVar29 == 0x66) {
    uVar29 = (uint4)*puRam000000011d2d6468;
code_r0x00011d2d5dd0:
    pxStack_18[2] = uVar29;
    F_89C0E0(auStack_1638,&xStack_1688);
code_r0x00011d2d5de4:
    func_0x00011d1a87b0(1);
    func_0x00011cf19e30(1,1);
  }
  else if (uVar29 < 0x67) {
    if (99 < uVar29) {
      *puRam000000011d2d6468 = 0;
      uVar29 = 0;
      if ((*pcRam000000011d2d6470 != '\0') && (*puRam000000011d2d6478 == 0)) {
        *puVar14 = 1;
        uVar29 = 1;
      }
      goto code_r0x00011d2d5dd0;
    }
code_r0x00011d2d5ed4:
    func_0x00011d269dc0(0x105c);
  }
  else if (uVar29 == 0x68) {
    pxStack_18[2] = (uint4)*puRam000000011d2d6468;
    F_89C0E0(auStack_1638,&xStack_1688);
    func_0x00011cf19e30(1,1);
  }
  else if (uVar29 < 0x68) {
    uVar26 = *(uint2 *)(param_1 + 0x5c);
    *puRam000000011d2d6468 = uVar26;
    if (puVar14[1] == uVar26) {
      uVar29 = uVar26 + 1 & 7;
      uVar2 = (uint2)uVar29;
      puVar14[1] = uVar2;
      if ((*pcRam000000011d2d6470 != '\0') && (*puRam000000011d2d6478 == uVar29)) {
        puVar14[1] = uVar2 + 1 & 7;
      }
    }
    pxStack_18[2] = (uint4)uVar26;
    F_89C0E0(auStack_1638,&xStack_1688);
    if (param_1[0x30] != *puRam000000011d2d6420) goto code_r0x00011d2d5de4;
    func_0x00011d1a87b0(0);
    func_0x00011cf19e30(1,0);
  }
  else {
    if (uVar29 != 0x69) goto code_r0x00011d2d5ed4;
    func_0x00011d1a87b0(0);
    func_0x00011cf19e30(3,1);
  }
  puVar4 = puRam000000011d2d6480;
  uVar23 = *puRam000000011d2d6420;
  func_0x00011ca3625c(puRam000000011d2d6480,0,0xf8);
  iVar16 = xStack_1668._2_2_;
  uVar36 = xStack_1668._4_1_;
  cVar22 = func_0x00011d272180(xStack_1570);
  bVar20 = iVar16 == 0;
  *puVar4 = bVar20 & uStack_1608;
  *(uint2 *)(puVar4 + 0xc) = uStack_1634;
  puVar14 = puRam000000011d2d6468;
  *(uint2 *)(puVar4 + 0xe) = *puRam000000011d2d6468;
  *(uint2 *)(puVar4 + 0x10) = puVar14[1];
  *(xunknown2 *)(puVar4 + 0x12) = xStack_1636;
  if ((*(uint4 *)(param_1 + 0x38) & 0xff00ff00) == 0) {
    iVar30 = *piRam000000011d2d6488;
  }
  else {
    iVar30 = *piRam000000011d2d6488 + 1;
    *piRam000000011d2d6488 = iVar30;
  }
  if ((iVar30 == 0) || (*(int4 *)(param_1 + 4) - 2U < 2)) {
    puRam000000011d2d6480[0x14] = 0;
    if (uStack_1607 == 0) goto code_r0x00011d2d6220;
code_r0x00011d2d5ac8:
    iVar32 = iRam000000011d2d6490;
    if (*(int2 *)(iRam000000011d2d6490 + 0x8aca) != 0) {
      puRam000000011d2d6480[0x16] = 1;
      *(xunknown2 *)(iVar32 + 0x8aca) = 0;
    }
    uVar24 = uStack_161e;
  }
  else {
    *piRam000000011d2d6488 = iVar30 + -1;
    puRam000000011d2d6480[0x14] = 1;
    if (uStack_1607 != 0) goto code_r0x00011d2d5ac8;
code_r0x00011d2d6220:
    puRam000000011d2d6480[0x16] = 0;
    uVar24 = uStack_1607;
  }
  puVar4 = puRam000000011d2d6480;
  puRam000000011d2d6480[0x15] = uVar24;
  puVar4[0x19] = uStack_161e;
  uVar24 = func_0x00011d2dd720();
  puVar4[0x17] = uVar24;
  puVar4 = puRam000000011d2d6480;
  uVar24 = 0;
  if (uStack_1607 != 0) {
    uVar24 = (uVar36 | (cVar22 == '\0' || !bVar20)) ^ 1;
  }
  puRam000000011d2d6480[0x18] = uVar24;
  *(xunknown4 *)(puVar4 + 0x1c) = (xunknown4)xStack_16a0;
  *(xunknown4 *)(puVar4 + 0x20) = xStack_16a0._4_4_;
  *(xunknown4 *)(puVar4 + 0x24) = (xunknown4)xStack_1698;
  *(xunknown4 *)(puVar4 + 0x28) = xStack_1698._4_4_;
  *(xunknown4 *)(puVar4 + 0x2c) = (xunknown4)xStack_1690;
  *(xunknown4 *)(puVar4 + 0x30) = xStack_1690._4_4_;
  *(xunknown4 *)(puVar4 + 0x34) = xStack_16bc;
  *(xunknown4 *)(puVar4 + 0x38) = xStack_16b8;
  *(xunknown4 *)(puVar4 + 0x3c) = xStack_16b4;
  xVar33 = *(xunknown8 *)(iStack_1648 + 0xb08);
  *(xunknown8 *)(puVar4 + 0x40) = *(xunknown8 *)(iStack_1648 + 0xb00);
  *(xunknown8 *)(puVar4 + 0x48) = xVar33;
  *(xunknown8 *)(puVar4 + 0x50) = xStack_1660;
  *(xunknown8 *)(puVar4 + 0x58) = xStack_1658;
  *(xunknown8 *)(puVar4 + 0x60) = xStack_1670;
  puVar4[0x68] = (uint1)xStack_1668;
  puVar4[0x69] = xStack_1668._1_1_;
  *(int4 *)(puVar4 + 0x74) = *piStack_1590;
  *(int4 *)(puVar4 + 0x78) = piStack_1590[1];
  *(xunknown4 *)(puVar4 + 0x7c) = *pxStack_15b8;
  *(xunknown4 *)(puVar4 + 0x80) = pxStack_15b8[1];
  *(xunknown4 *)(puVar4 + 0x84) = pxStack_15b8[2];
  xVar27 = pxStack_15b8[3];
  puVar4[0x7c] = 0;
  puVar4[0x7d] = 0;
  puVar4[0x7e] = 0;
  puVar4[0x7f] = 0;
  puVar4[0x80] = 0;
  puVar4[0x81] = 0;
  puVar4[0x82] = 0;
  puVar4[0x83] = 0;
  *(xunknown4 *)(puVar4 + 0x88) = xVar27;
  pxVar31 = *(xunknown4 **)(param_1 + 0x88);
  *(xunknown4 *)(puVar4 + 0x8c) = *pxVar31;
  *(xunknown4 *)(puVar4 + 0x90) = pxVar31[1];
  *(xunknown4 *)(puVar4 + 0x94) = pxVar31[2];
  xVar27 = pxVar31[3];
  *(int4 *)(puVar4 + 8) = iStack_16d0;
  *(xunknown4 *)(puVar4 + 0x98) = xVar27;
  *(int4 *)(puVar4 + 4) = iStack_16d4;
  iVar32 = func_0x00011d26c890();
  pxVar34 = (xunknown2 *)func_0x00011d26cae0(iStack_16d0);
  pxVar15 = pxStack_15f0;
  if (uStack_1608 != 0) {
    if (iVar16 == 0) {
      if ((char)xStack_1688 == '\0') {
        *(xunknown1 *)(iVar32 + 0x8a0) = 0;
        *(xunknown8 *)(iVar32 + 0x8a8) = 0;
        if (xStack_1688._1_1_ == '\0') goto code_r0x00011d2d5ef0;
        *(xunknown1 *)(iVar32 + 0x8a1) = 1;
        if (cVar22 == '\0') {
          *(xunknown8 *)(iVar32 + 0x8b0) = xStack_1468;
        }
      }
      else {
        *(xunknown1 *)(iVar32 + 0x8a0) = 1;
        if (cVar22 == '\0') {
          *(xunknown8 *)(iVar32 + 0x8a8) = xStack_1468;
          if (xStack_1688._1_1_ == '\0') goto code_r0x00011d2d5ef0;
          *(xunknown1 *)(iVar32 + 0x8a1) = 1;
          *(xunknown8 *)(iVar32 + 0x8b0) = xStack_1468;
        }
        else if (xStack_1688._1_1_ == '\0') {
code_r0x00011d2d5ef0:
          *(xunknown1 *)(iVar32 + 0x8a1) = 0;
          *(xunknown8 *)(iVar32 + 0x8b0) = 0;
        }
        else {
          *(xunknown1 *)(iVar32 + 0x8a1) = 1;
        }
      }
      *(char *)(iVar32 + 0xbd8) = xStack_1688._2_1_;
      *(char *)(iVar32 + 0xbd9) = xStack_1688._3_1_;
      xVar33 = 0;
      if (xStack_1688._2_1_ != '\0') {
        xVar33 = xStack_1470;
      }
      xVar1 = 0;
      if (xStack_1688._3_1_ != '\0') {
        xVar1 = xStack_1470;
      }
      *(xunknown8 *)(iVar32 + 0xbe0) = xVar33;
      *(xunknown8 *)(iVar32 + 0xbe8) = xVar1;
      *(xunknown1 *)(iVar32 + 0xcd0) = xStack_1688._4_1_;
      *(xunknown1 *)(iVar32 + 0xd50) = xStack_1688._5_1_;
      if (pxStack_15f0 != (xunknown1 *)0x0) {
        *(xunknown1 **)(puRam000000011d2d6480 + 0xa0) = pxStack_15f0;
        *(char *)(iVar32 + 0xd80) = xStack_1688._6_1_;
        if (xStack_1688._6_1_ == '\0') goto code_r0x00011d2d6250;
        *pxStack_15f0 = 1;
        *(xunknown8 *)(pxStack_15f0 + 8) = 0;
        func_0x00011d1fea20(xStack_1410,0);
        iVar30 = func_0x00011d1feca0();
        bVar17 = iVar30 == 1;
        *(bool *)(iVar32 + 0xd82) = bVar17;
        pxVar15[2] = bVar17;
        *(bool *)(iVar32 + 0xd83) = bVar17;
        pxVar15[3] = bVar17;
        if (uStack_1620 == 0) {
          pxVar31 = pxStack_15b8;
        }
        else {
          pxVar31 = pxStack_1598;
          if (uStack_161f == 0) {
            pxVar31 = pxStack_15a8;
          }
        }
        func_0x00011d2e4e50(pxVar31 + 2,pxVar15 + 0x3c0,pxVar15 + 0x3c2);
        func_0x00011d2e4e50(pxVar31 + 2,iVar32 + 0x1140,iVar32 + 0x1142);
        goto code_r0x00011d2d5fcc;
      }
code_r0x00011d2d62f8:
      puVar4 = puRam000000011d2d6480;
      puVar4[0xa0] = 0;
      puVar4[0xa1] = 0;
      puVar4[0xa2] = 0;
      puVar4[0xa3] = 0;
      puVar4[0xa4] = 0;
      puVar4[0xa5] = 0;
      puVar4[0xa6] = 0;
      puVar4[0xa7] = 0;
      if (puStack_15e8 == (uint1 *)0x0) goto code_r0x00011d2d6308;
code_r0x00011d2d6018:
      *(uint1 **)(puRam000000011d2d6480 + 0xa8) = puStack_15e8;
      *puStack_15e8 = bVar20 & xStack_1680._2_1_;
      puVar4 = puRam000000011d2d6480;
      xVar25 = 0;
      if (pxRam000000011d2d6498[1] != '\0') {
        xVar25 = *pxRam000000011d2d6498;
      }
      *(xunknown1 *)(*(int8 *)(puRam000000011d2d6480 + 0xa8) + 0x10) = xVar25;
      pxVar15 = pxRam000000011d2d6498;
      *pxRam000000011d2d6498 = 0;
      pxVar15[1] = **(xunknown1 **)(puVar4 + 0xa8);
    }
    else {
      if (pxStack_15f0 == (xunknown1 *)0x0) goto code_r0x00011d2d62f8;
      *(char *)(iVar32 + 0xd80) = xStack_1688._6_1_;
      *(xunknown1 **)(puVar4 + 0xa0) = pxStack_15f0;
code_r0x00011d2d6250:
      *pxStack_15f0 = 0;
      *(xunknown8 *)(pxStack_15f0 + 8) = 0;
code_r0x00011d2d5fcc:
      iVar35 = *(int8 *)(puRam000000011d2d6480 + 0xa0);
      if ((bVar20 & xStack_1688._7_1_) == 0) {
        *(xunknown1 *)(iVar35 + 0x3c8) = 0;
        if (!(bVar20 && (char)xStack_1680 != '\0')) goto code_r0x00011d2d5ff4;
code_r0x00011d2d6398:
        *(xunknown1 *)(iVar35 + 0x400) = 1;
        uVar36 = xStack_1680._1_1_;
      }
      else {
        *(xunknown1 *)(iVar35 + 0x3c8) = 1;
        if ((char)xStack_1680 != '\0') goto code_r0x00011d2d6398;
code_r0x00011d2d5ff4:
        *(xunknown1 *)(iVar35 + 0x400) = 0;
        uVar36 = bVar20 & xStack_1680._1_1_;
      }
      *(uint1 *)(iVar32 + 0x1148) = uVar36 & 1;
      *(uint1 *)(iVar35 + 0x414) = uVar36 & 1;
      if (puStack_15e8 != (uint1 *)0x0) goto code_r0x00011d2d6018;
code_r0x00011d2d6308:
      puVar4 = puRam000000011d2d6480;
      puVar4[0xa8] = 0;
      puVar4[0xa9] = 0;
      puVar4[0xaa] = 0;
      puVar4[0xab] = 0;
      puVar4[0xac] = 0;
      puVar4[0xad] = 0;
      puVar4[0xae] = 0;
      puVar4[0xaf] = 0;
    }
    if (puStack_15e0 == (uint1 *)0x0) {
      puVar4 = puRam000000011d2d6480 + 0xb1;
      puVar5 = puRam000000011d2d6480 + 0xb2;
      puVar6 = puRam000000011d2d6480 + 0xb3;
      puVar7 = puRam000000011d2d6480 + 0xb4;
      puVar8 = puRam000000011d2d6480 + 0xb5;
      puVar9 = puRam000000011d2d6480 + 0xb6;
      puVar10 = puRam000000011d2d6480 + 0xb7;
      puRam000000011d2d6480[0xb0] = 0;
      *puVar4 = 0;
      *puVar5 = 0;
      *puVar6 = 0;
      *puVar7 = 0;
      *puVar8 = 0;
      *puVar9 = 0;
      *puVar10 = 0;
    }
    else {
      *(uint1 **)(puRam000000011d2d6480 + 0xb0) = puStack_15e0;
      xStack_1678._3_1_ = (uint1)((uint8)xStack_1678 >> 0x18);
      *puStack_15e0 = bVar20 & xStack_1678._3_1_;
    }
  }
  xVar25 = func_0x00011d2dcf00(pxRam000000011d2d6418);
  *(xunknown1 *)(pxVar34 + 0x98) = xVar25;
  if (uStack_1608 == 0) goto code_r0x00011d2d6108;
  *pxVar34 = xStack_1636;
  *(uint4 *)(pxVar34 + 2) = (uint4)uStack_1634;
  iVar32 = 0;
  do {
    *(uint1 *)((int8)pxVar34 + iVar32 + 0x120) = bVar20 & auStack_1638[iVar32 + -0x45];
    iVar32 = iVar32 + 1;
  } while (iVar32 != 4);
  if ((bVar20 & xStack_1680._7_1_) == 0) {
    *(xunknown1 *)(pxVar34 + 4) = 0;
    if ((bVar20 & (uint1)xStack_1678) == 0) goto code_r0x00011d2d60e4;
code_r0x00011d2d636c:
    *(xunknown1 *)(pxVar34 + 0x38) = 1;
    if (xStack_1678._1_1_ != 0) goto code_r0x00011d2d637c;
code_r0x00011d2d60f4:
    *(xunknown1 *)(pxVar34 + 0x50) = 0;
    uVar36 = bVar20 & xStack_1678._2_1_;
  }
  else {
    *(xunknown1 *)(pxVar34 + 4) = 1;
    if ((uint1)xStack_1678 != 0) goto code_r0x00011d2d636c;
code_r0x00011d2d60e4:
    *(xunknown1 *)(pxVar34 + 0x38) = 0;
    if ((bVar20 & xStack_1678._1_1_) == 0) goto code_r0x00011d2d60f4;
code_r0x00011d2d637c:
    *(xunknown1 *)(pxVar34 + 0x50) = 1;
    uVar36 = xStack_1678._2_1_;
  }
  *(uint1 *)(pxVar34 + 0x68) = uVar36 & 1;
code_r0x00011d2d6108:
  puVar4 = puRam000000011d2d6480;
  uVar29 = 0;
  if (pxStack_15b8[3] != 0) {
    uVar29 = ((uint4)*(uint2 *)(aiStack_1488[0] + 0x40) << 10) / (uint4)pxStack_15b8[3];
  }
  *(uint4 *)(puRam000000011d2d6480 + 0xc4) = uVar29;
  puVar4[200] = uVar23 & param_1[0x30];
  *(uint4 *)(puVar4 + 0xcc) = (uint4)param_1[0x31];
  *(xunknown4 *)(puVar4 + 0xd4) = *(xunknown4 *)(param_1 + 0x2c);
  puVar4[0xd8] = param_1[0x38];
  puVar4[0xd9] = *(int4 *)(param_1 + 0x40) == 1;
  puVar4[0xda] = 0;
  puVar4[0xdb] = uVar21;
  puVar4[0xdc] = param_1[99];
  puVar4[0xdd] = param_1[100];
  puVar4[0xde] = param_1[0x65];
  *(xunknown8 *)(puVar4 + 0xe8) = xStack_1650;
  *(xunknown4 *)(puVar4 + 0xe4) = xStack_1678._4_4_;
  *(xunknown8 *)(puVar4 + 0xf0) = *pxRam000000011d2d6418;
  puVar4[0xc0] = xStack_1668._2_1_;
  puVar4[0xc1] = xStack_1668._3_1_;
  puVar4[0xc2] = (uint1)xStack_1640;
  *puRam000000011d2d6420 = param_1[0x30];
  *puRam000000011d2d6428 = param_1[0x32];
  func_0x00011cf14bb0(xRam000000011d2d64a0,0x251,puVar4);
  return puVar4;
}
