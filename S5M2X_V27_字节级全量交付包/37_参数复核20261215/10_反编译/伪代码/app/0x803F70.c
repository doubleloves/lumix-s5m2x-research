
void F_803F70(void)

{
  uint8 uVar1;
  xunknown2 xVar2;
  uint2 uVar3;
  int2 iVar4;
  int8 iVar5;
  int4 *piVar6;
  uint8 uVar7;
  xunknown2 *pxVar8;
  uint2 *puVar9;
  xunknown2 xVar10;
  uint4 uVar11;
  int8 iVar12;
  int8 iVar13;
  uint2 *puVar14;
  int8 unaff_x19;
  int4 iVar15;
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
  
  piVar6 = piRam000000011d239fd8;
  iVar5 = iRam000000011d239fc8;
  iVar15 = *piRam000000011d239fd8;
  *(xunknown4 *)(iRam000000011d239fc8 + 0x9d9c04) = 0xdeadbeef;
  *piVar6 = iVar15 + 1;
  func_0x00011d23ec80();
  if ((*(uint4 *)(unaff_x19 + 0xab4) >> 0x10 & 1) != 0) {
    *(xunknown1 *)(iVar5 + 0x9dff00) = 1;
    *(int4 *)(iVar5 + 0x9dff04) = *piVar6;
    func_0x00011d233590();
  }
  piVar6 = piRam000000011d239fd8;
  iVar12 = iRam000000011d239fc8;
  func_0x00011d23b650();
  uVar11 = *(uint4 *)(unaff_x19 + 0xab4);
  iVar5 = iRam000000011d239fc8;
  if ((uVar11 >> 0x14 & 1) != 0) {
    *(xunknown1 *)(iVar12 + 0x9e0238) = 1;
    *(int4 *)(iVar12 + 0x9e023c) = *piVar6;
    func_0x00011d230ba0();
    uVar11 = *(uint4 *)(unaff_x19 + 0xab4);
    iVar5 = iRam000000011d239fc8;
  }
  if ((uVar11 >> 0x15 & 1) != 0) {
    iRam000000011d239fc8 = iVar5;
    *(xunknown1 *)(iVar5 + 0x9e0354) = 1;
    *(int4 *)(iVar5 + 0x9e0358) = *piRam000000011d239fd8;
    func_0x00011d262330();
    uVar11 = *(uint4 *)(unaff_x19 + 0xab4);
    iVar5 = iRam000000011d239fc8;
  }
  xStack_20 = xStack0000000000000010;
  xStack_18 = in_stack_00000018;
  xStack_10 = in_stack_00000020;
  if ((uVar11 >> 0x16 & 1) != 0) {
    iRam000000011d239fc8 = iVar5;
    *(xunknown1 *)(iVar5 + 0x9e0498) = 1;
    *(int4 *)(iVar5 + 0x9e049c) = *piRam000000011d239fd8;
    func_0x00011d260ac0();
    uVar11 = *(uint4 *)(unaff_x19 + 0xab4);
    iVar5 = iRam000000011d239fc8;
    xStack_20 = xStack0000000000000010;
    xStack_18 = in_stack_00000018;
    xStack_10 = in_stack_00000020;
  }
  if ((uVar11 >> 0x17 & 1) == 0) {
    iRam000000011d239fc8 = iVar5;
    return;
  }
  iRam000000011d239fc8 = iVar5;
  *(xunknown1 *)(iVar5 + 0x9e2bf8) = 1;
  iVar12 = iVar5 + 0x9e2bf8;
  *(int4 *)(iVar5 + 0x9e2bfc) = *piRam000000011d239fd8;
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
  iVar15 = (int4)*(int2 *)(unaff_x19 + 0x1fa);
  if ((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) {
    func_0x00011d2629b0(xRam000000011d238b98,9,iVar15,&xStack0000000000000030);
    *(xunknown4 *)(iVar5 + 0x9e2ce4) = 1;
    *(int2 *)(iVar5 + 0x9e2d60) =
         (int2)((uint8)in_stack_00000040[0x3e] * (uint8)xStack0000000000000030._4_4_ +
                (uint8)(uint4)xStack0000000000000030 * (uint8)in_stack_00000038[0x3e] + 0x40000000 >> 0x1f);
    *(uint4 *)(iVar5 + 0x9e2d64) =
         (uint4)((uint8)in_stack_00000040[0x3f] * (uint8)xStack0000000000000030._4_4_ +
                 (uint8)(uint4)xStack0000000000000030 * (uint8)in_stack_00000038[0x3f] + 0x40000000 >> 0x1f) & 0xffff;
    *(uint4 *)(iVar5 + 0x9e3280) =
         (uint4)((uint8)in_stack_00000040[0x40] * (uint8)xStack0000000000000030._4_4_ +
                 (uint8)(uint4)xStack0000000000000030 * (uint8)in_stack_00000038[0x40] + 0x40000000 >> 0x1f) & 0xffff;
    iVar13 = iRam000000011d238ba0;
    *(xunknown2 *)(iVar5 + 0x9e2d6c) = *(xunknown2 *)(iRam000000011d238ba0 + 0x17330);
    *(uint4 *)(iVar5 + 0x9e2ce8) = (uint4)*(uint2 *)(iVar13 + 0x172dc);
    *(uint4 *)(iVar5 + 0x9e2d14) = (uint4)*(uint2 *)(iVar13 + 0x172e0);
    *(uint4 *)(iVar5 + 0x9e2d4c) = (uint4)*(uint2 *)(iVar13 + 0x17308);
    *(uint4 *)(iVar5 + 0x9e2d68) = (uint4)*(uint2 *)(iVar13 + 0x1732e);
    *(uint4 *)(iVar5 + 0x9e2d70) = (uint4)*(uint2 *)(iVar13 + 0x17332);
    *(uint4 *)(iVar5 + 0x9e2d74) = (uint4)*(uint2 *)(iVar13 + 0x17334);
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      *(uint4 *)(iVar5 + 0x9e2cec) = (uint4)*(uint2 *)(iVar13 + 0x172de);
      *(uint4 *)(iVar5 + 0x9e2d24) = (uint4)*(uint2 *)(iVar13 + 0x17306);
      *(uint4 *)(iVar5 + 0x9e2d5c) = (uint4)*(uint2 *)(iVar13 + 0x1734e);
    }
    else {
      *(uint4 *)(iVar5 + 0x9e2cec) = (uint4)*(uint2 *)(iVar13 + 0x17350);
      *(uint4 *)(iVar5 + 0x9e2d24) = (uint4)*(uint2 *)(iVar13 + 0x17352);
      *(uint4 *)(iVar5 + 0x9e2d5c) = (uint4)*(uint2 *)(iVar13 + 0x17354);
    }
    func_0x00011d235730(xRam000000011d238bb0,xRam000000011d238ba8,&xStack0000000000000030,iVar12);
    iVar13 = iRam000000011d238ba0;
    xStack0000000000000050._0_2_ = 0;
    xStack0000000000000050._2_2_ = *(xunknown2 *)(iRam000000011d238ba0 + 0x17344);
    xStack0000000000000050._4_2_ = *(xunknown2 *)(iRam000000011d238ba0 + 0x17346);
    xStack0000000000000050._6_2_ = *(xunknown2 *)(iRam000000011d238ba0 + 0x17348);
    xStack0000000000000058 = *(xunknown2 *)(iRam000000011d238ba0 + 0x1734a);
    xStack000000000000005a = *(xunknown2 *)(iRam000000011d238ba0 + 0x1734c);
    xStack000000000000005c = 0x3ff;
    func_0x00011d2353e0(&xStack0000000000000050,xRam000000011d238bb8,iVar5 + 0x9e2cc6);
    iVar4 = *(int2 *)(unaff_x19 + 0x1fa);
    *(xunknown4 *)(iVar5 + 0x9e2d78) = 1;
    func_0x00011d2629b0(xRam000000011d238bc0,9,(int8)iVar4,&xStack0000000000000050);
    func_0x00011d235800(xRam000000011d238bc8,&xStack0000000000000050,iVar12);
    if (*(char *)(unaff_x19 + 0xa71) == '\0') {
      xVar10 = *(xunknown2 *)(iVar13 + 0x17880);
    }
    else {
      xVar10 = *(xunknown2 *)(iVar13 + 0x178e4);
    }
    *(xunknown2 *)(iVar5 + 0x9e2e20) = xVar10;
    iVar12 = iRam000000011d238ba0;
    *(xunknown2 *)(iVar5 + 0x9e2e22) = *(xunknown2 *)(iRam000000011d238ba0 + 0x17882);
    *(xunknown2 *)(iVar5 + 0x9e2e24) = *(xunknown2 *)(iVar12 + 0x17884);
    *(xunknown2 *)(iVar5 + 0x9e2e26) = *(xunknown2 *)(iVar12 + 0x17886);
    *(xunknown2 *)(iVar5 + 0x9e2e28) = *(xunknown2 *)(iVar12 + 0x17888);
    *(xunknown2 *)(iVar5 + 0x9e2e2a) = *(xunknown2 *)(iVar12 + 0x1788a);
    *(xunknown2 *)(iVar5 + 0x9e2e2c) = *(xunknown2 *)(iVar12 + 0x1788c);
    *(xunknown2 *)(iVar5 + 0x9e2e2e) = *(xunknown2 *)(iVar12 + 0x1788e);
    *(char *)(iVar5 + 0x9e2e30) = (char)*(xunknown2 *)(iVar12 + 0x17890);
    *(char *)(iVar5 + 0x9e2e31) = (char)*(xunknown2 *)(iVar12 + 0x17892);
    *(char *)(iVar5 + 0x9e2e32) = (char)*(xunknown2 *)(iVar12 + 0x17894);
    *(char *)(iVar5 + 0x9e2e33) = (char)*(xunknown2 *)(iVar12 + 0x17896);
    *(char *)(iVar5 + 0x9e2e34) = (char)*(xunknown2 *)(iVar12 + 0x17898);
    *(char *)(iVar5 + 0x9e2e35) = (char)*(xunknown2 *)(iVar12 + 0x1789a);
    *(char *)(iVar5 + 0x9e2e36) = (char)*(xunknown2 *)(iVar12 + 0x1789c);
    *(char *)(iVar5 + 0x9e2e37) = (char)*(xunknown2 *)(iVar12 + 0x1789e);
    xVar10 = *(xunknown2 *)(iVar12 + 0x178a0);
    *(xunknown2 *)(iVar5 + 0x9e2e3e) = *(xunknown2 *)(iVar12 + 0x178a2);
    *(xunknown2 *)(iVar5 + 0x9e2e40) = *(xunknown2 *)(iVar12 + 0x178a4);
    *(xunknown2 *)(iVar5 + 0x9e2e42) = *(xunknown2 *)(iVar12 + 0x178a6);
    *(xunknown2 *)(iVar5 + 0x9e2e44) = *(xunknown2 *)(iVar12 + 0x178a8);
    *(xunknown2 *)(iVar5 + 0x9e2e46) = *(xunknown2 *)(iVar12 + 0x178aa);
    *(xunknown2 *)(iVar5 + 0x9e2e48) = *(xunknown2 *)(iVar12 + 0x178ac);
    *(xunknown2 *)(iVar5 + 0x9e2e4a) = *(xunknown2 *)(iVar12 + 0x178ae);
    *(xunknown2 *)(iVar5 + 0x9e2e4c) = *(xunknown2 *)(iVar12 + 0x178b0);
    *(xunknown2 *)(iVar5 + 0x9e2e4e) = *(xunknown2 *)(iVar12 + 0x178b2);
    *(xunknown2 *)(iVar5 + 0x9e2e50) = *(xunknown2 *)(iVar12 + 0x178b4);
    *(char *)(iVar5 + 0x9e2e52) = (char)*(xunknown2 *)(iVar12 + 0x178b6);
    *(char *)(iVar5 + 0x9e2e53) = (char)*(xunknown2 *)(iVar12 + 0x178b8);
    *(char *)(iVar5 + 0x9e2e54) = (char)*(xunknown2 *)(iVar12 + 0x178ba);
    *(char *)(iVar5 + 0x9e2e55) = (char)*(xunknown2 *)(iVar12 + 0x178bc);
    *(char *)(iVar5 + 0x9e2e56) = (char)*(xunknown2 *)(iVar12 + 0x178be);
    *(char *)(iVar5 + 0x9e2e57) = (char)*(xunknown2 *)(iVar12 + 0x178c0);
    *(xunknown2 *)(iVar5 + 0x9e2e58) = *(xunknown2 *)(iVar12 + 0x178c2);
    *(xunknown2 *)(iVar5 + 0x9e2e5a) = *(xunknown2 *)(iVar12 + 0x178c4);
    *(xunknown2 *)(iVar5 + 0x9e2e5c) = *(xunknown2 *)(iVar12 + 0x178c6);
    *(xunknown2 *)(iVar5 + 0x9e2e5e) = *(xunknown2 *)(iVar12 + 0x178c8);
    *(xunknown2 *)(iVar5 + 0x9e2e60) = *(xunknown2 *)(iVar12 + 0x178ca);
    *(xunknown2 *)(iVar5 + 0x9e2e62) = *(xunknown2 *)(iVar12 + 0x178cc);
    xVar2 = *(xunknown2 *)(iVar12 + 0x178ce);
    *(xunknown2 *)(iVar5 + 0x9e2e6a) = *(xunknown2 *)(iVar12 + 0x178d0);
    *(xunknown2 *)(iVar5 + 0x9e2e6c) = *(xunknown2 *)(iVar12 + 0x178d2);
    *(xunknown2 *)(iVar5 + 0x9e2e6e) = *(xunknown2 *)(iVar12 + 0x178d4);
    *(xunknown2 *)(iVar5 + 0x9e2e70) = *(xunknown2 *)(iVar12 + 0x178d6);
    *(xunknown2 *)(iVar5 + 0x9e2e72) = *(xunknown2 *)(iVar12 + 0x178d8);
    *(xunknown2 *)(iVar5 + 0x9e2e74) = *(xunknown2 *)(iVar12 + 0x178da);
    *(xunknown2 *)(iVar5 + 0x9e2e76) = *(xunknown2 *)(iVar12 + 0x178dc);
    *(xunknown2 *)(iVar5 + 0x9e2e78) = *(xunknown2 *)(iVar12 + 0x178de);
    *(xunknown2 *)(iVar5 + 0x9e2e7a) = *(xunknown2 *)(iVar12 + 0x178e0);
    *(xunknown2 *)(iVar5 + 0x9e2e7c) = *(xunknown2 *)(iVar12 + 0x178e2);
    func_0x00011d235c00(iVar5 + 0x9e2e20,xVar10,xVar2);
    goto code_r0x00011d237f68;
  }
  if (*(char *)(unaff_x19 + 9) == '\0') {
    func_0x00011d2629b0(xRam000000011d238bd8,7,iVar15,&xStack0000000000000030);
    puVar14 = puRam000000011d238b00;
  }
  else {
    func_0x00011d2629b0(xRam000000011d238bd0,7,iVar15,&xStack0000000000000030);
    puVar14 = puRam000000011d238af8;
  }
  uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
  if (uVar11 == 0xc) {
    if (*(char *)(unaff_x19 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238bf8,7,iVar15,&xStack0000000000000010);
      uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar9 = puRam000000011d238b20;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238bf0,7,iVar15,&xStack0000000000000010);
      uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar9 = puRam000000011d238b18;
    }
  }
  else if (uVar11 < 0xd) {
    if (uVar11 == 9) {
code_r0x00011d238508:
      puVar9 = (uint2 *)0x0;
    }
    else if (uVar11 < 10) {
      if (uVar11 == 6) goto code_r0x00011d238508;
code_r0x00011d23893c:
      if (*(char *)(unaff_x19 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c68,7,iVar15,&xStack0000000000000010);
        uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar9 = puRam000000011d238b90;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c60,7,iVar15,&xStack0000000000000010);
        uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar9 = puRam000000011d238b88;
      }
    }
    else if (uVar11 == 10) {
      if (*(char *)(unaff_x19 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c58,7,iVar15,&xStack0000000000000010);
        uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar9 = puRam000000011d238b80;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c50,7,iVar15,&xStack0000000000000010);
        uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar9 = puRam000000011d238b78;
      }
    }
    else {
      if (uVar11 != 0xb) goto code_r0x00011d23893c;
      if (*(char *)(unaff_x19 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238be8,7,iVar15,&xStack0000000000000010);
        uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar9 = puRam000000011d238b10;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238be0,7,iVar15,&xStack0000000000000010);
        uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar9 = puRam000000011d238b08;
      }
    }
  }
  else if (uVar11 == 0xf) {
    if (*(char *)(unaff_x19 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238c28,7,iVar15,&xStack0000000000000010);
      uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar9 = puRam000000011d238b50;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c20,7,iVar15,&xStack0000000000000010);
      uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar9 = puRam000000011d238b48;
    }
  }
  else if (uVar11 < 0x10) {
    if (uVar11 == 0xd) {
      if (*(char *)(unaff_x19 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c08,7,iVar15,&xStack0000000000000010);
        uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar9 = puRam000000011d238b30;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c00,7,iVar15,&xStack0000000000000010);
        uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar9 = puRam000000011d238b28;
      }
    }
    else {
      if (uVar11 != 0xe) goto code_r0x00011d23893c;
      if (*(char *)(unaff_x19 + 9) == '\0') {
        func_0x00011d2629b0(xRam000000011d238c18,7,iVar15,&xStack0000000000000010);
        uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar9 = puRam000000011d238b40;
      }
      else {
        func_0x00011d2629b0(xRam000000011d238c10,7,iVar15,&xStack0000000000000010);
        uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
        puVar9 = puRam000000011d238b38;
      }
    }
  }
  else if (uVar11 == 0x10) {
    if (*(char *)(unaff_x19 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238c38,7,iVar15,&xStack0000000000000010);
      uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar9 = puRam000000011d238b60;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c30,7,iVar15,&xStack0000000000000010);
      uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar9 = puRam000000011d238b58;
    }
  }
  else {
    if (uVar11 != 0x11) goto code_r0x00011d23893c;
    if (*(char *)(unaff_x19 + 9) == '\0') {
      func_0x00011d2629b0(xRam000000011d238c48,7,iVar15,&xStack0000000000000010);
      uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar9 = puRam000000011d238b70;
    }
    else {
      func_0x00011d2629b0(xRam000000011d238c40,7,iVar15,&xStack0000000000000010);
      uVar11 = *(uint4 *)(unaff_x19 + 0xa74);
      puVar9 = puRam000000011d238b68;
    }
  }
  if (uVar11 - 1 < 5) {
    *(uint4 *)(iVar5 + 0x9e2ce4) = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xd7d0);
    if (puVar9 != (uint2 *)0x0) goto code_r0x00011d238534;
code_r0x00011d23887c:
    *(uint4 *)(iVar5 + 0x9e2ce8) = (uint4)*puVar14;
    *(uint4 *)(iVar5 + 0x9e2cec) = (uint4)puVar14[1];
    *(uint4 *)(iVar5 + 0x9e2d14) = (uint4)puVar14[2];
    *(uint4 *)(iVar5 + 0x9e2d24) = (uint4)puVar14[0x15];
    *(uint4 *)(iVar5 + 0x9e2d4c) = (uint4)puVar14[0x16];
    *(uint4 *)(iVar5 + 0x9e2d68) = (uint4)puVar14[0x29];
    *(uint4 *)(iVar5 + 0x9e2d70) = (uint4)puVar14[0x2a];
    *(uint4 *)(iVar5 + 0x9e2d74) = (uint4)puVar14[0x2b];
    *(uint4 *)(iVar5 + 0x9e2d5c) = (uint4)puVar14[0x31];
    *(uint2 *)(iVar5 + 0x9e2d60) = puVar14[0x32];
    *(uint4 *)(iVar5 + 0x9e2d64) = (uint4)puVar14[0x33];
    if (in_stack_00000018 == (uint2 *)0x0) goto code_r0x00011d2388dc;
code_r0x00011d238594:
    xVar10 = (xunknown2)
             ((uint8)in_stack_00000020[0x14] * (xStack0000000000000010 >> 0x20) +
              (xStack0000000000000010 & 0xffffffff) * (uint8)in_stack_00000018[0x14] + 0x40000000 >> 0x1f);
  }
  else {
    *(uint4 *)(iVar5 + 0x9e2ce4) = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xd6b6);
    if (puVar9 == (uint2 *)0x0) goto code_r0x00011d23887c;
code_r0x00011d238534:
    *(uint4 *)(iVar5 + 0x9e2ce8) = (uint4)*puVar9;
    *(uint4 *)(iVar5 + 0x9e2cec) = (uint4)puVar9[1];
    *(uint4 *)(iVar5 + 0x9e2d14) = (uint4)puVar9[2];
    *(uint4 *)(iVar5 + 0x9e2d24) = (uint4)puVar9[3];
    *(uint4 *)(iVar5 + 0x9e2d4c) = (uint4)puVar9[4];
    *(uint4 *)(iVar5 + 0x9e2d68) = (uint4)puVar9[5];
    *(uint4 *)(iVar5 + 0x9e2d70) = (uint4)puVar9[6];
    *(uint4 *)(iVar5 + 0x9e2d74) = (uint4)puVar9[7];
    *(uint4 *)(iVar5 + 0x9e2d5c) = (uint4)puVar9[8];
    *(uint2 *)(iVar5 + 0x9e2d60) = puVar9[9];
    *(uint4 *)(iVar5 + 0x9e2d64) = (uint4)puVar9[10];
    if (in_stack_00000018 != (uint2 *)0x0) goto code_r0x00011d238594;
code_r0x00011d2388dc:
    xVar10 = (xunknown2)
             ((uint8)in_stack_00000040[0x3e] * (uint8)xStack0000000000000030._4_4_ +
              (uint8)(uint4)xStack0000000000000030 * (uint8)in_stack_00000038[0x3e] + 0x40000000 >> 0x1f);
  }
  *(xunknown2 *)(iVar5 + 0x9e2d6c) = xVar10;
  *(xunknown4 *)(iVar5 + 0x9e3280) = 0;
  func_0x00011d235730(puVar14 + 1,puVar14 + 0x15,&xStack0000000000000030,iVar12);
  xStack0000000000000000._2_2_ = 0;
  xStack0000000000000000._4_2_ = puVar14[0x2c];
  xStack0000000000000000._6_2_ = puVar14[0x2d];
  uStack0000000000000008 = puVar14[0x2e];
  uStack000000000000000a = puVar14[0x2f];
  uStack000000000000000c = puVar14[0x30];
  xStack000000000000000e = 0x3ff;
  iVar13 = 0x7e;
  do {
    *(int2 *)((int8)&xStack_30 + iVar13 + 2) =
         (int2)((uint8)*(uint2 *)((int8)in_stack_00000040 + iVar13) * (uint8)xStack0000000000000030._4_4_ +
                (uint8)(uint4)xStack0000000000000030 * (uint8)*(uint2 *)((int8)in_stack_00000038 + iVar13) +
                0x40000000 >> 0x1f);
    iVar13 = iVar13 + 2;
  } while (iVar13 != 0x8c);
  func_0x00011d2353e0((int8)&xStack0000000000000000 + 2,&xStack0000000000000050,iVar5 + 0x9e2cc6);
  iVar4 = *(int2 *)(unaff_x19 + 0x1fa);
  if (*(int4 *)(unaff_x19 + 0xa74) - 1U < 5) {
    uVar3 = *(uint2 *)(iRam000000011d238ba0 + 0x12c1e);
  }
  else {
    uVar3 = *(uint2 *)(iRam000000011d238ba0 + 0x12c02);
  }
  *(uint4 *)(iVar5 + 0x9e2d78) = (uint4)uVar3;
  func_0x00011d2629b0(xRam000000011d238c70,7,(int8)iVar4,&xStack0000000000000050);
  func_0x00011d235800(xRam000000011d238c78,&xStack0000000000000050,iVar12);
  if (*(char *)(unaff_x19 + 9) == '\0') {
    if ((*(int4 *)(unaff_x19 + 0xa74) - 1U < 5) && (*(char *)(unaff_x19 + 10) == '\0')) {
      *(xunknown2 *)(iVar5 + 0x9e2e20) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13de6);
    }
    else {
      *(xunknown2 *)(iVar5 + 0x9e2e20) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13d80);
    }
  }
  else {
    *(xunknown2 *)(iVar5 + 0x9e2e20) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13de4);
  }
  iVar12 = iRam000000011d238ba0;
  *(xunknown2 *)(iVar5 + 0x9e2e22) = *(xunknown2 *)(iRam000000011d238ba0 + 0x13d82);
  *(xunknown2 *)(iVar5 + 0x9e2e24) = *(xunknown2 *)(iVar12 + 0x13d84);
  *(xunknown2 *)(iVar5 + 0x9e2e26) = *(xunknown2 *)(iVar12 + 0x13d86);
  *(xunknown2 *)(iVar5 + 0x9e2e28) = *(xunknown2 *)(iVar12 + 0x13d88);
  *(xunknown2 *)(iVar5 + 0x9e2e2a) = *(xunknown2 *)(iVar12 + 0x13d8a);
  *(xunknown2 *)(iVar5 + 0x9e2e2c) = *(xunknown2 *)(iVar12 + 0x13d8c);
  *(xunknown2 *)(iVar5 + 0x9e2e2e) = *(xunknown2 *)(iVar12 + 0x13d8e);
  *(char *)(iVar5 + 0x9e2e30) = (char)*(xunknown2 *)(iVar12 + 0x13d90);
  *(char *)(iVar5 + 0x9e2e31) = (char)*(xunknown2 *)(iVar12 + 0x13d92);
  *(char *)(iVar5 + 0x9e2e32) = (char)*(xunknown2 *)(iVar12 + 0x13d94);
  *(char *)(iVar5 + 0x9e2e33) = (char)*(xunknown2 *)(iVar12 + 0x13d96);
  *(char *)(iVar5 + 0x9e2e34) = (char)*(xunknown2 *)(iVar12 + 0x13d98);
  *(char *)(iVar5 + 0x9e2e35) = (char)*(xunknown2 *)(iVar12 + 0x13d9a);
  *(char *)(iVar5 + 0x9e2e36) = (char)*(xunknown2 *)(iVar12 + 0x13d9c);
  *(char *)(iVar5 + 0x9e2e37) = (char)*(xunknown2 *)(iVar12 + 0x13d9e);
  xVar10 = *(xunknown2 *)(iVar12 + 0x13da0);
  *(xunknown2 *)(iVar5 + 0x9e2e3e) = *(xunknown2 *)(iVar12 + 0x13da2);
  *(xunknown2 *)(iVar5 + 0x9e2e40) = *(xunknown2 *)(iVar12 + 0x13da4);
  *(xunknown2 *)(iVar5 + 0x9e2e42) = *(xunknown2 *)(iVar12 + 0x13da6);
  *(xunknown2 *)(iVar5 + 0x9e2e44) = *(xunknown2 *)(iVar12 + 0x13da8);
  *(xunknown2 *)(iVar5 + 0x9e2e46) = *(xunknown2 *)(iVar12 + 0x13daa);
  *(xunknown2 *)(iVar5 + 0x9e2e48) = *(xunknown2 *)(iVar12 + 0x13dac);
  *(xunknown2 *)(iVar5 + 0x9e2e4a) = *(xunknown2 *)(iVar12 + 0x13dae);
  *(xunknown2 *)(iVar5 + 0x9e2e4c) = *(xunknown2 *)(iVar12 + 0x13db0);
  *(xunknown2 *)(iVar5 + 0x9e2e4e) = *(xunknown2 *)(iVar12 + 0x13db2);
  *(xunknown2 *)(iVar5 + 0x9e2e50) = *(xunknown2 *)(iVar12 + 0x13db4);
  *(char *)(iVar5 + 0x9e2e52) = (char)*(xunknown2 *)(iVar12 + 0x13db6);
  *(char *)(iVar5 + 0x9e2e53) = (char)*(xunknown2 *)(iVar12 + 0x13db8);
  *(char *)(iVar5 + 0x9e2e54) = (char)*(xunknown2 *)(iVar12 + 0x13dba);
  *(char *)(iVar5 + 0x9e2e55) = (char)*(xunknown2 *)(iVar12 + 0x13dbc);
  *(char *)(iVar5 + 0x9e2e56) = (char)*(xunknown2 *)(iVar12 + 0x13dbe);
  *(char *)(iVar5 + 0x9e2e57) = (char)*(xunknown2 *)(iVar12 + 0x13dc0);
  *(xunknown2 *)(iVar5 + 0x9e2e58) = *(xunknown2 *)(iVar12 + 0x13dc2);
  *(xunknown2 *)(iVar5 + 0x9e2e5a) = *(xunknown2 *)(iVar12 + 0x13dc4);
  *(xunknown2 *)(iVar5 + 0x9e2e5c) = *(xunknown2 *)(iVar12 + 0x13dc6);
  *(xunknown2 *)(iVar5 + 0x9e2e5e) = *(xunknown2 *)(iVar12 + 0x13dc8);
  *(xunknown2 *)(iVar5 + 0x9e2e60) = *(xunknown2 *)(iVar12 + 0x13dca);
  *(xunknown2 *)(iVar5 + 0x9e2e62) = *(xunknown2 *)(iVar12 + 0x13dcc);
  xVar2 = *(xunknown2 *)(iVar12 + 0x13dce);
  *(xunknown2 *)(iVar5 + 0x9e2e6a) = *(xunknown2 *)(iVar12 + 0x13dd0);
  *(xunknown2 *)(iVar5 + 0x9e2e6c) = *(xunknown2 *)(iVar12 + 0x13dd2);
  *(xunknown2 *)(iVar5 + 0x9e2e6e) = *(xunknown2 *)(iVar12 + 0x13dd4);
  *(xunknown2 *)(iVar5 + 0x9e2e70) = *(xunknown2 *)(iVar12 + 0x13dd6);
  *(xunknown2 *)(iVar5 + 0x9e2e72) = *(xunknown2 *)(iVar12 + 0x13dd8);
  *(xunknown2 *)(iVar5 + 0x9e2e74) = *(xunknown2 *)(iVar12 + 0x13dda);
  *(xunknown2 *)(iVar5 + 0x9e2e76) = *(xunknown2 *)(iVar12 + 0x13ddc);
  *(xunknown2 *)(iVar5 + 0x9e2e78) = *(xunknown2 *)(iVar12 + 0x13dde);
  *(xunknown2 *)(iVar5 + 0x9e2e7a) = *(xunknown2 *)(iVar12 + 0x13de0);
  *(xunknown2 *)(iVar5 + 0x9e2e7c) = *(xunknown2 *)(iVar12 + 0x13de2);
  func_0x00011d235c00(iVar5 + 0x9e2e20,xVar10,xVar2);
code_r0x00011d237f68:
  if (in_stack_00000018 == (uint2 *)0x0) {
    pxVar8 = (xunknown2 *)(iVar5 + 0x9e2cf0);
    uVar7 = (uint8)(uint4)xStack0000000000000030;
    uVar1 = (uint8)xStack0000000000000030._4_4_;
    puVar14 = in_stack_00000038;
    puVar9 = in_stack_00000040;
    do {
      xVar10 = (xunknown2)(*puVar9 * uVar1 + uVar7 * *puVar14 + 0x40000000 >> 0x1f);
      *pxVar8 = xVar10;
      pxVar8[4] = xVar10;
      xVar10 = (xunknown2)(puVar9[4] * uVar1 + uVar7 * puVar14[4] + 0x40000000 >> 0x1f);
      pxVar8[8] = xVar10;
      pxVar8[0xc] = xVar10;
      xVar10 = (xunknown2)(puVar9[0x1f] * uVar1 + uVar7 * puVar14[0x1f] + 0x40000000 >> 0x1f);
      pxVar8[0x1c] = xVar10;
      pxVar8[0x20] = xVar10;
      xVar10 = (xunknown2)(puVar9[0x23] * uVar1 + uVar7 * puVar14[0x23] + 0x40000000 >> 0x1f);
      pxVar8[0x24] = xVar10;
      pxVar8[0x28] = xVar10;
      puVar14 = puVar14 + 1;
      puVar9 = puVar9 + 1;
      pxVar8 = pxVar8 + 1;
    } while (in_stack_00000038 + 4 != puVar14);
    *(int2 *)(iVar5 + 0x9e2d10) =
         (int2)(in_stack_00000040[8] * uVar1 + uVar7 * in_stack_00000038[8] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar5 + 0x9e2d12) =
         (int2)(in_stack_00000040[9] * uVar1 + uVar7 * in_stack_00000038[9] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar5 + 0x9e2d48) =
         (int2)(in_stack_00000040[0x27] * uVar1 + uVar7 * in_stack_00000038[0x27] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar5 + 0x9e2d4a) =
         (int2)(in_stack_00000040[0x28] * uVar1 + uVar7 * in_stack_00000038[0x28] + 0x40000000 >> 0x1f);
  }
  else {
    pxVar8 = (xunknown2 *)(iVar5 + 0x9e2cf0);
    puVar14 = in_stack_00000018;
    puVar9 = in_stack_00000020;
    do {
      xVar10 = (xunknown2)
               ((uint8)*puVar9 * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)*puVar14 + 0x40000000 >> 0x1f);
      *pxVar8 = xVar10;
      pxVar8[4] = xVar10;
      xVar10 = (xunknown2)
               ((uint8)puVar9[4] * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)puVar14[4] + 0x40000000 >> 0x1f);
      pxVar8[8] = xVar10;
      pxVar8[0xc] = xVar10;
      xVar10 = (xunknown2)
               ((uint8)puVar9[10] * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)puVar14[10] + 0x40000000 >> 0x1f);
      pxVar8[0x1c] = xVar10;
      pxVar8[0x20] = xVar10;
      xVar10 = (xunknown2)
               ((uint8)puVar9[0xe] * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)puVar14[0xe] + 0x40000000 >> 0x1f);
      pxVar8[0x24] = xVar10;
      pxVar8[0x28] = xVar10;
      puVar14 = puVar14 + 1;
      puVar9 = puVar9 + 1;
      pxVar8 = pxVar8 + 1;
    } while (puVar14 != in_stack_00000018 + 4);
    *(int2 *)(iVar5 + 0x9e2d10) =
         (int2)((uint8)in_stack_00000020[8] * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)in_stack_00000018[8] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar5 + 0x9e2d12) =
         (int2)((uint8)in_stack_00000020[9] * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)in_stack_00000018[9] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar5 + 0x9e2d48) =
         (int2)((uint8)in_stack_00000020[0x12] * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)in_stack_00000018[0x12] + 0x40000000 >> 0x1f);
    *(int2 *)(iVar5 + 0x9e2d4a) =
         (int2)((uint8)in_stack_00000020[0x13] * (uint8)xStack0000000000000010._4_4_ +
                (xStack0000000000000010 & 0xffffffff) * (uint8)in_stack_00000018[0x13] + 0x40000000 >> 0x1f);
  }
  if (((*(uint4 *)(unaff_x19 + 0xa74) & 0xfffffff7) == 0) || (*(char *)(unaff_x19 + 9) == '\0')) {
    if (*(char *)(unaff_x19 + 0x28) != '\0') {
      func_0x00011d2629b0(xRam000000011d238c80,3,*(xunknown2 *)(unaff_x19 + 0x1fa),&xStack0000000000000030);
      pxVar8 = (xunknown2 *)(iVar5 + 0x9e2d00);
      iVar12 = 0;
      do {
        xVar10 = (xunknown2)
                 ((uint8)*(uint2 *)((int8)in_stack_00000040 + iVar12) * (uint8)xStack0000000000000030._4_4_ +
                  (uint8)(uint4)xStack0000000000000030 * (uint8)*(uint2 *)((int8)in_stack_00000038 + iVar12) +
                  0x40000000 >> 0x1f);
        *pxVar8 = xVar10;
        pxVar8[4] = xVar10;
        pxVar8 = pxVar8 + 1;
        iVar12 = iVar12 + 2;
      } while (iVar12 != 8);
    }
  }
  else {
    iVar15 = (uint4)*(uint2 *)(iRam000000011d238ba0 + 0xe71e) << 6;
    pxVar8 = (xunknown2 *)(iVar5 + 0x9e2d00);
    do {
      uVar7 = (int8)iVar15 * (int8)(int4)(uint4)(uint2)pxVar8[4] + 0x8000U >> 0x10;
      if (0x3fe < uVar7) {
        uVar7 = 0x3ff;
      }
      *pxVar8 = (int2)uVar7;
      uVar7 = (int8)iVar15 * (int8)(int4)(uint4)(uint2)pxVar8[0x20] + 0x8000U >> 0x10;
      if (0x3fe < uVar7) {
        uVar7 = 0x3ff;
      }
      pxVar8[0x1c] = (int2)uVar7;
      pxVar8 = pxVar8 + 1;
    } while (pxVar8 != (xunknown2 *)(iVar5 + 0x9e2d08));
  }
  *(xunknown1 *)(iVar5 + 0x9e2c00) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2d9e) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2da0) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2da2) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2da4) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2da6) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2da8) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2daa) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dac) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dae) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2db0) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2db2) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2db4) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2d94) = 0xfe00;
  *(xunknown2 *)(iVar5 + 0x9e2d96) = 0xfe00;
  *(xunknown2 *)(iVar5 + 0x9e2d98) = 0xfe00;
  *(xunknown2 *)(iVar5 + 0x9e2d9a) = 0xfe00;
  *(xunknown2 *)(iVar5 + 0x9e2d9c) = 0xfe00;
  *(xunknown2 *)(iVar5 + 0x9e2dc0) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dc2) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dc4) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dc6) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dc8) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dca) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dcc) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dce) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dd0) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dd2) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dd4) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2dd6) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2db6) = 0xfe00;
  *(xunknown4 *)(iVar5 + 0x9e2d90) = 0;
  *(xunknown2 *)(iVar5 + 0x9e2db8) = 0xfe00;
  *(xunknown2 *)(iVar5 + 0x9e2dba) = 0xfe00;
  *(xunknown2 *)(iVar5 + 0x9e2dbc) = 0xfe00;
  *(xunknown2 *)(iVar5 + 0x9e2dbe) = 0xfe00;
  func_0x00011ca370a4(iVar5 + 0x9e2dd8,iVar5 + 0x9e2d90,0x48);
  func_0x00011ca3625c(iVar5 + 0x9e2e7e,0,0x400);
  return;
}
