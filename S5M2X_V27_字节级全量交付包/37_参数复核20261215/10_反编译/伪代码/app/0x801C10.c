
void F_801C10(int8 param_1,int8 param_2)

{
  uint8 uVar1;
  xunknown2 xVar2;
  uint2 uVar3;
  int2 iVar4;
  uint8 uVar5;
  xunknown2 *pxVar6;
  uint2 *puVar7;
  xunknown2 xVar8;
  uint4 uVar9;
  int8 iVar10;
  uint2 *puVar11;
  int4 iVar12;
  xunknown2 axStack_1a0 [128];
  xunknown2 xStack_6e;
  uint2 uStack_6c;
  uint2 uStack_6a;
  uint2 uStack_68;
  uint2 uStack_66;
  uint2 uStack_64;
  xunknown2 xStack_62;
  xunknown8 xStack_60;
  uint2 *puStack_58;
  uint2 *puStack_50;
  xunknown8 xStack_48;
  uint4 uStack_40;
  uint4 uStack_3c;
  uint2 *puStack_38;
  uint2 *puStack_30;
  xunknown2 axStack_20 [16];
  
  xStack_60 = 0;
  puStack_58 = (uint2 *)0x0;
  puStack_50 = (uint2 *)0x0;
  xStack_48 = 0;
  iVar12 = (int4)*(int2 *)(param_1 + 0x1fa);
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    func_0x00011d2629b0(xRam000000011d238b98,9,iVar12,&uStack_40);
    *(xunknown4 *)(param_2 + 0xec) = 1;
    *(int2 *)(param_2 + 0x168) =
         (int2)((uint8)puStack_30[0x3e] * (uint8)uStack_3c + (uint8)uStack_40 * (uint8)puStack_38[0x3e] + 0x40000000
               >> 0x1f);
    *(uint4 *)(param_2 + 0x16c) =
         (uint4)((uint8)puStack_30[0x3f] * (uint8)uStack_3c + (uint8)uStack_40 * (uint8)puStack_38[0x3f] + 0x40000000
                >> 0x1f) & 0xffff;
    *(uint4 *)(param_2 + 0x688) =
         (uint4)((uint8)puStack_30[0x40] * (uint8)uStack_3c + (uint8)uStack_40 * (uint8)puStack_38[0x40] + 0x40000000
                >> 0x1f) & 0xffff;
    iVar10 = iRam000000011d238ba0;
    *(xunknown2 *)(param_2 + 0x174) = *(xunknown2 *)(iRam000000011d238ba0 + 0x17330);
    *(uint4 *)(param_2 + 0xf0) = (uint4)*(uint2 *)(iVar10 + 0x172dc);
    *(uint4 *)(param_2 + 0x11c) = (uint4)*(uint2 *)(iVar10 + 0x172e0);
    *(uint4 *)(param_2 + 0x154) = (uint4)*(uint2 *)(iVar10 + 0x17308);
    *(uint4 *)(param_2 + 0x170) = (uint4)*(uint2 *)(iVar10 + 0x1732e);
    *(uint4 *)(param_2 + 0x178) = (uint4)*(uint2 *)(iVar10 + 0x17332);
    *(uint4 *)(param_2 + 0x17c) = (uint4)*(uint2 *)(iVar10 + 0x17334);
    if (*(char *)(param_1 + 0xa71) == '\0') {
      *(uint4 *)(param_2 + 0xf4) = (uint4)*(uint2 *)(iVar10 + 0x172de);
      *(uint4 *)(param_2 + 300) = (uint4)*(uint2 *)(iVar10 + 0x17306);
      *(uint4 *)(param_2 + 0x164) = (uint4)*(uint2 *)(iVar10 + 0x1734e);
    }
    else {
      *(uint4 *)(param_2 + 0xf4) = (uint4)*(uint2 *)(iVar10 + 0x17350);
      *(uint4 *)(param_2 + 300) = (uint4)*(uint2 *)(iVar10 + 0x17352);
      *(uint4 *)(param_2 + 0x164) = (uint4)*(uint2 *)(iVar10 + 0x17354);
    }
    func_0x00011d235730(xRam000000011d238bb0,xRam000000011d238ba8,&uStack_40,param_2);
    iVar10 = iRam000000011d238ba0;
    axStack_20[0] = 0;
    axStack_20[1] = *(xunknown2 *)(iRam000000011d238ba0 + 0x17344);
    axStack_20[2] = *(xunknown2 *)(iRam000000011d238ba0 + 0x17346);
    axStack_20[3] = *(xunknown2 *)(iRam000000011d238ba0 + 0x17348);
    axStack_20[4] = *(xunknown2 *)(iRam000000011d238ba0 + 0x1734a);
    axStack_20[5] = *(xunknown2 *)(iRam000000011d238ba0 + 0x1734c);
    axStack_20[6] = 0x3ff;
    func_0x00011d2353e0(axStack_20,xRam000000011d238bb8,param_2 + 0xce);
    iVar4 = *(int2 *)(param_1 + 0x1fa);
    *(xunknown4 *)(param_2 + 0x180) = 1;
    func_0x00011d2629b0(xRam000000011d238bc0,9,(int8)iVar4,axStack_20);
    func_0x00011d235800(xRam000000011d238bc8,axStack_20,param_2);
    if (*(char *)(param_1 + 0xa71) == '\0') {
      xVar8 = *(xunknown2 *)(iVar10 + 0x17880);
    }
    else {
      xVar8 = *(xunknown2 *)(iVar10 + 0x178e4);
    }
    *(xunknown2 *)(param_2 + 0x228) = xVar8;
    iVar10 = iRam000000011d238ba0;
    *(xunknown2 *)(param_2 + 0x22a) = *(xunknown2 *)(iRam000000011d238ba0 + 0x17882);
    *(xunknown2 *)(param_2 + 0x22c) = *(xunknown2 *)(iVar10 + 0x17884);
    *(xunknown2 *)(param_2 + 0x22e) = *(xunknown2 *)(iVar10 + 0x17886);
    *(xunknown2 *)(param_2 + 0x230) = *(xunknown2 *)(iVar10 + 0x17888);
    *(xunknown2 *)(param_2 + 0x232) = *(xunknown2 *)(iVar10 + 0x1788a);
    *(xunknown2 *)(param_2 + 0x234) = *(xunknown2 *)(iVar10 + 0x1788c);
    *(xunknown2 *)(param_2 + 0x236) = *(xunknown2 *)(iVar10 + 0x1788e);
    *(char *)(param_2 + 0x238) = (char)*(xunknown2 *)(iVar10 + 0x17890);
    *(char *)(param_2 + 0x239) = (char)*(xunknown2 *)(iVar10 + 0x17892);
    *(char *)(param_2 + 0x23a) = (char)*(xunknown2 *)(iVar10 + 0x17894);
    *(char *)(param_2 + 0x23b) = (char)*(xunknown2 *)(iVar10 + 0x17896);
    *(char *)(param_2 + 0x23c) = (char)*(xunknown2 *)(iVar10 + 0x17898);
    *(char *)(param_2 + 0x23d) = (char)*(xunknown2 *)(iVar10 + 0x1789a);
    *(char *)(param_2 + 0x23e) = (char)*(xunknown2 *)(iVar10 + 0x1789c);
    *(char *)(param_2 + 0x23f) = (char)*(xunknown2 *)(iVar10 + 0x1789e);
    xVar8 = *(xunknown2 *)(iVar10 + 0x178a0);
    *(xunknown2 *)(param_2 + 0x246) = *(xunknown2 *)(iVar10 + 0x178a2);
    *(xunknown2 *)(param_2 + 0x248) = *(xunknown2 *)(iVar10 + 0x178a4);
    *(xunknown2 *)(param_2 + 0x24a) = *(xunknown2 *)(iVar10 + 0x178a6);
    *(xunknown2 *)(param_2 + 0x24c) = *(xunknown2 *)(iVar10 + 0x178a8);
    *(xunknown2 *)(param_2 + 0x24e) = *(xunknown2 *)(iVar10 + 0x178aa);
    *(xunknown2 *)(param_2 + 0x250) = *(xunknown2 *)(iVar10 + 0x178ac);
    *(xunknown2 *)(param_2 + 0x252) = *(xunknown2 *)(iVar10 + 0x178ae);
    *(xunknown2 *)(param_2 + 0x254) = *(xunknown2 *)(iVar10 + 0x178b0);
    *(xunknown2 *)(param_2 + 0x256) = *(xunknown2 *)(iVar10 + 0x178b2);
    *(xunknown2 *)(param_2 + 600) = *(xunknown2 *)(iVar10 + 0x178b4);
    *(char *)(param_2 + 0x25a) = (char)*(xunknown2 *)(iVar10 + 0x178b6);
    *(char *)(param_2 + 0x25b) = (char)*(xunknown2 *)(iVar10 + 0x178b8);
    *(char *)(param_2 + 0x25c) = (char)*(xunknown2 *)(iVar10 + 0x178ba);
    *(char *)(param_2 + 0x25d) = (char)*(xunknown2 *)(iVar10 + 0x178bc);
    *(char *)(param_2 + 0x25e) = (char)*(xunknown2 *)(iVar10 + 0x178be);
    *(char *)(param_2 + 0x25f) = (char)*(xunknown2 *)(iVar10 + 0x178c0);
    *(xunknown2 *)(param_2 + 0x260) = *(xunknown2 *)(iVar10 + 0x178c2);
    *(xunknown2 *)(param_2 + 0x262) = *(xunknown2 *)(iVar10 + 0x178c4);
    *(xunknown2 *)(param_2 + 0x264) = *(xunknown2 *)(iVar10 + 0x178c6);
    *(xunknown2 *)(param_2 + 0x266) = *(xunknown2 *)(iVar10 + 0x178c8);
    *(xunknown2 *)(param_2 + 0x268) = *(xunknown2 *)(iVar10 + 0x178ca);
    *(xunknown2 *)(param_2 + 0x26a) = *(xunknown2 *)(iVar10 + 0x178cc);
    xVar2 = *(xunknown2 *)(iVar10 + 0x178ce);
    *(xunknown2 *)(param_2 + 0x272) = *(xunknown2 *)(iVar10 + 0x178d0);
    *(xunknown2 *)(param_2 + 0x274) = *(xunknown2 *)(iVar10 + 0x178d2);
    *(xunknown2 *)(param_2 + 0x276) = *(xunknown2 *)(iVar10 + 0x178d4);
    *(xunknown2 *)(param_2 + 0x278) = *(xunknown2 *)(iVar10 + 0x178d6);
    *(xunknown2 *)(param_2 + 0x27a) = *(xunknown2 *)(iVar10 + 0x178d8);
    *(xunknown2 *)(param_2 + 0x27c) = *(xunknown2 *)(iVar10 + 0x178da);
    *(xunknown2 *)(param_2 + 0x27e) = *(xunknown2 *)(iVar10 + 0x178dc);
    *(xunknown2 *)(param_2 + 0x280) = *(xunknown2 *)(iVar10 + 0x178de);
    *(xunknown2 *)(param_2 + 0x282) = *(xunknown2 *)(iVar10 + 0x178e0);
    *(xunknown2 *)(param_2 + 0x284) = *(xunknown2 *)(iVar10 + 0x178e2);
    func_0x00011d235c00(param_2 + 0x228,xVar8,xVar2);
    goto code_r0x00011d237f68;
  }
  if (*(char *)(param_1 + 9) == '\0') {
    func_0x00011d2629b0(xRam000000011d238bd8,7,iVar12,&uStack_40);
    puVar11 = puRam000000011d238b00;
  }
  else {
    func_0x00011d2629b0(xRam000000011d238bd0,7,iVar12,&uStack_40);
    puVar11 = puRam000000011d238af8;
  }
  uVar9 = *(uint4 *)(param_1 + 0xa74);
  if (uVar9 == 0xc) {
    if (*(char *)(param_1 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238bf8,7,iVar12,&xStack_60);
      uVar9 = *(uint4 *)(param_1 + 0xa74);
      puVar7 = puRam000000011d238b20;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238bf0,7,iVar12,&xStack_60);
      uVar9 = *(uint4 *)(param_1 + 0xa74);
      puVar7 = puRam000000011d238b18;
    }
  }
  else if (uVar9 < 0xd) {
    if (uVar9 == 9) {
code_r0x00011d238508:
      puVar7 = (uint2 *)0x0;
    }
    else if (uVar9 < 10) {
      if (uVar9 == 6) goto code_r0x00011d238508;
code_r0x00011d23893c:
      if (*(char *)(param_1 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c68,7,iVar12,&xStack_60);
        uVar9 = *(uint4 *)(param_1 + 0xa74);
        puVar7 = puRam000000011d238b90;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c60,7,iVar12,&xStack_60);
        uVar9 = *(uint4 *)(param_1 + 0xa74);
        puVar7 = puRam000000011d238b88;
      }
    }
    else if (uVar9 == 10) {
      if (*(char *)(param_1 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c58,7,iVar12,&xStack_60);
        uVar9 = *(uint4 *)(param_1 + 0xa74);
        puVar7 = puRam000000011d238b80;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c50,7,iVar12,&xStack_60);
        uVar9 = *(uint4 *)(param_1 + 0xa74);
        puVar7 = puRam000000011d238b78;
      }
    }
    else {
      if (uVar9 != 0xb) goto code_r0x00011d23893c;
      if (*(char *)(param_1 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238be8,7,iVar12,&xStack_60);
        uVar9 = *(uint4 *)(param_1 + 0xa74);
        puVar7 = puRam000000011d238b10;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238be0,7,iVar12,&xStack_60);
        uVar9 = *(uint4 *)(param_1 + 0xa74);
        puVar7 = puRam000000011d238b08;
      }
    }
  }
  else if (uVar9 == 0xf) {
    if (*(char *)(param_1 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238c28,7,iVar12,&xStack_60);
      uVar9 = *(uint4 *)(param_1 + 0xa74);
      puVar7 = puRam000000011d238b50;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c20,7,iVar12,&xStack_60);
      uVar9 = *(uint4 *)(param_1 + 0xa74);
      puVar7 = puRam000000011d238b48;
    }
  }
  else if (uVar9 < 0x10) {
    if (uVar9 == 0xd) {
      if (*(char *)(param_1 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c08,7,iVar12,&xStack_60);
        uVar9 = *(uint4 *)(param_1 + 0xa74);
        puVar7 = puRam000000011d238b30;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c00,7,iVar12,&xStack_60);
        uVar9 = *(uint4 *)(param_1 + 0xa74);
        puVar7 = puRam000000011d238b28;
      }
    }
    else {
      if (uVar9 != 0xe) goto code_r0x00011d23893c;
      if (*(char *)(param_1 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c18,7,iVar12,&xStack_60);
        uVar9 = *(uint4 *)(param_1 + 0xa74);
        puVar7 = puRam000000011d238b40;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c10,7,iVar12,&xStack_60);
        uVar9 = *(uint4 *)(param_1 + 0xa74);
        puVar7 = puRam000000011d238b38;
      }
    }
  }
  else if (uVar9 == 0x10) {
    if (*(char *)(param_1 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238c38,7,iVar12,&xStack_60);
      uVar9 = *(uint4 *)(param_1 + 0xa74);
      puVar7 = puRam000000011d238b60;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c30,7,iVar12,&xStack_60);
      uVar9 = *(uint4 *)(param_1 + 0xa74);
      puVar7 = puRam000000011d238b58;
    }
  }
  else {
    if (uVar9 != 0x11) goto code_r0x00011d23893c;
    if (*(char *)(param_1 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238c48,7,iVar12,&xStack_60);
      uVar9 = *(uint4 *)(param_1 + 0xa74);
      puVar7 = puRam000000011d238b70;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c40,7,iVar12,&xStack_60);
      uVar9 = *(uint4 *)(param_1 + 0xa74);
      puVar7 = puRam000000011d238b68;
    }
  }
  if (uVar9 - 1 < 5) {
    *(uint4 *)(param_2 + 0xec) = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xd7d0);
    if (puVar7 == (uint2 *)0x0) goto code_r0x00011d23887c;
code_r0x00011d238534:
    *(uint4 *)(param_2 + 0xf0) = (uint4)*puVar7;
    *(uint4 *)(param_2 + 0xf4) = (uint4)puVar7[1];
    *(uint4 *)(param_2 + 0x11c) = (uint4)puVar7[2];
    *(uint4 *)(param_2 + 300) = (uint4)puVar7[3];
    *(uint4 *)(param_2 + 0x154) = (uint4)puVar7[4];
    *(uint4 *)(param_2 + 0x170) = (uint4)puVar7[5];
    *(uint4 *)(param_2 + 0x178) = (uint4)puVar7[6];
    *(uint4 *)(param_2 + 0x17c) = (uint4)puVar7[7];
    *(uint4 *)(param_2 + 0x164) = (uint4)puVar7[8];
    *(uint2 *)(param_2 + 0x168) = puVar7[9];
    *(uint4 *)(param_2 + 0x16c) = (uint4)puVar7[10];
    if (puStack_58 == (uint2 *)0x0) goto code_r0x00011d2388dc;
code_r0x00011d238594:
    xVar8 = (xunknown2)
            ((uint8)puStack_50[0x14] * (xStack_60 >> 0x20) + (xStack_60 & 0xffffffff) * (uint8)puStack_58[0x14] +
             0x40000000 >> 0x1f);
  }
  else {
    *(uint4 *)(param_2 + 0xec) = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xd6b6);
    if (puVar7 != (uint2 *)0x0) goto code_r0x00011d238534;
code_r0x00011d23887c:
    *(uint4 *)(param_2 + 0xf0) = (uint4)*puVar11;
    *(uint4 *)(param_2 + 0xf4) = (uint4)puVar11[1];
    *(uint4 *)(param_2 + 0x11c) = (uint4)puVar11[2];
    *(uint4 *)(param_2 + 300) = (uint4)puVar11[0x15];
    *(uint4 *)(param_2 + 0x154) = (uint4)puVar11[0x16];
    *(uint4 *)(param_2 + 0x170) = (uint4)puVar11[0x29];
    *(uint4 *)(param_2 + 0x178) = (uint4)puVar11[0x2a];
    *(uint4 *)(param_2 + 0x17c) = (uint4)puVar11[0x2b];
    *(uint4 *)(param_2 + 0x164) = (uint4)puVar11[0x31];
    *(uint2 *)(param_2 + 0x168) = puVar11[0x32];
    *(uint4 *)(param_2 + 0x16c) = (uint4)puVar11[0x33];
    if (puStack_58 != (uint2 *)0x0) goto code_r0x00011d238594;
code_r0x00011d2388dc:
    xVar8 = (xunknown2)
            ((uint8)puStack_30[0x3e] * (uint8)uStack_3c + (uint8)uStack_40 * (uint8)puStack_38[0x3e] + 0x40000000 >>
            0x1f);
  }
  *(xunknown2 *)(param_2 + 0x174) = xVar8;
  *(xunknown4 *)(param_2 + 0x688) = 0;
  func_0x00011d235730(puVar11 + 1,puVar11 + 0x15,&uStack_40,param_2);
  xStack_6e = 0;
  uStack_6c = puVar11[0x2c];
  uStack_6a = puVar11[0x2d];
  uStack_68 = puVar11[0x2e];
  uStack_66 = puVar11[0x2f];
  uStack_64 = puVar11[0x30];
  xStack_62 = 0x3ff;
  iVar10 = 0x7e;
  do {
    *(int2 *)((int8)axStack_1a0 + iVar10 + 0x102) =
         (int2)((uint8)*(uint2 *)((int8)puStack_30 + iVar10) * (uint8)uStack_3c +
                (uint8)uStack_40 * (uint8)*(uint2 *)((int8)puStack_38 + iVar10) + 0x40000000 >> 0x1f);
    iVar10 = iVar10 + 2;
  } while (iVar10 != 0x8c);
  func_0x00011d2353e0(&xStack_6e,axStack_20,param_2 + 0xce);
  iVar4 = *(int2 *)(param_1 + 0x1fa);
  if (*(int4 *)(param_1 + 0xa74) - 1U < 5) {
    uVar3 = *(uint2 *)(iRam000000011d238ba0 + 0x12c1e);
  }
  else {
    uVar3 = *(uint2 *)(iRam000000011d238ba0 + 0x12c02);
  }
  *(uint4 *)(param_2 + 0x180) = (uint4)uVar3;
  func_0x00011d2629b0(xRam000000011d238c70,7,(int8)iVar4,axStack_20);
  func_0x00011d235800(xRam000000011d238c78,axStack_20,param_2);
  if (*(char *)(param_1 + 9) == '\0') {
    if ((*(int4 *)(param_1 + 0xa74) - 1U < 5) && (*(char *)(param_1 + 10) == '\0')) {
      *(xunknown2 *)(param_2 + 0x228) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13de6);
    }
    else {
      *(xunknown2 *)(param_2 + 0x228) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13d80);
    }
  }
  else {
    *(xunknown2 *)(param_2 + 0x228) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13de4);
  }
  iVar10 = iRam000000011d238ba0;
  *(xunknown2 *)(param_2 + 0x22a) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13d82);
  *(xunknown2 *)(param_2 + 0x22c) = *(xunknown2 *)(iVar10 + 0x13d84);
  *(xunknown2 *)(param_2 + 0x22e) = *(xunknown2 *)(iVar10 + 0x13d86);
  *(xunknown2 *)(param_2 + 0x230) = *(xunknown2 *)(iVar10 + 0x13d88);
  *(xunknown2 *)(param_2 + 0x232) = *(xunknown2 *)(iVar10 + 0x13d8a);
  *(xunknown2 *)(param_2 + 0x234) = *(xunknown2 *)(iVar10 + 0x13d8c);
  *(xunknown2 *)(param_2 + 0x236) = *(xunknown2 *)(iVar10 + 0x13d8e);
  *(char *)(param_2 + 0x238) = (char)*(xunknown2 *)(iVar10 + 0x13d90);
  *(char *)(param_2 + 0x239) = (char)*(xunknown2 *)(iVar10 + 0x13d92);
  *(char *)(param_2 + 0x23a) = (char)*(xunknown2 *)(iVar10 + 0x13d94);
  *(char *)(param_2 + 0x23b) = (char)*(xunknown2 *)(iVar10 + 0x13d96);
  *(char *)(param_2 + 0x23c) = (char)*(xunknown2 *)(iVar10 + 0x13d98);
  *(char *)(param_2 + 0x23d) = (char)*(xunknown2 *)(iVar10 + 0x13d9a);
  *(char *)(param_2 + 0x23e) = (char)*(xunknown2 *)(iVar10 + 0x13d9c);
  *(char *)(param_2 + 0x23f) = (char)*(xunknown2 *)(iVar10 + 0x13d9e);
  xVar8 = *(xunknown2 *)(iVar10 + 0x13da0);
  *(xunknown2 *)(param_2 + 0x246) = *(xunknown2 *)(iVar10 + 0x13da2);
  *(xunknown2 *)(param_2 + 0x248) = *(xunknown2 *)(iVar10 + 0x13da4);
  *(xunknown2 *)(param_2 + 0x24a) = *(xunknown2 *)(iVar10 + 0x13da6);
  *(xunknown2 *)(param_2 + 0x24c) = *(xunknown2 *)(iVar10 + 0x13da8);
  *(xunknown2 *)(param_2 + 0x24e) = *(xunknown2 *)(iVar10 + 0x13daa);
  *(xunknown2 *)(param_2 + 0x250) = *(xunknown2 *)(iVar10 + 0x13dac);
  *(xunknown2 *)(param_2 + 0x252) = *(xunknown2 *)(iVar10 + 0x13dae);
  *(xunknown2 *)(param_2 + 0x254) = *(xunknown2 *)(iVar10 + 0x13db0);
  *(xunknown2 *)(param_2 + 0x256) = *(xunknown2 *)(iVar10 + 0x13db2);
  *(xunknown2 *)(param_2 + 600) = *(xunknown2 *)(iVar10 + 0x13db4);
  *(char *)(param_2 + 0x25a) = (char)*(xunknown2 *)(iVar10 + 0x13db6);
  *(char *)(param_2 + 0x25b) = (char)*(xunknown2 *)(iVar10 + 0x13db8);
  *(char *)(param_2 + 0x25c) = (char)*(xunknown2 *)(iVar10 + 0x13dba);
  *(char *)(param_2 + 0x25d) = (char)*(xunknown2 *)(iVar10 + 0x13dbc);
  *(char *)(param_2 + 0x25e) = (char)*(xunknown2 *)(iVar10 + 0x13dbe);
  *(char *)(param_2 + 0x25f) = (char)*(xunknown2 *)(iVar10 + 0x13dc0);
  *(xunknown2 *)(param_2 + 0x260) = *(xunknown2 *)(iVar10 + 0x13dc2);
  *(xunknown2 *)(param_2 + 0x262) = *(xunknown2 *)(iVar10 + 0x13dc4);
  *(xunknown2 *)(param_2 + 0x264) = *(xunknown2 *)(iVar10 + 0x13dc6);
  *(xunknown2 *)(param_2 + 0x266) = *(xunknown2 *)(iVar10 + 0x13dc8);
  *(xunknown2 *)(param_2 + 0x268) = *(xunknown2 *)(iVar10 + 0x13dca);
  *(xunknown2 *)(param_2 + 0x26a) = *(xunknown2 *)(iVar10 + 0x13dcc);
  xVar2 = *(xunknown2 *)(iVar10 + 0x13dce);
  *(xunknown2 *)(param_2 + 0x272) = *(xunknown2 *)(iVar10 + 0x13dd0);
  *(xunknown2 *)(param_2 + 0x274) = *(xunknown2 *)(iVar10 + 0x13dd2);
  *(xunknown2 *)(param_2 + 0x276) = *(xunknown2 *)(iVar10 + 0x13dd4);
  *(xunknown2 *)(param_2 + 0x278) = *(xunknown2 *)(iVar10 + 0x13dd6);
  *(xunknown2 *)(param_2 + 0x27a) = *(xunknown2 *)(iVar10 + 0x13dd8);
  *(xunknown2 *)(param_2 + 0x27c) = *(xunknown2 *)(iVar10 + 0x13dda);
  *(xunknown2 *)(param_2 + 0x27e) = *(xunknown2 *)(iVar10 + 0x13ddc);
  *(xunknown2 *)(param_2 + 0x280) = *(xunknown2 *)(iVar10 + 0x13dde);
  *(xunknown2 *)(param_2 + 0x282) = *(xunknown2 *)(iVar10 + 0x13de0);
  *(xunknown2 *)(param_2 + 0x284) = *(xunknown2 *)(iVar10 + 0x13de2);
  func_0x00011d235c00(param_2 + 0x228,xVar8,xVar2);
code_r0x00011d237f68:
  if (puStack_58 == (uint2 *)0x0) {
    pxVar6 = (xunknown2 *)(param_2 + 0xf8);
    uVar5 = (uint8)uStack_40;
    uVar1 = (uint8)uStack_3c;
    puVar11 = puStack_38;
    puVar7 = puStack_30;
    do {
      xVar8 = (xunknown2)(*puVar7 * uVar1 + uVar5 * *puVar11 + 0x40000000 >> 0x1f);
      *pxVar6 = xVar8;
      pxVar6[4] = xVar8;
      xVar8 = (xunknown2)(puVar7[4] * uVar1 + uVar5 * puVar11[4] + 0x40000000 >> 0x1f);
      pxVar6[8] = xVar8;
      pxVar6[0xc] = xVar8;
      xVar8 = (xunknown2)(puVar7[0x1f] * uVar1 + uVar5 * puVar11[0x1f] + 0x40000000 >> 0x1f);
      pxVar6[0x1c] = xVar8;
      pxVar6[0x20] = xVar8;
      xVar8 = (xunknown2)(puVar7[0x23] * uVar1 + uVar5 * puVar11[0x23] + 0x40000000 >> 0x1f);
      pxVar6[0x24] = xVar8;
      pxVar6[0x28] = xVar8;
      puVar11 = puVar11 + 1;
      puVar7 = puVar7 + 1;
      pxVar6 = pxVar6 + 1;
    } while (puStack_38 + 4 != puVar11);
    *(int2 *)(param_2 + 0x118) = (int2)(puStack_30[8] * uVar1 + uVar5 * puStack_38[8] + 0x40000000 >> 0x1f);
    *(int2 *)(param_2 + 0x11a) = (int2)(puStack_30[9] * uVar1 + uVar5 * puStack_38[9] + 0x40000000 >> 0x1f);
    *(int2 *)(param_2 + 0x150) = (int2)(puStack_30[0x27] * uVar1 + uVar5 * puStack_38[0x27] + 0x40000000 >> 0x1f);
    *(int2 *)(param_2 + 0x152) = (int2)(puStack_30[0x28] * uVar1 + uVar5 * puStack_38[0x28] + 0x40000000 >> 0x1f);
  }
  else {
    pxVar6 = (xunknown2 *)(param_2 + 0xf8);
    puVar11 = puStack_58;
    puVar7 = puStack_50;
    do {
      xVar8 = (xunknown2)
              ((uint8)*puVar7 * (uint8)xStack_60._4_4_ + (xStack_60 & 0xffffffff) * (uint8)*puVar11 + 0x40000000 >>
              0x1f);
      *pxVar6 = xVar8;
      pxVar6[4] = xVar8;
      xVar8 = (xunknown2)
              ((uint8)puVar7[4] * (uint8)xStack_60._4_4_ + (xStack_60 & 0xffffffff) * (uint8)puVar11[4] + 0x40000000
              >> 0x1f);
      pxVar6[8] = xVar8;
      pxVar6[0xc] = xVar8;
      xVar8 = (xunknown2)
              ((uint8)puVar7[10] * (uint8)xStack_60._4_4_ + (xStack_60 & 0xffffffff) * (uint8)puVar11[10] + 0x40000000
              >> 0x1f);
      pxVar6[0x1c] = xVar8;
      pxVar6[0x20] = xVar8;
      xVar8 = (xunknown2)
              ((uint8)puVar7[0xe] * (uint8)xStack_60._4_4_ + (xStack_60 & 0xffffffff) * (uint8)puVar11[0xe] +
               0x40000000 >> 0x1f);
      pxVar6[0x24] = xVar8;
      pxVar6[0x28] = xVar8;
      puVar11 = puVar11 + 1;
      puVar7 = puVar7 + 1;
      pxVar6 = pxVar6 + 1;
    } while (puVar11 != puStack_58 + 4);
    *(int2 *)(param_2 + 0x118) =
         (int2)((uint8)puStack_50[8] * (uint8)xStack_60._4_4_ + (xStack_60 & 0xffffffff) * (uint8)puStack_58[8] +
                0x40000000 >> 0x1f);
    *(int2 *)(param_2 + 0x11a) =
         (int2)((uint8)puStack_50[9] * (uint8)xStack_60._4_4_ + (xStack_60 & 0xffffffff) * (uint8)puStack_58[9] +
                0x40000000 >> 0x1f);
    *(int2 *)(param_2 + 0x150) =
         (int2)((uint8)puStack_50[0x12] * (uint8)xStack_60._4_4_ + (xStack_60 & 0xffffffff) * (uint8)puStack_58[0x12]
                + 0x40000000 >> 0x1f);
    *(int2 *)(param_2 + 0x152) =
         (int2)((uint8)puStack_50[0x13] * (uint8)xStack_60._4_4_ + (xStack_60 & 0xffffffff) * (uint8)puStack_58[0x13]
                + 0x40000000 >> 0x1f);
  }
  if (((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) || (*(char *)(param_1 + 9) == '\0')) {
    if (*(char *)(param_1 + 0x28) != '\0') {
      func_0x00011d2629b0(xRam000000011d238c80,3,*(xunknown2 *)(param_1 + 0x1fa),&uStack_40);
      pxVar6 = (xunknown2 *)(param_2 + 0x108);
      iVar10 = 0;
      do {
        xVar8 = (xunknown2)
                ((uint8)*(uint2 *)((int8)puStack_30 + iVar10) * (uint8)uStack_3c +
                 (uint8)uStack_40 * (uint8)*(uint2 *)((int8)puStack_38 + iVar10) + 0x40000000 >> 0x1f);
        *pxVar6 = xVar8;
        pxVar6[4] = xVar8;
        pxVar6 = pxVar6 + 1;
        iVar10 = iVar10 + 2;
      } while (iVar10 != 8);
    }
  }
  else {
    iVar12 = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xe71e) << 6;
    pxVar6 = (xunknown2 *)(param_2 + 0x108);
    do {
      uVar5 = (int8)iVar12 * (int8)(int4)(uint4)(uint2)pxVar6[4] + 0x8000U >> 0x10;
      if (0x3fe < uVar5) {
        uVar5 = 0x3ff;
      }
      *pxVar6 = (int2)uVar5;
      uVar5 = (int8)iVar12 * (int8)(int4)(uint4)(uint2)pxVar6[0x20] + 0x8000U >> 0x10;
      if (0x3fe < uVar5) {
        uVar5 = 0x3ff;
      }
      pxVar6[0x1c] = (int2)uVar5;
      pxVar6 = pxVar6 + 1;
    } while (pxVar6 != (xunknown2 *)(param_2 + 0x110));
  }
  *(xunknown1 *)(param_2 + 8) = 0;
  *(xunknown2 *)(param_2 + 0x1a6) = 0;
  *(xunknown2 *)(param_2 + 0x1a8) = 0;
  *(xunknown2 *)(param_2 + 0x1aa) = 0;
  *(xunknown2 *)(param_2 + 0x1ac) = 0;
  *(xunknown2 *)(param_2 + 0x1ae) = 0;
  *(xunknown2 *)(param_2 + 0x1b0) = 0;
  *(xunknown2 *)(param_2 + 0x1b2) = 0;
  *(xunknown2 *)(param_2 + 0x1b4) = 0;
  *(xunknown2 *)(param_2 + 0x1b6) = 0;
  *(xunknown2 *)(param_2 + 0x1b8) = 0;
  *(xunknown2 *)(param_2 + 0x1ba) = 0;
  *(xunknown2 *)(param_2 + 0x1bc) = 0;
  *(xunknown2 *)(param_2 + 0x19c) = 0xfe00;
  *(xunknown2 *)(param_2 + 0x19e) = 0xfe00;
  *(xunknown2 *)(param_2 + 0x1a0) = 0xfe00;
  *(xunknown2 *)(param_2 + 0x1a2) = 0xfe00;
  *(xunknown2 *)(param_2 + 0x1a4) = 0xfe00;
  *(xunknown2 *)(param_2 + 0x1c8) = 0;
  *(xunknown2 *)(param_2 + 0x1ca) = 0;
  *(xunknown2 *)(param_2 + 0x1cc) = 0;
  *(xunknown2 *)(param_2 + 0x1ce) = 0;
  *(xunknown2 *)(param_2 + 0x1d0) = 0;
  *(xunknown2 *)(param_2 + 0x1d2) = 0;
  *(xunknown2 *)(param_2 + 0x1d4) = 0;
  *(xunknown2 *)(param_2 + 0x1d6) = 0;
  *(xunknown2 *)(param_2 + 0x1d8) = 0;
  *(xunknown2 *)(param_2 + 0x1da) = 0;
  *(xunknown2 *)(param_2 + 0x1dc) = 0;
  *(xunknown2 *)(param_2 + 0x1de) = 0;
  *(xunknown2 *)(param_2 + 0x1be) = 0xfe00;
  *(xunknown4 *)(param_2 + 0x198) = 0;
  *(xunknown2 *)(param_2 + 0x1c0) = 0xfe00;
  *(xunknown2 *)(param_2 + 0x1c2) = 0xfe00;
  *(xunknown2 *)(param_2 + 0x1c4) = 0xfe00;
  *(xunknown2 *)(param_2 + 0x1c6) = 0xfe00;
  func_0x00011ca370a4(param_2 + 0x1e0,param_2 + 0x198,0x48);
  func_0x00011ca3625c(param_2 + 0x286,0,0x400);
  return;
}
