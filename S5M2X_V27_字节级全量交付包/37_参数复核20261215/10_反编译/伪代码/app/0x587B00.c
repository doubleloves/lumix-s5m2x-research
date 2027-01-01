
/* WARNING: Removing unreachable block (ram,0x00011d26a3ac) */
/* WARNING: Removing unreachable block (ram,0x00011d26a3ec) */
/* WARNING: Removing unreachable block (ram,0x00011d26a460) */
/* WARNING: Removing unreachable block (ram,0x00011d26a3f8) */
/* WARNING: Removing unreachable block (ram,0x00011d26a404) */

xunknown4 F_587B00(xunknown4 *param_1)

{
  int8 iVar1;
  int8 iVar2;
  char cVar3;
  xunknown2 xVar4;
  int4 iVar5;
  xunknown4 xVar6;
  int8 iVar7;
  int4 iVar8;
  xunknown4 *pxVar9;
  xunknown4 *pxVar10;
  xunknown1 *pxVar11;
  xunknown4 xStack_8;
  xunknown2 xStack_2;
  
  if (*(char *)((int8)param_1 + 0x4e) != '\0') {
    iVar7 = func_0x00011d38bb60(*param_1);
    pxVar11 = pxRam000000011cfbdfc0;
    *(xunknown2 *)(pxRam000000011cfbdfc0 + 0x84) = *(xunknown2 *)(iVar7 + 0xda);
    *(xunknown2 *)(pxVar11 + 0x86) = *(xunknown2 *)(iVar7 + 0xdc);
    *(xunknown2 *)(pxVar11 + 0x88) = *(xunknown2 *)(iVar7 + 0xde);
    *(xunknown2 *)(pxVar11 + 0x8a) = *(xunknown2 *)(iVar7 + 0xe0);
    *(xunknown2 *)(pxVar11 + 0x8c) = *(xunknown2 *)(iVar7 + 0xe2);
    *(xunknown2 *)(pxVar11 + 0x8e) = *(xunknown2 *)(iVar7 + 0xe4);
  }
  pxVar11 = pxRam000000011cfbdfc0;
  *(xunknown2 *)(pxRam000000011cfbdfc0 + 0xe) = *(xunknown2 *)(param_1 + 4);
  *(xunknown2 *)(pxVar11 + 0x10) = *(xunknown2 *)((int8)param_1 + 0x12);
  *(xunknown2 *)(pxVar11 + 0x12) = *(xunknown2 *)(param_1 + 5);
  *(xunknown4 *)(pxVar11 + 0x14) = param_1[6];
  *(xunknown4 *)(pxVar11 + 0x18) = param_1[7];
  *(xunknown4 *)(pxVar11 + 0x1c) = param_1[8];
  *(xunknown4 *)(pxVar11 + 0x20) = param_1[9];
  *(xunknown4 *)(pxVar11 + 0x24) = param_1[10];
  *(xunknown4 *)(pxVar11 + 0x28) = param_1[0xb];
  *(xunknown4 *)(pxVar11 + 0x34) = param_1[0x12];
  pxVar11[0x7d] = *(xunknown1 *)(param_1 + 0x13);
  pxVar11[0x7e] = *(xunknown1 *)((int8)param_1 + 0x4d);
  pxVar11[0xec] = 0;
  *(xunknown2 *)(pxVar11 + 0xfe) = *(xunknown2 *)(param_1 + 0x15);
  xVar4 = func_0x00011d2c11c0(param_1 + 0x10,*(xunknown2 *)(iRam000000011cfbdfc8 + 2));
  *(xunknown2 *)(pxVar11 + 0x102) = xVar4;
  *(xunknown4 *)(pxVar11 + 0x16c) = 1;
  pxVar11[0x81] = *(xunknown1 *)((int8)param_1 + 0x4e);
  pxVar11[0x82] = 0;
  pxVar11[0x83] = *(xunknown1 *)((int8)param_1 + 0x4f);
  pxVar11[0xe4] = *(xunknown1 *)(param_1 + 0x14);
  pxVar11[0xe5] = *(xunknown1 *)((int8)param_1 + 0x52);
  pxVar9 = *(xunknown4 **)(param_1 + 2);
  if (pxVar9 != (xunknown4 *)0x0) {
    *(xunknown2 *)(pxVar11 + 0x30) = *(xunknown2 *)((int8)pxVar9 + 0xa2);
    *(xunknown4 *)(pxVar11 + 0x2c) = pxVar9[0x26];
    *(xunknown2 *)(pxVar11 + 0x38) = *(xunknown2 *)(pxVar9 + 0x29);
    if (*(char *)((int8)param_1 + 0x53) == '\0') {
      func_0x00011ca3625c(pxVar11 + 2,0,0xc);
    }
    else {
      *(xunknown2 *)(pxVar11 + 2) = *(xunknown2 *)((int8)pxVar9 + 0x1da);
      *(xunknown2 *)(pxVar11 + 4) = *(xunknown2 *)(pxVar9 + 0x77);
      *(xunknown2 *)(pxVar11 + 6) = *(xunknown2 *)((int8)pxVar9 + 0x1de);
      *(xunknown2 *)(pxVar11 + 8) = *(xunknown2 *)(pxVar9 + 0x78);
      *(xunknown2 *)(pxVar11 + 10) = *(xunknown2 *)((int8)pxVar9 + 0x1e2);
      *(xunknown2 *)(pxVar11 + 0xc) = *(xunknown2 *)(pxVar9 + 0x79);
    }
    pxVar11 = pxRam000000011cfbdfc0;
    pxRam000000011cfbdfc0[0x79] = *(xunknown1 *)((int8)pxVar9 + 0x11e);
    pxVar11[0x7b] = *(xunknown1 *)((int8)pxVar9 + 0x125);
    *(xunknown2 *)(pxVar11 + 0x3a) = *(xunknown2 *)((int8)pxVar9 + 0xca);
    *(xunknown2 *)(pxVar11 + 0x3c) = *(xunknown2 *)(pxVar9 + 0x33);
    *(xunknown2 *)(pxVar11 + 0x3e) = *(xunknown2 *)(pxVar9 + 0x2f);
    pxVar11[0x7a] = *(xunknown1 *)((int8)pxVar9 + 0x126);
    *(xunknown2 *)(pxVar11 + 0xee) = *(xunknown2 *)(pxVar9 + 0x269);
    pxVar11[0x7c] = *(xunknown1 *)(pxVar9 + 0x4b);
    *(xunknown2 *)(pxVar11 + 0x40) = *(xunknown2 *)(pxVar9 + 0x3b);
    *(xunknown2 *)(pxVar11 + 0x32) = *(xunknown2 *)(pxVar9 + 0x28);
    *pxVar11 = *(xunknown1 *)((int8)pxVar9 + 0x10e);
    pxVar11[1] = *(xunknown1 *)((int8)pxVar9 + 0x10f);
    *(xunknown2 *)(pxVar11 + 0x48) = *(xunknown2 *)((int8)pxVar9 + 0xd6);
    *(xunknown2 *)(pxVar11 + 0x4a) = *(xunknown2 *)((int8)pxVar9 + 0xee);
    *(xunknown2 *)(pxVar11 + 0x4c) = *(xunknown2 *)(pxVar9 + 0x3c);
    *(xunknown2 *)(pxVar11 + 0x4e) = *(xunknown2 *)((int8)pxVar9 + 0xf2);
    pxVar11[0xe6] = *(xunknown1 *)(pxVar9 + 0x76);
    *(xunknown2 *)(pxVar11 + 0xe8) = *(xunknown2 *)(pxVar9 + 0x268);
    *(xunknown2 *)(pxVar11 + 0xf0) = *(xunknown2 *)(pxVar9 + 0x26a);
    *(xunknown2 *)(pxVar11 + 0xf2) = *(xunknown2 *)((int8)pxVar9 + 0x9aa);
    pxVar11[0xf4] = *(xunknown1 *)(pxVar9 + 0x276);
    *(xunknown2 *)(pxVar11 + 0xf6) = *(xunknown2 *)(pxVar9 + 0x27a);
    *(xunknown4 *)(pxVar11 + 0xf8) = pxVar9[0x27d];
    *(xunknown2 *)(pxVar11 + 0xfc) = *(xunknown2 *)(pxVar9 + 0x280);
    pxVar11[0x78] = (char)*(xunknown2 *)(pxVar9 + 0x286);
    *(xunknown2 *)(pxVar11 + 0x108) = *(xunknown2 *)((int8)pxVar9 + 0xce);
    *(xunknown2 *)(pxVar11 + 0x10a) = *(xunknown2 *)(pxVar9 + 0x43);
    *(xunknown2 *)(pxVar11 + 0x10c) = *(xunknown2 *)((int8)pxVar9 + 0xa02);
    *(xunknown2 *)(pxVar11 + 0x10e) = *(xunknown2 *)(pxVar9 + 0x281);
    func_0x00011ca370a4(pxVar11 + 0x120,(int8)pxVar9 + 0x15d,0x3c);
    *(xunknown2 *)(pxVar11 + 0x15c) = *(xunknown2 *)(pxVar9 + 0x27b);
    *(xunknown2 *)(pxVar11 + 0x15e) = *(xunknown2 *)((int8)pxVar9 + 0x9ee);
    *(xunknown2 *)(pxVar11 + 0x160) = *(xunknown2 *)(pxVar9 + 0x27c);
    pxVar11[0x162] = *(xunknown1 *)((int8)pxVar9 + 0x12f);
    *(xunknown2 *)(pxVar11 + 0x166) = *(xunknown2 *)(pxVar9 + 0x2a);
    *(xunknown2 *)(pxVar11 + 0x164) = *(xunknown2 *)((int8)pxVar9 + 0xa6);
    if (pxVar9[0x2ad] != 0) {
      *(xunknown4 *)(pxVar11 + 0x16c) = 0x1000;
    }
    pxVar11 = pxRam000000011cfbdfc0;
    *(xunknown2 *)(pxRam000000011cfbdfc0 + 0x16a) = *(xunknown2 *)(pxVar9 + 0x2af);
    *(xunknown2 *)(pxVar11 + 0x170) = *(xunknown2 *)(pxVar9 + 0x299);
    *(xunknown2 *)(pxVar11 + 0x172) = *(xunknown2 *)((int8)pxVar9 + 0xa66);
    *(xunknown2 *)(pxVar11 + 0x174) = *(xunknown2 *)(pxVar9 + 0x29a);
    *(xunknown2 *)(pxVar11 + 0x176) = *(xunknown2 *)((int8)pxVar9 + 0xbe);
    pxVar10 = pxVar9 + 1;
    pxVar11 = pxVar11 + 0x92;
    while( true ) {
      func_0x00011ca37acc(pxVar11,pxVar10,0x14);
      *(xunknown2 *)(pxVar11 + 0x14) = *(xunknown2 *)((int8)pxVar10 + 0x16);
      *(xunknown2 *)(pxVar11 + 0x16) = *(xunknown2 *)(pxVar10 + 6);
      *(xunknown2 *)(pxVar11 + 0x18) = *(xunknown2 *)(pxVar10 + 7);
      if (*(int2 *)((int8)pxVar10 + 0x1a) != *(int2 *)(pxVar10 + 7)) {
        func_0x00011d269dc0(0x1125);
      }
      if (pxVar10 == pxVar9 + 0x17) break;
      pxVar10 = pxVar10 + 0xb;
      pxVar11 = pxVar11 + 0x1a;
    }
    *(int2 *)(pxRam000000011cfbdfc0 + 0x90) = (int2)*pxVar9;
    xStack_8 = 0x10001;
    iVar5 = param_1[6];
    if (((iVar5 != 0) && (iVar8 = param_1[7], iVar8 != 0)) ||
       ((iVar5 = param_1[8], iVar5 != 0 && (iVar8 = param_1[9], iVar8 != 0)))) {
      xStack_8 = CONCAT22((int2)iVar8,(int2)iVar5);
    }
    xVar6 = func_0x00011d0c1810(xStack_8);
    pxVar11 = pxRam000000011cfbdfc0;
    *(int2 *)(pxRam000000011cfbdfc0 + 0xe0) = (int2)xVar6;
    *(xunknown2 *)(pxVar11 + 0x106) = 0;
    xStack_2 = (xunknown2)((uint4)xVar6 >> 0x10);
    *(xunknown2 *)(pxVar11 + 0xe2) = xStack_2;
    *(xunknown2 *)(pxVar11 + 0x100) = *(xunknown2 *)(pxVar9 + 0x28a);
    *(uint2 *)(pxVar11 + 0x104) = *(uint2 *)((int8)pxVar9 + 0x9e6) >> 7;
    *(xunknown4 *)(pxVar11 + 0x50) = pxVar9[0x36];
    *(xunknown4 *)(pxVar11 + 0x54) = pxVar9[0x37];
    *(xunknown4 *)(pxVar11 + 0x58) = pxVar9[0x3d];
    *(xunknown4 *)(pxVar11 + 0x5c) = pxVar9[0x3e];
    *(xunknown4 *)(pxVar11 + 0x60) = pxVar9[0x3f];
    *(xunknown4 *)(pxVar11 + 100) = pxVar9[0x40];
    *(xunknown4 *)(pxVar11 + 0x68) = pxVar9[0x41];
    *(xunknown4 *)(pxVar11 + 0x6c) = pxVar9[0x42];
    *(xunknown4 *)(pxVar11 + 0x70) = pxVar9[0x28b];
    *(xunknown4 *)(pxVar11 + 0x74) = pxVar9[0x28c];
    *(xunknown4 *)(pxVar11 + 0x110) = pxVar9[0x282];
    *(xunknown4 *)(pxVar11 + 0x114) = pxVar9[0x283];
    *(xunknown4 *)(pxVar11 + 0x118) = pxVar9[0x284];
    *(xunknown4 *)(pxVar11 + 0x11c) = pxVar9[0x285];
    pxVar11[0x178] = *(xunknown1 *)((int8)pxVar9 + 0x12a);
    pxVar11[0x80] = *(xunknown1 *)((int8)pxVar9 + 0xb2a);
    func_0x00011ca370a4(pxVar11 + 0x182,pxVar9 + 0x30c,0x100);
    func_0x00011ca370a4(pxVar11 + 0x282,(int8)pxVar9 + 0xb36,0xf9);
    *(xunknown2 *)(pxVar11 + 0x17a) = *(xunknown2 *)(pxVar9 + 0x2cb);
    *(xunknown2 *)(pxVar11 + 0x17c) = *(xunknown2 *)((int8)pxVar9 + 0xb2e);
    *(xunknown2 *)(pxVar11 + 0x17e) = *(xunknown2 *)(pxVar9 + 0x2cc);
    *(xunknown2 *)(pxVar11 + 0x180) = *(xunknown2 *)((int8)pxVar9 + 0xb32);
  }
  if (*(char *)((int8)param_1 + 0x51) == '\0') {
    func_0x00011cf19e00();
  }
  pxVar11 = pxRam000000011cfbdfc0;
  func_0x00011ca379fc();
  iVar2 = iRam000000011d26a478;
  iVar1 = (uint8)*puRam000000011d26a470 * 0x20;
  iVar7 = iVar1 + iRam000000011d26a478;
  *puRam000000011d26a470 = (*puRam000000011d26a470 + 1) % 0x180;
  func_0x00011ca37034();
  *(xunknown4 *)(iVar1 + iVar2) = *pxRam000000011d26a480;
  *(xunknown4 *)(iVar7 + 4) = *pxRam000000011d26a488;
  *(xunknown4 *)(iVar7 + 8) = 0x11f107;
  *(xunknown1 **)(iVar7 + 0x10) = pxVar11;
  *(xunknown4 *)(iVar7 + 0x18) = 0;
  cVar3 = func_0x00011d28b810();
  if (cVar3 == '\0') {
    cVar3 = func_0x00011ca3770c();
    pxVar9 = pxRam000000011d26a498;
  }
  else {
    cVar3 = func_0x00011ca3770c();
    pxVar9 = pxRam000000011d26a490;
  }
  if (cVar3 == '\0') {
    xVar6 = func_0x00011ca37404(*pxVar9,iVar7);
  }
  else {
    xVar6 = func_0x00011ca36e64();
  }
  return xVar6;
}
