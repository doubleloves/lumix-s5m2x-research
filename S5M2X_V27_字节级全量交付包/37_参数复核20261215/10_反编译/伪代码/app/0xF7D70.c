
void F_F7D70(int8 param_1)

{
  xunknown1 *pxVar1;
  xunknown4 xVar2;
  char cVar3;
  uint1 uVar4;
  uint1 uVar5;
  xunknown8 xVar6;
  xunknown1 xVar7;
  uint1 uVar8;
  char cVar9;
  xunknown1 *pxVar10;
  xunknown1 xVar11;
  uint1 uVar12;
  int8 iVar13;
  int8 iVar14;
  int8 iVar15;
  
  if (param_1 == 0) {
    return;
  }
  xVar2 = *pxRam000000011cb2f318;
  func_0x00011ca3656c(xVar2);
  xVar6 = xRam000000011cb2f320;
  if (*(char *)(param_1 + 0x910) == '\0') {
    cVar3 = *(char *)(param_1 + 0x911);
    goto joined_r0x00011cb2f1d8;
  }
  iVar15 = *(int8 *)(param_1 + 0x8f0);
  iVar13 = *(int8 *)(param_1 + 0x908);
  func_0x00011d3c1440(iVar15 != 0,xRam000000011cb2f320,0x197);
  func_0x00011d3c1440(iVar13 != 0,xVar6,0x198);
  pxVar1 = pxRam000000011cb2f328;
  *pxRam000000011cb2f328 = *(xunknown1 *)(iVar15 + 0x122d);
  pxVar1[1] = *(xunknown1 *)(iVar15 + 0x122e);
  xVar7 = *(xunknown1 *)(iVar15 + 0xde2);
  pxVar1[2] = xVar7;
  pxVar1[3] = *(uint1 *)(iVar15 + 0x5906) >> 2 & 1;
  cVar3 = *(char *)(iVar15 + 0x16b7);
  if (cVar3 == '\x01') {
    xVar11 = 5;
    if (*(char *)(iVar13 + 0x12) != '\x01') {
      xVar11 = 4;
    }
    pxVar1[4] = xVar11;
  }
  else {
    pxVar1[4] = *(xunknown1 *)(iVar15 + 0xdd4);
  }
  pxVar1 = pxRam000000011cb2f328;
  pxRam000000011cb2f328[0x214] = *(uint1 *)(iVar15 + 0x632e) >> 7;
  uVar8 = *(uint1 *)(iVar15 + 0x5902);
  pxVar1[5] = uVar8 >> 4 & 1;
  pxVar1[6] = *(xunknown1 *)(iVar15 + 0x4e3b);
  pxVar1[7] = uVar8 >> 5 & 1;
  pxVar1[8] = *(xunknown1 *)(iVar15 + 0x4ecd);
  pxVar1[9] = *(xunknown1 *)(iVar15 + 0xdd6);
  *(xunknown2 *)(pxVar1 + 10) = *(xunknown2 *)(iVar15 + 0xde4);
  *(xunknown2 *)(pxVar1 + 0xc) = *(xunknown2 *)(iVar15 + 0xde6);
  *(xunknown2 *)(pxVar1 + 0xe) = *(xunknown2 *)(iVar15 + 0x14b6);
  pxVar1[0x10] = *(xunknown1 *)(iVar15 + 0x4ef4);
  iVar14 = *(int8 *)(param_1 + 0x900);
  *(xunknown2 *)(pxVar1 + 0x28e) = *(xunknown2 *)(iVar14 + 0x1f8);
  *(xunknown2 *)(pxVar1 + 0x290) = *(xunknown2 *)(iVar14 + 0x1fa);
  *(xunknown2 *)(pxVar1 + 0x12) = *(xunknown2 *)(iVar14 + 0x1be);
  *(xunknown2 *)(pxVar1 + 0x14) = *(xunknown2 *)(iVar14 + 0x1c0);
  pxVar1[0x16] = *(xunknown1 *)(iVar14 + 0x1e0);
  pxVar1[0x17] = *(xunknown1 *)(iVar15 + 0x4eec);
  pxVar1[0x2af] = *(xunknown1 *)(iVar15 + 0x698f);
  pxVar1[0x19] = *(xunknown1 *)(iVar15 + 0x5aeb);
  pxVar1[0x1b] = *(xunknown1 *)(iVar14 + 0x1ee);
  pxVar1[0x1c] = uVar8 >> 6 & 1;
  pxVar1[0x1d] = *(xunknown1 *)(iVar15 + 0x4ef0);
  pxVar1[0x1e] = *(xunknown1 *)(iVar15 + 0xddd);
  pxVar1[0x20] = *(xunknown1 *)(iVar15 + 0x5f12);
  pxVar1[0x265] = *(uint1 *)(iVar15 + 0x5c3c) & 1;
  *(xunknown2 *)(pxVar1 + 0x268) = *(xunknown2 *)(iVar14 + 0x220);
  pxVar1[0x266] = *(xunknown1 *)(iVar15 + 0x5c45);
  pxVar1[0x4f9] = *(uint1 *)(iVar15 + 0x633c) >> 6 & 1;
  pxVar1[0xad] = *(xunknown1 *)(iVar14 + 0x1f2);
  pxVar1[0xae] = *(xunknown1 *)(iVar14 + 499);
  pxVar1 = pxRam000000011cb2f328;
  cVar9 = *(char *)(iVar15 + 0x5c17);
  if (cVar9 == '\x1b') {
    xVar11 = 1;
    cVar9 = '\x19';
  }
  else {
    xVar11 = *(xunknown1 *)(iVar15 + 0x5d19);
  }
  pxRam000000011cb2f328[0x288] = xVar11;
  pxVar1[0xb0] = cVar9;
  pxVar1[0x2c0] = *(xunknown1 *)(iVar14 + 0x230);
  pxVar1[0x2c1] = *(xunknown1 *)(iVar14 + 0x231);
  *(xunknown2 *)(pxVar1 + 0xb2) = *(xunknown2 *)(iVar15 + 0xebe);
  pxVar1[0xb4] = *(xunknown1 *)(iVar15 + 0x5bee);
  pxVar1[0xb5] = *(xunknown1 *)(iVar15 + 0xe0c);
  pxVar1[0xb6] = *(xunknown1 *)(iVar15 + 0xe0d);
  pxVar1[0xb7] = *(xunknown1 *)(iVar15 + 0xe0e);
  pxVar1[0xb8] = *(xunknown1 *)(iVar15 + 0xe0f);
  pxVar1[0xb9] = *(xunknown1 *)(iVar15 + 0xe10);
  pxVar1[0xba] = *(xunknown1 *)(iVar15 + 0xe11);
  pxVar1[0xbb] = *(xunknown1 *)(iVar15 + 0xe12);
  cVar9 = *(char *)(iVar15 + 0xe13);
  pxVar1[0xbc] = cVar9;
  if (*(char *)(iVar15 + 0xe14) == '\x01') {
    if (cVar9 == '\x02') {
      pxVar1[0xbc] = 5;
    }
    else if (cVar9 == '\x03') {
      pxVar1[0xbc] = 6;
    }
    else {
      xVar11 = 0;
      if (cVar9 == '\x01') {
        xVar11 = 4;
      }
      pxVar1[0xbc] = xVar11;
    }
  }
  pxVar1 = pxRam000000011cb2f328;
  pxRam000000011cb2f328[0x26e] = *(xunknown1 *)(iVar15 + 0x1547);
  pxVar1[0xbf] = *(xunknown1 *)(iVar15 + 0xe17);
  pxVar1[0xc0] = *(xunknown1 *)(iVar15 + 0x593b);
  pxVar1[0xaf] = *(xunknown1 *)(iVar14 + 0x210);
  pxVar1[0xc1] = xVar7;
  pxVar1[0xc2] = *(xunknown1 *)(iVar15 + 0x593d);
  pxVar1[0xc3] = *(uint1 *)(iVar15 + 0x632e) >> 6 & 1;
  pxVar1[0xc4] = *(xunknown1 *)(iVar15 + 0x29);
  uVar8 = *(uint1 *)(iVar15 + 0x58fb);
  pxVar1[0xc5] = uVar8 >> 2 & 1;
  pxVar1[199] = *(xunknown1 *)(iVar14 + 99);
  uVar12 = *(uint1 *)(iVar15 + 0x5900);
  pxVar1[0x114] = uVar12 >> 6 & 1;
  pxVar1[200] = *(uint1 *)(iVar15 + 0x5903) >> 1 & 1;
  pxVar1[0x247] = *(xunknown1 *)(iVar15 + 0x5c00);
  pxVar1[0x248] = *(xunknown1 *)(iVar15 + 0x5c01);
  pxVar1[0x249] = *(xunknown1 *)(iVar14 + 0x6a);
  pxVar1[0x24a] = *(xunknown1 *)(iVar14 + 0x6b);
  pxVar1[0x24b] = *(xunknown1 *)(iVar14 + 0x6c);
  pxVar1[0x24c] = *(xunknown1 *)(iVar14 + 0x6d);
  pxVar1[0x24d] = *(xunknown1 *)(iVar14 + 0x6e);
  pxVar1[0xc9] = *(xunknown1 *)(iVar15 + 0x5921);
  pxVar1[0xca] = uVar8 >> 3 & 1;
  pxVar1[0xcb] = *(xunknown1 *)(iVar15 + 0x629d);
  pxVar1[0xcc] = *(xunknown1 *)(iVar15 + 0x6245);
  pxVar1[0xcd] = *(xunknown1 *)(iVar15 + 0x5aa7);
  pxVar1[0x21e] = *(uint1 *)(iVar15 + 0x6332) >> 2 & 1;
  pxVar1[0x25c] = *(uint1 *)(iVar15 + 0x6337) >> 5 & 1;
  pxVar1[0x21f] = *(uint1 *)(iVar15 + 0x6329) >> 6 & 1;
  pxVar1[0xce] = uVar8 >> 1 & 1;
  pxVar1[0xcf] = *(xunknown1 *)(iVar15 + 0x5963);
  pxVar1[0xd4] = *(xunknown1 *)(iVar15 + 0x62ba);
  pxVar1[0xd5] = *(xunknown1 *)(iVar15 + 0x62bb);
  pxVar1[0xd6] = *(xunknown1 *)(iVar15 + 0x62bc);
  pxVar1[0xd7] = *(xunknown1 *)(iVar15 + 0x62bd);
  pxVar1[0xd8] = *(xunknown1 *)(iVar15 + 0x62be);
  pxVar1[0x23e] = *(xunknown1 *)(iVar15 + 0x4ef3);
  uVar4 = *(uint1 *)(iVar15 + 0x5909);
  pxVar1[0xd0] = uVar4 >> 6 & 1;
  pxVar1[0xd1] = *(xunknown1 *)(iVar15 + 0x4efb);
  pxVar1[0xd2] = *(xunknown1 *)(iVar15 + 0x4efc);
  pxVar1[0x23f] = *(xunknown1 *)(iVar15 + 0x5ad3);
  *(xunknown2 *)(pxVar1 + 0x240) = *(xunknown2 *)(iVar15 + 0x5ad4);
  pxVar1[0x242] = *(uint1 *)(iVar15 + 0x5906) & 1;
  pxVar1[0x243] = *(xunknown1 *)(iVar15 + 0x4efd);
  pxVar1[0x244] = *(xunknown1 *)(iVar15 + 0xe21);
  pxVar1[0x252] = *(xunknown1 *)(iVar15 + 0x5ae7);
  pxVar1[0xd3] = uVar8 & 1;
  pxVar1[0xd9] = *(xunknown1 *)(iVar15 + 0xe04);
  *(xunknown2 *)(pxVar1 + 0xda) = *(xunknown2 *)(iVar15 + 0xdec);
  *(xunknown2 *)(pxVar1 + 0xdc) = *(xunknown2 *)(iVar15 + 0xdee);
  *(xunknown2 *)(pxVar1 + 0xde) = *(xunknown2 *)(iVar15 + 0xdf0);
  *(xunknown2 *)(pxVar1 + 0xe0) = *(xunknown2 *)(iVar15 + 0xdf2);
  *(xunknown2 *)(pxVar1 + 0xe2) = *(xunknown2 *)(iVar15 + 0xdf4);
  *(xunknown2 *)(pxVar1 + 0xe4) = *(xunknown2 *)(iVar15 + 0xdf6);
  pxVar1[0xe7] = *(xunknown1 *)(iVar15 + 0x10738);
  *(xunknown2 *)(pxVar1 + 0xe8) = *(xunknown2 *)(iVar15 + 0x593e);
  *(xunknown2 *)(pxVar1 + 0xea) = *(xunknown2 *)(iVar15 + 0x5940);
  *(xunknown2 *)(pxVar1 + 0xec) = *(xunknown2 *)(iVar15 + 0x5942);
  *(xunknown2 *)(pxVar1 + 0xee) = *(xunknown2 *)(iVar15 + 0x5944);
  *(xunknown2 *)(pxVar1 + 0xf0) = *(xunknown2 *)(iVar15 + 0x12d0);
  *(xunknown2 *)(pxVar1 + 0xf2) = *(xunknown2 *)(iVar15 + 0x12d2);
  *(int2 *)(pxVar1 + 0xf4) = (int2)*(xunknown4 *)(iVar15 + 0xf94);
  *(int2 *)(pxVar1 + 0xf6) = (int2)*(xunknown4 *)(iVar15 + 0xf98);
  *(xunknown2 *)(pxVar1 + 0xf8) = *(xunknown2 *)(iVar15 + 0x12c2);
  *(xunknown2 *)(pxVar1 + 0xfa) = *(xunknown2 *)(iVar15 + 0x12c4);
  *(xunknown2 *)(pxVar1 + 0xfc) = *(xunknown2 *)(iVar15 + 0x12c6);
  *(xunknown2 *)(pxVar1 + 0xfe) = *(xunknown2 *)(iVar15 + 0x12c8);
  *(xunknown2 *)(pxVar1 + 0x2aa) = *(xunknown2 *)(iVar14 + 0x218);
  *(xunknown2 *)(pxVar1 + 0x2ac) = *(xunknown2 *)(iVar14 + 0x21a);
  *(xunknown2 *)(pxVar1 + 0x2a6) = *(xunknown2 *)(iVar14 + 0x214);
  *(xunknown2 *)(pxVar1 + 0x2a8) = *(xunknown2 *)(iVar14 + 0x216);
  pxVar1[0x100] = *(xunknown1 *)(iVar15 + 0x593a);
  pxVar1[0x101] = *(xunknown1 *)(iVar15 + 0x121e);
  pxVar1[0x102] = *(xunknown1 *)(iVar14 + 0x19);
  pxVar1[0x103] = *(xunknown1 *)(iVar14 + 4);
  pxVar1[0x104] = *(xunknown1 *)(iVar15 + 0x6236);
  pxVar1[0x105] = *(xunknown1 *)(iVar15 + 0xf34);
  uVar5 = *(uint1 *)(iVar15 + 0x5907);
  pxVar1[0x106] = uVar5 >> 1 & 1;
  pxVar1[0x107] = uVar5 >> 2 & 1;
  pxVar1[0x108] = uVar8 >> 4 & 1;
  pxVar1[0x109] = uVar8 >> 5 & 1;
  pxVar1[0x26b] = *(xunknown1 *)(iVar15 + 0x5c40);
  pxVar1[0x26c] = *(xunknown1 *)(iVar14 + 0x1ca);
  pxVar1[0x26d] = *(xunknown1 *)(iVar14 + 0x1cb);
  pxVar1[0x264] = *(xunknown1 *)(iVar14 + 0x21d);
  uVar8 = *(uint1 *)(iVar15 + 0x58fd);
  pxVar1[0x10a] = uVar8 >> 2 & 1;
  pxVar1[0x10b] = *(xunknown1 *)(iVar15 + 0x59ab);
  pxVar1[0x10c] = *(xunknown1 *)(iVar14 + 0x4c);
  pxVar1[0x10d] = *(xunknown1 *)(iVar14 + 0x67);
  pxVar1[0x10e] = *(xunknown1 *)(iVar15 + 0x59a8);
  pxVar1[0x10f] = uVar8 >> 1 & 1;
  cVar9 = *(char *)(iVar15 + 0x5924);
  pxVar1[0x110] = cVar9;
  pxVar1[0x111] = *(xunknown1 *)(iVar15 + 0x5d72);
  pxVar1[0x2a4] = cVar9 == '\x02';
  pxVar1[0x112] = uVar12 >> 4 & 1;
  pxVar1[0x113] = uVar12 >> 5 & 1;
  pxVar1[0x115] = *(xunknown1 *)(iVar15 + 0x11b2);
  pxVar1[0x116] = *(xunknown1 *)(iVar15 + 0x5925);
  pxVar1[0x117] = *(xunknown1 *)(iVar14 + 0x51);
  pxVar1[0x118] = uVar12 >> 7;
  pxVar1[0x119] = *(uint1 *)(iVar15 + 0x58fc) >> 4 & 1;
  pxVar1[600] = *(xunknown1 *)(iVar15 + 0x5aed);
  pxVar1[0x259] = *(xunknown1 *)(iVar14 + 0x71);
  pxVar1[0x11a] = *(xunknown1 *)(iVar14 + 0x1ef);
  pxVar1[0x11b] = *(xunknown1 *)(iVar14 + 0x1f1);
  pxVar1[0x11c] = *(xunknown1 *)(iVar15 + 0x5eaf);
  pxVar1[0x11d] = *(xunknown1 *)(iVar15 + 0x1204);
  pxVar1[0x11e] = *(xunknown1 *)(iVar15 + 0x59b7);
  pxVar1[0x11f] = *(uint1 *)(iVar15 + 0x5902) >> 3 & 1;
  pxVar1[0x120] = *(uint1 *)(iVar15 + 0x590c) & 1;
  pxVar1[0x1f5] = *(uint1 *)(iVar15 + 0x5905) >> 3 & 1;
  *(xunknown2 *)(pxVar1 + 0x122) = *(xunknown2 *)(iVar15 + 0x1206);
  *(xunknown2 *)(pxVar1 + 0x124) = *(xunknown2 *)(iVar15 + 0x1208);
  pxVar1[0x126] = *(xunknown1 *)(iVar15 + 0x120a);
  pxVar1[0x127] = *(xunknown1 *)(iVar15 + 0x120b);
  *(xunknown2 *)(pxVar1 + 0x128) = *(xunknown2 *)(iVar15 + 0x5a3e);
  *(xunknown2 *)(pxVar1 + 0x12a) = *(xunknown2 *)(iVar15 + 0x5a40);
  pxVar1[300] = *(xunknown1 *)(iVar15 + 0x5a42);
  pxVar1[0x12d] = *(xunknown1 *)(iVar15 + 0x1249);
  pxVar1[0x12e] = *(xunknown1 *)(iVar15 + 0x124a);
  pxVar1[0x12f] = uVar8 >> 4 & 1;
  pxVar1[0x130] = *(xunknown1 *)(iVar14 + 0x1d8);
  pxVar1[0x131] = uVar8 >> 6 & 1;
  pxVar1[0x132] = *(xunknown1 *)(iVar14 + 0x50);
  pxVar1[0x1b6] = *(xunknown1 *)(iVar14 + 0x25);
  pxVar1[0x1b7] = *(xunknown1 *)(iVar14 + 0x26);
  pxVar1[0x1b8] = *(xunknown1 *)(iVar14 + 0x27);
  pxVar1[0x1b9] = *(xunknown1 *)(iVar14 + 0x28);
  pxVar1[0x1ba] = *(xunknown1 *)(iVar14 + 0x29);
  pxVar1[0x1bb] = *(xunknown1 *)(iVar14 + 0x2a);
  pxVar1[0x1bc] = 1;
  pxVar1[0x1bd] = *(xunknown1 *)(iVar14 + 0x2c);
  pxVar1[0x1be] = *(xunknown1 *)(iVar14 + 0x2d);
  pxVar1[0x1bf] = *(xunknown1 *)(iVar14 + 0x2e);
  pxVar1[0x1c0] = *(xunknown1 *)(iVar14 + 0x2f);
  pxVar1[0x1c1] = *(xunknown1 *)(iVar14 + 0x30);
  pxVar1[0x1c2] = *(xunknown1 *)(iVar14 + 0x32);
  pxVar1[0x24e] = *(xunknown1 *)(iVar15 + 0x5a9d);
  *(xunknown2 *)(pxVar1 + 0x134) = *(xunknown2 *)(iVar15 + 0x1216);
  pxVar1[0x136] = *(xunknown1 *)(iVar15 + 0x62c0);
  pxVar1[0x137] = *(xunknown1 *)(iVar15 + 0x121c);
  pxVar1[0x138] = *(xunknown1 *)(iVar15 + 0x6252);
  pxVar1[0x263] = *(xunknown1 *)(iVar15 + 0x63a7);
  pxVar1[0x139] = 1;
  pxVar1[0xe6] = *(xunknown1 *)(iVar15 + 0x5a0b);
  pxVar1[0x13a] = *(xunknown1 *)(iVar15 + 0x122f);
  pxVar1[0x13c] = *(xunknown1 *)(iVar15 + 0x124c);
  pxVar1[0x13b] = *(xunknown1 *)(iVar15 + 0x1248);
  pxVar1[0x245] = *(xunknown1 *)(iVar15 + 0x5ad6);
  pxVar1[0x246] = uVar4 >> 7;
  cVar9 = *(char *)(iVar15 + 0x5a0e);
  uVar12 = *(uint1 *)(iVar15 + 0x58fe) >> 2 & 1;
  uVar8 = *(uint1 *)(iVar15 + 0x58fe) >> 3 & 1;
  xVar7 = *(xunknown1 *)(iVar15 + 0x5a10);
  if (*(char *)(iVar15 + 0xe8c) == '\0') {
    pxVar1[0x13d] = cVar9;
    pxVar1[0x141] = uVar12;
    pxVar1[0x142] = uVar8;
    pxVar1[0x13e] = xVar7;
    if (cVar9 != '\x02') goto code_r0x00011cb2e550;
code_r0x00011cb2e55c:
    uVar8 = *(uint1 *)(iVar15 + 0x58fe) >> 1 & 1;
  }
  else {
    if (cVar9 == '\x02') {
      pxVar1[0x13d] = 0;
      pxVar1[0x141] = uVar12;
      pxVar1[0x142] = uVar8;
      pxVar1[0x13e] = xVar7;
      goto code_r0x00011cb2e55c;
    }
    pxVar1[0x13d] = cVar9;
    pxVar1[0x141] = uVar12;
    pxVar1[0x142] = uVar8;
    pxVar1[0x13e] = xVar7;
code_r0x00011cb2e550:
    uVar8 = 0;
    if ((*(uint1 *)(iVar15 + 0x58fe) >> 2 & 1) != 0) goto code_r0x00011cb2e55c;
  }
  pxVar1 = pxRam000000011cb2f328;
  pxRam000000011cb2f328[0x13f] = uVar8;
  pxVar1[0x140] = *(uint1 *)(iVar15 + 0x5907) >> 5 & 1;
  pxVar1[0x143] = *(xunknown1 *)(iVar14 + 0x211);
  pxVar1[0x144] = *(xunknown1 *)(iVar15 + 0x5a17);
  uVar8 = *(uint1 *)(iVar15 + 0x5904);
  pxVar1[0x145] = uVar8 & 3;
  pxVar1[0x156] = *(uint1 *)(iVar15 + 0x5903) >> 3 & 1;
  pxVar1[0x157] = *(xunknown1 *)(iVar15 + 0x5a24);
  pxVar1[0x146] = uVar8 >> 2 & 3;
  pxVar1[0x147] = uVar8 >> 4 & 3;
  pxVar1[0x148] = uVar8 >> 6;
  pxVar1[0x149] = *(xunknown1 *)(iVar15 + 0x5a18);
  pxVar1[0x14a] = *(xunknown1 *)(iVar15 + 0x5a19);
  pxVar1[0x14b] = *(xunknown1 *)(iVar15 + 0x5a1a);
  pxVar1[0x14c] = *(xunknown1 *)(iVar15 + 0x5a1b);
  pxVar1[0x14d] = *(xunknown1 *)(iVar15 + 0x5a1c);
  pxVar1[0x14e] = *(xunknown1 *)(iVar15 + 0x5a1d);
  pxVar1[0x14f] = *(xunknown1 *)(iVar15 + 0x5a1e);
  pxVar1[0x150] = *(xunknown1 *)(iVar15 + 0x5a1f);
  pxVar1[0x151] = *(xunknown1 *)(iVar15 + 0x5a20);
  pxVar1[0x164] = *(xunknown1 *)(iVar14 + 0x212);
  pxVar1[0x165] = *(xunknown1 *)(iVar15 + 0x5a44);
  pxVar1[0x166] = *(xunknown1 *)(iVar15 + 0x5a45);
  pxVar1[0x167] = *(xunknown1 *)(iVar15 + 0x5a46);
  pxVar1[0x152] = *(xunknown1 *)(iVar15 + 0x5a21);
  pxVar1[0x155] = *(uint1 *)(iVar15 + 0x58fe) >> 6 & 1;
  pxVar1[0x153] = *(xunknown1 *)(iVar15 + 0x5a22);
  pxVar1[0x154] = *(xunknown1 *)(iVar15 + 0x5a23);
  pxVar1[0x158] = *(xunknown1 *)(iVar15 + 0x62a5);
  pxVar1[0x159] = *(xunknown1 *)(iVar15 + 0x62a6);
  pxVar1[0x15a] = *(xunknown1 *)(iVar14 + 0x1bb);
  pxVar1[0x15b] = *(xunknown1 *)(iVar15 + 0x5a34);
  pxVar1[0x15c] = *(uint1 *)(iVar15 + 0x5909) >> 5 & 1;
  pxVar1[0x15d] = *(xunknown1 *)(iVar15 + 0xdd3);
  pxVar1[0x15e] = *(xunknown1 *)(iVar15 + 0x633f);
  pxVar1[0x1ef] = *(xunknown1 *)(iVar15 + 0x6340);
  pxVar1[0x1f1] = *(uint1 *)(iVar15 + 0x58ff) >> 1 & 1;
  pxVar1[0x1f0] = *(xunknown1 *)(iVar14 + 0x35);
  pxVar1[0x15f] = *(xunknown1 *)(iVar15 + 0x12bd);
  *(xunknown2 *)(pxVar1 + 0x160) = *(xunknown2 *)(iVar15 + 0x12be);
  *(xunknown2 *)(pxVar1 + 0x162) = *(xunknown2 *)(iVar15 + 0x12c0);
  pxVar1[0x168] = *(uint1 *)(iVar15 + 0x5908) >> 3 & 1;
  pxVar1 = pxRam000000011cb2f328;
  xVar7 = 0;
  if (*(char *)(iVar14 + 0x232) == '\b') {
    xVar7 = *(xunknown1 *)(iVar15 + 0x5a8b);
  }
  pxRam000000011cb2f328[0x169] = xVar7;
  pxVar1[0x16a] = *(xunknown1 *)(iVar15 + 0x5a8c);
  pxVar1[0x16b] = *(xunknown1 *)(iVar15 + 0x12d8);
  pxVar1[0x16c] = *(xunknown1 *)(iVar15 + 0x12d9);
  *(xunknown2 *)(pxVar1 + 0x16e) = *(xunknown2 *)(iVar15 + 0x12ca);
  *(xunknown2 *)(pxVar1 + 0x170) = *(xunknown2 *)(iVar15 + 0x12cc);
  *(xunknown2 *)(pxVar1 + 0x172) = *(xunknown2 *)(iVar15 + 0x12d4);
  *(xunknown2 *)(pxVar1 + 0x174) = *(xunknown2 *)(iVar15 + 0x12d6);
  pxVar1[0x176] = *(xunknown1 *)(iVar15 + 0x5aa8);
  pxVar1[0x177] = *(xunknown1 *)(iVar15 + 0x5aa9);
  pxVar1[0x178] = *(uint1 *)(iVar15 + 0x5901) >> 6 & 1;
  *(xunknown4 *)(pxVar1 + 0x17c) = *(xunknown4 *)(iVar15 + 0x5aa0);
  *(xunknown2 *)(pxVar1 + 0x180) = *(xunknown2 *)(iVar15 + 0x5aa4);
  pxVar1[0x513] = *(xunknown1 *)(iVar15 + 0x60b9);
  *(xunknown4 *)(pxVar1 + 0x184) = *(xunknown4 *)(iVar15 + 0x13a4);
  *(xunknown4 *)(pxVar1 + 0x188) = *(xunknown4 *)(iVar15 + 0x13a8);
  *(xunknown4 *)(pxVar1 + 0x18c) = *(xunknown4 *)(iVar15 + 0x13ac);
  *(xunknown4 *)(pxVar1 + 400) = *(xunknown4 *)(iVar15 + 0x13b0);
  *(xunknown4 *)(pxVar1 + 0x194) = *(xunknown4 *)(iVar15 + 0x13b4);
  *(xunknown4 *)(pxVar1 + 0x198) = *(xunknown4 *)(iVar15 + 0x13b8);
  *(xunknown4 *)(pxVar1 + 0x19c) = *(xunknown4 *)(iVar15 + 0x13bc);
  *(xunknown4 *)(pxVar1 + 0x1a0) = *(xunknown4 *)(iVar15 + 0x13c0);
  *(xunknown4 *)(pxVar1 + 0x1a4) = *(xunknown4 *)(iVar15 + 0x13c4);
  *(xunknown4 *)(pxVar1 + 0x1a8) = *(xunknown4 *)(iVar15 + 0x13c8);
  pxVar1[0x1ae] = *(xunknown1 *)(iVar14 + 0x31);
  pxVar1[0x1b0] = *(xunknown1 *)(iVar15 + 0x15c7);
  pxVar1[0x1b2] = *(xunknown1 *)(iVar15 + 0x15c8);
  pxVar1[0x1af] = *(xunknown1 *)(iVar15 + 0x15c9);
  pxVar1[0x1b1] = *(xunknown1 *)(iVar15 + 0x15ca);
  pxVar1[0x1b3] = *(xunknown1 *)(iVar15 + 0x5a91);
  *(xunknown2 *)(pxVar1 + 0x1b4) = *(xunknown2 *)(iVar14 + 0x68);
  pxVar1[0x1ac] = *(xunknown1 *)(iVar14 + 0x24);
  pxVar1[0x1ad] = *(xunknown1 *)(iVar15 + 0x13ce);
  pxVar1[0x1c3] = *(xunknown1 *)(iVar15 + 0x174e);
  pxVar1[0x1c4] = *(xunknown1 *)(iVar15 + 0x174f);
  pxVar1[0x1c5] = *(xunknown1 *)(iVar15 + 0x13e4);
  pxVar1[0x1c6] = *(uint1 *)(iVar15 + 0x5903) >> 7;
  pxVar1[0x1d0] = *(xunknown1 *)(iVar15 + 0x5aad);
  pxVar1[0x1d1] = *(xunknown1 *)(iVar15 + 0x5aae);
  pxVar1[0x1d2] = *(xunknown1 *)(iVar15 + 0x5aaf);
  pxVar1[0x1d3] = *(uint1 *)(iVar15 + 0x5909) >> 4 & 1;
  pxVar1[0x1c7] = *(uint1 *)(iVar15 + 0x5905) & 1;
  *(xunknown2 *)(pxVar1 + 0x1da) = *(xunknown2 *)(iVar15 + 0x1412);
  *(xunknown2 *)(pxVar1 + 0x1dc) = *(xunknown2 *)(iVar15 + 0x1414);
  *(xunknown2 *)(pxVar1 + 0x1de) = *(xunknown2 *)(iVar15 + 0x1416);
  *(xunknown2 *)(pxVar1 + 0x1e0) = *(xunknown2 *)(iVar15 + 0x1418);
  pxVar1[0x1e2] = *(xunknown1 *)(iVar15 + 0x141a);
  if (*(char *)(iVar15 + 0x1456) == '\x01') {
    xVar7 = 1;
    if (*(int2 *)(iVar14 + 0x1ae) == 0x178) {
      xVar7 = 2;
    }
    pxVar1[0x1d4] = xVar7;
  }
  else {
    pxVar1[0x1d4] = 0;
  }
  pxVar1 = pxRam000000011cb2f328;
  pxRam000000011cb2f328[0x1d5] = *(uint1 *)(iVar15 + 0x5905) >> 2 & 1;
  pxVar1[0x1d6] = *(uint1 *)(iVar15 + 0x590b) >> 2 & 1;
  pxVar1[0x1d7] = *(xunknown1 *)(iVar14 + 0x62);
  pxVar1[0x1d8] = *(xunknown1 *)(iVar14 + 0x1b0);
  pxVar1[0x1e3] = *(uint1 *)(iVar15 + 0x6333) >> 3 & 1;
  uVar8 = *(uint1 *)(iVar15 + 0x6334);
  pxVar1[0x1e7] = uVar8 >> 5 & 1;
  pxVar1[0x1e4] = uVar8 >> 2 & 1;
  pxVar1[0x1e5] = uVar8 >> 3 & 1;
  pxVar1[0x1e6] = uVar8 >> 4 & 1;
  pxVar1[0x1e8] = uVar8 >> 6 & 1;
  pxVar1[0x1e9] = uVar8 >> 7;
  uVar8 = *(uint1 *)(iVar15 + 0x6335);
  pxVar1[0x1ea] = uVar8 & 1;
  pxVar1[0x1eb] = *(xunknown1 *)(iVar15 + 0x5aea);
  pxVar1[0x2b0] = *(xunknown1 *)(iVar15 + 0x6990);
  pxVar1[0x1ec] = uVar8 >> 2 & 1;
  pxVar1[0x1ed] = uVar8 >> 3 & 1;
  pxVar1[0x1ee] = uVar8 >> 4 & 1;
  pxVar1[0x18] = *(xunknown1 *)(iVar15 + 0x4eed);
  pxVar1[0x1a] = *(xunknown1 *)(iVar15 + 0x5aec);
  pxVar1 = pxRam000000011cb2f328;
  uVar8 = 1;
  if (*(char *)(iVar15 + 0xb8) != '\x01') {
    uVar8 = *(uint1 *)(iVar15 + 0x58fb) >> 7;
  }
  pxRam000000011cb2f328[499] = uVar8;
  if (*(char *)(iVar15 + 0xc7c) == '\0') {
    pxVar1[499] = 0;
  }
  pxVar10 = pxRam000000011cb2f328;
  pxRam000000011cb2f328[0x1f6] = *(xunknown1 *)(iVar15 + 22999);
  uVar8 = *(uint1 *)(iVar15 + 0x633b);
  pxVar10[0x1f7] = uVar8 >> 1 & 1;
  *(xunknown2 *)(pxVar10 + 0x206) = *(xunknown2 *)(iVar15 + 0x6246);
  *(uint2 *)(pxVar10 + 0x20c) = *(uint1 *)(iVar15 + 0x632d) >> 6 & 1;
  pxVar10[0x1f8] = *(uint1 *)(iVar15 + 0x6329) >> 4 & 1;
  pxVar10[0x1f9] = *(xunknown1 *)(iVar15 + 0x145a);
  *(xunknown2 *)(pxVar10 + 0x1fa) = *(xunknown2 *)(iVar15 + 0x145e);
  pxVar10[0x1fc] = *(xunknown1 *)(iVar15 + 0x145c);
  pxVar10[0x1ff] = *(xunknown1 *)(iVar15 + 0x1460);
  pxVar10[0x2de] = *(xunknown1 *)(iVar15 + 0x1774);
  pxVar10[0x200] = *(xunknown1 *)(iVar15 + 0x1461);
  pxVar10[0x1fd] = *(xunknown1 *)(iVar14 + 0x5a);
  pxVar10[0x1fe] = *(xunknown1 *)(iVar14 + 0x5b);
  pxVar10[0x201] = *(xunknown1 *)(iVar14 + 0x5c);
  pxVar10[0x202] = *(xunknown1 *)(iVar14 + 0x5d);
  pxVar10[0x203] = *(xunknown1 *)(iVar14 + 0x5e);
  pxVar10[0x204] = *(xunknown1 *)(iVar14 + 0x5f);
  pxVar10[0x20e] = *(uint1 *)(iVar15 + 0x6344) >> 7;
  pxVar10[0x4fe] = *(xunknown1 *)(iVar14 + 0x2aa);
  pxVar10[0x4ff] = *(xunknown1 *)(iVar15 + 0x5f20);
  pxVar10[0x500] = *(xunknown1 *)(iVar14 + 0x2a7);
  pxVar10[0x501] = *(xunknown1 *)(iVar14 + 0x2a8);
  pxVar10[0x502] = *(xunknown1 *)(iVar14 + 0x2a9);
  pxVar10[0x503] = *(xunknown1 *)(iVar15 + 0x5f1e);
  pxVar10[0x504] = *(xunknown1 *)(iVar15 + 0x6bfa);
  pxVar10[0x514] = *(xunknown1 *)(iVar14 + 0x2ab);
  pxVar10[0x1f2] = *(xunknown1 *)(iVar14 + 0x34);
  pxVar10[500] = *(xunknown1 *)(iVar14 + 0x3e);
  uVar12 = *(uint1 *)(iVar15 + 0x6331);
  pxVar10[0x208] = uVar12 >> 2 & 1;
  pxVar10[0x209] = uVar12 >> 3 & 1;
  pxVar10[0x20a] = uVar12 >> 4 & 1;
  pxVar10[0x20f] = *(xunknown1 *)(iVar15 + 0x5ab9);
  pxVar10[0x210] = *(xunknown1 *)(iVar15 + 0x5aba);
  *(xunknown2 *)(pxVar10 + 0x212) = *(xunknown2 *)(iVar14 + 0x56);
  pxVar10[0x215] = *(xunknown1 *)(iVar14 + 0x58);
  pxVar10[0x216] = *(xunknown1 *)(iVar14 + 0x59);
  *(xunknown2 *)(pxVar10 + 0x218) = *(xunknown2 *)(iVar15 + 0x147a);
  *(xunknown2 *)(pxVar10 + 0x21a) = *(xunknown2 *)(iVar15 + 0x147c);
  pxVar10[0x21c] = *(xunknown1 *)(iVar15 + 0x147e);
  pxVar10[0x21d] = uVar8 >> 6 & 1;
  *(xunknown2 *)(pxVar10 + 0x220) = *(xunknown2 *)(iVar15 + 0x5946);
  *(xunknown2 *)(pxVar10 + 0x222) = *(xunknown2 *)(iVar15 + 0x5948);
  pxVar10[0x224] = *(xunknown1 *)(iVar13 + 2);
  pxVar10[0x225] = *(xunknown1 *)(iVar13 + 3);
  pxVar10[0x226] = *(xunknown1 *)(iVar13 + 4);
  pxVar10[0x24f] = *(xunknown1 *)(iVar13 + 0x13);
  pxVar10[0x227] = *(xunknown1 *)(iVar15 + 0x5962);
  pxVar10[0x228] = *(xunknown1 *)(iVar14 + 0x60);
  pxVar10[0x229] = *(xunknown1 *)(iVar14 + 0x61);
  pxVar10[0x23a] = *(xunknown1 *)(iVar15 + 0x5ad2);
  *(xunknown2 *)(pxVar10 + 0x22a) = *(xunknown2 *)(iVar15 + 0x5abe);
  *(xunknown2 *)(pxVar10 + 0x22c) = *(xunknown2 *)(iVar15 + 0x5ac0);
  *(xunknown2 *)(pxVar10 + 0x22e) = *(xunknown2 *)(iVar15 + 0x5ac2);
  *(xunknown2 *)(pxVar10 + 0x230) = *(xunknown2 *)(iVar15 + 0x5ac4);
  *(xunknown2 *)(pxVar10 + 0x232) = *(xunknown2 *)(iVar15 + 0x5ac6);
  *(xunknown2 *)(pxVar10 + 0x234) = *(xunknown2 *)(iVar15 + 0x5ac8);
  *(xunknown2 *)(pxVar10 + 0x236) = *(xunknown2 *)(iVar15 + 0x5aca);
  *(xunknown2 *)(pxVar10 + 0x238) = *(xunknown2 *)(iVar15 + 0x5acc);
  uVar8 = *(uint1 *)(iVar15 + 0x590a);
  pxVar10[0x250] = uVar8 >> 2 & 1;
  pxVar10[0x251] = uVar8 >> 3 & 1;
  pxVar10[0x253] = *(xunknown1 *)(iVar15 + 0x5aee);
  *(xunknown2 *)(pxVar10 + 0x254) = *(xunknown2 *)(iVar15 + 0x5af0);
  *(xunknown2 *)(pxVar10 + 0x256) = *(xunknown2 *)(iVar15 + 0x5af2);
  pxVar10[0x25a] = *(xunknown1 *)(iVar15 + 0x150c);
  pxVar10[0x25b] = *(xunknown1 *)(iVar15 + 0x1698);
  pxVar10[0x26a] = *(xunknown1 *)(iVar15 + 0x5aaa);
  *(xunknown2 *)(pxVar10 + 0x25e) = *(xunknown2 *)(iVar15 + 0x5c24);
  pxVar10[0x260] = *(xunknown1 *)(iVar15 + 0x5c27);
  pxVar10[0x262] = *(xunknown1 *)(iVar15 + 0x5c22);
  pxVar10[0x26f] = *(xunknown1 *)(iVar15 + 0x154c);
  pxVar10[0x270] = *(xunknown1 *)(iVar15 + 0x154d);
  pxVar10[0x271] = *(xunknown1 *)(iVar15 + 0x154e);
  *(xunknown2 *)(pxVar10 + 0x272) = *(xunknown2 *)(iVar15 + 0x1550);
  *(xunknown2 *)(pxVar10 + 0x274) = *(xunknown2 *)(iVar15 + 0x1552);
  *(xunknown2 *)(pxVar10 + 0x276) = *(xunknown2 *)(iVar15 + 0x1554);
  *(xunknown2 *)(pxVar10 + 0x278) = *(xunknown2 *)(iVar15 + 0x1556);
  pxVar10[0x27a] = *(xunknown1 *)(iVar14 + 0x294);
  pxVar10[0x27c] = *(xunknown1 *)(iVar15 + 0x5cac);
  pxVar10[0x27b] = *(xunknown1 *)(iVar14 + 0x1d9);
  pxVar10[0x27d] = *(xunknown1 *)(iVar15 + 0x5d0e);
  pxVar10[0xac] = *(xunknown1 *)(iVar15 + 0x5d14);
  pxVar10[0x1f] = *(xunknown1 *)(iVar15 + 0x5d18);
  pxVar10[0x21] = *(xunknown1 *)(iVar15 + 0x15c1);
  pxVar10[0x22] = *(xunknown1 *)(iVar15 + 0x15c0);
  func_0x00011ca370a4(pxVar10 + 0x24,iVar15 + (uint8)*(uint1 *)(iVar15 + 0x1697) * 0x26 + 0x67a8);
  pxVar10[0x23] = *(xunknown1 *)(iVar15 + 0x1bfb);
  pxVar10[0x27e] = *(xunknown1 *)(iVar15 + 0x15a6);
  *(xunknown2 *)(pxVar10 + 0x280) = *(xunknown2 *)(iVar14 + 0x1de);
  pxVar10[0x284] = *(xunknown1 *)(iVar15 + 0x1586);
  *(xunknown2 *)(pxVar10 + 0x286) = *(xunknown2 *)(iVar15 + 0x5d1c);
  *(xunknown2 *)(pxVar10 + 0x282) = *(xunknown2 *)(iVar14 + 500);
  pxVar10[0x2b7] = *(xunknown1 *)(iVar15 + 0x4eea);
  *(xunknown2 *)(pxVar10 + 0x2b8) = *(xunknown2 *)(iVar15 + 0x5d04);
  *(xunknown2 *)(pxVar10 + 0x2ba) = *(xunknown2 *)(iVar15 + 0x5d06);
  *(xunknown2 *)(pxVar10 + 700) = *(xunknown2 *)(iVar15 + 0x5d08);
  *(xunknown2 *)(pxVar10 + 0x28a) = *(xunknown2 *)(iVar14 + 0x1fc);
  pxVar10[0x28c] = *(xunknown1 *)(iVar15 + 0x5c3f);
  pxVar10[0x292] = *(xunknown1 *)(iVar15 + 0x5d5b);
  pxVar10[0x2b5] = *(xunknown1 *)(iVar15 + 0x5e17);
  pxVar10[0x293] = *(xunknown1 *)(iVar15 + 0x5d5f);
  pxVar10[0x261] = *(xunknown1 *)(iVar15 + 0x5c28);
  pxVar10[0x294] = *(xunknown1 *)(iVar15 + 0x5d61);
  *(xunknown4 *)(pxVar10 + 0x298) = *(xunknown4 *)(iVar14 + 0x204);
  *(xunknown4 *)(pxVar10 + 0x29c) = *(xunknown4 *)(iVar14 + 0x208);
  *(xunknown4 *)(pxVar10 + 0x2a0) = *(xunknown4 *)(iVar14 + 0x20c);
  uVar8 = *(uint1 *)(iVar15 + 0x633c);
  pxVar10[0x2ae] = uVar8 & 1;
  pxVar10[0x2b1] = *(xunknown1 *)(iVar14 + 0x6f);
  pxVar10[0x2b2] = *(xunknown1 *)(iVar14 + 0x70);
  pxVar10[0x2b3] = uVar8 >> 1 & 1;
  pxVar10[0x2b4] = *(xunknown1 *)(iVar15 + 0x59aa);
  pxVar10[0x2b6] = cVar3;
  pxVar10[0x2be] = *(xunknown1 *)(iVar15 + 0x5e0c);
  pxVar10[0x2bf] = *(uint1 *)(iVar15 + 0x5913) >> 6 & 1;
  pxVar10[0x2c2] = *(xunknown1 *)(iVar14 + 0x226);
  *(xunknown2 *)(pxVar10 + 0x2c4) = *(xunknown2 *)(iVar14 + 0x228);
  *(xunknown2 *)(pxVar10 + 0x2c6) = *(xunknown2 *)(iVar14 + 0x22a);
  *(xunknown2 *)(pxVar10 + 0x2c8) = *(xunknown2 *)(iVar14 + 0x22c);
  *(xunknown2 *)(pxVar10 + 0x2ca) = *(xunknown2 *)(iVar14 + 0x22e);
  *(xunknown2 *)(pxVar10 + 0x4f0) = *(xunknown2 *)(iVar14 + 0x2a0);
  *(xunknown2 *)(pxVar10 + 0x4f2) = *(xunknown2 *)(iVar14 + 0x2a2);
  pxVar10[0x4f5] = *(xunknown1 *)(iVar15 + 0x1c05);
  pxVar10[0x4f6] = *(xunknown1 *)(iVar15 + 0x1c06);
  pxVar10[0x4f7] = *(xunknown1 *)(iVar15 + 0x1c07);
  pxVar10[0x4f8] = *(xunknown1 *)(iVar15 + 0x1c08);
  pxVar10[0x2cd] = *(uint1 *)(iVar15 + 0x5914) >> 7;
  pxVar10[0x2ce] = *(uint1 *)(iVar15 + 0x632b) >> 5 & 1;
  pxVar10[0x2cf] = *(xunknown1 *)(iVar15 + 0x13dc);
  pxVar10[0x2cc] = *(xunknown1 *)(iVar15 + 0x5e4e);
  pxVar10[0x2d0] = *(xunknown1 *)(iVar14 + 0x233);
  pxVar10[0xa0] = *(xunknown1 *)(iVar14 + 0x23c);
  *(xunknown4 *)(pxVar10 + 0xa4) = *(xunknown4 *)(iVar14 + 0x234);
  *(xunknown4 *)(pxVar10 + 0xa8) = *(xunknown4 *)(iVar14 + 0x238);
  func_0x00011ca370a4(pxVar10 + 0x4c,iVar14 + 0x240,0x54);
  pxVar10[0x2d1] = *(uint1 *)(iVar15 + 0x5915) & 1;
  pxVar10[0x2d4] = *(xunknown1 *)(iVar14 + 0x297);
  pxVar10[0x2d2] = *(xunknown1 *)(iVar14 + 0x295);
  pxVar10[0x2d3] = *(xunknown1 *)(iVar14 + 0x296);
  pxVar10[0x2d5] = *(xunknown1 *)(iVar15 + 0x176e);
  pxVar10[0x2d6] = *(xunknown1 *)(iVar15 + 0x4bd2);
  pxVar10[0x2d7] = *(xunknown1 *)(iVar15 + 0x4bd3);
  pxVar10[0x2d8] = *(xunknown1 *)(iVar15 + 0x4bd4);
  pxVar10[0x2da] = *(xunknown1 *)(iVar15 + 0x5eb4);
  pxVar10[0x2d9] = *(xunknown1 *)(iVar15 + 0x1775);
  pxVar1 = pxVar10 + 0x2df;
  func_0x00011ca3625c(pxVar1,0,0x101);
  func_0x00011ca3625c(pxVar10 + 0x3e1,0,0x101);
  pxVar10[0x4e7] = 0;
  if (*(uint1 *)(iVar15 + 0xe0c) == 0x23) {
    cVar3 = *(char *)(iVar15 + 0x1c51);
    if (*(char *)(iVar15 + 0x1c50) == '\x01') {
      pxVar10[0x4e3] = 1;
      pxVar10[0x4e5] = cVar3;
      func_0x00011d2039d0(iVar15 + 0x17c2,0x101,pxVar1,0x100);
      pxVar10[0x3e0] = *(xunknown1 *)(iVar15 + 0x1c89);
      pxVar10[0x4e7] = pxVar10[0x4e7] | 1;
    }
    else if (cVar3 == ')') {
      pxVar10[0x3e0] = 0;
    }
    else {
      pxVar10[0x4e3] = *(char *)(iVar15 + 0x1c50);
      pxVar10[0x4e5] = cVar3;
      pxVar10[0x3e0] = 0;
    }
  }
  else if (*(uint1 *)(iVar15 + 0xe0c) < 0x24) {
    pxVar10[0x4e3] = 0;
    pxVar10[0x4e5] = 0x29;
    pxVar10[0x4e4] = 0;
    pxVar10[0x4e6] = 0x29;
  }
  else {
    cVar3 = *(char *)(iVar15 + 0x1bc8);
    if (*(char *)(iVar15 + 0x1bc6) == '\x01') {
      pxVar10[0x4e3] = 1;
      pxVar10[0x4e5] = cVar3;
      func_0x00011d2039d0(iVar15 + 0x17c2,0x101,pxVar1,0x100);
      pxVar10[0x3e0] = *(xunknown1 *)(iVar15 + 0x1c8a);
      pxVar10[0x4e7] = pxVar10[0x4e7] | 1;
    }
    else if (cVar3 == ')') {
      pxVar10[0x3e0] = 0;
    }
    else {
      pxVar10[0x4e3] = *(char *)(iVar15 + 0x1bc6);
      pxVar10[0x4e5] = cVar3;
      pxVar10[0x3e0] = 0;
    }
    pxVar1 = pxRam000000011cb2f328;
    cVar3 = *(char *)(iVar15 + 0x1bc9);
    if (*(char *)(iVar15 + 0x1bc7) == '\x01') {
      pxRam000000011cb2f328[0x4e4] = 1;
      pxVar1[0x4e6] = cVar3;
      func_0x00011d2039d0(iVar15 + 0x19c4,0x101,pxVar1 + 0x3e1,0x100);
      pxVar1[0x4e2] = *(xunknown1 *)(iVar15 + 0x1c8b);
      pxVar1[0x4e7] = pxVar1[0x4e7] | 2;
    }
    else if (cVar3 == ')') {
      pxRam000000011cb2f328[0x4e2] = 0;
    }
    else {
      pxRam000000011cb2f328[0x4e4] = *(char *)(iVar15 + 0x1bc7);
      pxVar1[0x4e6] = cVar3;
      pxVar1[0x4e2] = 0;
    }
  }
  if ((*(char *)(iVar15 + 0x5f1e) == '\0') && (*(char *)(iVar15 + 0x5f20) == '\0')) {
    if (*(uint1 *)(iVar15 + 0xe0c) == 0x23) {
      if (*(char *)(iVar15 + 0x1c51) != ')') {
        func_0x00011d2039d0(iVar15 + 0x17c2,0x101,xRam000000011cb2f330,0x100);
        pxVar1 = pxRam000000011cb2f328;
        pxRam000000011cb2f328[0x3e0] = *(xunknown1 *)(iVar15 + 0x1c89);
        pxVar1[0x4e7] = pxVar1[0x4e7] | 4;
      }
    }
    else if (0x23 < *(uint1 *)(iVar15 + 0xe0c)) {
      if (*(char *)(iVar15 + 0x1bc8) != ')') {
        func_0x00011d2039d0(iVar15 + 0x17c2,0x101,xRam000000011cb2f330,0x100);
        pxVar1 = pxRam000000011cb2f328;
        pxRam000000011cb2f328[0x3e0] = *(xunknown1 *)(iVar15 + 0x1c8a);
        pxVar1[0x4e7] = pxVar1[0x4e7] | 4;
      }
      if (*(char *)(iVar15 + 0x1bc9) != ')') {
        func_0x00011d2039d0(iVar15 + 0x19c4,0x101,xRam000000011cb2f338,0x100);
        pxVar1 = pxRam000000011cb2f328;
        pxRam000000011cb2f328[0x4e2] = *(xunknown1 *)(iVar15 + 0x1c8b);
        pxVar1[0x4e7] = pxVar1[0x4e7] | 4;
      }
    }
  }
  pxVar1 = pxRam000000011cb2f328;
  *(xunknown8 *)(pxRam000000011cb2f328 + 0x4e8) = *(xunknown8 *)(iVar15 + 0x1bd0);
  pxVar1[0x2db] = *(xunknown1 *)(iVar15 + 0x1772);
  pxVar1[0x2dc] = *(char *)(iVar15 + 6000) + -10;
  pxVar1[0x2dd] = *(char *)(iVar15 + 0x1771) + -10;
  pxVar1[0x4f4] = *(xunknown1 *)(iVar15 + 0xdb7);
  pxVar1[0x4fb] = *(xunknown1 *)(*(int8 *)(param_1 + 0x900) + 0x2a6);
  *(xunknown2 *)(pxVar1 + 0x4fc) = *(xunknown2 *)(iVar15 + 0x1c6a);
  pxVar1[0x50e] = *(xunknown1 *)(iVar15 + 0x1c8f);
  pxVar1[0x510] = *(xunknown1 *)(iVar15 + 0x1c90);
  pxVar1[0x512] = *(xunknown1 *)(iVar15 + 0x60a7);
  pxVar1[0x511] = *(xunknown1 *)(iVar15 + 0x1c91);
  pxVar1[0x50f] = *(xunknown1 *)(iVar15 + 0x1c9c);
  pxVar1[0x505] = *(xunknown1 *)(iVar15 + 0x60b1);
  pxVar1[0x506] = *(xunknown1 *)(iVar15 + 0x60b2);
  *(xunknown2 *)(pxVar1 + 0x508) = *(xunknown2 *)(iVar15 + 0x60b6);
  pxVar1[0x50c] = *(char *)(iVar15 + 0x60b5) == '\x01';
  pxVar1[0x50d] = *(xunknown1 *)(iVar15 + 0x60b8);
  *(uint4 *)(pxVar1 + 0x17e4) = *(uint4 *)(pxVar1 + 0x17e4) | 1;
  cVar3 = *(char *)(param_1 + 0x911);
joined_r0x00011cb2f1d8:
  if (cVar3 == '\0') {
    cVar3 = *(char *)(param_1 + 0x912);
  }
  else {
    iVar13 = *(int8 *)(param_1 + 0x8f0);
    func_0x00011d3c1440(iVar13 != 0,xRam000000011cb2f320,0x508);
    pxVar1 = pxRam000000011cb2f328;
    pxVar10 = *(xunknown1 **)(param_1 + 0x900);
    pxRam000000011cb2f328[0x524] = pxVar10[0x1f0];
    *(xunknown2 *)(pxVar1 + 0x518) = *(xunknown2 *)(pxVar10 + 0x1e6);
    *(xunknown2 *)(pxVar1 + 0x51a) = *(xunknown2 *)(pxVar10 + 0x1ea);
    *(xunknown2 *)(pxVar1 + 0x51c) = *(xunknown2 *)(pxVar10 + 0x1e8);
    *(xunknown2 *)(pxVar1 + 0x51e) = *(xunknown2 *)(pxVar10 + 0x1ec);
    *(xunknown2 *)(pxVar1 + 0x520) = *(xunknown2 *)(pxVar10 + 0x1e2);
    *(xunknown2 *)(pxVar1 + 0x522) = *(xunknown2 *)(pxVar10 + 0x1e4);
    *(xunknown2 *)(pxVar1 + 0x53c) = *(xunknown2 *)(pxVar10 + 0x46);
    *(xunknown2 *)(pxVar1 + 0x526) = *(xunknown2 *)(iVar13 + 4000);
    pxVar1[0x528] = *pxVar10;
    *(xunknown2 *)(pxVar1 + 0x52a) = *(xunknown2 *)(pxVar10 + 2);
    *(xunknown2 *)(pxVar1 + 0x52c) = *(xunknown2 *)(pxVar10 + 6);
    *(xunknown2 *)(pxVar1 + 0x550) = *(xunknown2 *)(pxVar10 + 0x1f6);
    pxVar1[0x52e] = pxVar10[0x14];
    pxVar1[0x52f] = pxVar10[0x18];
    pxVar1[0x530] = pxVar10[0x225];
    pxVar1[0x531] = *(xunknown1 *)(iVar13 + 0x13cf);
    *(xunknown2 *)(pxVar1 + 0x532) = *(xunknown2 *)(iVar13 + 0x6318);
    pxVar1[0x534] = *(xunknown1 *)(iVar13 + 0x13d2);
    *(xunknown2 *)(pxVar1 + 0x536) = *(xunknown2 *)(pxVar10 + 0x1c4);
    *(xunknown2 *)(pxVar1 + 0x538) = *(xunknown2 *)(pxVar10 + 0x1c6);
    *(xunknown2 *)(pxVar1 + 0x53a) = *(xunknown2 *)(pxVar10 + 0x1c8);
    pxVar1[0x542] = pxVar10[0x65];
    *(xunknown2 *)(pxVar1 + 0x53e) = *(xunknown2 *)(pxVar10 + 0x52);
    *(xunknown2 *)(pxVar1 + 0x540) = *(xunknown2 *)(pxVar10 + 0x54);
    pxVar1[0x543] = *(xunknown1 *)(iVar13 + 0x1458);
    *(xunknown8 *)(pxVar1 + 0x548) = *(xunknown8 *)(pxVar10 + 0x1d0);
    *(uint4 *)(pxVar1 + 0x17e4) = *(uint4 *)(pxVar1 + 0x17e4) | 2;
    cVar3 = *(char *)(param_1 + 0x912);
  }
  if (cVar3 == '\0') {
    func_0x00011ca369ac(xVar2);
    return;
  }
  func_0x00011cb87c60(xRam000000011cb2f340,*(xunknown8 *)(param_1 + 0x8f8),0x9a0);
  *(uint4 *)(pxRam000000011cb2f328 + 0x17e4) = *(uint4 *)(pxRam000000011cb2f328 + 0x17e4) | 4;
  func_0x00011ca369ac(xVar2);
  return;
}
