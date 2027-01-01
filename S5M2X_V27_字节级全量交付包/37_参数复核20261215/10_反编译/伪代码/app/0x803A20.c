
/* WARNING: Removing unreachable block (ram,0x00011d238594) */
/* WARNING: Removing unreachable block (ram,0x00011d237f70) */
/* WARNING: Removing unreachable block (ram,0x00011d237f8c) */
/* WARNING: Removing unreachable block (ram,0x00011d238020) */

void F_803A20(uint1 *param_1)

{
  uint8 uVar1;
  uint1 uVar2;
  xunknown2 xVar3;
  uint2 uVar4;
  int2 iVar5;
  int8 iVar6;
  int4 *piVar7;
  xunknown2 *pxVar8;
  uint2 *puVar9;
  int8 iVar10;
  xunknown2 xVar11;
  uint4 uVar12;
  uint2 *puVar13;
  int8 iVar14;
  int4 iVar15;
  uint4 uVar16;
  int8 iVar17;
  int8 iVar18;
  uint8 unaff_x25;
  uint8 uVar19;
  int8 iVar20;
  uint2 *unaff_x26;
  uint2 *unaff_x27;
  xunknown2 axStack_9e [23];
  xunknown2 axStack_16 [11];
  
  uVar16 = *(uint4 *)(param_1 + 0xab0);
  uVar2 = *param_1;
  if (uVar2 == 8) {
    if (uVar16 != 0x106) {
      func_0x00011d3c1460(0,uVar16,xRam000000011d239fd0,0xa5);
      iVar10 = 0x9e0038;
      iVar20 = 0x9e3288;
      if (param_1[0xab8] != 0) {
        iVar14 = 0x9d9d00;
        iVar18 = 0x9d9c00;
        uVar16 = 0x106;
        uVar19 = 0x106;
        goto code_r0x00011d239cf0;
      }
      iVar18 = 0x9d9c00;
      iVar14 = 0x9d9d00;
      uVar19 = 0x106;
      goto code_r0x00011d239a94;
    }
    iVar10 = 0x9e0038;
    iVar20 = 0x9e3288;
    iVar14 = 0x9d9d00;
    iVar18 = 0x9d9c00;
    uVar19 = 0x106;
    goto code_r0x00011d239a8c;
  }
  if (uVar2 < 9) {
    if (uVar2 == 0) {
      uVar19 = (uint8)uVar16;
      if (7 < uVar16) {
        func_0x00011d3c1460(0,uVar19,xRam000000011d239fd0,0x94);
        uVar2 = param_1[0xab8];
        goto joined_r0x00011d239e60;
      }
      iVar18 = (uint8)uVar16 * 0x9a00;
      iVar14 = iVar18 + 0x100;
      iVar20 = iVar18 + 0x9688;
      iVar10 = iVar18 + 0x6438;
      if (param_1[0xab8] != 0) {
        func_0x00011d260a60(iRam000000011d239fc8 + iVar18 + 0x6898);
        goto code_r0x00011d239a8c;
      }
    }
    else if (uVar2 == 1) {
      uVar19 = (uint8)uVar16;
      if (uVar16 - 8 < 0xfe) {
        iVar18 = (uint8)uVar16 * 0x9a00;
        iVar14 = iVar18 + 0x100;
        iVar20 = iVar18 + 0x9688;
        iVar10 = iVar18 + 0x6438;
        goto code_r0x00011d239a8c;
      }
      func_0x00011d3c1460(0,uVar19,xRam000000011d239fd0,0x9d);
      iVar10 = 0x53438;
      iVar20 = 0x56688;
      if (param_1[0xab8] != 0) {
        iVar14 = 0x4d100;
        iVar18 = 0x4d000;
        uVar16 = 8;
        uVar19 = 8;
        goto code_r0x00011d239cf0;
      }
      iVar18 = 0x4d000;
      iVar14 = 0x4d100;
      uVar19 = 8;
    }
    else {
code_r0x00011d239cb4:
      func_0x00011d3c1460(0,uVar16,xRam000000011d239fd0,0xbb);
      uVar2 = param_1[0xab8];
joined_r0x00011d239e60:
      if (uVar2 != 0) {
        iVar10 = 0x6438;
        iVar20 = 0x9688;
        iVar14 = 0x100;
        iVar18 = 0;
        uVar16 = 0;
        uVar19 = 0;
        goto code_r0x00011d239cf0;
      }
      iVar10 = 0x6438;
      iVar20 = 0x9688;
      iVar18 = 0;
      iVar14 = 0x100;
      uVar19 = 0;
    }
  }
  else {
    if (uVar2 == 9) {
      if (uVar16 == 0x107) {
        iVar10 = 0x9e9a38;
        iVar20 = 0x9ecc88;
        iVar14 = 0x9e3700;
        iVar18 = 0x9e3600;
        uVar19 = 0x107;
        goto code_r0x00011d239a8c;
      }
      func_0x00011d3c1460(0,uVar16,xRam000000011d239fd0,0xad);
      iVar10 = 0x9e9a38;
      iVar20 = 0x9ecc88;
      if (param_1[0xab8] == 0) {
        iVar18 = 0x9e3600;
        iVar14 = 0x9e3700;
        uVar19 = 0x107;
        goto code_r0x00011d239a94;
      }
      iVar14 = 0x9e3700;
      iVar18 = 0x9e3600;
      uVar16 = 0x107;
      uVar19 = 0x107;
    }
    else {
      if (uVar2 != 10) goto code_r0x00011d239cb4;
      if (uVar16 != 0x108) {
        func_0x00011d3c1460(0,uVar16,xRam000000011d239fd0,0xb5);
        iVar10 = 0x9f3438;
        iVar20 = 0x9f6688;
        if (param_1[0xab8] != 0) {
          iVar14 = 0x9ed100;
          iVar18 = 0x9ed000;
          uVar16 = 0x108;
          uVar19 = 0x108;
          goto code_r0x00011d239cf0;
        }
        iVar18 = 0x9ed000;
        iVar14 = 0x9ed100;
        uVar19 = 0x108;
        goto code_r0x00011d239a94;
      }
      iVar10 = 0x9f3438;
      iVar20 = 0x9f6688;
      iVar14 = 0x9ed100;
      iVar18 = 0x9ed000;
      uVar19 = 0x108;
code_r0x00011d239a8c:
      if (param_1[0xab8] == 0) goto code_r0x00011d239a94;
    }
code_r0x00011d239cf0:
    func_0x00011d2390b0(uVar16);
  }
code_r0x00011d239a94:
  piVar7 = piRam000000011d239fd8;
  iVar6 = iRam000000011d239fc8;
  iVar17 = iRam000000011d239fc8 + uVar19 * 0x9a00;
  iVar20 = iVar20 + iRam000000011d239fc8;
  iVar14 = iRam000000011d239fc8 + iVar14;
  iVar15 = *piRam000000011d239fd8;
  *(xunknown4 *)(iVar17 + 4) = 0xdeadbeef;
  *piVar7 = iVar15 + 1;
  func_0x00011d23ec80(param_1,iVar15 + 1,iVar14,iVar20);
  if ((*(uint4 *)(param_1 + 0xab4) >> 0x10 & 1) != 0) {
    *(xunknown1 *)(iVar17 + 0x6300) = 1;
    *(int4 *)(iVar17 + 0x6304) = *piVar7;
    func_0x00011d233590(param_1,iVar6 + iVar18 + 0x6300,iVar6 + iVar18 + 0x96fc);
  }
  piVar7 = piRam000000011d239fd8;
  iVar14 = iRam000000011d239fc8;
  func_0x00011d23b650(param_1,*piRam000000011d239fd8,iRam000000011d239fc8 + iVar10);
  uVar16 = *(uint4 *)(param_1 + 0xab4);
  iVar10 = iRam000000011d239fc8;
  if ((uVar16 >> 0x14 & 1) != 0) {
    iVar10 = iVar14 + uVar19 * 0x9a00;
    *(xunknown1 *)(iVar10 + 0x6638) = 1;
    *(int4 *)(iVar10 + 0x663c) = *piVar7;
    F_7FABA0(param_1,iVar14 + iVar18 + 0x6638,iVar20);
    uVar16 = *(uint4 *)(param_1 + 0xab4);
    iVar10 = iRam000000011d239fc8;
  }
  if ((uVar16 >> 0x15 & 1) != 0) {
    iVar20 = iVar10 + uVar19 * 0x9a00;
    iRam000000011d239fc8 = iVar10;
    *(xunknown1 *)(iVar20 + 0x6754) = 1;
    *(int4 *)(iVar20 + 0x6758) = *piRam000000011d239fd8;
    func_0x00011d262330(param_1,iVar10 + iVar18 + 0x6754);
    uVar16 = *(uint4 *)(param_1 + 0xab4);
    iVar10 = iRam000000011d239fc8;
  }
  if ((uVar16 >> 0x16 & 1) != 0) {
    iVar20 = iVar10 + uVar19 * 0x9a00;
    iRam000000011d239fc8 = iVar10;
    *(xunknown1 *)(iVar20 + 0x6898) = 1;
    *(int4 *)(iVar20 + 0x689c) = *piRam000000011d239fd8;
    func_0x00011d260ac0(param_1,xRam000000011d239fe0,iVar10 + iVar18 + 0x6898);
    uVar16 = *(uint4 *)(param_1 + 0xab4);
    iVar10 = iRam000000011d239fc8;
  }
  if ((uVar16 >> 0x17 & 1) == 0) {
    iRam000000011d239fc8 = iVar10;
    return;
  }
  iVar20 = iVar10 + uVar19 * 0x9a00;
  iRam000000011d239fc8 = iVar10;
  *(xunknown1 *)(iVar20 + 0x8ff8) = 1;
  iVar10 = iVar10 + iVar18 + 0x8ff8;
  *(int4 *)(iVar20 + 0x8ffc) = *piRam000000011d239fd8;
  iVar15 = (int4)*(int2 *)(param_1 + 0x1fa);
  uVar16 = (uint4)(unaff_x25 >> 0x20);
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    func_0x00011d2629b0(xRam000000011d238b98,9,iVar15,axStack_16 + -0x15);
    *(xunknown4 *)(iVar10 + 0xec) = 1;
    *(int2 *)(iVar10 + 0x168) =
         (int2)((uint8)unaff_x27[0x3e] * (uint8)uVar16 + (unaff_x25 & 0xffffffff) * (uint8)unaff_x26[0x3e] +
                0x40000000 >> 0x1f);
    *(uint4 *)(iVar10 + 0x16c) =
         (uint4)((uint8)unaff_x27[0x3f] * (uint8)uVar16 + (unaff_x25 & 0xffffffff) * (uint8)unaff_x26[0x3f] +
                 0x40000000 >> 0x1f) & 0xffff;
    *(uint4 *)(iVar10 + 0x688) =
         (uint4)((uint8)unaff_x27[0x40] * (uint8)uVar16 + (unaff_x25 & 0xffffffff) * (uint8)unaff_x26[0x40] +
                 0x40000000 >> 0x1f) & 0xffff;
    iVar20 = iRam000000011d238ba0;
    *(xunknown2 *)(iVar10 + 0x174) = *(xunknown2 *)(iRam000000011d238ba0 + 0x17330);
    *(uint4 *)(iVar10 + 0xf0) = (uint4)*(uint2 *)(iVar20 + 0x172dc);
    *(uint4 *)(iVar10 + 0x11c) = (uint4)*(uint2 *)(iVar20 + 0x172e0);
    *(uint4 *)(iVar10 + 0x154) = (uint4)*(uint2 *)(iVar20 + 0x17308);
    *(uint4 *)(iVar10 + 0x170) = (uint4)*(uint2 *)(iVar20 + 0x1732e);
    *(uint4 *)(iVar10 + 0x178) = (uint4)*(uint2 *)(iVar20 + 0x17332);
    *(uint4 *)(iVar10 + 0x17c) = (uint4)*(uint2 *)(iVar20 + 0x17334);
    if (param_1[0xa71] == 0) {
      *(uint4 *)(iVar10 + 0xf4) = (uint4)*(uint2 *)(iVar20 + 0x172de);
      *(uint4 *)(iVar10 + 300) = (uint4)*(uint2 *)(iVar20 + 0x17306);
      *(uint4 *)(iVar10 + 0x164) = (uint4)*(uint2 *)(iVar20 + 0x1734e);
    }
    else {
      *(uint4 *)(iVar10 + 0xf4) = (uint4)*(uint2 *)(iVar20 + 0x17350);
      *(uint4 *)(iVar10 + 300) = (uint4)*(uint2 *)(iVar20 + 0x17352);
      *(uint4 *)(iVar10 + 0x164) = (uint4)*(uint2 *)(iVar20 + 0x17354);
    }
    func_0x00011d235730(xRam000000011d238bb0,xRam000000011d238ba8,axStack_16 + -0x15,iVar10);
    iVar20 = iRam000000011d238ba0;
    func_0x00011d2353e0(axStack_16 + -5,xRam000000011d238bb8,iVar10 + 0xce);
    iVar5 = *(int2 *)(param_1 + 0x1fa);
    *(xunknown4 *)(iVar10 + 0x180) = 1;
    func_0x00011d2629b0(xRam000000011d238bc0,9,(int8)iVar5,axStack_16 + -5);
    func_0x00011d235800(xRam000000011d238bc8,axStack_16 + -5,iVar10);
    if (param_1[0xa71] == 0) {
      xVar11 = *(xunknown2 *)(iVar20 + 0x17880);
    }
    else {
      xVar11 = *(xunknown2 *)(iVar20 + 0x178e4);
    }
    *(xunknown2 *)(iVar10 + 0x228) = xVar11;
    iVar20 = iRam000000011d238ba0;
    *(xunknown2 *)(iVar10 + 0x22a) = *(xunknown2 *)(iRam000000011d238ba0 + 0x17882);
    *(xunknown2 *)(iVar10 + 0x22c) = *(xunknown2 *)(iVar20 + 0x17884);
    *(xunknown2 *)(iVar10 + 0x22e) = *(xunknown2 *)(iVar20 + 0x17886);
    *(xunknown2 *)(iVar10 + 0x230) = *(xunknown2 *)(iVar20 + 0x17888);
    *(xunknown2 *)(iVar10 + 0x232) = *(xunknown2 *)(iVar20 + 0x1788a);
    *(xunknown2 *)(iVar10 + 0x234) = *(xunknown2 *)(iVar20 + 0x1788c);
    *(xunknown2 *)(iVar10 + 0x236) = *(xunknown2 *)(iVar20 + 0x1788e);
    *(char *)(iVar10 + 0x238) = (char)*(xunknown2 *)(iVar20 + 0x17890);
    *(char *)(iVar10 + 0x239) = (char)*(xunknown2 *)(iVar20 + 0x17892);
    *(char *)(iVar10 + 0x23a) = (char)*(xunknown2 *)(iVar20 + 0x17894);
    *(char *)(iVar10 + 0x23b) = (char)*(xunknown2 *)(iVar20 + 0x17896);
    *(char *)(iVar10 + 0x23c) = (char)*(xunknown2 *)(iVar20 + 0x17898);
    *(char *)(iVar10 + 0x23d) = (char)*(xunknown2 *)(iVar20 + 0x1789a);
    *(char *)(iVar10 + 0x23e) = (char)*(xunknown2 *)(iVar20 + 0x1789c);
    *(char *)(iVar10 + 0x23f) = (char)*(xunknown2 *)(iVar20 + 0x1789e);
    xVar11 = *(xunknown2 *)(iVar20 + 0x178a0);
    *(xunknown2 *)(iVar10 + 0x246) = *(xunknown2 *)(iVar20 + 0x178a2);
    *(xunknown2 *)(iVar10 + 0x248) = *(xunknown2 *)(iVar20 + 0x178a4);
    *(xunknown2 *)(iVar10 + 0x24a) = *(xunknown2 *)(iVar20 + 0x178a6);
    *(xunknown2 *)(iVar10 + 0x24c) = *(xunknown2 *)(iVar20 + 0x178a8);
    *(xunknown2 *)(iVar10 + 0x24e) = *(xunknown2 *)(iVar20 + 0x178aa);
    *(xunknown2 *)(iVar10 + 0x250) = *(xunknown2 *)(iVar20 + 0x178ac);
    *(xunknown2 *)(iVar10 + 0x252) = *(xunknown2 *)(iVar20 + 0x178ae);
    *(xunknown2 *)(iVar10 + 0x254) = *(xunknown2 *)(iVar20 + 0x178b0);
    *(xunknown2 *)(iVar10 + 0x256) = *(xunknown2 *)(iVar20 + 0x178b2);
    *(xunknown2 *)(iVar10 + 600) = *(xunknown2 *)(iVar20 + 0x178b4);
    *(char *)(iVar10 + 0x25a) = (char)*(xunknown2 *)(iVar20 + 0x178b6);
    *(char *)(iVar10 + 0x25b) = (char)*(xunknown2 *)(iVar20 + 0x178b8);
    *(char *)(iVar10 + 0x25c) = (char)*(xunknown2 *)(iVar20 + 0x178ba);
    *(char *)(iVar10 + 0x25d) = (char)*(xunknown2 *)(iVar20 + 0x178bc);
    *(char *)(iVar10 + 0x25e) = (char)*(xunknown2 *)(iVar20 + 0x178be);
    *(char *)(iVar10 + 0x25f) = (char)*(xunknown2 *)(iVar20 + 0x178c0);
    *(xunknown2 *)(iVar10 + 0x260) = *(xunknown2 *)(iVar20 + 0x178c2);
    *(xunknown2 *)(iVar10 + 0x262) = *(xunknown2 *)(iVar20 + 0x178c4);
    *(xunknown2 *)(iVar10 + 0x264) = *(xunknown2 *)(iVar20 + 0x178c6);
    *(xunknown2 *)(iVar10 + 0x266) = *(xunknown2 *)(iVar20 + 0x178c8);
    *(xunknown2 *)(iVar10 + 0x268) = *(xunknown2 *)(iVar20 + 0x178ca);
    *(xunknown2 *)(iVar10 + 0x26a) = *(xunknown2 *)(iVar20 + 0x178cc);
    xVar3 = *(xunknown2 *)(iVar20 + 0x178ce);
    *(xunknown2 *)(iVar10 + 0x272) = *(xunknown2 *)(iVar20 + 0x178d0);
    *(xunknown2 *)(iVar10 + 0x274) = *(xunknown2 *)(iVar20 + 0x178d2);
    *(xunknown2 *)(iVar10 + 0x276) = *(xunknown2 *)(iVar20 + 0x178d4);
    *(xunknown2 *)(iVar10 + 0x278) = *(xunknown2 *)(iVar20 + 0x178d6);
    *(xunknown2 *)(iVar10 + 0x27a) = *(xunknown2 *)(iVar20 + 0x178d8);
    *(xunknown2 *)(iVar10 + 0x27c) = *(xunknown2 *)(iVar20 + 0x178da);
    *(xunknown2 *)(iVar10 + 0x27e) = *(xunknown2 *)(iVar20 + 0x178dc);
    *(xunknown2 *)(iVar10 + 0x280) = *(xunknown2 *)(iVar20 + 0x178de);
    *(xunknown2 *)(iVar10 + 0x282) = *(xunknown2 *)(iVar20 + 0x178e0);
    *(xunknown2 *)(iVar10 + 0x284) = *(xunknown2 *)(iVar20 + 0x178e2);
    F_7FFC00(iVar10 + 0x228,xVar11,xVar3);
    goto code_r0x00011d237f68;
  }
  pxVar8 = axStack_16 + -0x15;
  if (param_1[9] == 0) {
    func_0x00011d2629b0(xRam000000011d238bd8,7,iVar15,pxVar8);
    puVar13 = puRam000000011d238b00;
  }
  else {
    func_0x00011d2629b0(xRam000000011d238bd0,7,iVar15,pxVar8);
    puVar13 = puRam000000011d238af8;
  }
  uVar12 = *(uint4 *)(param_1 + 0xa74);
  if (uVar12 == 0xc) {
    if (param_1[9] == 0) {
      func_0x00011d2629b0(xRam000000011d238bf8,7,iVar15,axStack_9e + 0x1f);
      uVar12 = *(uint4 *)(param_1 + 0xa74);
      puVar9 = puRam000000011d238b20;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238bf0,7,iVar15,axStack_9e + 0x1f);
      uVar12 = *(uint4 *)(param_1 + 0xa74);
      puVar9 = puRam000000011d238b18;
    }
  }
  else if (uVar12 < 0xd) {
    if (uVar12 == 9) {
code_r0x00011d238508:
      puVar9 = (uint2 *)0x0;
    }
    else if (uVar12 < 10) {
      if (uVar12 == 6) goto code_r0x00011d238508;
code_r0x00011d23893c:
      if (param_1[9] == 0) {
        func_0x00011d2629b0(xRam000000011d238c68,7,iVar15,axStack_9e + 0x1f);
        uVar12 = *(uint4 *)(param_1 + 0xa74);
        puVar9 = puRam000000011d238b90;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c60,7,iVar15,axStack_9e + 0x1f);
        uVar12 = *(uint4 *)(param_1 + 0xa74);
        puVar9 = puRam000000011d238b88;
      }
    }
    else if (uVar12 == 10) {
      if (param_1[9] == 0) {
        func_0x00011d2629b0(xRam000000011d238c58,7,iVar15,axStack_9e + 0x1f);
        uVar12 = *(uint4 *)(param_1 + 0xa74);
        puVar9 = puRam000000011d238b80;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c50,7,iVar15,axStack_9e + 0x1f);
        uVar12 = *(uint4 *)(param_1 + 0xa74);
        puVar9 = puRam000000011d238b78;
      }
    }
    else {
      if (uVar12 != 0xb) goto code_r0x00011d23893c;
      if (param_1[9] == 0) {
        func_0x00011d2629b0(xRam000000011d238be8,7,iVar15,axStack_9e + 0x1f);
        uVar12 = *(uint4 *)(param_1 + 0xa74);
        puVar9 = puRam000000011d238b10;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238be0,7,iVar15,axStack_9e + 0x1f);
        uVar12 = *(uint4 *)(param_1 + 0xa74);
        puVar9 = puRam000000011d238b08;
      }
    }
  }
  else if (uVar12 == 0xf) {
    if (param_1[9] == 0) {
      func_0x00011d2629b0(xRam000000011d238c28,7,iVar15,axStack_9e + 0x1f);
      uVar12 = *(uint4 *)(param_1 + 0xa74);
      puVar9 = puRam000000011d238b50;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c20,7,iVar15,axStack_9e + 0x1f);
      uVar12 = *(uint4 *)(param_1 + 0xa74);
      puVar9 = puRam000000011d238b48;
    }
  }
  else if (uVar12 < 0x10) {
    if (uVar12 == 0xd) {
      if (param_1[9] == 0) {
        func_0x00011d2629b0(xRam000000011d238c08,7,iVar15,axStack_9e + 0x1f);
        uVar12 = *(uint4 *)(param_1 + 0xa74);
        puVar9 = puRam000000011d238b30;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c00,7,iVar15,axStack_9e + 0x1f);
        uVar12 = *(uint4 *)(param_1 + 0xa74);
        puVar9 = puRam000000011d238b28;
      }
    }
    else {
      if (uVar12 != 0xe) goto code_r0x00011d23893c;
      if (param_1[9] == 0) {
        func_0x00011d2629b0(xRam000000011d238c18,7,iVar15,axStack_9e + 0x1f);
        uVar12 = *(uint4 *)(param_1 + 0xa74);
        puVar9 = puRam000000011d238b40;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c10,7,iVar15,axStack_9e + 0x1f);
        uVar12 = *(uint4 *)(param_1 + 0xa74);
        puVar9 = puRam000000011d238b38;
      }
    }
  }
  else if (uVar12 == 0x10) {
    if (param_1[9] == 0) {
      func_0x00011d2629b0(xRam000000011d238c38,7,iVar15,axStack_9e + 0x1f);
      uVar12 = *(uint4 *)(param_1 + 0xa74);
      puVar9 = puRam000000011d238b60;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c30,7,iVar15,axStack_9e + 0x1f);
      uVar12 = *(uint4 *)(param_1 + 0xa74);
      puVar9 = puRam000000011d238b58;
    }
  }
  else {
    if (uVar12 != 0x11) goto code_r0x00011d23893c;
    if (param_1[9] == 0) {
      func_0x00011d2629b0(xRam000000011d238c48,7,iVar15,axStack_9e + 0x1f);
      uVar12 = *(uint4 *)(param_1 + 0xa74);
      puVar9 = puRam000000011d238b70;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c40,7,iVar15,axStack_9e + 0x1f);
      uVar12 = *(uint4 *)(param_1 + 0xa74);
      puVar9 = puRam000000011d238b68;
    }
  }
  if (uVar12 - 1 < 5) {
    *(uint4 *)(iVar10 + 0xec) = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xd7d0);
    if (puVar9 == (uint2 *)0x0) goto code_r0x00011d23887c;
code_r0x00011d238534:
    *(uint4 *)(iVar10 + 0xf0) = (uint4)*puVar9;
    *(uint4 *)(iVar10 + 0xf4) = (uint4)puVar9[1];
    *(uint4 *)(iVar10 + 0x11c) = (uint4)puVar9[2];
    *(uint4 *)(iVar10 + 300) = (uint4)puVar9[3];
    *(uint4 *)(iVar10 + 0x154) = (uint4)puVar9[4];
    *(uint4 *)(iVar10 + 0x170) = (uint4)puVar9[5];
    *(uint4 *)(iVar10 + 0x178) = (uint4)puVar9[6];
    *(uint4 *)(iVar10 + 0x17c) = (uint4)puVar9[7];
    *(uint4 *)(iVar10 + 0x164) = (uint4)puVar9[8];
    *(uint2 *)(iVar10 + 0x168) = puVar9[9];
    *(uint4 *)(iVar10 + 0x16c) = (uint4)puVar9[10];
  }
  else {
    *(uint4 *)(iVar10 + 0xec) = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xd6b6);
    if (puVar9 != (uint2 *)0x0) goto code_r0x00011d238534;
code_r0x00011d23887c:
    *(uint4 *)(iVar10 + 0xf0) = (uint4)*puVar13;
    *(uint4 *)(iVar10 + 0xf4) = (uint4)puVar13[1];
    *(uint4 *)(iVar10 + 0x11c) = (uint4)puVar13[2];
    *(uint4 *)(iVar10 + 300) = (uint4)puVar13[0x15];
    *(uint4 *)(iVar10 + 0x154) = (uint4)puVar13[0x16];
    *(uint4 *)(iVar10 + 0x170) = (uint4)puVar13[0x29];
    *(uint4 *)(iVar10 + 0x178) = (uint4)puVar13[0x2a];
    *(uint4 *)(iVar10 + 0x17c) = (uint4)puVar13[0x2b];
    *(uint4 *)(iVar10 + 0x164) = (uint4)puVar13[0x31];
    *(uint2 *)(iVar10 + 0x168) = puVar13[0x32];
    *(uint4 *)(iVar10 + 0x16c) = (uint4)puVar13[0x33];
  }
  *(int2 *)(iVar10 + 0x174) =
       (int2)((uint8)unaff_x27[0x3e] * (uint8)uVar16 + (unaff_x25 & 0xffffffff) * (uint8)unaff_x26[0x3e] + 0x40000000
             >> 0x1f);
  *(xunknown4 *)(iVar10 + 0x688) = 0;
  func_0x00011d235730(puVar13 + 1,puVar13 + 0x15,pxVar8,iVar10);
  iVar20 = 0x7e;
  do {
    *(int2 *)((int8)axStack_9e + iVar20) =
         (int2)((uint8)*(uint2 *)((int8)unaff_x27 + iVar20) * (uint8)uVar16 +
                (unaff_x25 & 0xffffffff) * (uint8)*(uint2 *)((int8)unaff_x26 + iVar20) + 0x40000000 >> 0x1f);
    iVar20 = iVar20 + 2;
  } while (iVar20 != 0x8c);
  func_0x00011d2353e0(axStack_9e + 0x18,axStack_16 + -5,iVar10 + 0xce);
  iVar5 = *(int2 *)(param_1 + 0x1fa);
  if (*(int4 *)(param_1 + 0xa74) - 1U < 5) {
    uVar4 = *(uint2 *)(iRam000000011d238ba0 + 0x12c1e);
  }
  else {
    uVar4 = *(uint2 *)(iRam000000011d238ba0 + 0x12c02);
  }
  *(uint4 *)(iVar10 + 0x180) = (uint4)uVar4;
  func_0x00011d2629b0(xRam000000011d238c70,7,(int8)iVar5,axStack_16 + -5);
  func_0x00011d235800(xRam000000011d238c78,axStack_16 + -5,iVar10);
  if (param_1[9] == 0) {
    if ((*(int4 *)(param_1 + 0xa74) - 1U < 5) && (param_1[10] == 0)) {
      *(xunknown2 *)(iVar10 + 0x228) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13de6);
    }
    else {
      *(xunknown2 *)(iVar10 + 0x228) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13d80);
    }
  }
  else {
    *(xunknown2 *)(iVar10 + 0x228) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13de4);
  }
  iVar20 = iRam000000011d238ba0;
  *(xunknown2 *)(iVar10 + 0x22a) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13d82);
  *(xunknown2 *)(iVar10 + 0x22c) = *(xunknown2 *)(iVar20 + 0x13d84);
  *(xunknown2 *)(iVar10 + 0x22e) = *(xunknown2 *)(iVar20 + 0x13d86);
  *(xunknown2 *)(iVar10 + 0x230) = *(xunknown2 *)(iVar20 + 0x13d88);
  *(xunknown2 *)(iVar10 + 0x232) = *(xunknown2 *)(iVar20 + 0x13d8a);
  *(xunknown2 *)(iVar10 + 0x234) = *(xunknown2 *)(iVar20 + 0x13d8c);
  *(xunknown2 *)(iVar10 + 0x236) = *(xunknown2 *)(iVar20 + 0x13d8e);
  *(char *)(iVar10 + 0x238) = (char)*(xunknown2 *)(iVar20 + 0x13d90);
  *(char *)(iVar10 + 0x239) = (char)*(xunknown2 *)(iVar20 + 0x13d92);
  *(char *)(iVar10 + 0x23a) = (char)*(xunknown2 *)(iVar20 + 0x13d94);
  *(char *)(iVar10 + 0x23b) = (char)*(xunknown2 *)(iVar20 + 0x13d96);
  *(char *)(iVar10 + 0x23c) = (char)*(xunknown2 *)(iVar20 + 0x13d98);
  *(char *)(iVar10 + 0x23d) = (char)*(xunknown2 *)(iVar20 + 0x13d9a);
  *(char *)(iVar10 + 0x23e) = (char)*(xunknown2 *)(iVar20 + 0x13d9c);
  *(char *)(iVar10 + 0x23f) = (char)*(xunknown2 *)(iVar20 + 0x13d9e);
  xVar11 = *(xunknown2 *)(iVar20 + 0x13da0);
  *(xunknown2 *)(iVar10 + 0x246) = *(xunknown2 *)(iVar20 + 0x13da2);
  *(xunknown2 *)(iVar10 + 0x248) = *(xunknown2 *)(iVar20 + 0x13da4);
  *(xunknown2 *)(iVar10 + 0x24a) = *(xunknown2 *)(iVar20 + 0x13da6);
  *(xunknown2 *)(iVar10 + 0x24c) = *(xunknown2 *)(iVar20 + 0x13da8);
  *(xunknown2 *)(iVar10 + 0x24e) = *(xunknown2 *)(iVar20 + 0x13daa);
  *(xunknown2 *)(iVar10 + 0x250) = *(xunknown2 *)(iVar20 + 0x13dac);
  *(xunknown2 *)(iVar10 + 0x252) = *(xunknown2 *)(iVar20 + 0x13dae);
  *(xunknown2 *)(iVar10 + 0x254) = *(xunknown2 *)(iVar20 + 0x13db0);
  *(xunknown2 *)(iVar10 + 0x256) = *(xunknown2 *)(iVar20 + 0x13db2);
  *(xunknown2 *)(iVar10 + 600) = *(xunknown2 *)(iVar20 + 0x13db4);
  *(char *)(iVar10 + 0x25a) = (char)*(xunknown2 *)(iVar20 + 0x13db6);
  *(char *)(iVar10 + 0x25b) = (char)*(xunknown2 *)(iVar20 + 0x13db8);
  *(char *)(iVar10 + 0x25c) = (char)*(xunknown2 *)(iVar20 + 0x13dba);
  *(char *)(iVar10 + 0x25d) = (char)*(xunknown2 *)(iVar20 + 0x13dbc);
  *(char *)(iVar10 + 0x25e) = (char)*(xunknown2 *)(iVar20 + 0x13dbe);
  *(char *)(iVar10 + 0x25f) = (char)*(xunknown2 *)(iVar20 + 0x13dc0);
  *(xunknown2 *)(iVar10 + 0x260) = *(xunknown2 *)(iVar20 + 0x13dc2);
  *(xunknown2 *)(iVar10 + 0x262) = *(xunknown2 *)(iVar20 + 0x13dc4);
  *(xunknown2 *)(iVar10 + 0x264) = *(xunknown2 *)(iVar20 + 0x13dc6);
  *(xunknown2 *)(iVar10 + 0x266) = *(xunknown2 *)(iVar20 + 0x13dc8);
  *(xunknown2 *)(iVar10 + 0x268) = *(xunknown2 *)(iVar20 + 0x13dca);
  *(xunknown2 *)(iVar10 + 0x26a) = *(xunknown2 *)(iVar20 + 0x13dcc);
  xVar3 = *(xunknown2 *)(iVar20 + 0x13dce);
  *(xunknown2 *)(iVar10 + 0x272) = *(xunknown2 *)(iVar20 + 0x13dd0);
  *(xunknown2 *)(iVar10 + 0x274) = *(xunknown2 *)(iVar20 + 0x13dd2);
  *(xunknown2 *)(iVar10 + 0x276) = *(xunknown2 *)(iVar20 + 0x13dd4);
  *(xunknown2 *)(iVar10 + 0x278) = *(xunknown2 *)(iVar20 + 0x13dd6);
  *(xunknown2 *)(iVar10 + 0x27a) = *(xunknown2 *)(iVar20 + 0x13dd8);
  *(xunknown2 *)(iVar10 + 0x27c) = *(xunknown2 *)(iVar20 + 0x13dda);
  *(xunknown2 *)(iVar10 + 0x27e) = *(xunknown2 *)(iVar20 + 0x13ddc);
  *(xunknown2 *)(iVar10 + 0x280) = *(xunknown2 *)(iVar20 + 0x13dde);
  *(xunknown2 *)(iVar10 + 0x282) = *(xunknown2 *)(iVar20 + 0x13de0);
  *(xunknown2 *)(iVar10 + 0x284) = *(xunknown2 *)(iVar20 + 0x13de2);
  F_7FFC00(iVar10 + 0x228,xVar11,xVar3);
code_r0x00011d237f68:
  pxVar8 = (xunknown2 *)(iVar10 + 0xf8);
  uVar19 = unaff_x25 & 0xffffffff;
  uVar1 = (uint8)uVar16;
  puVar13 = unaff_x26;
  puVar9 = unaff_x27;
  do {
    xVar11 = (xunknown2)(*puVar9 * uVar1 + uVar19 * *puVar13 + 0x40000000 >> 0x1f);
    *pxVar8 = xVar11;
    pxVar8[4] = xVar11;
    xVar11 = (xunknown2)(puVar9[4] * uVar1 + uVar19 * puVar13[4] + 0x40000000 >> 0x1f);
    pxVar8[8] = xVar11;
    pxVar8[0xc] = xVar11;
    xVar11 = (xunknown2)(puVar9[0x1f] * uVar1 + uVar19 * puVar13[0x1f] + 0x40000000 >> 0x1f);
    pxVar8[0x1c] = xVar11;
    pxVar8[0x20] = xVar11;
    xVar11 = (xunknown2)(puVar9[0x23] * uVar1 + uVar19 * puVar13[0x23] + 0x40000000 >> 0x1f);
    pxVar8[0x24] = xVar11;
    pxVar8[0x28] = xVar11;
    puVar13 = puVar13 + 1;
    puVar9 = puVar9 + 1;
    pxVar8 = pxVar8 + 1;
  } while (unaff_x26 + 4 != puVar13);
  *(int2 *)(iVar10 + 0x118) = (int2)(unaff_x27[8] * uVar1 + uVar19 * unaff_x26[8] + 0x40000000 >> 0x1f);
  *(int2 *)(iVar10 + 0x11a) = (int2)(unaff_x27[9] * uVar1 + uVar19 * unaff_x26[9] + 0x40000000 >> 0x1f);
  *(int2 *)(iVar10 + 0x150) = (int2)(unaff_x27[0x27] * uVar1 + uVar19 * unaff_x26[0x27] + 0x40000000 >> 0x1f);
  *(int2 *)(iVar10 + 0x152) = (int2)(unaff_x27[0x28] * uVar1 + uVar19 * unaff_x26[0x28] + 0x40000000 >> 0x1f);
  if (((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) || (param_1[9] == 0)) {
    if (param_1[0x28] != 0) {
      func_0x00011d2629b0(xRam000000011d238c80,3,*(xunknown2 *)(param_1 + 0x1fa),axStack_16 + -0x15);
      pxVar8 = (xunknown2 *)(iVar10 + 0x108);
      iVar20 = 0;
      do {
        xVar11 = (xunknown2)
                 ((uint8)*(uint2 *)((int8)unaff_x27 + iVar20) * (uint8)uVar16 +
                  (unaff_x25 & 0xffffffff) * (uint8)*(uint2 *)((int8)unaff_x26 + iVar20) + 0x40000000 >> 0x1f);
        *pxVar8 = xVar11;
        pxVar8[4] = xVar11;
        pxVar8 = pxVar8 + 1;
        iVar20 = iVar20 + 2;
      } while (iVar20 != 8);
    }
  }
  else {
    iVar15 = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xe71e) << 6;
    pxVar8 = (xunknown2 *)(iVar10 + 0x108);
    do {
      uVar19 = (int8)iVar15 * (int8)(int4)(uint4)(uint2)pxVar8[4] + 0x8000U >> 0x10;
      if (0x3fe < uVar19) {
        uVar19 = 0x3ff;
      }
      *pxVar8 = (int2)uVar19;
      uVar19 = (int8)iVar15 * (int8)(int4)(uint4)(uint2)pxVar8[0x20] + 0x8000U >> 0x10;
      if (0x3fe < uVar19) {
        uVar19 = 0x3ff;
      }
      pxVar8[0x1c] = (int2)uVar19;
      pxVar8 = pxVar8 + 1;
    } while (pxVar8 != (xunknown2 *)(iVar10 + 0x110));
  }
  *(xunknown1 *)(iVar10 + 8) = 0;
  *(xunknown2 *)(iVar10 + 0x1a6) = 0;
  *(xunknown2 *)(iVar10 + 0x1a8) = 0;
  *(xunknown2 *)(iVar10 + 0x1aa) = 0;
  *(xunknown2 *)(iVar10 + 0x1ac) = 0;
  *(xunknown2 *)(iVar10 + 0x1ae) = 0;
  *(xunknown2 *)(iVar10 + 0x1b0) = 0;
  *(xunknown2 *)(iVar10 + 0x1b2) = 0;
  *(xunknown2 *)(iVar10 + 0x1b4) = 0;
  *(xunknown2 *)(iVar10 + 0x1b6) = 0;
  *(xunknown2 *)(iVar10 + 0x1b8) = 0;
  *(xunknown2 *)(iVar10 + 0x1ba) = 0;
  *(xunknown2 *)(iVar10 + 0x1bc) = 0;
  *(xunknown2 *)(iVar10 + 0x19c) = 0xfe00;
  *(xunknown2 *)(iVar10 + 0x19e) = 0xfe00;
  *(xunknown2 *)(iVar10 + 0x1a0) = 0xfe00;
  *(xunknown2 *)(iVar10 + 0x1a2) = 0xfe00;
  *(xunknown2 *)(iVar10 + 0x1a4) = 0xfe00;
  *(xunknown2 *)(iVar10 + 0x1c8) = 0;
  *(xunknown2 *)(iVar10 + 0x1ca) = 0;
  *(xunknown2 *)(iVar10 + 0x1cc) = 0;
  *(xunknown2 *)(iVar10 + 0x1ce) = 0;
  *(xunknown2 *)(iVar10 + 0x1d0) = 0;
  *(xunknown2 *)(iVar10 + 0x1d2) = 0;
  *(xunknown2 *)(iVar10 + 0x1d4) = 0;
  *(xunknown2 *)(iVar10 + 0x1d6) = 0;
  *(xunknown2 *)(iVar10 + 0x1d8) = 0;
  *(xunknown2 *)(iVar10 + 0x1da) = 0;
  *(xunknown2 *)(iVar10 + 0x1dc) = 0;
  *(xunknown2 *)(iVar10 + 0x1de) = 0;
  *(xunknown2 *)(iVar10 + 0x1be) = 0xfe00;
  *(xunknown4 *)(iVar10 + 0x198) = 0;
  *(xunknown2 *)(iVar10 + 0x1c0) = 0xfe00;
  *(xunknown2 *)(iVar10 + 0x1c2) = 0xfe00;
  *(xunknown2 *)(iVar10 + 0x1c4) = 0xfe00;
  *(xunknown2 *)(iVar10 + 0x1c6) = 0xfe00;
  func_0x00011ca370a4(iVar10 + 0x1e0,iVar10 + 0x198,0x48);
  func_0x00011ca3625c(iVar10 + 0x286,0,0x400);
  return;
}
