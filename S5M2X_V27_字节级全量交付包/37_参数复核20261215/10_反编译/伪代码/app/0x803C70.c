
void F_803C70(void)

{
  uint8 uVar1;
  xunknown2 xVar2;
  uint2 uVar3;
  int2 iVar4;
  uint8 uVar5;
  xunknown2 *pxVar6;
  uint2 *puVar7;
  int8 iVar8;
  xunknown2 xVar9;
  uint4 uVar10;
  uint2 *puVar11;
  int8 unaff_x19;
  int4 iVar12;
  int8 unaff_x20;
  int8 unaff_x21;
  int8 unaff_x23;
  int8 unaff_x24;
  int8 iVar13;
  int8 unaff_x25;
  xunknown4 *unaff_x27;
  xunknown8 xStack0000000000000000;
  uint2 uStack0000000000000008;
  uint2 uStack000000000000000a;
  uint2 uStack000000000000000c;
  xunknown2 xStack000000000000000e;
  xunknown8 xStack0000000000000010;
  uint2 *in_stack_00000018;
  uint2 *in_stack_00000020;
  xunknown8 in_stack_00000028;
  xunknown8 xStack0000000000000030;
  uint2 *in_stack_00000038;
  uint2 *in_stack_00000040;
  xunknown8 xStack0000000000000050;
  xunknown2 xStack0000000000000058;
  xunknown2 xStack000000000000005a;
  xunknown2 xStack000000000000005c;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  iVar8 = unaff_x20 + unaff_x25 * 0x9a00;
  *(xunknown1 *)(iVar8 + 0x6638) = 1;
  *(xunknown4 *)(iVar8 + 0x663c) = *unaff_x27;
  func_0x00011d230ba0();
  uVar10 = *(uint4 *)(unaff_x19 + 0xab4);
  if ((uVar10 >> 0x15 & 1) != 0) {
    iVar8 = *(int8 *)(unaff_x23 + 0xfc8) + unaff_x25 * 0x9a00;
    *(xunknown1 *)(iVar8 + 0x6754) = 1;
    *(xunknown4 *)(iVar8 + 0x6758) = **(xunknown4 **)(unaff_x24 + 0xfd8);
    func_0x00011d262330();
    uVar10 = *(uint4 *)(unaff_x19 + 0xab4);
  }
  xStack_20 = xStack0000000000000010;
  xStack_18 = in_stack_00000018;
  xStack_10 = in_stack_00000020;
  if ((uVar10 >> 0x16 & 1) != 0) {
    iVar8 = *(int8 *)(unaff_x23 + 0xfc8) + unaff_x25 * 0x9a00;
    *(xunknown1 *)(iVar8 + 0x6898) = 1;
    *(xunknown4 *)(iVar8 + 0x689c) = **(xunknown4 **)(unaff_x24 + 0xfd8);
    func_0x00011d260ac0();
    uVar10 = *(uint4 *)(unaff_x19 + 0xab4);
    xStack_20 = xStack0000000000000010;
    xStack_18 = in_stack_00000018;
    xStack_10 = in_stack_00000020;
  }
  if ((uVar10 >> 0x17 & 1) == 0) {
    return;
  }
  iVar8 = *(int8 *)(unaff_x23 + 0xfc8);
  iVar13 = iVar8 + unaff_x25 * 0x9a00;
  *(xunknown1 *)(iVar13 + 0x8ff8) = 1;
  iVar8 = iVar8 + unaff_x21 + 0x8ff8;
  *(xunknown4 *)(iVar13 + 0x8ffc) = **(xunknown4 **)(unaff_x24 + 0xfd8);
  xStack_8 = CONCAT26(xStack0000000000000050._6_2_,
                      CONCAT24(xStack0000000000000050._4_2_,
                               CONCAT22(xStack0000000000000050._2_2_,(xunknown2)xStack0000000000000050)));
  xStack_30 = CONCAT26(xStack0000000000000000._6_2_,
                       CONCAT24(xStack0000000000000000._4_2_,
                                CONCAT22(xStack0000000000000000._2_2_,(xunknown2)xStack0000000000000000)));
  xStack_28 = CONCAT26(xStack000000000000000e,
                       CONCAT24(uStack000000000000000c,CONCAT22(uStack000000000000000a,uStack0000000000000008)));
  xStack0000000000000010 = 0;
  in_stack_00000018 = (uint2 *)0x0;
  in_stack_00000020 = (uint2 *)0x0;
  in_stack_00000028 = 0;
  iVar12 = (int4)*(int2 *)(unaff_x19 + 0x1fa);
  if ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) {
    func_0x00011d2629b0(xRam000000011d238b98,9,iVar12,&xStack0000000000000030);
    *(xunknown4 *)(iVar8 + 0xec) = 1;
    *(int2 *)(iVar8 + 0x168) =
         (int2)((uint8)in_stack_00000040[0x3e] * (uint8)xStack0000000000000030._4_4_ +
                (uint8)(uint4)xStack0000000000000030 * (uint8)in_stack_00000038[0x3e] + 0x40000000 >> 0x1f);
    *(uint4 *)(iVar8 + 0x16c) =
         (uint4)((uint8)in_stack_00000040[0x3f] * (uint8)xStack0000000000000030._4_4_ +
                 (uint8)(uint4)xStack0000000000000030 * (uint8)in_stack_00000038[0x3f] + 0x40000000 >> 0x1f) & 0xffff;
    *(uint4 *)(iVar8 + 0x688) =
         (uint4)((uint8)in_stack_00000040[0x40] * (uint8)xStack0000000000000030._4_4_ +
                 (uint8)(uint4)xStack0000000000000030 * (uint8)in_stack_00000038[0x40] + 0x40000000 >> 0x1f) & 0xffff;
    iVar13 = iRam000000011d238ba0;
    *(xunknown2 *)(iVar8 + 0x174) = *(xunknown2 *)(iRam000000011d238ba0 + 0x17330);
    *(uint4 *)(iVar8 + 0xf0) = (uint4)*(uint2 *)(iVar13 + 0x172dc);
    *(uint4 *)(iVar8 + 0x11c) = (uint4)*(uint2 *)(iVar13 + 0x172e0);
    *(uint4 *)(iVar8 + 0x154) = (uint4)*(uint2 *)(iVar13 + 0x17308);
    *(uint4 *)(iVar8 + 0x170) = (uint4)*(uint2 *)(iVar13 + 0x1732e);
    *(uint4 *)(iVar8 + 0x178) = (uint4)*(uint2 *)(iVar13 + 0x17332);
    *(uint4 *)(iVar8 + 0x17c) = (uint4)*(uint2 *)(iVar13 + 0x17334);
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      *(uint4 *)(iVar8 + 0xf4) = (uint4)*(uint2 *)(iVar13 + 0x172de);
      *(uint4 *)(iVar8 + 300) = (uint4)*(uint2 *)(iVar13 + 0x17306);
      *(uint4 *)(iVar8 + 0x164) = (uint4)*(uint2 *)(iVar13 + 0x1734e);
    }
    else {
      *(uint4 *)(iVar8 + 0xf4) = (uint4)*(uint2 *)(iVar13 + 0x17350);
      *(uint4 *)(iVar8 + 300) = (uint4)*(uint2 *)(iVar13 + 0x17352);
      *(uint4 *)(iVar8 + 0x164) = (uint4)*(uint2 *)(iVar13 + 0x17354);
    }
    func_0x00011d235730(xRam000000011d238bb0,xRam000000011d238ba8,&xStack0000000000000030,iVar8);
    iVar13 = iRam000000011d238ba0;
    xStack0000000000000050._0_2_ = 0;
    xStack0000000000000050._2_2_ = *(xunknown2 *)(iRam000000011d238ba0 + 0x17344);
    xStack0000000000000050._4_2_ = *(xunknown2 *)(iRam000000011d238ba0 + 0x17346);
    xStack0000000000000050._6_2_ = *(xunknown2 *)(iRam000000011d238ba0 + 0x17348);
    xStack0000000000000058 = *(xunknown2 *)(iRam000000011d238ba0 + 0x1734a);
    xStack000000000000005a = *(xunknown2 *)(iRam000000011d238ba0 + 0x1734c);
    xStack000000000000005c = 0x3ff;
    func_0x00011d2353e0(&xStack0000000000000050,xRam000000011d238bb8,iVar8 + 0xce);
    iVar4 = *(int2 *)(unaff_x19 + 0x1fa);
    *(xunknown4 *)(iVar8 + 0x180) = 1;
    func_0x00011d2629b0(xRam000000011d238bc0,9,(int8)iVar4,&xStack0000000000000050);
    func_0x00011d235800(xRam000000011d238bc8,&xStack0000000000000050,iVar8);
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      xVar9 = *(xunknown2 *)(iVar13 + 0x17880);
    }
    else {
      xVar9 = *(xunknown2 *)(iVar13 + 0x178e4);
    }
    *(xunknown2 *)(iVar8 + 0x228) = xVar9;
    iVar13 = iRam000000011d238ba0;
    *(xunknown2 *)(iVar8 + 0x22a) = *(xunknown2 *)(iRam000000011d238ba0 + 0x17882);
    *(xunknown2 *)(iVar8 + 0x22c) = *(xunknown2 *)(iVar13 + 0x17884);
    *(xunknown2 *)(iVar8 + 0x22e) = *(xunknown2 *)(iVar13 + 0x17886);
    *(xunknown2 *)(iVar8 + 0x230) = *(xunknown2 *)(iVar13 + 0x17888);
    *(xunknown2 *)(iVar8 + 0x232) = *(xunknown2 *)(iVar13 + 0x1788a);
    *(xunknown2 *)(iVar8 + 0x234) = *(xunknown2 *)(iVar13 + 0x1788c);
    *(xunknown2 *)(iVar8 + 0x236) = *(xunknown2 *)(iVar13 + 0x1788e);
    *(char *)(iVar8 + 0x238) = (char)*(xunknown2 *)(iVar13 + 0x17890);
    *(char *)(iVar8 + 0x239) = (char)*(xunknown2 *)(iVar13 + 0x17892);
    *(char *)(iVar8 + 0x23a) = (char)*(xunknown2 *)(iVar13 + 0x17894);
    *(char *)(iVar8 + 0x23b) = (char)*(xunknown2 *)(iVar13 + 0x17896);
    *(char *)(iVar8 + 0x23c) = (char)*(xunknown2 *)(iVar13 + 0x17898);
    *(char *)(iVar8 + 0x23d) = (char)*(xunknown2 *)(iVar13 + 0x1789a);
    *(char *)(iVar8 + 0x23e) = (char)*(xunknown2 *)(iVar13 + 0x1789c);
    *(char *)(iVar8 + 0x23f) = (char)*(xunknown2 *)(iVar13 + 0x1789e);
    xVar9 = *(xunknown2 *)(iVar13 + 0x178a0);
    *(xunknown2 *)(iVar8 + 0x246) = *(xunknown2 *)(iVar13 + 0x178a2);
    *(xunknown2 *)(iVar8 + 0x248) = *(xunknown2 *)(iVar13 + 0x178a4);
    *(xunknown2 *)(iVar8 + 0x24a) = *(xunknown2 *)(iVar13 + 0x178a6);
    *(xunknown2 *)(iVar8 + 0x24c) = *(xunknown2 *)(iVar13 + 0x178a8);
    *(xunknown2 *)(iVar8 + 0x24e) = *(xunknown2 *)(iVar13 + 0x178aa);
    *(xunknown2 *)(iVar8 + 0x250) = *(xunknown2 *)(iVar13 + 0x178ac);
    *(xunknown2 *)(iVar8 + 0x252) = *(xunknown2 *)(iVar13 + 0x178ae);
    *(xunknown2 *)(iVar8 + 0x254) = *(xunknown2 *)(iVar13 + 0x178b0);
    *(xunknown2 *)(iVar8 + 0x256) = *(xunknown2 *)(iVar13 + 0x178b2);
    *(xunknown2 *)(iVar8 + 600) = *(xunknown2 *)(iVar13 + 0x178b4);
    *(char *)(iVar8 + 0x25a) = (char)*(xunknown2 *)(iVar13 + 0x178b6);
    *(char *)(iVar8 + 0x25b) = (char)*(xunknown2 *)(iVar13 + 0x178b8);
    *(char *)(iVar8 + 0x25c) = (char)*(xunknown2 *)(iVar13 + 0x178ba);
    *(char *)(iVar8 + 0x25d) = (char)*(xunknown2 *)(iVar13 + 0x178bc);
    *(char *)(iVar8 + 0x25e) = (char)*(xunknown2 *)(iVar13 + 0x178be);
    *(char *)(iVar8 + 0x25f) = (char)*(xunknown2 *)(iVar13 + 0x178c0);
    *(xunknown2 *)(iVar8 + 0x260) = *(xunknown2 *)(iVar13 + 0x178c2);
    *(xunknown2 *)(iVar8 + 0x262) = *(xunknown2 *)(iVar13 + 0x178c4);
    *(xunknown2 *)(iVar8 + 0x264) = *(xunknown2 *)(iVar13 + 0x178c6);
    *(xunknown2 *)(iVar8 + 0x266) = *(xunknown2 *)(iVar13 + 0x178c8);
    *(xunknown2 *)(iVar8 + 0x268) = *(xunknown2 *)(iVar13 + 0x178ca);
    *(xunknown2 *)(iVar8 + 0x26a) = *(xunknown2 *)(iVar13 + 0x178cc);
    xVar2 = *(xunknown2 *)(iVar13 + 0x178ce);
    *(xunknown2 *)(iVar8 + 0x272) = *(xunknown2 *)(iVar13 + 0x178d0);
    *(xunknown2 *)(iVar8 + 0x274) = *(xunknown2 *)(iVar13 + 0x178d2);
    *(xunknown2 *)(iVar8 + 0x276) = *(xunknown2 *)(iVar13 + 0x178d4);
    *(xunknown2 *)(iVar8 + 0x278) = *(xunknown2 *)(iVar13 + 0x178d6);
    *(xunknown2 *)(iVar8 + 0x27a) = *(xunknown2 *)(iVar13 + 0x178d8);
    *(xunknown2 *)(iVar8 + 0x27c) = *(xunknown2 *)(iVar13 + 0x178da);
    *(xunknown2 *)(iVar8 + 0x27e) = *(xunknown2 *)(iVar13 + 0x178dc);
    *(xunknown2 *)(iVar8 + 0x280) = *(xunknown2 *)(iVar13 + 0x178de);
    *(xunknown2 *)(iVar8 + 0x282) = *(xunknown2 *)(iVar13 + 0x178e0);
    *(xunknown2 *)(iVar8 + 0x284) = *(xunknown2 *)(iVar13 + 0x178e2);
    func_0x00011d235c00(iVar8 + 0x228,xVar9,xVar2);
    goto code_r0x00011d237f68;
  }
  if (*(char *)(unaff_x19 + 9) == '\0') {
    func_0x00011d2629b0(xRam000000011d238bd8,7,iVar12,&xStack0000000000000030);
    puVar11 = puRam000000011d238b00;
  }
  else {
    func_0x00011d2629b0(xRam000000011d238bd0,7,iVar12,&xStack0000000000000030);
    puVar11 = puRam000000011d238af8;
  }
  uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
  if (uVar10 == 0xc) {
    if (*(char *)(unaff_x19 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238bf8,7,iVar12,&xStack0000000000000010);
      uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar7 = puRam000000011d238b20;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238bf0,7,iVar12,&xStack0000000000000010);
      uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar7 = puRam000000011d238b18;
    }
  }
  else if (uVar10 < 0xd) {
    if (uVar10 == 9) {
code_r0x00011d238508:
      puVar7 = (uint2 *)0x0;
    }
    else if (uVar10 < 10) {
      if (uVar10 == 6) goto code_r0x00011d238508;
code_r0x00011d23893c:
      if (*(char *)(unaff_x19 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c68,7,iVar12,&xStack0000000000000010);
        uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar7 = puRam000000011d238b90;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c60,7,iVar12,&xStack0000000000000010);
        uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar7 = puRam000000011d238b88;
      }
    }
    else if (uVar10 == 10) {
      if (*(char *)(unaff_x19 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c58,7,iVar12,&xStack0000000000000010);
        uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar7 = puRam000000011d238b80;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c50,7,iVar12,&xStack0000000000000010);
        uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar7 = puRam000000011d238b78;
      }
    }
    else {
      if (uVar10 != 0xb) goto code_r0x00011d23893c;
      if (*(char *)(unaff_x19 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238be8,7,iVar12,&xStack0000000000000010);
        uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar7 = puRam000000011d238b10;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238be0,7,iVar12,&xStack0000000000000010);
        uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar7 = puRam000000011d238b08;
      }
    }
  }
  else if (uVar10 == 0xf) {
    if (*(char *)(unaff_x19 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238c28,7,iVar12,&xStack0000000000000010);
      uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar7 = puRam000000011d238b50;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c20,7,iVar12,&xStack0000000000000010);
      uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar7 = puRam000000011d238b48;
    }
  }
  else if (uVar10 < 0x10) {
    if (uVar10 == 0xd) {
      if (*(char *)(unaff_x19 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c08,7,iVar12,&xStack0000000000000010);
        uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar7 = puRam000000011d238b30;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c00,7,iVar12,&xStack0000000000000010);
        uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar7 = puRam000000011d238b28;
      }
    }
    else {
      if (uVar10 != 0xe) goto code_r0x00011d23893c;
      if (*(char *)(unaff_x19 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c18,7,iVar12,&xStack0000000000000010);
        uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar7 = puRam000000011d238b40;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c10,7,iVar12,&xStack0000000000000010);
        uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar7 = puRam000000011d238b38;
      }
    }
  }
  else if (uVar10 == 0x10) {
    if (*(char *)(unaff_x19 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238c38,7,iVar12,&xStack0000000000000010);
      uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar7 = puRam000000011d238b60;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c30,7,iVar12,&xStack0000000000000010);
      uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar7 = puRam000000011d238b58;
    }
  }
  else {
    if (uVar10 != 0x11) goto code_r0x00011d23893c;
    if (*(char *)(unaff_x19 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238c48,7,iVar12,&xStack0000000000000010);
      uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar7 = puRam000000011d238b70;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c40,7,iVar12,&xStack0000000000000010);
      uVar10 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar7 = puRam000000011d238b68;
    }
  }
  if (uVar10 - 1 < 5) {
    *(uint4 *)(iVar8 + 0xec) = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xd7d0);
    if (puVar7 != (uint2 *)0x0) goto code_r0x00011d238534;
code_r0x00011d23887c:
    *(uint4 *)(iVar8 + 0xf0) = (uint4)*puVar11;
    *(uint4 *)(iVar8 + 0xf4) = (uint4)puVar11[1];
    *(uint4 *)(iVar8 + 0x11c) = (uint4)puVar11[2];
    *(uint4 *)(iVar8 + 300) = (uint4)puVar11[0x15];
    *(uint4 *)(iVar8 + 0x154) = (uint4)puVar11[0x16];
    *(uint4 *)(iVar8 + 0x170) = (uint4)puVar11[0x29];
    *(uint4 *)(iVar8 + 0x178) = (uint4)puVar11[0x2a];
    *(uint4 *)(iVar8 + 0x17c) = (uint4)puVar11[0x2b];
    *(uint4 *)(iVar8 + 0x164) = (uint4)puVar11[0x31];
    *(uint2 *)(iVar8 + 0x168) = puVar11[0x32];
    *(uint4 *)(iVar8 + 0x16c) = (uint4)puVar11[0x33];
    if (in_stack_00000018 == (uint2 *)0x0) goto code_r0x00011d2388dc;
code_r0x00011d238594:
    xVar9 = (xunknown2)
            ((uint8)in_stack_00000020[0x14] * (xStack0000000000000010 >> 0x20) +
             (xStack0000000000000010 & 0xffffffff) * (uint8)in_stack_00000018[0x14] + 0x40000000 >> 0x1f);
  }
  else {
    *(uint4 *)(iVar8 + 0xec) = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xd6b6);
    if (puVar7 == (uint2 *)0x0) goto code_r0x00011d23887c;
code_r0x00011d238534:
    *(uint4 *)(iVar8 + 0xf0) = (uint4)*puVar7;
    *(uint4 *)(iVar8 + 0xf4) = (uint4)puVar7[1];
    *(uint4 *)(iVar8 + 0x11c) = (uint4)puVar7[2];
    *(uint4 *)(iVar8 + 300) = (uint4)puVar7[3];
    *(uint4 *)(iVar8 + 0x154) = (uint4)puVar7[4];
    *(uint4 *)(iVar8 + 0x170) = (uint4)puVar7[5];
    *(uint4 *)(iVar8 + 0x178) = (uint4)puVar7[6];
    *(uint4 *)(iVar8 + 0x17c) = (uint4)puVar7[7];
    *(uint4 *)(iVar8 + 0x164) = (uint4)puVar7[8];
    *(uint2 *)(iVar8 + 0x168) = puVar7[9];
    *(uint4 *)(iVar8 + 0x16c) = (uint4)puVar7[10];
    if (in_stack_00000018 != (uint2 *)0x0) goto code_r0x00011d238594;
code_r0x00011d2388dc:
    xVar9 = (xunknown2)
            ((uint8)in_stack_00000040[0x3e] * (uint8)xStack0000000000000030._4_4_ +
             (uint8)(uint4)xStack0000000000000030 * (uint8)in_stack_00000038[0x3e] + 0x40000000 >> 0x1f);
  }
  *(xunknown2 *)(iVar8 + 0x174) = xVar9;
  *(xunknown4 *)(iVar8 + 0x688) = 0;
  func_0x00011d235730(puVar11 + 1,puVar11 + 0x15,&xStack0000000000000030,iVar8);
  xStack0000000000000000._2_2_ = 0;
  xStack0000000000000000._4_2_ = puVar11[0x2c];
  xStack0000000000000000._6_2_ = puVar11[0x2d];
  uStack0000000000000008 = puVar11[0x2e];
  uStack000000000000000a = puVar11[0x2f];
  uStack000000000000000c = puVar11[0x30];
  xStack000000000000000e = 0x3ff;
  iVar13 = 0x7e;
  do {
    *(int2 *)((int8)&xStack_30 + iVar13 + 2) =
         (int2)((uint8)*(uint2 *)((int8)in_stack_00000040 + iVar13) * (uint8)xStack0000000000000030._4_4_ +
                (uint8)(uint4)xStack0000000000000030 * (uint8)*(uint2 *)((int8)in_stack_00000038 + iVar13) +
                0x40000000 >> 0x1f);
    iVar13 = iVar13 + 2;
  } while (iVar13 != 0x8c);
  func_0x00011d2353e0((int8)&xStack0000000000000000 + 2,&xStack0000000000000050,iVar8 + 0xce);
  iVar4 = *(int2 *)(unaff_x19 + 0x1fa);
  if (*(int4 *)(unaff_x19 + 0xa74) - 1U < 5) {
    uVar3 = *(uint2 *)(iRam000000011d238ba0 + 0x12c1e);
  }
  else {
    uVar3 = *(uint2 *)(iRam000000011d238ba0 + 0x12c02);
  }
  *(uint4 *)(iVar8 + 0x180) = (uint4)uVar3;
  func_0x00011d2629b0(xRam000000011d238c70,7,(int8)iVar4,&xStack0000000000000050);
  func_0x00011d235800(xRam000000011d238c78,&xStack0000000000000050,iVar8);
  if (*(char *)(unaff_x19 + 9) == '\0') {
    if ((*(int4 *)(unaff_x19 + 0xa74) - 1U < 5) && (*(char *)(unaff_x19 + 10) == '\0')) {
      *(xunknown2 *)(iVar8 + 0x228) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13de6);
    }
    else {
      *(xunknown2 *)(iVar8 + 0x228) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13d80);
    }
  }
  else {
    *(xunknown2 *)(iVar8 + 0x228) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13de4);
  }
  iVar13 = iRam000000011d238ba0;
  *(xunknown2 *)(iVar8 + 0x22a) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13d82);
  *(xunknown2 *)(iVar8 + 0x22c) = *(xunknown2 *)(iVar13 + 0x13d84);
  *(xunknown2 *)(iVar8 + 0x22e) = *(xunknown2 *)(iVar13 + 0x13d86);
  *(xunknown2 *)(iVar8 + 0x230) = *(xunknown2 *)(iVar13 + 0x13d88);
  *(xunknown2 *)(iVar8 + 0x232) = *(xunknown2 *)(iVar13 + 0x13d8a);
  *(xunknown2 *)(iVar8 + 0x234) = *(xunknown2 *)(iVar13 + 0x13d8c);
  *(xunknown2 *)(iVar8 + 0x236) = *(xunknown2 *)(iVar13 + 0x13d8e);
  *(char *)(iVar8 + 0x238) = (char)*(xunknown2 *)(iVar13 + 0x13d90);
  *(char *)(iVar8 + 0x239) = (char)*(xunknown2 *)(iVar13 + 0x13d92);
  *(char *)(iVar8 + 0x23a) = (char)*(xunknown2 *)(iVar13 + 0x13d94);
  *(char *)(iVar8 + 0x23b) = (char)*(xunknown2 *)(iVar13 + 0x13d96);
  *(char *)(iVar8 + 0x23c) = (char)*(xunknown2 *)(iVar13 + 0x13d98);
  *(char *)(iVar8 + 0x23d) = (char)*(xunknown2 *)(iVar13 + 0x13d9a);
  *(char *)(iVar8 + 0x23e) = (char)*(xunknown2 *)(iVar13 + 0x13d9c);
  *(char *)(iVar8 + 0x23f) = (char)*(xunknown2 *)(iVar13 + 0x13d9e);
  xVar9 = *(xunknown2 *)(iVar13 + 0x13da0);
  *(xunknown2 *)(iVar8 + 0x246) = *(xunknown2 *)(iVar13 + 0x13da2);
  *(xunknown2 *)(iVar8 + 0x248) = *(xunknown2 *)(iVar13 + 0x13da4);
  *(xunknown2 *)(iVar8 + 0x24a) = *(xunknown2 *)(iVar13 + 0x13da6);
  *(xunknown2 *)(iVar8 + 0x24c) = *(xunknown2 *)(iVar13 + 0x13da8);
  *(xunknown2 *)(iVar8 + 0x24e) = *(xunknown2 *)(iVar13 + 0x13daa);
  *(xunknown2 *)(iVar8 + 0x250) = *(xunknown2 *)(iVar13 + 0x13dac);
  *(xunknown2 *)(iVar8 + 0x252) = *(xunknown2 *)(iVar13 + 0x13dae);
  *(xunknown2 *)(iVar8 + 0x254) = *(xunknown2 *)(iVar13 + 0x13db0);
  *(xunknown2 *)(iVar8 + 0x256) = *(xunknown2 *)(iVar13 + 0x13db2);
  *(xunknown2 *)(iVar8 + 600) = *(xunknown2 *)(iVar13 + 0x13db4);
  *(char *)(iVar8 + 0x25a) = (char)*(xunknown2 *)(iVar13 + 0x13db6);
  *(char *)(iVar8 + 0x25b) = (char)*(xunknown2 *)(iVar13 + 0x13db8);
  *(char *)(iVar8 + 0x25c) = (char)*(xunknown2 *)(iVar13 + 0x13dba);
  *(char *)(iVar8 + 0x25d) = (char)*(xunknown2 *)(iVar13 + 0x13dbc);
  *(char *)(iVar8 + 0x25e) = (char)*(xunknown2 *)(iVar13 + 0x13dbe);
  *(char *)(iVar8 + 0x25f) = (char)*(xunknown2 *)(iVar13 + 0x13dc0);
  *(xunknown2 *)(iVar8 + 0x260) = *(xunknown2 *)(iVar13 + 0x13dc2);
  *(xunknown2 *)(iVar8 + 0x262) = *(xunknown2 *)(iVar13 + 0x13dc4);
  *(xunknown2 *)(iVar8 + 0x264) = *(xunknown2 *)(iVar13 + 0x13dc6);
  *(xunknown2 *)(iVar8 + 0x266) = *(xunknown2 *)(iVar13 + 0x13dc8);
  *(xunknown2 *)(iVar8 + 0x268) = *(xunknown2 *)(iVar13 + 0x13dca);
  *(xunknown2 *)(iVar8 + 0x26a) = *(xunknown2 *)(iVar13 + 0x13dcc);
  xVar2 = *(xunknown2 *)(iVar13 + 0x13dce);
  *(xunknown2 *)(iVar8 + 0x272) = *(xunknown2 *)(iVar13 + 0x13dd0);
  *(xunknown2 *)(iVar8 + 0x274) = *(xunknown2 *)(iVar13 + 0x13dd2);
  *(xunknown2 *)(iVar8 + 0x276) = *(xunknown2 *)(iVar13 + 0x13dd4);
  *(xunknown2 *)(iVar8 + 0x278) = *(xunknown2 *)(iVar13 + 0x13dd6);
  *(xunknown2 *)(iVar8 + 0x27a) = *(xunknown2 *)(iVar13 + 0x13dd8);
  *(xunknown2 *)(iVar8 + 0x27c) = *(xunknown2 *)(iVar13 + 0x13dda);
  *(xunknown2 *)(iVar8 + 0x27e) = *(xunknown2 *)(iVar13 + 0x13ddc);
  *(xunknown2 *)(iVar8 + 0x280) = *(xunknown2 *)(iVar13 + 0x13dde);
  *(xunknown2 *)(iVar8 + 0x282) = *(xunknown2 *)(iVar13 + 0x13de0);
  *(xunknown2 *)(iVar8 + 0x284) = *(xunknown2 *)(iVar13 + 0x13de2);
  func_0x00011d235c00(iVar8 + 0x228,xVar9,xVar2);
code_r0x00011d237f68:
  if (in_stack_00000018 == (uint2 *)0x0) {
    pxVar6 = (xunknown2 *)(iVar8 + 0xf8);
    uVar5 = (uint8)(uint4)xStack0000000000000030;
    uVar1 = (uint8)xStack0000000000000030._4_4_;
    puVar11 = in_stack_00000038;
    puVar7 = in_stack_00000040;
    do {
      xVar9 = (xunknown2)(*puVar7 * uVar1 + uVar5 * *puVar11 + 0x40000000 >> 0x1f);
      *pxVar6 = xVar9;
      pxVar6[4] = xVar9;
      xVar9 = (xunknown2)(puVar7[4] * uVar1 + uVar5 * puVar11[4] + 0x40000000 >> 0x1f);
      pxVar6[8] = xVar9;
      pxVar6[0xc] = xVar9;
      xVar9 = (xunknown2)(puVar7[0x1f] * uVar1 + uVar5 * puVar11[0x1f] + 0x40000000 >> 0x1f);
      pxVar6[0x1c] = xVar9;
      pxVar6[0x20] = xVar9;
      xVar9 = (xunknown2)(puVar7[0x23] * uVar1 + uVar5 * puVar11[0x23] + 0x40000000 >> 0x1f);
      pxVar6[0x24] = xVar9;
      pxVar6[0x28] = xVar9;
      puVar11 = puVar11 + 1;
      puVar7 = puVar7 + 1;
      pxVar6 = pxVar6 + 1;
    } while (in_stack_00000038 + 4 != puVar11);
    *(int2 *)(iVar8 + 0x118) =
         (int2)(in_stack_00000040[8] * uVar1 + uVar5 * in_stack_00000038[8] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar8 + 0x11a) =
         (int2)(in_stack_00000040[9] * uVar1 + uVar5 * in_stack_00000038[9] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar8 + 0x150) =
         (int2)(in_stack_00000040[0x27] * uVar1 + uVar5 * in_stack_00000038[0x27] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar8 + 0x152) =
         (int2)(in_stack_00000040[0x28] * uVar1 + uVar5 * in_stack_00000038[0x28] + 0x40000000 >> 0x1f);
  }
  else {
    pxVar6 = (xunknown2 *)(iVar8 + 0xf8);
    puVar11 = in_stack_00000018;
    puVar7 = in_stack_00000020;
    do {
      xVar9 = (xunknown2)
              ((uint8)*puVar7 * (uint8)xStack0000000000000010._4_4_ +
               (xStack0000000000000010 & 0xffffffff) * (uint8)*puVar11 + 0x40000000 >> 0x1f);
      *pxVar6 = xVar9;
      pxVar6[4] = xVar9;
      xVar9 = (xunknown2)
              ((uint8)puVar7[4] * (uint8)xStack0000000000000010._4_4_ +
               (xStack0000000000000010 & 0xffffffff) * (uint8)puVar11[4] + 0x40000000 >> 0x1f);
      pxVar6[8] = xVar9;
      pxVar6[0xc] = xVar9;
      xVar9 = (xunknown2)
              ((uint8)puVar7[10] * (uint8)xStack0000000000000010._4_4_ +
               (xStack0000000000000010 & 0xffffffff) * (uint8)puVar11[10] + 0x40000000 >> 0x1f);
      pxVar6[0x1c] = xVar9;
      pxVar6[0x20] = xVar9;
      xVar9 = (xunknown2)
              ((uint8)puVar7[0xe] * (uint8)xStack0000000000000010._4_4_ +
               (xStack0000000000000010 & 0xffffffff) * (uint8)puVar11[0xe] + 0x40000000 >> 0x1f);
      pxVar6[0x24] = xVar9;
      pxVar6[0x28] = xVar9;
      puVar11 = puVar11 + 1;
      puVar7 = puVar7 + 1;
      pxVar6 = pxVar6 + 1;
    } while (puVar11 != in_stack_00000018 + 4);
    *(int2 *)(iVar8 + 0x118) =
         (int2)((uint8)in_stack_00000020[8] * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)in_stack_00000018[8] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar8 + 0x11a) =
         (int2)((uint8)in_stack_00000020[9] * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)in_stack_00000018[9] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar8 + 0x150) =
         (int2)((uint8)in_stack_00000020[0x12] * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)in_stack_00000018[0x12] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar8 + 0x152) =
         (int2)((uint8)in_stack_00000020[0x13] * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)in_stack_00000018[0x13] + 0x40000000 >> 0x1f);
  }
  if (((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) || (*(char *)(unaff_x19 + 9) == '\0')) {
    if (*(char *)(unaff_x19 + 0x28) != '\0') {
      func_0x00011d2629b0(xRam000000011d238c80,3,*(xunknown2 *)(unaff_x19 + 0x1fa),&xStack0000000000000030);
      pxVar6 = (xunknown2 *)(iVar8 + 0x108);
      iVar13 = 0;
      do {
        xVar9 = (xunknown2)
                ((uint8)*(uint2 *)((int8)in_stack_00000040 + iVar13) * (uint8)xStack0000000000000030._4_4_ +
                 (uint8)(uint4)xStack0000000000000030 * (uint8)*(uint2 *)((int8)in_stack_00000038 + iVar13) +
                 0x40000000 >> 0x1f);
        *pxVar6 = xVar9;
        pxVar6[4] = xVar9;
        pxVar6 = pxVar6 + 1;
        iVar13 = iVar13 + 2;
      } while (iVar13 != 8);
    }
  }
  else {
    iVar12 = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xe71e) << 6;
    pxVar6 = (xunknown2 *)(iVar8 + 0x108);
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
    } while (pxVar6 != (xunknown2 *)(iVar8 + 0x110));
  }
  *(xunknown1 *)(iVar8 + 8) = 0;
  *(xunknown2 *)(iVar8 + 0x1a6) = 0;
  *(xunknown2 *)(iVar8 + 0x1a8) = 0;
  *(xunknown2 *)(iVar8 + 0x1aa) = 0;
  *(xunknown2 *)(iVar8 + 0x1ac) = 0;
  *(xunknown2 *)(iVar8 + 0x1ae) = 0;
  *(xunknown2 *)(iVar8 + 0x1b0) = 0;
  *(xunknown2 *)(iVar8 + 0x1b2) = 0;
  *(xunknown2 *)(iVar8 + 0x1b4) = 0;
  *(xunknown2 *)(iVar8 + 0x1b6) = 0;
  *(xunknown2 *)(iVar8 + 0x1b8) = 0;
  *(xunknown2 *)(iVar8 + 0x1ba) = 0;
  *(xunknown2 *)(iVar8 + 0x1bc) = 0;
  *(xunknown2 *)(iVar8 + 0x19c) = 0xfe00;
  *(xunknown2 *)(iVar8 + 0x19e) = 0xfe00;
  *(xunknown2 *)(iVar8 + 0x1a0) = 0xfe00;
  *(xunknown2 *)(iVar8 + 0x1a2) = 0xfe00;
  *(xunknown2 *)(iVar8 + 0x1a4) = 0xfe00;
  *(xunknown2 *)(iVar8 + 0x1c8) = 0;
  *(xunknown2 *)(iVar8 + 0x1ca) = 0;
  *(xunknown2 *)(iVar8 + 0x1cc) = 0;
  *(xunknown2 *)(iVar8 + 0x1ce) = 0;
  *(xunknown2 *)(iVar8 + 0x1d0) = 0;
  *(xunknown2 *)(iVar8 + 0x1d2) = 0;
  *(xunknown2 *)(iVar8 + 0x1d4) = 0;
  *(xunknown2 *)(iVar8 + 0x1d6) = 0;
  *(xunknown2 *)(iVar8 + 0x1d8) = 0;
  *(xunknown2 *)(iVar8 + 0x1da) = 0;
  *(xunknown2 *)(iVar8 + 0x1dc) = 0;
  *(xunknown2 *)(iVar8 + 0x1de) = 0;
  *(xunknown2 *)(iVar8 + 0x1be) = 0xfe00;
  *(xunknown4 *)(iVar8 + 0x198) = 0;
  *(xunknown2 *)(iVar8 + 0x1c0) = 0xfe00;
  *(xunknown2 *)(iVar8 + 0x1c2) = 0xfe00;
  *(xunknown2 *)(iVar8 + 0x1c4) = 0xfe00;
  *(xunknown2 *)(iVar8 + 0x1c6) = 0xfe00;
  func_0x00011ca370a4(iVar8 + 0x1e0,iVar8 + 0x198,0x48);
  func_0x00011ca3625c(iVar8 + 0x286,0,0x400);
  return;
}
