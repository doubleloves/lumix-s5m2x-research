
void F_3C7930(int8 param_1,int8 param_2,uint4 param_3)

{
  int8 iVar1;
  int8 iVar2;
  int8 iVar3;
  int4 iVar4;
  uint1 uVar5;
  int2 iVar6;
  int2 iVar7;
  bool bVar8;
  uint1 *puVar9;
  int8 iVar10;
  xunknown8 xVar11;
  xunknown1 *pxVar12;
  xunknown1 xVar13;
  char cVar14;
  xunknown2 xVar15;
  uint4 uVar16;
  xunknown4 xVar17;
  xunknown4 xVar18;
  xunknown2 *pxVar19;
  bool bVar20;
  xunknown2 *pxVar21;
  int8 iVar22;
  int8 iVar23;
  int8 iVar24;
  int8 iVar25;
  int8 iVar26;
  xunknown2 xStack_1a;
  xunknown1 axStack_18 [4];
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  
  if ((*pcRam000000011cdfe370 == '\0') || (cVar14 = func_0x00011d272090(param_2 + 0xa8), cVar14 == '\0')) {
    if ((*(char *)(param_1 + 0x45) == '\0') || (*(char *)(param_1 + 0x48) != '\0')) {
      bVar8 = false;
    }
    else {
      bVar8 = true;
    }
  }
  else {
    bVar8 = true;
  }
  iVar6 = *(int2 *)(param_1 + 0x2e);
  iVar7 = *piRam000000011cdfe378;
  *piRam000000011cdfe378 = iVar6;
  iVar22 = iRam000000011cdfe388;
  puVar9 = puRam000000011cdfe380;
  uVar5 = *puRam000000011cdfe380;
  iVar25 = (uint8)uVar5 * 0x1400;
  iVar1 = iVar25 + iRam000000011cdfe388;
  iVar2 = iRam000000011cdfe390 + (uint8)uVar5 * 0x10;
  iVar24 = (int8)(int4)(uint4)uVar5;
  iVar23 = iVar24 * 0x1400;
  iVar26 = iRam000000011cdfe388 + iVar23;
  *(uint4 *)(iVar26 + 0x38) = param_3 & 0xffff;
  *puVar9 = (uint1)((uVar5 + 1) % 3);
  *(xunknown4 *)(iVar22 + iVar23) = *(xunknown4 *)(param_1 + 0x10);
  *(xunknown4 *)(iVar26 + 4) = *(xunknown4 *)(param_1 + 0x18);
  *(xunknown2 *)(iVar26 + 8) = *(xunknown2 *)(param_1 + 0x24);
  *(xunknown2 *)(iVar26 + 10) = *(xunknown2 *)(param_1 + 0x2e);
  *(bool *)(iVar26 + 0xc) = iVar7 != iVar6;
  *(xunknown8 *)(iVar26 + 0x10) = *(xunknown8 *)(param_1 + 0x38);
  *(xunknown1 *)(iVar26 + 0x18) = *(xunknown1 *)(param_1 + 0x40);
  *(xunknown1 *)(iVar26 + 0x19) = *(xunknown1 *)(param_1 + 0x41);
  *(xunknown1 *)(iVar26 + 0x1a) = *(xunknown1 *)(param_1 + 0x42);
  *(xunknown1 *)(iVar26 + 0x1b) = *(xunknown1 *)(param_1 + 0x45);
  *(xunknown1 *)(iVar26 + 0x1c) = *(xunknown1 *)(param_1 + 0x46);
  *(xunknown1 *)(iVar26 + 0x1d) = *(xunknown1 *)(param_1 + 0x47);
  *(xunknown1 *)(iVar26 + 0x1e) = *(xunknown1 *)(param_1 + 0x48);
  *(xunknown1 *)(iVar26 + 0x1f) = *(xunknown1 *)(param_1 + 0x49);
  *(xunknown1 *)(iVar26 + 0x20) = *(xunknown1 *)(param_1 + 0x4c);
  *(xunknown1 *)(iVar26 + 0x21) = *(xunknown1 *)(param_1 + 0x51);
  *(xunknown1 *)(iVar26 + 0x22) = *(xunknown1 *)(param_1 + 0x52);
  *(xunknown1 *)(iVar26 + 0x23) = *(xunknown1 *)(param_1 + 0x54);
  *(xunknown1 *)(iVar26 + 0x24) = *(xunknown1 *)(param_1 + 0x60);
  *(xunknown1 *)(iVar26 + 0x25) = *(xunknown1 *)(param_1 + 0x61);
  *(xunknown1 *)(iVar26 + 0x26) = *(xunknown1 *)(param_1 + 0x62);
  *(xunknown1 *)(iVar26 + 0x27) = *(xunknown1 *)(param_1 + 99);
  *(xunknown1 *)(iVar26 + 0x28) = *(xunknown1 *)(param_1 + 100);
  *(xunknown1 *)(iVar26 + 0x29) = *(xunknown1 *)(param_1 + 0x67);
  *(xunknown1 *)(iVar26 + 0x2a) = *(xunknown1 *)(param_1 + 0x68);
  *(xunknown1 *)(iVar26 + 0x2b) = *(xunknown1 *)(param_1 + 0x69);
  *(xunknown4 *)(iVar26 + 0x2c) = *(xunknown4 *)(param_1 + 0x84);
  *(xunknown1 *)(iVar26 + 0x30) = *(xunknown1 *)(param_1 + 0x88);
  *(xunknown2 *)(iVar26 + 0x13dc) = *(xunknown2 *)(param_1 + 0x8a);
  func_0x00011ca370a4(iVar26 + 0x13de,param_1 + 0x8c,0x14);
  iVar10 = iRam000000011cdfe398;
  iVar3 = iRam000000011cdfe398 + 0x1758;
  *(xunknown4 *)(iVar26 + 0x3c) = *(xunknown4 *)(param_1 + 0x30);
  func_0x00011ca370a4(iVar26 + 0x128,iVar3,0x50);
  func_0x00011ca370a4(iVar26 + 0x178,iVar10 + 0x17a8,0x50);
  *(xunknown1 *)(iVar26 + 0xf50) = *(xunknown1 *)(iVar10 + 0x24);
  *(xunknown1 *)(iVar26 + 5000) = *(xunknown1 *)(iVar10 + 0x25);
  *(xunknown2 *)(iVar26 + 0x138a) = *(xunknown2 *)(iVar10 + 0x26);
  *(xunknown2 *)(iVar26 + 0x138c) = *(xunknown2 *)(iVar10 + 0x28);
  *(xunknown2 *)(iVar26 + 0x1390) = *(xunknown2 *)(iVar10 + 0x2a);
  *(xunknown4 *)(iVar26 + 0x1394) = *(xunknown4 *)(iVar10 + 0x2c);
  *(xunknown4 *)(iVar26 + 0x1398) = *(xunknown4 *)(iVar10 + 0x30);
  *(xunknown4 *)(iVar26 + 0x13a4) = *(xunknown4 *)(iVar10 + 0x34);
  func_0x00011ca370a4(iVar26 + 0xf58,iVar10 + 0x478,0x430);
  *(xunknown2 *)(iVar26 + 0x138e) = *(xunknown2 *)(iVar10 + 0x8a8);
  *(xunknown1 *)(iVar26 + 0x139c) = *(xunknown1 *)(iVar10 + 0x8aa);
  *(xunknown2 *)(iVar26 + 0x139e) = *(xunknown2 *)(iVar10 + 0x8ac);
  *(xunknown2 *)(iVar26 + 0x13a0) = *(xunknown2 *)(iVar10 + 0x2f34);
  *(xunknown1 *)(iVar26 + 0x6a) = *(xunknown1 *)(iVar10 + 0x9e8);
  *(xunknown4 *)(iVar26 + 0xd0) = *(xunknown4 *)(iVar10 + 0x9ec);
  *(xunknown1 *)(iVar26 + 0x69) = *(xunknown1 *)(iVar10 + 0xaa0);
  *(xunknown1 *)(iVar26 + 0x6b) = *(xunknown1 *)(iVar10 + 0xaa1);
  *(xunknown4 *)(iVar26 + 0x54) = *(xunknown4 *)(iVar10 + 0xd38);
  *(xunknown4 *)(iVar26 + 0x58) = *(xunknown4 *)(iVar10 + 0xd3c);
  *(xunknown4 *)(iVar26 + 0x5c) = *(xunknown4 *)(iVar10 + 0xd40);
  *(xunknown2 *)(iVar26 + 0x60) = *(xunknown2 *)(iVar10 + 0xd60);
  *(xunknown4 *)(iVar26 + 100) = *(xunknown4 *)(iVar10 + 0xd64);
  *(xunknown1 *)(iVar26 + 0x68) = *(xunknown1 *)(iVar10 + 0xd68);
  *(xunknown4 *)(iVar26 + 0x6c) = *(xunknown4 *)(iVar10 + 0xdd8);
  *(xunknown4 *)(iVar26 + 0x70) = *(xunknown4 *)(iVar10 + 0xddc);
  *(xunknown2 *)(iVar26 + 0x74) = *(xunknown2 *)(iVar10 + 0xde2);
  func_0x00011ca370a4(iVar26 + 0x78,iVar10 + 0xd80,0x58);
  xVar13 = func_0x00011cd7a700();
  *(xunknown1 *)(iVar26 + 0xd4) = xVar13;
  xVar13 = func_0x00011cd7a500();
  *(xunknown1 *)(iVar26 + 0xd5) = xVar13;
  *(xunknown1 *)(iVar26 + 0xd6) = *(xunknown1 *)(iVar10 + 0xb92);
  *(xunknown1 *)(iVar26 + 0xd7) = *(xunknown1 *)(iVar10 + 0xb93);
  *(xunknown2 *)(iVar26 + 0xdc) = *(xunknown2 *)(iVar10 + 0xba0);
  *(xunknown1 *)(iVar26 + 0x114) = *(xunknown1 *)(iVar10 + 0xba2);
  *(xunknown2 *)(iVar26 + 0x11c) = *(xunknown2 *)(iVar10 + 0xba4);
  *(xunknown1 *)(iVar26 + 0x121) = *(xunknown1 *)(iVar10 + 0xba8);
  *(xunknown1 *)(iVar26 + 0x122) = *(xunknown1 *)(iVar10 + 0xba9);
  *(xunknown1 *)(iVar26 + 0x124) = *(xunknown1 *)(iVar10 + 0xbaa);
  xVar13 = func_0x00011d381360();
  *(xunknown1 *)(iVar26 + 0x120) = xVar13;
  uVar16 = func_0x00011d1e67d0();
  *(uint4 *)(iVar26 + 0xe0) = uVar16 & 0xffff;
  xVar17 = func_0x00011d1cc6d0();
  *(xunknown4 *)(iVar26 + 0xe4) = xVar17;
  xVar15 = func_0x00011d1e6630();
  *(xunknown2 *)(iVar26 + 0xe8) = xVar15;
  xVar15 = func_0x00011d1cc770();
  *(xunknown2 *)(iVar26 + 0xec) = xVar15;
  xVar15 = func_0x00011d3813a0();
  *(xunknown2 *)(iVar26 + 0xee) = xVar15;
  xVar13 = func_0x00011d1ad4e0();
  *(xunknown1 *)(iVar26 + 0xf0) = xVar13;
  xVar15 = func_0x00011d1c8820();
  *(xunknown2 *)(iVar26 + 0xf2) = xVar15;
  *(xunknown1 *)(iVar26 + 0xd9) = *(xunknown1 *)(iVar10 + 0x38);
  *(xunknown1 *)(iVar26 + 0xd8) = *(xunknown1 *)(iVar10 + 0x1485);
  *(xunknown2 *)(iVar26 + 0xda) = *(xunknown2 *)(iVar10 + 0x1488);
  xVar11 = xRam000000011cdfe3a0;
  *(xunknown4 *)(iVar26 + 0x118) = *(xunknown4 *)(iVar10 + 0x14f8);
  *(xunknown1 *)(iVar26 + 0x123) = *(xunknown1 *)(iVar10 + 0x16ac);
  *(xunknown2 *)(iVar26 + 0xea) = *(xunknown2 *)(iVar10 + 0xd5a);
  func_0x00011ca370a4(iVar22 + iVar25 + 0xf4,xVar11,0x20);
  *(xunknown2 *)(iVar26 + 0x11e) = *(xunknown2 *)(iVar10 + 0x15b0);
  *(uint8 *)(iVar23 + iVar22 + 0x13f4) = CONCAT44(*(xunknown4 *)(iVar10 + 0x15e8),(uint4)*(uint2 *)(iVar10 + 0x15dc));
  *(uint8 *)(iVar22 + iVar23 + 0x2e8) =
       CONCAT26((int2)((uint8)*(xunknown8 *)(iVar10 + 0x9f0) >> 0x10),
                CONCAT24((int2)((uint8)*(xunknown8 *)(iVar10 + 0x1448) >> 0x10),
                         CONCAT22((int2)*(xunknown8 *)(iVar10 + 0x9f0),(int2)*(xunknown8 *)(iVar10 + 0x1448))));
  *(xunknown2 *)(iVar26 + 0x2f0) = *(xunknown2 *)(iVar10 + 0x144c);
  *(xunknown1 *)(iVar26 + 0x2f2) = *(xunknown1 *)(iVar10 + 0x144e);
  *(xunknown1 *)(iVar26 + 0x2f3) = *(xunknown1 *)(iVar10 + 0x144f);
  *(xunknown2 *)(iVar26 + 0x2f4) = *(xunknown2 *)(iVar10 + 0x1450);
  iVar23 = iVar22 + 6 + iVar23;
  *(xunknown2 *)(iVar23 + 0x2f0) = *(xunknown2 *)(iVar10 + 0x1452);
  *(xunknown2 *)(iVar23 + 0x2f2) = *(xunknown2 *)(iVar10 + 0x1454);
  *(xunknown2 *)(iVar23 + 0x2f4) = *(xunknown2 *)(iVar10 + 0x1456);
  *(xunknown1 *)(iVar26 + 0x2fc) = *(xunknown1 *)(iVar10 + 0x1458);
  *(xunknown1 *)(iVar26 + 0x2fd) = *(xunknown1 *)(iVar10 + 0x1459);
  *(xunknown1 *)(iVar26 + 0x2fe) = *(xunknown1 *)(iVar10 + 0x145a);
  xVar13 = func_0x00011d370b70();
  *(xunknown1 *)(iVar26 + 0x2ff) = xVar13;
  *(xunknown1 *)(iVar26 + 0x300) = *(xunknown1 *)(iVar10 + 0xd69);
  *(xunknown2 *)(iVar26 + 0x302) = *(xunknown2 *)(iVar10 + 0xd6a);
  *(xunknown1 *)(iVar26 + 0x304) = *(xunknown1 *)(iVar10 + 0xd6c);
  *(xunknown2 *)(iVar26 + 0x306) = *(xunknown2 *)(iVar10 + 0xd6e);
  *(xunknown1 *)(iVar26 + 0x308) = *(xunknown1 *)(iVar10 + 0x145e);
  *(xunknown1 *)(iVar26 + 0x30c) = *(xunknown1 *)(iVar10 + 0x9f4);
  *(xunknown1 *)(iVar26 + 0x30d) = *(xunknown1 *)(iVar10 + 0x9f5);
  *(xunknown2 *)(iVar26 + 0x30a) = *(xunknown2 *)(iVar10 + 0x1460);
  iVar3 = iRam000000011cdfe410;
  *(xunknown2 *)(iVar26 + 0x30e) = *(xunknown2 *)(iRam000000011cdfe410 + 0x62);
  *(xunknown2 *)(iVar26 + 0x310) = *(xunknown2 *)(iVar3 + 100);
  *(xunknown1 *)(iVar26 + 0x312) = *(xunknown1 *)(iVar3 + 0x66);
  pxVar21 = (xunknown2 *)(iVar22 + iVar25 + 0xe28);
  pxVar19 = pxRam000000011cdfe3a8;
  do {
    *pxVar21 = *pxVar19;
    pxVar21[1] = pxVar19[1];
    pxVar21[2] = pxVar19[2];
    *(xunknown1 *)(pxVar21 + 3) = *(xunknown1 *)(pxVar19 + 7);
    *(xunknown1 *)((int8)pxVar21 + 7) = *(xunknown1 *)((int8)pxVar19 + 0xf);
    iVar3 = iRam000000011cdfe398;
    iVar26 = iRam000000011cdfe388;
    pxVar19 = pxVar19 + 8;
    pxVar21 = pxVar21 + 4;
  } while (pxVar19 != (xunknown2 *)(iVar10 + 0x2658));
  iVar23 = iRam000000011cdfe388 + iVar24 * 0x1400;
  *(xunknown1 *)(iVar23 + 0xea0) = *(xunknown1 *)(iRam000000011cdfe398 + 0x2658);
  *(xunknown8 *)(iVar24 * 0x1400 + iVar26 + 0xea4) = *(xunknown8 *)(iVar3 + 0x265c);
  *(xunknown4 *)(iVar23 + 0xeac) = *(xunknown4 *)(iVar3 + 0x2664);
  *(xunknown1 *)(iVar23 + 0xeb0) = *(xunknown1 *)(iVar3 + 0x27bc);
  *(xunknown1 *)(iVar23 + 0xeb1) = *(xunknown1 *)(iVar3 + 0x27bd);
  *(xunknown1 *)(iVar23 + 0xeb2) = *(xunknown1 *)(iVar3 + 0x27be);
  *(xunknown1 *)(iVar23 + 0xeb3) = *(xunknown1 *)(iVar3 + 0x27bf);
  *(xunknown1 *)(iVar23 + 0xeb4) = *(xunknown1 *)(iVar3 + 0x2e10);
  *(xunknown1 *)(iVar23 + 0xeb5) = *(xunknown1 *)(iVar3 + 0x2e11);
  *(xunknown2 *)(iVar23 + 0xeb6) = *(xunknown2 *)(iVar3 + 0x2e16);
  *(xunknown2 *)(iVar23 + 0xeb8) = *(xunknown2 *)(iVar3 + 0x2e18);
  *(xunknown1 *)(iVar23 + 0xebc) = *(xunknown1 *)(iVar3 + 0x2e24);
  xVar17 = *(xunknown4 *)(iVar3 + 0x2e2c);
  *(xunknown4 *)(iVar23 + 0xec0) = *(xunknown4 *)(iVar3 + 0x2e28);
  *(xunknown4 *)(iVar23 + 0xec4) = xVar17;
  *(xunknown4 *)(iVar23 + 0xec8) = *(xunknown4 *)(iVar3 + 0x2e30);
  xVar17 = *(xunknown4 *)(iVar3 + 0x2e74);
  *(xunknown4 *)(iVar23 + 0xecc) = *(xunknown4 *)(iVar3 + 0x2e34);
  *(xunknown4 *)(iVar23 + 0xedc) = xVar17;
  *(xunknown1 *)(iVar23 + 0xee0) = *(xunknown1 *)(iVar3 + 0x2e7c);
  *(xunknown1 *)(iVar23 + 0xee4) = *(xunknown1 *)(iVar3 + 0x2ea4);
  *(xunknown2 *)(iVar23 + 0xee6) = *(xunknown2 *)(iVar3 + 0x2ea8);
  *(xunknown4 *)(iVar23 + 0xed0) = *(xunknown4 *)(iVar3 + 0x2e38);
  *(xunknown4 *)(iVar23 + 0xed4) = *(xunknown4 *)(iVar3 + 0x2e3c);
  *(xunknown4 *)(iVar23 + 0xed8) = *(xunknown4 *)(iVar3 + 0x2e40);
  func_0x00011ca370a4(iVar23 + 0xeec,iVar3 + 0x2ecc,100);
  iVar26 = iRam000000011cdfe388;
  bVar20 = true;
  if ((*(int2 *)(iVar3 + 0x2f30) != 0x101) && (bVar20 = false, *(char *)(iVar3 + 0x2f22) == '\x01')) {
    bVar20 = 1 < *(uint1 *)(iVar3 + 0x2ecd);
  }
  iVar22 = iVar24 * 0x1400;
  iVar3 = iRam000000011cdfe388 + iVar22;
  *(bool *)(iVar3 + 0xee8) = bVar20;
  iVar23 = iRam000000011cdfe398;
  *(xunknown8 *)(iVar22 + iVar26 + 0x13ba) = *(xunknown8 *)(iRam000000011cdfe398 + 0x9f8);
  *(xunknown2 *)(iVar3 + 0x13c2) = *(xunknown2 *)(iVar23 + 0xa00);
  *(xunknown2 *)(iVar3 + 0x13c6) = *(xunknown2 *)(iVar23 + 0xa02);
  *(xunknown1 *)(iVar3 + 0x13c8) = *(xunknown1 *)(iVar23 + 0xa04);
  *(xunknown1 *)(iVar3 + 0x13c9) = *(xunknown1 *)(iVar23 + 0xa05);
  *(xunknown4 *)(iVar3 + 0x13ac) = *(xunknown4 *)(iVar23 + 0x2f38);
  *(xunknown4 *)(iVar3 + 0x13b0) = *(xunknown4 *)(iVar23 + 0x2f3c);
  *(xunknown1 *)(iVar3 + 0x13b4) = *(xunknown1 *)(iVar23 + 0x2f47);
  *(xunknown2 *)(iVar3 + 0x13b6) = *(xunknown2 *)(iVar23 + 0x2f48);
  *(xunknown2 *)(iVar3 + 0x13b8) = *(xunknown2 *)(iVar23 + 0x2f4a);
  *(xunknown2 *)(iVar3 + 0x13c4) = *(xunknown2 *)(iVar23 + 0x2f4c);
  xVar11 = xRam000000011cdfe3b8;
  func_0x00011ca370a4(xRam000000011cdfe3b8,xRam000000011cdfe3b0,0x17e8);
  *(xunknown8 *)(iVar3 + 0x318) = xVar11;
  func_0x00011ca370a4(iVar3 + 800,iVar23 + 0x1810,0xb08);
  *(xunknown2 *)(iVar3 + 0x4c) = *(xunknown2 *)(iVar23 + 0xd58);
  *(xunknown1 *)(iVar3 + 0x4e) = *(xunknown1 *)(iVar23 + 0xd55);
  *(xunknown1 *)(iVar3 + 0x4f) = *(xunknown1 *)(iVar23 + 0x470);
  *(xunknown1 *)(iVar3 + 0x50) = 0;
  func_0x00011cd289b0(xVar11,iVar26 + iVar25 + 0x1c8);
  *(xunknown8 *)(iVar22 + 0x40 + iVar26) = *(xunknown8 *)(iVar23 + 0xd48);
  *(xunknown4 *)(iVar3 + 0x48) = *(xunknown4 *)(iVar23 + 0xd50);
  if (*(char *)(iRam000000011cdfe3c0 + 0xbf) == '\0') {
    *(xunknown2 *)(iVar3 + 0x13cc) = 0;
    *(xunknown4 *)(iVar3 + 0x13d0) = 0;
    *(xunknown4 *)(iVar3 + 0x13d4) = 0;
  }
  else {
    func_0x00011d165920(axStack_18,&xStack_1a);
    *(xunknown2 *)(iVar3 + 0x13cc) = xStack_1a;
    *(xunknown4 *)(iVar3 + 0x13d0) = xStack_14;
    *(xunknown4 *)(iVar3 + 0x13d4) = xStack_10;
  }
  xVar15 = func_0x00011cd2c3e0();
  iVar26 = iRam000000011cdfe388 + iVar24 * 0x1400;
  *(xunknown2 *)(iVar26 + 0x13d8) = xVar15;
  xVar13 = func_0x00011d26dcf0();
  *(xunknown1 *)(iVar26 + 0x13da) = xVar13;
  xVar13 = func_0x00011d26dde0(2);
  *(xunknown1 *)(iVar26 + 0x13db) = xVar13;
  *(xunknown1 *)(iVar26 + 0x13f2) = *(xunknown1 *)(param_2 + 0x242);
  *(xunknown1 *)(iVar26 + 0x13f3) = *(xunknown1 *)(param_2 + 0x243);
  pxVar12 = pxRam000000011cdfe3c8;
  pxRam000000011cdfe3c8[1] = 0;
  if (*pcRam000000011cdfe3d0 != '\0') {
    *pxVar12 = 1;
  }
  *pcRam000000011cdfe3d0 = '\x01';
  if (bVar8) {
    *(xunknown8 *)(iRam000000011cdfe390 + iVar24 * 0x10 + 8) = xRam000000011cdfe3d8;
    if ((*pcRam000000011cdfe370 != '\0') && (*pcRam000000011cdfe3e0 == '\0')) {
      func_0x00011cdfd870();
    }
    func_0x00011cecf0d0(iVar1,iRam000000011cdfe3e8,iVar2);
    xVar17 = func_0x00011d1fd5b0();
    iVar1 = iRam000000011cdfe3f0;
    *(xunknown1 *)(iRam000000011cdfe3f0 + 0x163a) = 0xff;
    *(xunknown1 *)(iVar1 + 0x163b) = 0xff;
    func_0x00011ca36ed4();
    xVar18 = func_0x00011d1fd5b0();
    xVar15 = func_0x00011d1fd670(xVar17,xVar18);
    *(char *)(iVar1 + 0x163a) = (char)xVar15;
    *(char *)(iVar1 + 0x163b) = (char)((uint2)xVar15 >> 8);
    if ((*pcRam000000011cdfe370 != '\0') && (*pcRam000000011cdfe3e0 != '\0')) {
      func_0x00011cdfd8d0();
    }
    iVar1 = iRam000000011cdfe3e8;
    func_0x00011cf21900(iRam000000011cdfe3e8);
    func_0x00011cd4d210(iVar1 + 0x60);
    func_0x00011cdfc910(iVar1);
    func_0x00011cf21a10(iVar1 + 0x160);
    func_0x00011cdfca10(iVar1 + 0x160);
  }
  else {
    *(xunknown8 *)(iRam000000011cdfe390 + iVar24 * 0x10 + 8) = xRam000000011cdfe3f8;
    iVar4 = *(int4 *)(param_2 + 0x78);
    cVar14 = func_0x00011cdff140();
    if (((((cVar14 != '\0') && (*(int4 *)(iVar1 + 4) == 2)) || (cVar14 = func_0x00011cdff160(), cVar14 != '\0')) ||
        ((*(char *)(iVar1 + 0x1b) != '\0' && (iVar4 - 2U < 2)))) || (cVar14 = func_0x00011d373720(), cVar14 != '\0'))
    {
      func_0x00011ca36b0c(*pxRam000000011cdfe400,0x1e);
    }
    if ((*(int4 *)(param_1 + 0x14) == 4) &&
       (((cVar14 = func_0x00011d370e60(), cVar14 == '\0' ||
         ((cVar14 = func_0x00011d38d0a0(), cVar14 != '\0' && (cVar14 = func_0x00011cf1d060(), cVar14 == '\0')))) ||
        ((cVar14 = func_0x00011d38d180(), cVar14 != '\0' && (cVar14 = func_0x00011cf1d060(), cVar14 == '\0')))))) {
      func_0x00011cecf930(iVar1,xRam000000011cdfe408,iVar2);
    }
    else {
      func_0x00011cecf0d0(iVar1,iRam000000011cdfe3e8,iVar2);
    }
  }
  *pcRam000000011cdfe370 = '\0';
  return;
}
