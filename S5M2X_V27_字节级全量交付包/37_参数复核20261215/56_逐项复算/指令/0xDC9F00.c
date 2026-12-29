
int4 F_DC9F00(uint4 param_1,int8 param_2)

{
  uint4 uVar1;
  xunknown4 xVar2;
  xunknown4 xVar3;
  int2 iVar4;
  xunknown8 *pxVar5;
  char *pcVar6;
  char cVar7;
  char cVar8;
  xunknown2 xVar9;
  int4 iVar10;
  int4 iVar11;
  xunknown4 xVar12;
  int4 iVar13;
  int4 iVar14;
  xunknown4 xVar15;
  xunknown8 xVar16;
  xunknown8 xVar17;
  int8 iVar18;
  code *pcVar19;
  uint4 uVar20;
  uint4 uVar21;
  int8 iVar22;
  uint4 uVar23;
  uint4 uVar24;
  xunknown8 xVar25;
  xunknown4 *pxVar26;
  xunknown4 *pxVar27;
  int8 iVar28;
  xunknown8 xVar29;
  uint8 uVar30;
  xunknown4 xVar31;
  int4 iStack_dc;
  int8 iStack_d8;
  uint4 *puStack_d0;
  xunknown4 xStack_c4;
  uint4 uStack_c0;
  xunknown8 xStack_b0;
  xunknown8 xStack_a8;
  xunknown8 xStack_a0;
  xunknown8 xStack_98;
  char cStack_87;
  xunknown2 xStack_86;
  uint4 uStack_84;
  xunknown8 xStack_80;
  xunknown8 xStack_78;
  xunknown8 xStack_70;
  xunknown8 xStack_68;
  xunknown4 *pxStack_60;
  xunknown4 xStack_58;
  uint4 uStack_54;
  xunknown8 xStack_50;
  xunknown4 xStack_48;
  xunknown8 xStack_40;
  xunknown8 xStack_38;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  uint8 uStack_10;
  xunknown8 xStack_8;
  
  pxVar5 = pxRam000000011d81cd50;
  xStack_40 = 0;
  xStack_38 = 0;
  xStack_30 = 0;
  xStack_28 = 0;
  xStack_20 = 0;
  xStack_18 = 0;
  uStack_10 = 0;
  xStack_8 = 0;
  xStack_86 = 0;
  xStack_68 = 0;
  pxStack_60 = (xunknown4 *)0x0;
  cStack_87 = '\0';
  uStack_84 = 0;
  xStack_80 = 0;
  xStack_78 = 0;
  xStack_70 = 0;
  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
    if (param_2 == 0) goto code_r0x00011d8002d4;
  }
  else if (((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) == 0) || (*(int2 *)*pxRam000000011d81cd68 == 0)) {
    if (param_2 == 0) goto code_r0x00011d801058;
  }
  else {
    iVar14 = func_0x00011da31800(&xStack_58);
    if (iVar14 == 0) {
      if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cd78,xStack_58,xRam000000011d81cd70,0x101,
                   *(xunknown4 *)(*(int8 *)(param_2 + 0x30) + 4));
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    if (param_2 == 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) goto code_r0x00011d8002d4;
code_r0x00011d801058:
      if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
           (iVar14 = func_0x00011da31800(&xStack_58), iVar14 == 0)) &&
          ((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0)) &&
         (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cd80,xStack_58,xRam000000011d81cd70,0x105,xRam000000011d81cbf8);
      }
      *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
code_r0x00011d8002d4:
      func_0x00011ca37134(0,xRam000000011d81cd98,0x105,xRam000000011d81cd90,xRam000000011d81cbf8);
      return 0xd;
    }
  }
  if (param_1 == 0) {
    iVar14 = 0xaa;
    xVar29 = 0x4c;
    xVar31 = 2;
    xVar15 = 3;
    xStack_c4 = 4;
    iStack_dc = 3;
    func_0x00011da31390(0x4c,0xab);
    cVar7 = func_0x00011d846380(0);
    if (cVar7 == '\0') goto code_r0x00011d800358;
code_r0x00011d7fffe0:
    pxVar5 = pxRam000000011d81cd50;
    if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
          (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
         (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
        (*pcVar19)(xRam000000011d81cd80,xStack_58,xRam000000011d81cd70,0x123,xRam000000011d81cc78);
      }
      *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d81cd98,0x123,xRam000000011d81cd90,xRam000000011d81cc78);
    pxVar27 = (xunknown4 *)0x0;
    iVar11 = 0x1d;
    goto code_r0x00011d800050;
  }
  iVar14 = 0xa5;
  xVar29 = 0x4d;
  xVar31 = 3;
  xVar15 = 2;
  xStack_c4 = 3;
  iStack_dc = 4;
  func_0x00011da31390(0x4d,0xa6);
  cVar7 = func_0x00011d846380(0);
  if (cVar7 != '\0') goto code_r0x00011d7fffe0;
code_r0x00011d800358:
  func_0x00011da340a0(7,0xffffffff);
  uVar30 = (uint8)param_1;
  func_0x00011d829ba0(iStack_dc,1);
  iVar28 = iRam000000011d81cda0;
  iVar22 = uVar30 * 0xa18;
  pxVar27 = (xunknown4 *)(iVar22 + iRam000000011d81cda0);
  func_0x00011ca3625c(pxVar27,0,0xa18);
  *(xunknown4 *)(iVar22 + iVar28) = *(xunknown4 *)(*(int8 *)(param_2 + 0x30) + 4);
  xVar16 = *(xunknown8 *)(param_2 + 0x40);
  *(xunknown8 *)(pxVar27 + 0xc6) = xVar16;
  *(xunknown8 *)(pxVar27 + 200) = *(xunknown8 *)(param_2 + 0x48);
  *(xunknown8 *)(pxVar27 + 0xe8) = *(xunknown8 *)(param_2 + 200);
  *(xunknown8 *)(pxVar27 + 0x108) = *(xunknown8 *)(param_2 + 0x148);
  *(xunknown8 *)(pxVar27 + 0xca) = *(xunknown8 *)(param_2 + 0x50);
  *(xunknown8 *)(pxVar27 + 0xea) = *(xunknown8 *)(param_2 + 0xd0);
  *(xunknown8 *)(pxVar27 + 0x10a) = *(xunknown8 *)(param_2 + 0x150);
  *(xunknown8 *)(pxVar27 + 0xcc) = *(xunknown8 *)(param_2 + 0x58);
  *(xunknown8 *)(pxVar27 + 0xec) = *(xunknown8 *)(param_2 + 0xd8);
  *(xunknown8 *)(pxVar27 + 0x10c) = *(xunknown8 *)(param_2 + 0x158);
  *(xunknown8 *)(pxVar27 + 0xce) = *(xunknown8 *)(param_2 + 0x60);
  *(xunknown8 *)(pxVar27 + 0xee) = *(xunknown8 *)(param_2 + 0xe0);
  *(xunknown8 *)(pxVar27 + 0x10e) = *(xunknown8 *)(param_2 + 0x160);
  *(xunknown8 *)(pxVar27 + 0xd0) = *(xunknown8 *)(param_2 + 0x68);
  *(xunknown8 *)(pxVar27 + 0xf0) = *(xunknown8 *)(param_2 + 0xe8);
  *(xunknown8 *)(pxVar27 + 0x110) = *(xunknown8 *)(param_2 + 0x168);
  *(xunknown8 *)(pxVar27 + 0xd2) = *(xunknown8 *)(param_2 + 0x70);
  *(xunknown8 *)(pxVar27 + 0xf2) = *(xunknown8 *)(param_2 + 0xf0);
  *(xunknown8 *)(pxVar27 + 0x112) = *(xunknown8 *)(param_2 + 0x170);
  *(xunknown8 *)(pxVar27 + 0xd4) = *(xunknown8 *)(param_2 + 0x78);
  *(xunknown8 *)(pxVar27 + 0xf4) = *(xunknown8 *)(param_2 + 0xf8);
  *(xunknown8 *)(pxVar27 + 0x114) = *(xunknown8 *)(param_2 + 0x178);
  *(xunknown8 *)(pxVar27 + 0xd6) = *(xunknown8 *)(param_2 + 0x80);
  *(xunknown8 *)(pxVar27 + 0xf6) = *(xunknown8 *)(param_2 + 0x100);
  *(xunknown8 *)(pxVar27 + 0x116) = *(xunknown8 *)(param_2 + 0x180);
  *(xunknown8 *)(pxVar27 + 0xd8) = *(xunknown8 *)(param_2 + 0x88);
  *(xunknown8 *)(pxVar27 + 0xf8) = *(xunknown8 *)(param_2 + 0x108);
  *(xunknown8 *)(pxVar27 + 0x118) = *(xunknown8 *)(param_2 + 0x188);
  *(xunknown8 *)(pxVar27 + 0xda) = *(xunknown8 *)(param_2 + 0x90);
  *(xunknown8 *)(pxVar27 + 0xfa) = *(xunknown8 *)(param_2 + 0x110);
  *(xunknown8 *)(pxVar27 + 0x11a) = *(xunknown8 *)(param_2 + 400);
  *(xunknown8 *)(pxVar27 + 0xdc) = *(xunknown8 *)(param_2 + 0x98);
  *(xunknown8 *)(pxVar27 + 0xfc) = *(xunknown8 *)(param_2 + 0x118);
  *(xunknown8 *)(pxVar27 + 0x11c) = *(xunknown8 *)(param_2 + 0x198);
  *(xunknown8 *)(pxVar27 + 0xde) = *(xunknown8 *)(param_2 + 0xa0);
  *(xunknown8 *)(pxVar27 + 0xfe) = *(xunknown8 *)(param_2 + 0x120);
  *(xunknown8 *)(pxVar27 + 0x11e) = *(xunknown8 *)(param_2 + 0x1a0);
  *(xunknown8 *)(pxVar27 + 0xe0) = *(xunknown8 *)(param_2 + 0xa8);
  *(xunknown8 *)(pxVar27 + 0x100) = *(xunknown8 *)(param_2 + 0x128);
  *(xunknown8 *)(pxVar27 + 0x120) = *(xunknown8 *)(param_2 + 0x1a8);
  *(xunknown8 *)(pxVar27 + 0xe2) = *(xunknown8 *)(param_2 + 0xb0);
  *(xunknown8 *)(pxVar27 + 0x102) = *(xunknown8 *)(param_2 + 0x130);
  *(xunknown8 *)(pxVar27 + 0x122) = *(xunknown8 *)(param_2 + 0x1b0);
  *(xunknown8 *)(pxVar27 + 0xe4) = *(xunknown8 *)(param_2 + 0xb8);
  *(xunknown8 *)(pxVar27 + 0x104) = *(xunknown8 *)(param_2 + 0x138);
  *(xunknown8 *)(pxVar27 + 0x124) = *(xunknown8 *)(param_2 + 0x1b8);
  *(xunknown8 *)(pxVar27 + 0xe6) = *(xunknown8 *)(param_2 + 0xc0);
  *(xunknown8 *)(pxVar27 + 0x106) = *(xunknown8 *)(param_2 + 0x140);
  *(xunknown8 *)(pxVar27 + 0x126) = *(xunknown8 *)(param_2 + 0x1c0);
  pxVar27[0x265] = 0;
  *(xunknown2 *)(pxVar27 + 2) = 0xffff;
  *(int8 *)(pxVar27 + 0x282) = param_2 + 0x1c;
  iVar18 = iVar22 + 0x9d8 + iVar28;
  func_0x00011d743940(iVar18,xVar16);
  func_0x00011d829f50(iStack_dc,&xStack_40);
  pxVar5 = pxRam000000011d81cd50;
  cVar7 = *(char *)(*(int8 *)(pxVar27 + 0xc6) + 9);
  if (*(char *)(param_2 + 0x1c) == '\0') {
    xStack_86 = 0;
    func_0x00011d7fdc50(xVar31,&xStack_86);
    func_0x00011da32910(xVar31,0x40000);
    pxVar27[0x200] = xVar15;
    pxVar27[0x201] = xVar31;
    func_0x00011d829f50(xStack_c4,&xStack_20);
    func_0x00011d7feb90(*(xunknown8 *)(pxVar27 + 0xc6),iVar28 + iVar22 + 4);
    func_0x00011da340a0(0xf,0xffffffff);
    pxVar5 = pxRam000000011d81cd50;
    if ((*(uint4 *)(iVar22 + iVar28) & 3) == 1) {
      cVar8 = func_0x00011d7429d0(pxVar27[1]);
      if (cVar8 != '\0') {
        func_0x00011da35a50(3,0xffffffff);
      }
      iVar28 = iRam000000011d81cda0 + uVar30 * 0xa18;
      iVar11 = func_0x00011d844300(0,*(xunknown4 *)(iVar28 + 4),iRam000000011d81cda0 + iVar22 + 8,0,iVar18,0,0);
      *(xunknown1 *)(iVar28 + 0x7fc) = 0;
      func_0x00011d7ffeb0(*(int8 *)(iVar28 + 0x318) + 0xbdc,1);
      func_0x00011da349f0(0xf);
      if (iVar11 == 0) goto code_r0x00011d801370;
      goto code_r0x00011d8005e0;
    }
    if ((1 < xStack_20._4_4_ - 2U) || (pxVar27[1] != xStack_18._4_4_)) {
      iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
      *(xunknown2 *)(iVar18 + 8) = 0xffff;
      *(xunknown1 *)(iVar18 + 0x7fc) = 0;
      if ((*(uint2 *)*pxVar5 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
             (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
          iVar11 = *(int4 *)(iVar18 + 4);
          if (iVar11 == 0) {
            xVar16 = xRam000000011d81c8b8;
          }
          else if (iVar11 == 1) {
            xVar16 = xRam000000011d81c8b0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81c8c0;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81c8c8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81c8d0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81c8d8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81c8e0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81c8e8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81c8f0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81c8f8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81c900;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81c908;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81c910;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81c918;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81c920;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81c928;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81c930;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81c938;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81c940;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81c948;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81c950;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81c958;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81c960;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81c968;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81c970;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81c978;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81c980;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81c988;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81c990;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81c998;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81c9a0;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81c9a8;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81c9b0;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81c9b8;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81c9c0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81c9c8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81c9d0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81c9d8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81c9e0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81c9e8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81c9f0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81c9f8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81ca00;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81ca08;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ca10;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ca18;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81ca20;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81ca28;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81ca30;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81ca38;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81ca40;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81ca48;
          }
          else if (iVar11 == 0x34) {
            xVar16 = xRam000000011d81ca50;
          }
          else if (iVar11 == 0x35) {
            xVar16 = xRam000000011d81ca58;
          }
          else if (iVar11 == 0x36) {
            xVar16 = xRam000000011d81ca60;
          }
          else if (iVar11 == 0x37) {
            xVar16 = xRam000000011d81ca68;
          }
          else if (iVar11 == 0x38) {
            xVar16 = xRam000000011d81ca70;
          }
          else if (iVar11 == 0x39) {
            xVar16 = xRam000000011d81ca78;
          }
          else if (iVar11 == 0x3a) {
            xVar16 = xRam000000011d81ca80;
          }
          else if (iVar11 == 0x3b) {
            xVar16 = xRam000000011d81ca88;
          }
          else if (iVar11 == 0x3c) {
            xVar16 = xRam000000011d81ca90;
          }
          else if (iVar11 == 0x3d) {
            xVar16 = xRam000000011d81ca98;
          }
          else if (iVar11 == 0x3e) {
            xVar16 = xRam000000011d81caa0;
          }
          else if (iVar11 == 0x3f) {
            xVar16 = xRam000000011d81caa8;
          }
          else if (iVar11 == 0x40) {
            xVar16 = xRam000000011d81cab0;
          }
          else if (iVar11 == 0x41) {
            xVar16 = xRam000000011d81cab8;
          }
          else if (iVar11 == 0x42) {
            xVar16 = xRam000000011d81cac0;
          }
          else if (iVar11 == 0x43) {
            xVar16 = xRam000000011d81cac8;
          }
          else if (iVar11 == 0x44) {
            xVar16 = xRam000000011d81cad0;
          }
          else if (iVar11 == 0x45) {
            xVar16 = xRam000000011d81cad8;
          }
          else if (iVar11 == 0x46) {
            xVar16 = xRam000000011d81cae0;
          }
          else if (iVar11 == 0x47) {
            xVar16 = xRam000000011d81cae8;
          }
          else if (iVar11 == 0x48) {
            xVar16 = xRam000000011d81caf0;
          }
          else {
            xVar16 = xRam000000011d81cb00;
            if (iVar11 != 0x49) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          if (xStack_18._4_4_ == 0) {
            xVar17 = xRam000000011d81c8b8;
          }
          else if (xStack_18._4_4_ == 1) {
            xVar17 = xRam000000011d81c8b0;
          }
          else if (xStack_18._4_4_ == 2) {
            xVar17 = xRam000000011d81c8c0;
          }
          else if (xStack_18._4_4_ == 3) {
            xVar17 = xRam000000011d81c8c8;
          }
          else if (xStack_18._4_4_ == 4) {
            xVar17 = xRam000000011d81c8d0;
          }
          else if (xStack_18._4_4_ == 5) {
            xVar17 = xRam000000011d81c8d8;
          }
          else if (xStack_18._4_4_ == 6) {
            xVar17 = xRam000000011d81c8e0;
          }
          else if (xStack_18._4_4_ == 7) {
            xVar17 = xRam000000011d81c8e8;
          }
          else if (xStack_18._4_4_ == 8) {
            xVar17 = xRam000000011d81c8f0;
          }
          else if (xStack_18._4_4_ == 9) {
            xVar17 = xRam000000011d81c8f8;
          }
          else if (xStack_18._4_4_ == 10) {
            xVar17 = xRam000000011d81c900;
          }
          else if (xStack_18._4_4_ == 0xb) {
            xVar17 = xRam000000011d81c908;
          }
          else if (xStack_18._4_4_ == 0xc) {
            xVar17 = xRam000000011d81c910;
          }
          else if (xStack_18._4_4_ == 0xd) {
            xVar17 = xRam000000011d81c918;
          }
          else if (xStack_18._4_4_ == 0xe) {
            xVar17 = xRam000000011d81c920;
          }
          else if (xStack_18._4_4_ == 0xf) {
            xVar17 = xRam000000011d81c928;
          }
          else if (xStack_18._4_4_ == 0x10) {
            xVar17 = xRam000000011d81c930;
          }
          else if (xStack_18._4_4_ == 0x11) {
            xVar17 = xRam000000011d81c938;
          }
          else if (xStack_18._4_4_ == 0x12) {
            xVar17 = xRam000000011d81c940;
          }
          else if (xStack_18._4_4_ == 0x13) {
            xVar17 = xRam000000011d81c948;
          }
          else if (xStack_18._4_4_ == 0x14) {
            xVar17 = xRam000000011d81c950;
          }
          else if (xStack_18._4_4_ == 0x15) {
            xVar17 = xRam000000011d81c958;
          }
          else if (xStack_18._4_4_ == 0x16) {
            xVar17 = xRam000000011d81c960;
          }
          else if (xStack_18._4_4_ == 0x17) {
            xVar17 = xRam000000011d81c968;
          }
          else if (xStack_18._4_4_ == 0x18) {
            xVar17 = xRam000000011d81c970;
          }
          else if (xStack_18._4_4_ == 0x19) {
            xVar17 = xRam000000011d81c978;
          }
          else if (xStack_18._4_4_ == 0x1a) {
            xVar17 = xRam000000011d81c980;
          }
          else if (xStack_18._4_4_ == 0x1b) {
            xVar17 = xRam000000011d81c988;
          }
          else if (xStack_18._4_4_ == 0x1c) {
            xVar17 = xRam000000011d81c990;
          }
          else if (xStack_18._4_4_ == 0x1d) {
            xVar17 = xRam000000011d81c998;
          }
          else if (xStack_18._4_4_ == 0x1e) {
            xVar17 = xRam000000011d81c9a0;
          }
          else if (xStack_18._4_4_ == 0x1f) {
            xVar17 = xRam000000011d81c9a8;
          }
          else if (xStack_18._4_4_ == 0x20) {
            xVar17 = xRam000000011d81c9b0;
          }
          else if (xStack_18._4_4_ == 0x21) {
            xVar17 = xRam000000011d81c9b8;
          }
          else if (xStack_18._4_4_ == 0x22) {
            xVar17 = xRam000000011d81c9c0;
          }
          else if (xStack_18._4_4_ == 0x23) {
            xVar17 = xRam000000011d81c9c8;
          }
          else if (xStack_18._4_4_ == 0x24) {
            xVar17 = xRam000000011d81c9d0;
          }
          else if (xStack_18._4_4_ == 0x25) {
            xVar17 = xRam000000011d81c9d8;
          }
          else if (xStack_18._4_4_ == 0x26) {
            xVar17 = xRam000000011d81c9e0;
          }
          else if (xStack_18._4_4_ == 0x27) {
            xVar17 = xRam000000011d81c9e8;
          }
          else if (xStack_18._4_4_ == 0x28) {
            xVar17 = xRam000000011d81c9f0;
          }
          else if (xStack_18._4_4_ == 0x29) {
            xVar17 = xRam000000011d81c9f8;
          }
          else if (xStack_18._4_4_ == 0x2a) {
            xVar17 = xRam000000011d81ca00;
          }
          else if (xStack_18._4_4_ == 0x2b) {
            xVar17 = xRam000000011d81ca08;
          }
          else if (xStack_18._4_4_ == 0x2c) {
            xVar17 = xRam000000011d81ca10;
          }
          else if (xStack_18._4_4_ == 0x2d) {
            xVar17 = xRam000000011d81ca18;
          }
          else if (xStack_18._4_4_ == 0x2e) {
            xVar17 = xRam000000011d81ca20;
          }
          else if (xStack_18._4_4_ == 0x2f) {
            xVar17 = xRam000000011d81ca28;
          }
          else if (xStack_18._4_4_ == 0x30) {
            xVar17 = xRam000000011d81ca30;
          }
          else if (xStack_18._4_4_ == 0x31) {
            xVar17 = xRam000000011d81ca38;
          }
          else if (xStack_18._4_4_ == 0x32) {
            xVar17 = xRam000000011d81ca40;
          }
          else if (xStack_18._4_4_ == 0x33) {
            xVar17 = xRam000000011d81ca48;
          }
          else if (xStack_18._4_4_ == 0x34) {
            xVar17 = xRam000000011d81ca50;
          }
          else if (xStack_18._4_4_ == 0x35) {
            xVar17 = xRam000000011d81ca58;
          }
          else if (xStack_18._4_4_ == 0x36) {
            xVar17 = xRam000000011d81ca60;
          }
          else if (xStack_18._4_4_ == 0x37) {
            xVar17 = xRam000000011d81ca68;
          }
          else if (xStack_18._4_4_ == 0x38) {
            xVar17 = xRam000000011d81ca70;
          }
          else if (xStack_18._4_4_ == 0x39) {
            xVar17 = xRam000000011d81ca78;
          }
          else if (xStack_18._4_4_ == 0x3a) {
            xVar17 = xRam000000011d81ca80;
          }
          else if (xStack_18._4_4_ == 0x3b) {
            xVar17 = xRam000000011d81ca88;
          }
          else if (xStack_18._4_4_ == 0x3c) {
            xVar17 = xRam000000011d81ca90;
          }
          else if (xStack_18._4_4_ == 0x3d) {
            xVar17 = xRam000000011d81ca98;
          }
          else if (xStack_18._4_4_ == 0x3e) {
            xVar17 = xRam000000011d81caa0;
          }
          else if (xStack_18._4_4_ == 0x3f) {
            xVar17 = xRam000000011d81caa8;
          }
          else if (xStack_18._4_4_ == 0x40) {
            xVar17 = xRam000000011d81cab0;
          }
          else if (xStack_18._4_4_ == 0x41) {
            xVar17 = xRam000000011d81cab8;
          }
          else if (xStack_18._4_4_ == 0x42) {
            xVar17 = xRam000000011d81cac0;
          }
          else if (xStack_18._4_4_ == 0x43) {
            xVar17 = xRam000000011d81cac8;
          }
          else if (xStack_18._4_4_ == 0x44) {
            xVar17 = xRam000000011d81cad0;
          }
          else if (xStack_18._4_4_ == 0x45) {
            xVar17 = xRam000000011d81cad8;
          }
          else if (xStack_18._4_4_ == 0x46) {
            xVar17 = xRam000000011d81cae0;
          }
          else if (xStack_18._4_4_ == 0x47) {
            xVar17 = xRam000000011d81cae8;
          }
          else if (xStack_18._4_4_ == 0x48) {
            xVar17 = xRam000000011d81caf0;
          }
          else {
            xVar17 = xRam000000011d81cb00;
            if (xStack_18._4_4_ != 0x49) {
              xVar17 = xRam000000011d81caf8;
            }
          }
          if (xStack_20._4_4_ == 0) {
            xVar25 = xRam000000011d81cb10;
          }
          else if (xStack_20._4_4_ == 1) {
            xVar25 = xRam000000011d81cb08;
          }
          else if (xStack_20._4_4_ == 2) {
            xVar25 = xRam000000011d81cb18;
          }
          else {
            xVar25 = xRam000000011d81cb20;
            if (xStack_20._4_4_ != 3) {
              xVar25 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cdc8,xStack_58,xRam000000011d81cd70,0x1a3,
                     *(xunknown4 *)(iRam000000011d81cda0 + uVar30 * 0xa18),xVar16,xVar17,xVar25);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 4);
      if (iVar11 == 0) {
        xVar16 = xRam000000011d81c8b8;
      }
      else if (iVar11 == 1) {
        xVar16 = xRam000000011d81c8b0;
      }
      else if (iVar11 == 2) {
        xVar16 = xRam000000011d81c8c0;
      }
      else if (iVar11 == 3) {
        xVar16 = xRam000000011d81c8c8;
      }
      else if (iVar11 == 4) {
        xVar16 = xRam000000011d81c8d0;
      }
      else if (iVar11 == 5) {
        xVar16 = xRam000000011d81c8d8;
      }
      else if (iVar11 == 6) {
        xVar16 = xRam000000011d81c8e0;
      }
      else if (iVar11 == 7) {
        xVar16 = xRam000000011d81c8e8;
      }
      else if (iVar11 == 8) {
        xVar16 = xRam000000011d81c8f0;
      }
      else if (iVar11 == 9) {
        xVar16 = xRam000000011d81c8f8;
      }
      else if (iVar11 == 10) {
        xVar16 = xRam000000011d81c900;
      }
      else if (iVar11 == 0xb) {
        xVar16 = xRam000000011d81c908;
      }
      else if (iVar11 == 0xc) {
        xVar16 = xRam000000011d81c910;
      }
      else if (iVar11 == 0xd) {
        xVar16 = xRam000000011d81c918;
      }
      else if (iVar11 == 0xe) {
        xVar16 = xRam000000011d81c920;
      }
      else if (iVar11 == 0xf) {
        xVar16 = xRam000000011d81c928;
      }
      else if (iVar11 == 0x10) {
        xVar16 = xRam000000011d81c930;
      }
      else if (iVar11 == 0x11) {
        xVar16 = xRam000000011d81c938;
      }
      else if (iVar11 == 0x12) {
        xVar16 = xRam000000011d81c940;
      }
      else if (iVar11 == 0x13) {
        xVar16 = xRam000000011d81c948;
      }
      else if (iVar11 == 0x14) {
        xVar16 = xRam000000011d81c950;
      }
      else if (iVar11 == 0x15) {
        xVar16 = xRam000000011d81c958;
      }
      else if (iVar11 == 0x16) {
        xVar16 = xRam000000011d81c960;
      }
      else if (iVar11 == 0x17) {
        xVar16 = xRam000000011d81c968;
      }
      else if (iVar11 == 0x18) {
        xVar16 = xRam000000011d81c970;
      }
      else if (iVar11 == 0x19) {
        xVar16 = xRam000000011d81c978;
      }
      else if (iVar11 == 0x1a) {
        xVar16 = xRam000000011d81c980;
      }
      else if (iVar11 == 0x1b) {
        xVar16 = xRam000000011d81c988;
      }
      else if (iVar11 == 0x1c) {
        xVar16 = xRam000000011d81c990;
      }
      else if (iVar11 == 0x1d) {
        xVar16 = xRam000000011d81c998;
      }
      else if (iVar11 == 0x1e) {
        xVar16 = xRam000000011d81c9a0;
      }
      else if (iVar11 == 0x1f) {
        xVar16 = xRam000000011d81c9a8;
      }
      else if (iVar11 == 0x20) {
        xVar16 = xRam000000011d81c9b0;
      }
      else if (iVar11 == 0x21) {
        xVar16 = xRam000000011d81c9b8;
      }
      else if (iVar11 == 0x22) {
        xVar16 = xRam000000011d81c9c0;
      }
      else if (iVar11 == 0x23) {
        xVar16 = xRam000000011d81c9c8;
      }
      else if (iVar11 == 0x24) {
        xVar16 = xRam000000011d81c9d0;
      }
      else if (iVar11 == 0x25) {
        xVar16 = xRam000000011d81c9d8;
      }
      else if (iVar11 == 0x26) {
        xVar16 = xRam000000011d81c9e0;
      }
      else if (iVar11 == 0x27) {
        xVar16 = xRam000000011d81c9e8;
      }
      else if (iVar11 == 0x28) {
        xVar16 = xRam000000011d81c9f0;
      }
      else if (iVar11 == 0x29) {
        xVar16 = xRam000000011d81c9f8;
      }
      else if (iVar11 == 0x2a) {
        xVar16 = xRam000000011d81ca00;
      }
      else if (iVar11 == 0x2b) {
        xVar16 = xRam000000011d81ca08;
      }
      else if (iVar11 == 0x2c) {
        xVar16 = xRam000000011d81ca10;
      }
      else if (iVar11 == 0x2d) {
        xVar16 = xRam000000011d81ca18;
      }
      else if (iVar11 == 0x2e) {
        xVar16 = xRam000000011d81ca20;
      }
      else if (iVar11 == 0x2f) {
        xVar16 = xRam000000011d81ca28;
      }
      else if (iVar11 == 0x30) {
        xVar16 = xRam000000011d81ca30;
      }
      else if (iVar11 == 0x31) {
        xVar16 = xRam000000011d81ca38;
      }
      else if (iVar11 == 0x32) {
        xVar16 = xRam000000011d81ca40;
      }
      else if (iVar11 == 0x33) {
        xVar16 = xRam000000011d81ca48;
      }
      else if (iVar11 == 0x34) {
        xVar16 = xRam000000011d81ca50;
      }
      else if (iVar11 == 0x35) {
        xVar16 = xRam000000011d81ca58;
      }
      else if (iVar11 == 0x36) {
        xVar16 = xRam000000011d81ca60;
      }
      else if (iVar11 == 0x37) {
        xVar16 = xRam000000011d81ca68;
      }
      else if (iVar11 == 0x38) {
        xVar16 = xRam000000011d81ca70;
      }
      else if (iVar11 == 0x39) {
        xVar16 = xRam000000011d81ca78;
      }
      else if (iVar11 == 0x3a) {
        xVar16 = xRam000000011d81ca80;
      }
      else if (iVar11 == 0x3b) {
        xVar16 = xRam000000011d81ca88;
      }
      else if (iVar11 == 0x3c) {
        xVar16 = xRam000000011d81ca90;
      }
      else if (iVar11 == 0x3d) {
        xVar16 = xRam000000011d81ca98;
      }
      else if (iVar11 == 0x3e) {
        xVar16 = xRam000000011d81caa0;
      }
      else if (iVar11 == 0x3f) {
        xVar16 = xRam000000011d81caa8;
      }
      else if (iVar11 == 0x40) {
        xVar16 = xRam000000011d81cab0;
      }
      else if (iVar11 == 0x41) {
        xVar16 = xRam000000011d81cab8;
      }
      else if (iVar11 == 0x42) {
        xVar16 = xRam000000011d81cac0;
      }
      else if (iVar11 == 0x43) {
        xVar16 = xRam000000011d81cac8;
      }
      else if (iVar11 == 0x44) {
        xVar16 = xRam000000011d81cad0;
      }
      else if (iVar11 == 0x45) {
        xVar16 = xRam000000011d81cad8;
      }
      else if (iVar11 == 0x46) {
        xVar16 = xRam000000011d81cae0;
      }
      else if (iVar11 == 0x47) {
        xVar16 = xRam000000011d81cae8;
      }
      else if (iVar11 == 0x48) {
        xVar16 = xRam000000011d81caf0;
      }
      else {
        xVar16 = xRam000000011d81cb00;
        if (iVar11 != 0x49) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      if (xStack_18._4_4_ == 0) {
        xVar17 = xRam000000011d81c8b8;
      }
      else if (xStack_18._4_4_ == 1) {
        xVar17 = xRam000000011d81c8b0;
      }
      else if (xStack_18._4_4_ == 2) {
        xVar17 = xRam000000011d81c8c0;
      }
      else if (xStack_18._4_4_ == 3) {
        xVar17 = xRam000000011d81c8c8;
      }
      else if (xStack_18._4_4_ == 4) {
        xVar17 = xRam000000011d81c8d0;
      }
      else if (xStack_18._4_4_ == 5) {
        xVar17 = xRam000000011d81c8d8;
      }
      else if (xStack_18._4_4_ == 6) {
        xVar17 = xRam000000011d81c8e0;
      }
      else if (xStack_18._4_4_ == 7) {
        xVar17 = xRam000000011d81c8e8;
      }
      else if (xStack_18._4_4_ == 8) {
        xVar17 = xRam000000011d81c8f0;
      }
      else if (xStack_18._4_4_ == 9) {
        xVar17 = xRam000000011d81c8f8;
      }
      else if (xStack_18._4_4_ == 10) {
        xVar17 = xRam000000011d81c900;
      }
      else if (xStack_18._4_4_ == 0xb) {
        xVar17 = xRam000000011d81c908;
      }
      else if (xStack_18._4_4_ == 0xc) {
        xVar17 = xRam000000011d81c910;
      }
      else if (xStack_18._4_4_ == 0xd) {
        xVar17 = xRam000000011d81c918;
      }
      else if (xStack_18._4_4_ == 0xe) {
        xVar17 = xRam000000011d81c920;
      }
      else if (xStack_18._4_4_ == 0xf) {
        xVar17 = xRam000000011d81c928;
      }
      else if (xStack_18._4_4_ == 0x10) {
        xVar17 = xRam000000011d81c930;
      }
      else if (xStack_18._4_4_ == 0x11) {
        xVar17 = xRam000000011d81c938;
      }
      else if (xStack_18._4_4_ == 0x12) {
        xVar17 = xRam000000011d81c940;
      }
      else if (xStack_18._4_4_ == 0x13) {
        xVar17 = xRam000000011d81c948;
      }
      else if (xStack_18._4_4_ == 0x14) {
        xVar17 = xRam000000011d81c950;
      }
      else if (xStack_18._4_4_ == 0x15) {
        xVar17 = xRam000000011d81c958;
      }
      else if (xStack_18._4_4_ == 0x16) {
        xVar17 = xRam000000011d81c960;
      }
      else if (xStack_18._4_4_ == 0x17) {
        xVar17 = xRam000000011d81c968;
      }
      else if (xStack_18._4_4_ == 0x18) {
        xVar17 = xRam000000011d81c970;
      }
      else if (xStack_18._4_4_ == 0x19) {
        xVar17 = xRam000000011d81c978;
      }
      else if (xStack_18._4_4_ == 0x1a) {
        xVar17 = xRam000000011d81c980;
      }
      else if (xStack_18._4_4_ == 0x1b) {
        xVar17 = xRam000000011d81c988;
      }
      else if (xStack_18._4_4_ == 0x1c) {
        xVar17 = xRam000000011d81c990;
      }
      else if (xStack_18._4_4_ == 0x1d) {
        xVar17 = xRam000000011d81c998;
      }
      else if (xStack_18._4_4_ == 0x1e) {
        xVar17 = xRam000000011d81c9a0;
      }
      else if (xStack_18._4_4_ == 0x1f) {
        xVar17 = xRam000000011d81c9a8;
      }
      else if (xStack_18._4_4_ == 0x20) {
        xVar17 = xRam000000011d81c9b0;
      }
      else if (xStack_18._4_4_ == 0x21) {
        xVar17 = xRam000000011d81c9b8;
      }
      else if (xStack_18._4_4_ == 0x22) {
        xVar17 = xRam000000011d81c9c0;
      }
      else if (xStack_18._4_4_ == 0x23) {
        xVar17 = xRam000000011d81c9c8;
      }
      else if (xStack_18._4_4_ == 0x24) {
        xVar17 = xRam000000011d81c9d0;
      }
      else if (xStack_18._4_4_ == 0x25) {
        xVar17 = xRam000000011d81c9d8;
      }
      else if (xStack_18._4_4_ == 0x26) {
        xVar17 = xRam000000011d81c9e0;
      }
      else if (xStack_18._4_4_ == 0x27) {
        xVar17 = xRam000000011d81c9e8;
      }
      else if (xStack_18._4_4_ == 0x28) {
        xVar17 = xRam000000011d81c9f0;
      }
      else if (xStack_18._4_4_ == 0x29) {
        xVar17 = xRam000000011d81c9f8;
      }
      else if (xStack_18._4_4_ == 0x2a) {
        xVar17 = xRam000000011d81ca00;
      }
      else if (xStack_18._4_4_ == 0x2b) {
        xVar17 = xRam000000011d81ca08;
      }
      else if (xStack_18._4_4_ == 0x2c) {
        xVar17 = xRam000000011d81ca10;
      }
      else if (xStack_18._4_4_ == 0x2d) {
        xVar17 = xRam000000011d81ca18;
      }
      else if (xStack_18._4_4_ == 0x2e) {
        xVar17 = xRam000000011d81ca20;
      }
      else if (xStack_18._4_4_ == 0x2f) {
        xVar17 = xRam000000011d81ca28;
      }
      else if (xStack_18._4_4_ == 0x30) {
        xVar17 = xRam000000011d81ca30;
      }
      else if (xStack_18._4_4_ == 0x31) {
        xVar17 = xRam000000011d81ca38;
      }
      else if (xStack_18._4_4_ == 0x32) {
        xVar17 = xRam000000011d81ca40;
      }
      else if (xStack_18._4_4_ == 0x33) {
        xVar17 = xRam000000011d81ca48;
      }
      else if (xStack_18._4_4_ == 0x34) {
        xVar17 = xRam000000011d81ca50;
      }
      else if (xStack_18._4_4_ == 0x35) {
        xVar17 = xRam000000011d81ca58;
      }
      else if (xStack_18._4_4_ == 0x36) {
        xVar17 = xRam000000011d81ca60;
      }
      else if (xStack_18._4_4_ == 0x37) {
        xVar17 = xRam000000011d81ca68;
      }
      else if (xStack_18._4_4_ == 0x38) {
        xVar17 = xRam000000011d81ca70;
      }
      else if (xStack_18._4_4_ == 0x39) {
        xVar17 = xRam000000011d81ca78;
      }
      else if (xStack_18._4_4_ == 0x3a) {
        xVar17 = xRam000000011d81ca80;
      }
      else if (xStack_18._4_4_ == 0x3b) {
        xVar17 = xRam000000011d81ca88;
      }
      else if (xStack_18._4_4_ == 0x3c) {
        xVar17 = xRam000000011d81ca90;
      }
      else if (xStack_18._4_4_ == 0x3d) {
        xVar17 = xRam000000011d81ca98;
      }
      else if (xStack_18._4_4_ == 0x3e) {
        xVar17 = xRam000000011d81caa0;
      }
      else if (xStack_18._4_4_ == 0x3f) {
        xVar17 = xRam000000011d81caa8;
      }
      else if (xStack_18._4_4_ == 0x40) {
        xVar17 = xRam000000011d81cab0;
      }
      else if (xStack_18._4_4_ == 0x41) {
        xVar17 = xRam000000011d81cab8;
      }
      else if (xStack_18._4_4_ == 0x42) {
        xVar17 = xRam000000011d81cac0;
      }
      else if (xStack_18._4_4_ == 0x43) {
        xVar17 = xRam000000011d81cac8;
      }
      else if (xStack_18._4_4_ == 0x44) {
        xVar17 = xRam000000011d81cad0;
      }
      else if (xStack_18._4_4_ == 0x45) {
        xVar17 = xRam000000011d81cad8;
      }
      else if (xStack_18._4_4_ == 0x46) {
        xVar17 = xRam000000011d81cae0;
      }
      else if (xStack_18._4_4_ == 0x47) {
        xVar17 = xRam000000011d81cae8;
      }
      else if (xStack_18._4_4_ == 0x48) {
        xVar17 = xRam000000011d81caf0;
      }
      else {
        xVar17 = xRam000000011d81cb00;
        if (xStack_18._4_4_ != 0x49) {
          xVar17 = xRam000000011d81caf8;
        }
      }
      if (xStack_20._4_4_ == 0) {
        xVar25 = xRam000000011d81cb10;
      }
      else if (xStack_20._4_4_ == 1) {
        xVar25 = xRam000000011d81cb08;
      }
      else if (xStack_20._4_4_ == 2) {
        xVar25 = xRam000000011d81cb18;
      }
      else {
        xVar25 = xRam000000011d81cb20;
        if (xStack_20._4_4_ != 3) {
          xVar25 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x1a3,xRam000000011d81cdd0,
                          *(xunknown4 *)(iRam000000011d81cda0 + uVar30 * 0xa18),xVar16,xVar17,xVar25);
      func_0x00011da349f0(0xf);
      iVar11 = 0xd;
      goto code_r0x00011d8005e0;
    }
    *(xunknown2 *)(pxVar27 + 2) = (xunknown2)uStack_10;
    func_0x00011d8408a0(uStack_10 & 0xffff,0);
    *(xunknown1 *)(pxVar27 + 0x1ff) = 1;
    func_0x00011da349f0(0xf);
code_r0x00011d801370:
    iVar28 = iRam000000011d81cda0 + uVar30 * 0xa18;
    func_0x00011d829cf0(iStack_dc,*(xunknown4 *)(iVar28 + 4));
    func_0x00011d829e20(iStack_dc,*(xunknown2 *)(iVar28 + 8));
    iVar18 = *(int8 *)(iVar28 + 0x318);
    xVar12 = func_0x00011d7ff480();
    *(xunknown4 *)(iVar28 + 0x10) = xVar12;
    *(xunknown1 *)(iVar28 + 0x14) = 1;
    pxVar5 = pxRam000000011d81cd50;
    if ((*(char *)(iVar18 + 0xb2e) == '\0') && (*(char *)(iVar18 + 0xb2c) != '\0')) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
           (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))))
        {
          (*pcVar19)(xRam000000011d81cd80,xStack_58,xRam000000011d81cd70,0x1bb,xRam000000011d81cba8);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x1bb,xRam000000011d81cd90,xRam000000011d81cba8);
      iVar11 = 3;
      goto code_r0x00011d8005e0;
    }
    func_0x00011d730320(pxVar27);
    func_0x00011d740f50(pxVar27);
    func_0x00011ca3625c(iRam000000011d81cda0 + iVar22 + 0x818,0,0xdc);
    uStack_c0 = 0;
    if (*(int8 *)(param_2 + 0x48) != 0) {
      func_0x00011d731620(pxVar27);
      uStack_c0 = 4;
    }
    if (*(int8 *)(param_2 + 0x50) != 0) {
      uStack_c0 = uStack_c0 | 8;
      func_0x00011d731760(pxVar27);
    }
    uVar20 = uStack_c0 | 0x10;
    if (*(int8 *)(param_2 + 0x58) == 0) {
      uVar20 = uStack_c0;
    }
    uVar1 = uVar20 | 0x20;
    if (*(int8 *)(param_2 + 0x60) == 0) {
      uVar1 = uVar20;
    }
    func_0x00011da323f0(xVar15,0x200000);
    pxVar5 = pxRam000000011d81cd50;
    if (*(char *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x7fc) == '\0') {
      func_0x00011da35a50(1,0xffffffff);
      pxVar5 = pxRam000000011d81cd50;
      if (((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)
           ) && (*(int2 *)*pxRam000000011d81cd68 != 0)) && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) {
        if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))
        {
          (*pcVar19)(xRam000000011d81cdd8,xStack_58,xRam000000011d81cd70,0x22d);
        }
        iVar4 = *(int2 *)*pxRam000000011d81cd68;
        if (iVar4 != -1) {
          *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
        }
      }
      if (*(char *)(*(int8 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x318) + 8) == '\0') {
        *piRam000000011d81cdb8 = 1;
        *pxRam000000011d81cde0 = 1;
      }
      func_0x00011d7fdcc0(1);
      if (cVar7 == '\0') {
        func_0x00011d7fdd00(0);
      }
      else {
        func_0x00011d7fdd00(1);
      }
      xStack_86 = 0x101;
      func_0x00011d7fdc50(xVar31,&xStack_86);
      *piRam000000011d81cde8 = 0;
      func_0x00011da32910(xVar15,0xfffbffff);
      pxVar26 = pxRam000000011d81cdf0;
      iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
      *(char *)(pxRam000000011d81cdf0 + 1) = (char)param_1;
      *(xunknown2 *)((int8)pxVar26 + 5) = 0;
      *(xunknown1 *)(pxVar26 + 4) = 0;
      *pxVar26 = *(xunknown4 *)(iVar18 + 0x994);
      *(xunknown4 **)(pxVar26 + 2) = pxVar27;
      xVar9 = func_0x00011d4ec770(*(xunknown2 *)(iVar18 + 8));
      *(xunknown2 *)(iVar18 + 0x16) = xVar9;
      iVar11 = func_0x00011d7402d0();
      if (iVar11 == 0) {
        xVar15 = func_0x00011ca378bc();
        *(xunknown4 *)(iVar18 + 0xa00) = xVar15;
        func_0x00011d70c960(pxVar27);
        pxVar5 = pxRam000000011d81cd50;
        if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) &&
            ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
           ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)))) {
          if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)
             ) {
            (*pcVar19)(xRam000000011d81cdf8,xStack_58,xRam000000011d81cd70,0x266);
          }
          iVar4 = *(int2 *)*pxRam000000011d81cd68;
          if (iVar4 != -1) {
            *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
          }
        }
        iVar10 = func_0x00011d3fcf10(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8));
        pxVar5 = pxRam000000011d81cd50;
        if (((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) &&
             ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) && (*(int2 *)*pxRam000000011d81cd68 != 0)) &&
           (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) {
          if (((*(uint2 *)*pxVar5 & 2) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
            (*pcVar19)(xRam000000011d81ce00,xStack_58,xRam000000011d81cd70,0x268);
          }
          iVar4 = *(int2 *)*pxRam000000011d81cd68;
          if (iVar4 != -1) {
            *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
          }
        }
        iVar11 = 0xb;
        if (iVar10 == 0) {
          iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
          func_0x00011d4009c0(*(xunknown2 *)(iVar18 + 8),xRam000000011d81ce08,pxVar27);
          iVar11 = func_0x00011d7a8dc0(pxVar27,0,1,0);
          pxVar5 = pxRam000000011d81cd50;
          if (iVar11 == 0) {
            if (((*(int8 *)(iVar18 + 0x918) != 0) &&
                ((iVar18 = *(int8 *)(iVar18 + 0x318), *(char *)(iVar18 + 0xb7a) != '\0' ||
                 (*(char *)(iVar18 + 0xb71) != '\0')))) && (*(char *)(iVar18 + 0xb69) == '\0')) {
              if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                if (((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) &&
                     (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) && ((*(uint2 *)*pxVar5 & 2) != 0)) &&
                   (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                  (*pcVar19)(xRam000000011d81ce10,xStack_58,xRam000000011d81cd70,0x27a,xRam000000011d81cd38);
                }
                *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
              }
              func_0x00011ca37134(0,xRam000000011d81cd98,0x27a,xRam000000011d81ce18,xRam000000011d81cd38);
            }
            func_0x00011d70de40(pxVar27);
            func_0x00011d70f560(pxVar27);
            func_0x00011d6fb960(pxVar27);
            func_0x00011d6fbee0(pxVar27);
            iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
            if (*(char *)(*(int8 *)(iVar18 + 0x318) + 0xb2e) != '\0') {
              xStack_b0 = *(xunknown8 *)(pxVar27 + 0x278);
              xStack_a8 = *(xunknown8 *)(pxVar27 + 0x27a);
              xStack_a0 = *(xunknown8 *)(pxVar27 + 0x27c);
              xStack_98 = *(xunknown8 *)(pxVar27 + 0x27e);
              func_0x00011d4081d0(*(xunknown2 *)(iVar18 + 8),&xStack_b0);
            }
            pxVar5 = pxRam000000011d81cd50;
            if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) &&
                ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
               ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)))) {
              if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) &&
                 (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                (*pcVar19)(xRam000000011d81ce20,xStack_58,xRam000000011d81cd70,0x289);
              }
              iVar4 = *(int2 *)*pxRam000000011d81cd68;
              if (iVar4 != -1) {
                *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
              }
            }
            iVar11 = func_0x00011d3ffda0(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8),0);
            pxVar5 = pxRam000000011d81cd50;
            if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
              if (iVar11 != 0) goto code_r0x00011d803ec8;
code_r0x00011d802bdc:
              iVar11 = func_0x00011d3ffda0(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8),0xffff8001);
              pxVar5 = pxRam000000011d81cd50;
              if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) &&
                  ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
                 ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0))))
              {
                if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) &&
                   (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                  (*pcVar19)(xRam000000011d81ce58,xStack_58,xRam000000011d81cd70,0x29a);
                }
                iVar4 = *(int2 *)*pxRam000000011d81cd68;
                if (iVar4 != -1) {
                  *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
                }
              }
              if (iVar11 == 0) {
                iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
                iVar11 = func_0x00011d400b70(*(xunknown2 *)(iVar18 + 8),xRam000000011d81ce60,pxVar27);
                if (iVar11 != 0) goto code_r0x00011d804384;
                if (*(char *)(*(int8 *)(iVar18 + 0x318) + 8) != '\0') {
                  iVar11 = func_0x00011da32e30(xVar31,2,0x21,&uStack_84,1000);
                  pxVar5 = pxRam000000011d81cd50;
                  if (iVar11 == 0) {
                    iVar11 = func_0x00011da32e30(xVar31,1,0x21,&uStack_84,0);
                    pxVar5 = pxRam000000011d81cd50;
                    if (iVar11 == 0xc) {
                      xStack_86 = 0x100;
                      func_0x00011d7fdc50(xVar31,&xStack_86);
                      iVar11 = func_0x00011da32e30(xVar31,2,0x21,&uStack_84,1000);
                      pxVar5 = pxRam000000011d81cd50;
                      if (iVar11 == 0) goto code_r0x00011d8139c0;
                      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                             (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                            ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
                           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                          if (iVar11 == 1) {
                            xVar16 = xRam000000011d81cba0;
                          }
                          else if (iVar11 == 2) {
                            xVar16 = xRam000000011d81cb98;
                          }
                          else if (iVar11 == 3) {
                            xVar16 = xRam000000011d81cba8;
                          }
                          else if (iVar11 == 4) {
                            xVar16 = xRam000000011d81cbb0;
                          }
                          else if (iVar11 == 5) {
                            xVar16 = xRam000000011d81cbb8;
                          }
                          else if (iVar11 == 6) {
                            xVar16 = xRam000000011d81cbc0;
                          }
                          else if (iVar11 == 7) {
                            xVar16 = xRam000000011d81cbc8;
                          }
                          else if (iVar11 == 8) {
                            xVar16 = xRam000000011d81cbd0;
                          }
                          else if (iVar11 == 9) {
                            xVar16 = xRam000000011d81cbd8;
                          }
                          else if (iVar11 == 10) {
                            xVar16 = xRam000000011d81cbe0;
                          }
                          else if (iVar11 == 0xb) {
                            xVar16 = xRam000000011d81cbe8;
                          }
                          else if (iVar11 == 0xc) {
                            xVar16 = xRam000000011d81cbf0;
                          }
                          else if (iVar11 == 0xd) {
                            xVar16 = xRam000000011d81cbf8;
                          }
                          else if (iVar11 == 0xe) {
                            xVar16 = xRam000000011d81cc00;
                          }
                          else if (iVar11 == 0xf) {
                            xVar16 = xRam000000011d81cc08;
                          }
                          else if (iVar11 == 0x10) {
                            xVar16 = xRam000000011d81cc10;
                          }
                          else if (iVar11 == 0x11) {
                            xVar16 = xRam000000011d81cc18;
                          }
                          else if (iVar11 == 0x12) {
                            xVar16 = xRam000000011d81cc20;
                          }
                          else if (iVar11 == 0x13) {
                            xVar16 = xRam000000011d81cc28;
                          }
                          else if (iVar11 == 0x14) {
                            xVar16 = xRam000000011d81cc30;
                          }
                          else if (iVar11 == 0x15) {
                            xVar16 = xRam000000011d81cc38;
                          }
                          else if (iVar11 == 0x16) {
                            xVar16 = xRam000000011d81cc40;
                          }
                          else if (iVar11 == 0x17) {
                            xVar16 = xRam000000011d81cc48;
                          }
                          else if (iVar11 == 0x18) {
                            xVar16 = xRam000000011d81cc50;
                          }
                          else if (iVar11 == 0x19) {
                            xVar16 = xRam000000011d81cc58;
                          }
                          else if (iVar11 == 0x1a) {
                            xVar16 = xRam000000011d81cc60;
                          }
                          else if (iVar11 == 0x1b) {
                            xVar16 = xRam000000011d81cc68;
                          }
                          else if (iVar11 == 0x1c) {
                            xVar16 = xRam000000011d81cc70;
                          }
                          else if (iVar11 == 0x1d) {
                            xVar16 = xRam000000011d81cc78;
                          }
                          else if (iVar11 == 0x1e) {
                            xVar16 = xRam000000011d81cc80;
                          }
                          else if (iVar11 == 0x1f) {
                            xVar16 = xRam000000011d81cc88;
                          }
                          else if (iVar11 == 0x20) {
                            xVar16 = xRam000000011d81cc90;
                          }
                          else if (iVar11 == 0x21) {
                            xVar16 = xRam000000011d81cc98;
                          }
                          else if (iVar11 == 0x22) {
                            xVar16 = xRam000000011d81cca0;
                          }
                          else if (iVar11 == 0x23) {
                            xVar16 = xRam000000011d81cca8;
                          }
                          else if (iVar11 == 0x24) {
                            xVar16 = xRam000000011d81ccb0;
                          }
                          else if (iVar11 == 0x25) {
                            xVar16 = xRam000000011d81ccb8;
                          }
                          else if (iVar11 == 0x26) {
                            xVar16 = xRam000000011d81ccc0;
                          }
                          else if (iVar11 == 0x27) {
                            xVar16 = xRam000000011d81ccc8;
                          }
                          else if (iVar11 == 0x28) {
                            xVar16 = xRam000000011d81ccd0;
                          }
                          else if (iVar11 == 0x29) {
                            xVar16 = xRam000000011d81ccd8;
                          }
                          else if (iVar11 == 0x2a) {
                            xVar16 = xRam000000011d81cce0;
                          }
                          else if (iVar11 == 0x2b) {
                            xVar16 = xRam000000011d81cce8;
                          }
                          else if (iVar11 == 0x2c) {
                            xVar16 = xRam000000011d81ccf0;
                          }
                          else if (iVar11 == 0x2d) {
                            xVar16 = xRam000000011d81ccf8;
                          }
                          else if (iVar11 == 0x2e) {
                            xVar16 = xRam000000011d81cd00;
                          }
                          else if (iVar11 == 0x2f) {
                            xVar16 = xRam000000011d81cd08;
                          }
                          else if (iVar11 == 0x30) {
                            xVar16 = xRam000000011d81cd10;
                          }
                          else if (iVar11 == 0x31) {
                            xVar16 = xRam000000011d81cd18;
                          }
                          else if (iVar11 == 0x32) {
                            xVar16 = xRam000000011d81cd20;
                          }
                          else if (iVar11 == 0x33) {
                            xVar16 = xRam000000011d81cd28;
                          }
                          else {
                            xVar16 = xRam000000011d81cd30;
                            if (iVar11 != 0x34) {
                              xVar16 = xRam000000011d81caf8;
                            }
                          }
                          (*pcVar19)(xRam000000011d81cd80,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x2c7,
                                     xVar16);
                        }
                        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                      }
                      if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xc) {
                        xVar16 = xRam000000011d81cbf0;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      func_0x00011ca37134(0,xRam000000011d81cd98,0x2c7,xRam000000011d81cd90,xVar16);
                    }
                    else {
                      if (iVar11 == 0) {
code_r0x00011d8139c0:
                        pxVar5 = pxRam000000011d81cd50;
                        if (*(char *)(param_2 + 0x1c) != '\0') {
                          if ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0) {
                            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
                                (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                               (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                                (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                              (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x2d3,
                                         xRam000000011d81cc00);
                            }
                            *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
                            pxVar5 = pxRam000000011d81cd50;
                            if (((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0))
                               && (((*(uint2 *)*pxRam000000011d81cd60 & 8) != 0 &&
                                   (((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 &&
                                     ((*(uint2 *)*pxVar5 & 2) != 0)) &&
                                    (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))))) {
                              xVar16 = 0x2d3;
                              goto code_r0x00011d801904;
                            }
                          }
                          goto code_r0x00011d8018ec;
                        }
                        xStack_86 = 0x101;
                        *piRam000000011d81cdb8 = 1;
                        *pxRam000000011d81cde0 = 1;
                        func_0x00011d7fdc50(xVar31,&xStack_86);
                        goto code_r0x00011d804174;
                      }
                      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                            (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                           (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                            (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                          if (iVar11 == 1) {
                            xVar16 = xRam000000011d81cba0;
                          }
                          else if (iVar11 == 2) {
                            xVar16 = xRam000000011d81cb98;
                          }
                          else if (iVar11 == 3) {
                            xVar16 = xRam000000011d81cba8;
                          }
                          else if (iVar11 == 4) {
                            xVar16 = xRam000000011d81cbb0;
                          }
                          else if (iVar11 == 5) {
                            xVar16 = xRam000000011d81cbb8;
                          }
                          else if (iVar11 == 6) {
                            xVar16 = xRam000000011d81cbc0;
                          }
                          else if (iVar11 == 7) {
                            xVar16 = xRam000000011d81cbc8;
                          }
                          else if (iVar11 == 8) {
                            xVar16 = xRam000000011d81cbd0;
                          }
                          else if (iVar11 == 9) {
                            xVar16 = xRam000000011d81cbd8;
                          }
                          else if (iVar11 == 10) {
                            xVar16 = xRam000000011d81cbe0;
                          }
                          else if (iVar11 == 0xb) {
                            xVar16 = xRam000000011d81cbe8;
                          }
                          else if (iVar11 == 0xd) {
                            xVar16 = xRam000000011d81cbf8;
                          }
                          else if (iVar11 == 0xe) {
                            xVar16 = xRam000000011d81cc00;
                          }
                          else if (iVar11 == 0xf) {
                            xVar16 = xRam000000011d81cc08;
                          }
                          else if (iVar11 == 0x10) {
                            xVar16 = xRam000000011d81cc10;
                          }
                          else if (iVar11 == 0x11) {
                            xVar16 = xRam000000011d81cc18;
                          }
                          else if (iVar11 == 0x12) {
                            xVar16 = xRam000000011d81cc20;
                          }
                          else if (iVar11 == 0x13) {
                            xVar16 = xRam000000011d81cc28;
                          }
                          else if (iVar11 == 0x14) {
                            xVar16 = xRam000000011d81cc30;
                          }
                          else if (iVar11 == 0x15) {
                            xVar16 = xRam000000011d81cc38;
                          }
                          else if (iVar11 == 0x16) {
                            xVar16 = xRam000000011d81cc40;
                          }
                          else if (iVar11 == 0x17) {
                            xVar16 = xRam000000011d81cc48;
                          }
                          else if (iVar11 == 0x18) {
                            xVar16 = xRam000000011d81cc50;
                          }
                          else if (iVar11 == 0x19) {
                            xVar16 = xRam000000011d81cc58;
                          }
                          else if (iVar11 == 0x1a) {
                            xVar16 = xRam000000011d81cc60;
                          }
                          else if (iVar11 == 0x1b) {
                            xVar16 = xRam000000011d81cc68;
                          }
                          else if (iVar11 == 0x1c) {
                            xVar16 = xRam000000011d81cc70;
                          }
                          else if (iVar11 == 0x1d) {
                            xVar16 = xRam000000011d81cc78;
                          }
                          else if (iVar11 == 0x1e) {
                            xVar16 = xRam000000011d81cc80;
                          }
                          else if (iVar11 == 0x1f) {
                            xVar16 = xRam000000011d81cc88;
                          }
                          else if (iVar11 == 0x20) {
                            xVar16 = xRam000000011d81cc90;
                          }
                          else if (iVar11 == 0x21) {
                            xVar16 = xRam000000011d81cc98;
                          }
                          else if (iVar11 == 0x22) {
                            xVar16 = xRam000000011d81cca0;
                          }
                          else if (iVar11 == 0x23) {
                            xVar16 = xRam000000011d81cca8;
                          }
                          else if (iVar11 == 0x24) {
                            xVar16 = xRam000000011d81ccb0;
                          }
                          else if (iVar11 == 0x25) {
                            xVar16 = xRam000000011d81ccb8;
                          }
                          else if (iVar11 == 0x26) {
                            xVar16 = xRam000000011d81ccc0;
                          }
                          else if (iVar11 == 0x27) {
                            xVar16 = xRam000000011d81ccc8;
                          }
                          else if (iVar11 == 0x28) {
                            xVar16 = xRam000000011d81ccd0;
                          }
                          else if (iVar11 == 0x29) {
                            xVar16 = xRam000000011d81ccd8;
                          }
                          else if (iVar11 == 0x2a) {
                            xVar16 = xRam000000011d81cce0;
                          }
                          else if (iVar11 == 0x2b) {
                            xVar16 = xRam000000011d81cce8;
                          }
                          else if (iVar11 == 0x2c) {
                            xVar16 = xRam000000011d81ccf0;
                          }
                          else if (iVar11 == 0x2d) {
                            xVar16 = xRam000000011d81ccf8;
                          }
                          else if (iVar11 == 0x2e) {
                            xVar16 = xRam000000011d81cd00;
                          }
                          else if (iVar11 == 0x2f) {
                            xVar16 = xRam000000011d81cd08;
                          }
                          else if (iVar11 == 0x30) {
                            xVar16 = xRam000000011d81cd10;
                          }
                          else if (iVar11 == 0x31) {
                            xVar16 = xRam000000011d81cd18;
                          }
                          else if (iVar11 == 0x32) {
                            xVar16 = xRam000000011d81cd20;
                          }
                          else if (iVar11 == 0x33) {
                            xVar16 = xRam000000011d81cd28;
                          }
                          else {
                            xVar16 = xRam000000011d81cd30;
                            if (iVar11 != 0x34) {
                              xVar16 = xRam000000011d81caf8;
                            }
                          }
                          (*pcVar19)(xRam000000011d81cd80,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x2cc,
                                     xVar16);
                        }
                        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                      }
                      if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      func_0x00011ca37134(0,xRam000000011d81cd98,0x2cc,xRam000000011d81cd90,xVar16);
                    }
                  }
                  else {
                    if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                      if ((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) &&
                          (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                         (((*(uint2 *)*pxVar5 & 2) != 0 &&
                          (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                        if (iVar11 == 1) {
                          xVar16 = xRam000000011d81cba0;
                        }
                        else if (iVar11 == 2) {
                          xVar16 = xRam000000011d81cb98;
                        }
                        else if (iVar11 == 3) {
                          xVar16 = xRam000000011d81cba8;
                        }
                        else if (iVar11 == 4) {
                          xVar16 = xRam000000011d81cbb0;
                        }
                        else if (iVar11 == 5) {
                          xVar16 = xRam000000011d81cbb8;
                        }
                        else if (iVar11 == 6) {
                          xVar16 = xRam000000011d81cbc0;
                        }
                        else if (iVar11 == 7) {
                          xVar16 = xRam000000011d81cbc8;
                        }
                        else if (iVar11 == 8) {
                          xVar16 = xRam000000011d81cbd0;
                        }
                        else if (iVar11 == 9) {
                          xVar16 = xRam000000011d81cbd8;
                        }
                        else if (iVar11 == 10) {
                          xVar16 = xRam000000011d81cbe0;
                        }
                        else if (iVar11 == 0xb) {
                          xVar16 = xRam000000011d81cbe8;
                        }
                        else if (iVar11 == 0xc) {
                          xVar16 = xRam000000011d81cbf0;
                        }
                        else if (iVar11 == 0xd) {
                          xVar16 = xRam000000011d81cbf8;
                        }
                        else if (iVar11 == 0xe) {
                          xVar16 = xRam000000011d81cc00;
                        }
                        else if (iVar11 == 0xf) {
                          xVar16 = xRam000000011d81cc08;
                        }
                        else if (iVar11 == 0x10) {
                          xVar16 = xRam000000011d81cc10;
                        }
                        else if (iVar11 == 0x11) {
                          xVar16 = xRam000000011d81cc18;
                        }
                        else if (iVar11 == 0x12) {
                          xVar16 = xRam000000011d81cc20;
                        }
                        else if (iVar11 == 0x13) {
                          xVar16 = xRam000000011d81cc28;
                        }
                        else if (iVar11 == 0x14) {
                          xVar16 = xRam000000011d81cc30;
                        }
                        else if (iVar11 == 0x15) {
                          xVar16 = xRam000000011d81cc38;
                        }
                        else if (iVar11 == 0x16) {
                          xVar16 = xRam000000011d81cc40;
                        }
                        else if (iVar11 == 0x17) {
                          xVar16 = xRam000000011d81cc48;
                        }
                        else if (iVar11 == 0x18) {
                          xVar16 = xRam000000011d81cc50;
                        }
                        else if (iVar11 == 0x19) {
                          xVar16 = xRam000000011d81cc58;
                        }
                        else if (iVar11 == 0x1a) {
                          xVar16 = xRam000000011d81cc60;
                        }
                        else if (iVar11 == 0x1b) {
                          xVar16 = xRam000000011d81cc68;
                        }
                        else if (iVar11 == 0x1c) {
                          xVar16 = xRam000000011d81cc70;
                        }
                        else if (iVar11 == 0x1d) {
                          xVar16 = xRam000000011d81cc78;
                        }
                        else if (iVar11 == 0x1e) {
                          xVar16 = xRam000000011d81cc80;
                        }
                        else if (iVar11 == 0x1f) {
                          xVar16 = xRam000000011d81cc88;
                        }
                        else if (iVar11 == 0x20) {
                          xVar16 = xRam000000011d81cc90;
                        }
                        else if (iVar11 == 0x21) {
                          xVar16 = xRam000000011d81cc98;
                        }
                        else if (iVar11 == 0x22) {
                          xVar16 = xRam000000011d81cca0;
                        }
                        else if (iVar11 == 0x23) {
                          xVar16 = xRam000000011d81cca8;
                        }
                        else if (iVar11 == 0x24) {
                          xVar16 = xRam000000011d81ccb0;
                        }
                        else if (iVar11 == 0x25) {
                          xVar16 = xRam000000011d81ccb8;
                        }
                        else if (iVar11 == 0x26) {
                          xVar16 = xRam000000011d81ccc0;
                        }
                        else if (iVar11 == 0x27) {
                          xVar16 = xRam000000011d81ccc8;
                        }
                        else if (iVar11 == 0x28) {
                          xVar16 = xRam000000011d81ccd0;
                        }
                        else if (iVar11 == 0x29) {
                          xVar16 = xRam000000011d81ccd8;
                        }
                        else if (iVar11 == 0x2a) {
                          xVar16 = xRam000000011d81cce0;
                        }
                        else if (iVar11 == 0x2b) {
                          xVar16 = xRam000000011d81cce8;
                        }
                        else if (iVar11 == 0x2c) {
                          xVar16 = xRam000000011d81ccf0;
                        }
                        else if (iVar11 == 0x2d) {
                          xVar16 = xRam000000011d81ccf8;
                        }
                        else if (iVar11 == 0x2e) {
                          xVar16 = xRam000000011d81cd00;
                        }
                        else if (iVar11 == 0x2f) {
                          xVar16 = xRam000000011d81cd08;
                        }
                        else if (iVar11 == 0x30) {
                          xVar16 = xRam000000011d81cd10;
                        }
                        else if (iVar11 == 0x31) {
                          xVar16 = xRam000000011d81cd18;
                        }
                        else if (iVar11 == 0x32) {
                          xVar16 = xRam000000011d81cd20;
                        }
                        else if (iVar11 == 0x33) {
                          xVar16 = xRam000000011d81cd28;
                        }
                        else {
                          xVar16 = xRam000000011d81cd30;
                          if (iVar11 != 0x34) {
                            xVar16 = xRam000000011d81caf8;
                          }
                        }
                        (*pcVar19)(xRam000000011d81cd80,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x2b7,
                                   xVar16);
                      }
                      *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    }
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                    func_0x00011ca37134(0,xRam000000011d81cd98,0x2b7,xRam000000011d81cd90,xVar16);
                  }
                  goto code_r0x00011d8005e0;
                }
code_r0x00011d804174:
                puStack_d0 = &uStack_84;
                iVar18 = *(int8 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x318);
                if (((*(char *)(iVar18 + 0xc74) != '\0') &&
                    ((*(char *)(iVar18 + 0xc24) == '\0' || (*(int4 *)(iVar18 + 0xc2c) != 10)))) &&
                   ((*(char *)(iVar18 + 0xc44) == '\0' || (*(int4 *)(iVar18 + 0xc4c) != 10)))) {
                  func_0x00011daf0850(4,2);
                  *pcRam000000011d81ce68 = '\x01';
                }
                func_0x00011d730860(pxVar27,&xStack_78);
                iVar18 = iRam000000011d81ce70;
                *(uint4 *)(iRam000000011d81ce70 + 0x5000) =
                     *(uint4 *)(iRam000000011d81ce70 + 0x5000) & 0xfffffff0 | (uint4)xStack_78 & 0xf;
                uVar20 = *(uint4 *)(iVar18 + 0x5000);
                *(uint4 *)(iVar18 + 0x5000) = uVar20 & 0xfffff000 | uVar20 & 0xff | (xStack_78._4_4_ & 0xf) << 8;
                iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
                xStack_68 = CONCAT44(xVar31,*(xunknown4 *)(iRam000000011d81cda0 + uVar30 * 0xa18));
                pxStack_60 = pxVar27;
                func_0x00011d7fad20(&xStack_68);
                if (*(char *)(*(int8 *)(iVar18 + 0x318) + 8) != '\0') {
                  iVar11 = func_0x00011d70e310(pxVar27);
                  pxVar5 = pxRam000000011d81cd50;
                  if (iVar11 != 0) {
                    if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                      if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                           (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                          ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
                         (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                        if (iVar11 == 1) {
                          xVar16 = xRam000000011d81cba0;
                        }
                        else if (iVar11 == 2) {
                          xVar16 = xRam000000011d81cb98;
                        }
                        else if (iVar11 == 3) {
                          xVar16 = xRam000000011d81cba8;
                        }
                        else if (iVar11 == 4) {
                          xVar16 = xRam000000011d81cbb0;
                        }
                        else if (iVar11 == 5) {
                          xVar16 = xRam000000011d81cbb8;
                        }
                        else if (iVar11 == 6) {
                          xVar16 = xRam000000011d81cbc0;
                        }
                        else if (iVar11 == 7) {
                          xVar16 = xRam000000011d81cbc8;
                        }
                        else if (iVar11 == 8) {
                          xVar16 = xRam000000011d81cbd0;
                        }
                        else if (iVar11 == 9) {
                          xVar16 = xRam000000011d81cbd8;
                        }
                        else if (iVar11 == 10) {
                          xVar16 = xRam000000011d81cbe0;
                        }
                        else if (iVar11 == 0xb) {
                          xVar16 = xRam000000011d81cbe8;
                        }
                        else if (iVar11 == 0xc) {
                          xVar16 = xRam000000011d81cbf0;
                        }
                        else if (iVar11 == 0xd) {
                          xVar16 = xRam000000011d81cbf8;
                        }
                        else if (iVar11 == 0xe) {
                          xVar16 = xRam000000011d81cc00;
                        }
                        else if (iVar11 == 0xf) {
                          xVar16 = xRam000000011d81cc08;
                        }
                        else if (iVar11 == 0x10) {
                          xVar16 = xRam000000011d81cc10;
                        }
                        else if (iVar11 == 0x11) {
                          xVar16 = xRam000000011d81cc18;
                        }
                        else if (iVar11 == 0x12) {
                          xVar16 = xRam000000011d81cc20;
                        }
                        else if (iVar11 == 0x13) {
                          xVar16 = xRam000000011d81cc28;
                        }
                        else if (iVar11 == 0x14) {
                          xVar16 = xRam000000011d81cc30;
                        }
                        else if (iVar11 == 0x15) {
                          xVar16 = xRam000000011d81cc38;
                        }
                        else if (iVar11 == 0x16) {
                          xVar16 = xRam000000011d81cc40;
                        }
                        else if (iVar11 == 0x17) {
                          xVar16 = xRam000000011d81cc48;
                        }
                        else if (iVar11 == 0x18) {
                          xVar16 = xRam000000011d81cc50;
                        }
                        else if (iVar11 == 0x19) {
                          xVar16 = xRam000000011d81cc58;
                        }
                        else if (iVar11 == 0x1a) {
                          xVar16 = xRam000000011d81cc60;
                        }
                        else if (iVar11 == 0x1b) {
                          xVar16 = xRam000000011d81cc68;
                        }
                        else if (iVar11 == 0x1c) {
                          xVar16 = xRam000000011d81cc70;
                        }
                        else if (iVar11 == 0x1d) {
                          xVar16 = xRam000000011d81cc78;
                        }
                        else if (iVar11 == 0x1e) {
                          xVar16 = xRam000000011d81cc80;
                        }
                        else if (iVar11 == 0x1f) {
                          xVar16 = xRam000000011d81cc88;
                        }
                        else if (iVar11 == 0x20) {
                          xVar16 = xRam000000011d81cc90;
                        }
                        else if (iVar11 == 0x21) {
                          xVar16 = xRam000000011d81cc98;
                        }
                        else if (iVar11 == 0x22) {
                          xVar16 = xRam000000011d81cca0;
                        }
                        else if (iVar11 == 0x23) {
                          xVar16 = xRam000000011d81cca8;
                        }
                        else if (iVar11 == 0x24) {
                          xVar16 = xRam000000011d81ccb0;
                        }
                        else if (iVar11 == 0x25) {
                          xVar16 = xRam000000011d81ccb8;
                        }
                        else if (iVar11 == 0x26) {
                          xVar16 = xRam000000011d81ccc0;
                        }
                        else if (iVar11 == 0x27) {
                          xVar16 = xRam000000011d81ccc8;
                        }
                        else if (iVar11 == 0x28) {
                          xVar16 = xRam000000011d81ccd0;
                        }
                        else if (iVar11 == 0x29) {
                          xVar16 = xRam000000011d81ccd8;
                        }
                        else if (iVar11 == 0x2a) {
                          xVar16 = xRam000000011d81cce0;
                        }
                        else if (iVar11 == 0x2b) {
                          xVar16 = xRam000000011d81cce8;
                        }
                        else if (iVar11 == 0x2c) {
                          xVar16 = xRam000000011d81ccf0;
                        }
                        else if (iVar11 == 0x2d) {
                          xVar16 = xRam000000011d81ccf8;
                        }
                        else if (iVar11 == 0x2e) {
                          xVar16 = xRam000000011d81cd00;
                        }
                        else if (iVar11 == 0x2f) {
                          xVar16 = xRam000000011d81cd08;
                        }
                        else if (iVar11 == 0x30) {
                          xVar16 = xRam000000011d81cd10;
                        }
                        else if (iVar11 == 0x31) {
                          xVar16 = xRam000000011d81cd18;
                        }
                        else if (iVar11 == 0x32) {
                          xVar16 = xRam000000011d81cd20;
                        }
                        else if (iVar11 == 0x33) {
                          xVar16 = xRam000000011d81cd28;
                        }
                        else {
                          xVar16 = xRam000000011d81cd30;
                          if (iVar11 != 0x34) {
                            xVar16 = xRam000000011d81caf8;
                          }
                        }
                        (*pcVar19)(xRam000000011d81ce78,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x2f9,
                                   xVar16);
                      }
                      *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    }
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                    func_0x00011ca37134(0,xRam000000011d81cd98,0x2f9,xRam000000011d81ce80,xVar16);
                  }
                  iVar11 = func_0x00011d70f740(pxVar27);
                  pxVar5 = pxRam000000011d81cd50;
                  if (iVar11 != 0) {
                    if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                      if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                          (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                         (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                          (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                        if (iVar11 == 1) {
                          xVar16 = xRam000000011d81cba0;
                        }
                        else if (iVar11 == 2) {
                          xVar16 = xRam000000011d81cb98;
                        }
                        else if (iVar11 == 3) {
                          xVar16 = xRam000000011d81cba8;
                        }
                        else if (iVar11 == 4) {
                          xVar16 = xRam000000011d81cbb0;
                        }
                        else if (iVar11 == 5) {
                          xVar16 = xRam000000011d81cbb8;
                        }
                        else if (iVar11 == 6) {
                          xVar16 = xRam000000011d81cbc0;
                        }
                        else if (iVar11 == 7) {
                          xVar16 = xRam000000011d81cbc8;
                        }
                        else if (iVar11 == 8) {
                          xVar16 = xRam000000011d81cbd0;
                        }
                        else if (iVar11 == 9) {
                          xVar16 = xRam000000011d81cbd8;
                        }
                        else if (iVar11 == 10) {
                          xVar16 = xRam000000011d81cbe0;
                        }
                        else if (iVar11 == 0xb) {
                          xVar16 = xRam000000011d81cbe8;
                        }
                        else if (iVar11 == 0xc) {
                          xVar16 = xRam000000011d81cbf0;
                        }
                        else if (iVar11 == 0xd) {
                          xVar16 = xRam000000011d81cbf8;
                        }
                        else if (iVar11 == 0xe) {
                          xVar16 = xRam000000011d81cc00;
                        }
                        else if (iVar11 == 0xf) {
                          xVar16 = xRam000000011d81cc08;
                        }
                        else if (iVar11 == 0x10) {
                          xVar16 = xRam000000011d81cc10;
                        }
                        else if (iVar11 == 0x11) {
                          xVar16 = xRam000000011d81cc18;
                        }
                        else if (iVar11 == 0x12) {
                          xVar16 = xRam000000011d81cc20;
                        }
                        else if (iVar11 == 0x13) {
                          xVar16 = xRam000000011d81cc28;
                        }
                        else if (iVar11 == 0x14) {
                          xVar16 = xRam000000011d81cc30;
                        }
                        else if (iVar11 == 0x15) {
                          xVar16 = xRam000000011d81cc38;
                        }
                        else if (iVar11 == 0x16) {
                          xVar16 = xRam000000011d81cc40;
                        }
                        else if (iVar11 == 0x17) {
                          xVar16 = xRam000000011d81cc48;
                        }
                        else if (iVar11 == 0x18) {
                          xVar16 = xRam000000011d81cc50;
                        }
                        else if (iVar11 == 0x19) {
                          xVar16 = xRam000000011d81cc58;
                        }
                        else if (iVar11 == 0x1a) {
                          xVar16 = xRam000000011d81cc60;
                        }
                        else if (iVar11 == 0x1b) {
                          xVar16 = xRam000000011d81cc68;
                        }
                        else if (iVar11 == 0x1c) {
                          xVar16 = xRam000000011d81cc70;
                        }
                        else if (iVar11 == 0x1d) {
                          xVar16 = xRam000000011d81cc78;
                        }
                        else if (iVar11 == 0x1e) {
                          xVar16 = xRam000000011d81cc80;
                        }
                        else if (iVar11 == 0x1f) {
                          xVar16 = xRam000000011d81cc88;
                        }
                        else if (iVar11 == 0x20) {
                          xVar16 = xRam000000011d81cc90;
                        }
                        else if (iVar11 == 0x21) {
                          xVar16 = xRam000000011d81cc98;
                        }
                        else if (iVar11 == 0x22) {
                          xVar16 = xRam000000011d81cca0;
                        }
                        else if (iVar11 == 0x23) {
                          xVar16 = xRam000000011d81cca8;
                        }
                        else if (iVar11 == 0x24) {
                          xVar16 = xRam000000011d81ccb0;
                        }
                        else if (iVar11 == 0x25) {
                          xVar16 = xRam000000011d81ccb8;
                        }
                        else if (iVar11 == 0x26) {
                          xVar16 = xRam000000011d81ccc0;
                        }
                        else if (iVar11 == 0x27) {
                          xVar16 = xRam000000011d81ccc8;
                        }
                        else if (iVar11 == 0x28) {
                          xVar16 = xRam000000011d81ccd0;
                        }
                        else if (iVar11 == 0x29) {
                          xVar16 = xRam000000011d81ccd8;
                        }
                        else if (iVar11 == 0x2a) {
                          xVar16 = xRam000000011d81cce0;
                        }
                        else if (iVar11 == 0x2b) {
                          xVar16 = xRam000000011d81cce8;
                        }
                        else if (iVar11 == 0x2c) {
                          xVar16 = xRam000000011d81ccf0;
                        }
                        else if (iVar11 == 0x2d) {
                          xVar16 = xRam000000011d81ccf8;
                        }
                        else if (iVar11 == 0x2e) {
                          xVar16 = xRam000000011d81cd00;
                        }
                        else if (iVar11 == 0x2f) {
                          xVar16 = xRam000000011d81cd08;
                        }
                        else if (iVar11 == 0x30) {
                          xVar16 = xRam000000011d81cd10;
                        }
                        else if (iVar11 == 0x31) {
                          xVar16 = xRam000000011d81cd18;
                        }
                        else if (iVar11 == 0x32) {
                          xVar16 = xRam000000011d81cd20;
                        }
                        else if (iVar11 == 0x33) {
                          xVar16 = xRam000000011d81cd28;
                        }
                        else {
                          xVar16 = xRam000000011d81cd30;
                          if (iVar11 != 0x34) {
                            xVar16 = xRam000000011d81caf8;
                          }
                        }
                        (*pcVar19)(xRam000000011d81ce88,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x2ff,
                                   xVar16);
                      }
                      *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    }
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                    func_0x00011ca37134(0,xRam000000011d81cd98,0x2ff,xRam000000011d81ce90,xVar16);
                  }
                  iVar11 = func_0x00011d6fbb30(pxVar27);
                  pxVar5 = pxRam000000011d81cd50;
                  if (iVar11 != 0) {
                    if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                      if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                          (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                         (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                          (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                        if (iVar11 == 1) {
                          xVar16 = xRam000000011d81cba0;
                        }
                        else if (iVar11 == 2) {
                          xVar16 = xRam000000011d81cb98;
                        }
                        else if (iVar11 == 3) {
                          xVar16 = xRam000000011d81cba8;
                        }
                        else if (iVar11 == 4) {
                          xVar16 = xRam000000011d81cbb0;
                        }
                        else if (iVar11 == 5) {
                          xVar16 = xRam000000011d81cbb8;
                        }
                        else if (iVar11 == 6) {
                          xVar16 = xRam000000011d81cbc0;
                        }
                        else if (iVar11 == 7) {
                          xVar16 = xRam000000011d81cbc8;
                        }
                        else if (iVar11 == 8) {
                          xVar16 = xRam000000011d81cbd0;
                        }
                        else if (iVar11 == 9) {
                          xVar16 = xRam000000011d81cbd8;
                        }
                        else if (iVar11 == 10) {
                          xVar16 = xRam000000011d81cbe0;
                        }
                        else if (iVar11 == 0xb) {
                          xVar16 = xRam000000011d81cbe8;
                        }
                        else if (iVar11 == 0xc) {
                          xVar16 = xRam000000011d81cbf0;
                        }
                        else if (iVar11 == 0xd) {
                          xVar16 = xRam000000011d81cbf8;
                        }
                        else if (iVar11 == 0xe) {
                          xVar16 = xRam000000011d81cc00;
                        }
                        else if (iVar11 == 0xf) {
                          xVar16 = xRam000000011d81cc08;
                        }
                        else if (iVar11 == 0x10) {
                          xVar16 = xRam000000011d81cc10;
                        }
                        else if (iVar11 == 0x11) {
                          xVar16 = xRam000000011d81cc18;
                        }
                        else if (iVar11 == 0x12) {
                          xVar16 = xRam000000011d81cc20;
                        }
                        else if (iVar11 == 0x13) {
                          xVar16 = xRam000000011d81cc28;
                        }
                        else if (iVar11 == 0x14) {
                          xVar16 = xRam000000011d81cc30;
                        }
                        else if (iVar11 == 0x15) {
                          xVar16 = xRam000000011d81cc38;
                        }
                        else if (iVar11 == 0x16) {
                          xVar16 = xRam000000011d81cc40;
                        }
                        else if (iVar11 == 0x17) {
                          xVar16 = xRam000000011d81cc48;
                        }
                        else if (iVar11 == 0x18) {
                          xVar16 = xRam000000011d81cc50;
                        }
                        else if (iVar11 == 0x19) {
                          xVar16 = xRam000000011d81cc58;
                        }
                        else if (iVar11 == 0x1a) {
                          xVar16 = xRam000000011d81cc60;
                        }
                        else if (iVar11 == 0x1b) {
                          xVar16 = xRam000000011d81cc68;
                        }
                        else if (iVar11 == 0x1c) {
                          xVar16 = xRam000000011d81cc70;
                        }
                        else if (iVar11 == 0x1d) {
                          xVar16 = xRam000000011d81cc78;
                        }
                        else if (iVar11 == 0x1e) {
                          xVar16 = xRam000000011d81cc80;
                        }
                        else if (iVar11 == 0x1f) {
                          xVar16 = xRam000000011d81cc88;
                        }
                        else if (iVar11 == 0x20) {
                          xVar16 = xRam000000011d81cc90;
                        }
                        else if (iVar11 == 0x21) {
                          xVar16 = xRam000000011d81cc98;
                        }
                        else if (iVar11 == 0x22) {
                          xVar16 = xRam000000011d81cca0;
                        }
                        else if (iVar11 == 0x23) {
                          xVar16 = xRam000000011d81cca8;
                        }
                        else if (iVar11 == 0x24) {
                          xVar16 = xRam000000011d81ccb0;
                        }
                        else if (iVar11 == 0x25) {
                          xVar16 = xRam000000011d81ccb8;
                        }
                        else if (iVar11 == 0x26) {
                          xVar16 = xRam000000011d81ccc0;
                        }
                        else if (iVar11 == 0x27) {
                          xVar16 = xRam000000011d81ccc8;
                        }
                        else if (iVar11 == 0x28) {
                          xVar16 = xRam000000011d81ccd0;
                        }
                        else if (iVar11 == 0x29) {
                          xVar16 = xRam000000011d81ccd8;
                        }
                        else if (iVar11 == 0x2a) {
                          xVar16 = xRam000000011d81cce0;
                        }
                        else if (iVar11 == 0x2b) {
                          xVar16 = xRam000000011d81cce8;
                        }
                        else if (iVar11 == 0x2c) {
                          xVar16 = xRam000000011d81ccf0;
                        }
                        else if (iVar11 == 0x2d) {
                          xVar16 = xRam000000011d81ccf8;
                        }
                        else if (iVar11 == 0x2e) {
                          xVar16 = xRam000000011d81cd00;
                        }
                        else if (iVar11 == 0x2f) {
                          xVar16 = xRam000000011d81cd08;
                        }
                        else if (iVar11 == 0x30) {
                          xVar16 = xRam000000011d81cd10;
                        }
                        else if (iVar11 == 0x31) {
                          xVar16 = xRam000000011d81cd18;
                        }
                        else if (iVar11 == 0x32) {
                          xVar16 = xRam000000011d81cd20;
                        }
                        else if (iVar11 == 0x33) {
                          xVar16 = xRam000000011d81cd28;
                        }
                        else {
                          xVar16 = xRam000000011d81cd30;
                          if (iVar11 != 0x34) {
                            xVar16 = xRam000000011d81caf8;
                          }
                        }
                        (*pcVar19)(xRam000000011d81ce98,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x305,
                                   xVar16);
                      }
                      *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    }
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                    func_0x00011ca37134(0,xRam000000011d81cd98,0x305,xRam000000011d81cea0,xVar16);
                  }
                }
                iVar11 = func_0x00011da32e30(xVar31,0x800000,0x20,puStack_d0,0);
                pxVar5 = pxRam000000011d81cd50;
                if (iVar11 != 0xc) {
                  if (*(char *)(param_2 + 0x1c) == '\0') goto code_r0x00011d814d58;
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                    if (((((*(uint2 *)*pxRam000000011d81cd60 & 4) != 0) &&
                         (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) && ((*(uint2 *)*pxVar5 & 2) != 0))
                       && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x310,xRam000000011d81cc00);
                    }
                    *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
                    pxVar5 = pxRam000000011d81cd50;
                    if ((((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0)) &&
                        (((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0 &&
                         ((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 &&
                          ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)))))) &&
                       (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      xVar16 = 0x310;
                      goto code_r0x00011d801904;
                    }
                  }
                  goto code_r0x00011d8018ec;
                }
                iVar11 = func_0x00011d728350(pxVar27,iStack_dc);
                if (iVar11 != 0) goto code_r0x00011d8005e0;
                *pcRam000000011d81cea8 = '\x01';
                iVar11 = func_0x00011d715030(pxVar27,*piRam000000011d81cde8);
                iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
                *(int4 *)(iVar18 + 0x4a0) = iVar11;
                pxVar5 = pxRam000000011d81cd50;
                if (iVar11 != 0) {
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d814e14:
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                  }
                  else {
                    if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                         (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                        ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
                       (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      iVar11 = *(int4 *)(iVar18 + 0x4a0);
                      if (iVar11 == 0) {
                        xVar16 = xRam000000011d81cd38;
                      }
                      else if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xc) {
                        xVar16 = xRam000000011d81cbf0;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar19)(xRam000000011d81ceb0,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x326,xVar16)
                      ;
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4a0);
                    if (iVar11 != 0) goto code_r0x00011d814e14;
                    xVar16 = xRam000000011d81cd38;
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x326,xRam000000011d81ceb8,xVar16);
                }
                iVar11 = func_0x00011d716cd0(pxVar27,*piRam000000011d81cde8);
                iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
                *(int4 *)(iVar18 + 0x4a4) = iVar11;
                pxVar5 = pxRam000000011d81cd50;
                if (iVar11 != 0) {
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d81505c:
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                  }
                  else {
                    if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                        (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                       (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                        (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                      iVar11 = *(int4 *)(iVar18 + 0x4a4);
                      if (iVar11 == 0) {
                        xVar16 = xRam000000011d81cd38;
                      }
                      else if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xc) {
                        xVar16 = xRam000000011d81cbf0;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar19)(xRam000000011d81cec0,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x32c,xVar16)
                      ;
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4a4);
                    if (iVar11 != 0) goto code_r0x00011d81505c;
                    xVar16 = xRam000000011d81cd38;
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x32c,xRam000000011d81cec8,xVar16);
                }
                iVar11 = func_0x00011d719050(pxVar27,*piRam000000011d81cde8);
                iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
                *(int4 *)(iVar18 + 0x4a8) = iVar11;
                pxVar5 = pxRam000000011d81cd50;
                if (iVar11 != 0) {
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d8152a4:
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                  }
                  else {
                    if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                        (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                       (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                        (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                      iVar11 = *(int4 *)(iVar18 + 0x4a8);
                      if (iVar11 == 0) {
                        xVar16 = xRam000000011d81cd38;
                      }
                      else if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xc) {
                        xVar16 = xRam000000011d81cbf0;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar19)(xRam000000011d81ced0,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x332,xVar16)
                      ;
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4a8);
                    if (iVar11 != 0) goto code_r0x00011d8152a4;
                    xVar16 = xRam000000011d81cd38;
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x332,xRam000000011d81ced8,xVar16);
                }
                iVar11 = func_0x00011d71e910(pxVar27);
                iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
                *(int4 *)(iVar18 + 0x4ac) = iVar11;
                pxVar5 = pxRam000000011d81cd50;
                if (iVar11 != 0) {
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d8154e0:
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                  }
                  else {
                    if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                         (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                        ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
                       (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      iVar11 = *(int4 *)(iVar18 + 0x4ac);
                      if (iVar11 == 0) {
                        xVar16 = xRam000000011d81cd38;
                      }
                      else if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xc) {
                        xVar16 = xRam000000011d81cbf0;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar19)(xRam000000011d81cee0,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x338,xVar16)
                      ;
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4ac);
                    if (iVar11 != 0) goto code_r0x00011d8154e0;
                    xVar16 = xRam000000011d81cd38;
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x338,xRam000000011d81cee8,xVar16);
                }
                iVar11 = func_0x00011d7188b0(pxVar27);
                iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
                *(int4 *)(iVar18 + 0x4b0) = iVar11;
                pxVar5 = pxRam000000011d81cd50;
                if (iVar11 != 0) {
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d81571c:
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                  }
                  else {
                    if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                        (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                       (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                        (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                      iVar11 = *(int4 *)(iVar18 + 0x4b0);
                      if (iVar11 == 0) {
                        xVar16 = xRam000000011d81cd38;
                      }
                      else if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xc) {
                        xVar16 = xRam000000011d81cbf0;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar19)(xRam000000011d81cef0,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x33e,xVar16)
                      ;
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4b0);
                    if (iVar11 != 0) goto code_r0x00011d81571c;
                    xVar16 = xRam000000011d81cd38;
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x33e,xRam000000011d81cef8,xVar16);
                }
                iVar11 = func_0x00011d724e80(pxVar27);
                iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
                *(int4 *)(iVar18 + 0x4b4) = iVar11;
                pxVar5 = pxRam000000011d81cd50;
                if (iVar11 != 0) {
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d815958:
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                  }
                  else {
                    if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                        (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                       (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                        (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                      iVar11 = *(int4 *)(iVar18 + 0x4b4);
                      if (iVar11 == 0) {
                        xVar16 = xRam000000011d81cd38;
                      }
                      else if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xc) {
                        xVar16 = xRam000000011d81cbf0;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar19)(xRam000000011d81cf00,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x344,xVar16)
                      ;
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4b4);
                    if (iVar11 != 0) goto code_r0x00011d815958;
                    xVar16 = xRam000000011d81cd38;
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x344,xRam000000011d81cf08,xVar16);
                }
                iVar11 = func_0x00011d72e290(pxVar27);
                iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
                *(int4 *)(iVar18 + 0x4b8) = iVar11;
                pxVar5 = pxRam000000011d81cd50;
                if (iVar11 != 0) {
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d815b94:
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                  }
                  else {
                    if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                         (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                        ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
                       (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      iVar11 = *(int4 *)(iVar18 + 0x4b8);
                      if (iVar11 == 0) {
                        xVar16 = xRam000000011d81cd38;
                      }
                      else if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xc) {
                        xVar16 = xRam000000011d81cbf0;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar19)(xRam000000011d81cf10,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x34a,xVar16)
                      ;
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4b8);
                    if (iVar11 != 0) goto code_r0x00011d815b94;
                    xVar16 = xRam000000011d81cd38;
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x34a,xRam000000011d81cf18,xVar16);
                }
                iVar11 = func_0x00011d719530(pxVar27);
                iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
                *(int4 *)(iVar18 + 0x4bc) = iVar11;
                pxVar5 = pxRam000000011d81cd50;
                if (iVar11 != 0) {
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d815dd0:
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cba0;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb98;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cba8;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cbb0;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cbb8;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cbc0;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cbc8;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cbd0;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cbd8;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cbe0;
                    }
                    else if (iVar11 == 0xb) {
                      xVar16 = xRam000000011d81cbe8;
                    }
                    else if (iVar11 == 0xc) {
                      xVar16 = xRam000000011d81cbf0;
                    }
                    else if (iVar11 == 0xd) {
                      xVar16 = xRam000000011d81cbf8;
                    }
                    else if (iVar11 == 0xe) {
                      xVar16 = xRam000000011d81cc00;
                    }
                    else if (iVar11 == 0xf) {
                      xVar16 = xRam000000011d81cc08;
                    }
                    else if (iVar11 == 0x10) {
                      xVar16 = xRam000000011d81cc10;
                    }
                    else if (iVar11 == 0x11) {
                      xVar16 = xRam000000011d81cc18;
                    }
                    else if (iVar11 == 0x12) {
                      xVar16 = xRam000000011d81cc20;
                    }
                    else if (iVar11 == 0x13) {
                      xVar16 = xRam000000011d81cc28;
                    }
                    else if (iVar11 == 0x14) {
                      xVar16 = xRam000000011d81cc30;
                    }
                    else if (iVar11 == 0x15) {
                      xVar16 = xRam000000011d81cc38;
                    }
                    else if (iVar11 == 0x16) {
                      xVar16 = xRam000000011d81cc40;
                    }
                    else if (iVar11 == 0x17) {
                      xVar16 = xRam000000011d81cc48;
                    }
                    else if (iVar11 == 0x18) {
                      xVar16 = xRam000000011d81cc50;
                    }
                    else if (iVar11 == 0x19) {
                      xVar16 = xRam000000011d81cc58;
                    }
                    else if (iVar11 == 0x1a) {
                      xVar16 = xRam000000011d81cc60;
                    }
                    else if (iVar11 == 0x1b) {
                      xVar16 = xRam000000011d81cc68;
                    }
                    else if (iVar11 == 0x1c) {
                      xVar16 = xRam000000011d81cc70;
                    }
                    else if (iVar11 == 0x1d) {
                      xVar16 = xRam000000011d81cc78;
                    }
                    else if (iVar11 == 0x1e) {
                      xVar16 = xRam000000011d81cc80;
                    }
                    else if (iVar11 == 0x1f) {
                      xVar16 = xRam000000011d81cc88;
                    }
                    else if (iVar11 == 0x20) {
                      xVar16 = xRam000000011d81cc90;
                    }
                    else if (iVar11 == 0x21) {
                      xVar16 = xRam000000011d81cc98;
                    }
                    else if (iVar11 == 0x22) {
                      xVar16 = xRam000000011d81cca0;
                    }
                    else if (iVar11 == 0x23) {
                      xVar16 = xRam000000011d81cca8;
                    }
                    else if (iVar11 == 0x24) {
                      xVar16 = xRam000000011d81ccb0;
                    }
                    else if (iVar11 == 0x25) {
                      xVar16 = xRam000000011d81ccb8;
                    }
                    else if (iVar11 == 0x26) {
                      xVar16 = xRam000000011d81ccc0;
                    }
                    else if (iVar11 == 0x27) {
                      xVar16 = xRam000000011d81ccc8;
                    }
                    else if (iVar11 == 0x28) {
                      xVar16 = xRam000000011d81ccd0;
                    }
                    else if (iVar11 == 0x29) {
                      xVar16 = xRam000000011d81ccd8;
                    }
                    else if (iVar11 == 0x2a) {
                      xVar16 = xRam000000011d81cce0;
                    }
                    else if (iVar11 == 0x2b) {
                      xVar16 = xRam000000011d81cce8;
                    }
                    else if (iVar11 == 0x2c) {
                      xVar16 = xRam000000011d81ccf0;
                    }
                    else if (iVar11 == 0x2d) {
                      xVar16 = xRam000000011d81ccf8;
                    }
                    else if (iVar11 == 0x2e) {
                      xVar16 = xRam000000011d81cd00;
                    }
                    else if (iVar11 == 0x2f) {
                      xVar16 = xRam000000011d81cd08;
                    }
                    else if (iVar11 == 0x30) {
                      xVar16 = xRam000000011d81cd10;
                    }
                    else if (iVar11 == 0x31) {
                      xVar16 = xRam000000011d81cd18;
                    }
                    else if (iVar11 == 0x32) {
                      xVar16 = xRam000000011d81cd20;
                    }
                    else if (iVar11 == 0x33) {
                      xVar16 = xRam000000011d81cd28;
                    }
                    else {
                      xVar16 = xRam000000011d81cd30;
                      if (iVar11 != 0x34) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                  }
                  else {
                    if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                        (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                       (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                        (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                      iVar11 = *(int4 *)(iVar18 + 0x4bc);
                      if (iVar11 == 0) {
                        xVar16 = xRam000000011d81cd38;
                      }
                      else if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xc) {
                        xVar16 = xRam000000011d81cbf0;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar19)(xRam000000011d81cf20,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x350,xVar16)
                      ;
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4bc);
                    if (iVar11 != 0) goto code_r0x00011d815dd0;
                    xVar16 = xRam000000011d81cd38;
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x350,xRam000000011d81cf28,xVar16);
                }
                puStack_d0 = &uStack_84;
                uVar20 = *puRam000000011d81cf30;
                *puRam000000011d81cf30 = uVar20 + 1;
                if (1 < uVar20 + 1) {
                  func_0x00011d7fde70();
                }
                pxVar26 = pxRam000000011d81cdf0;
                func_0x00011d7aa690(pxRam000000011d81cdf0);
                pxVar5 = pxRam000000011d81cd50;
                if (*(char *)(param_2 + 0x1c) != '\0') {
                  if ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0) {
                    if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
                        (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                       (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                        (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                      (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x359,xRam000000011d81cc00);
                    }
                    *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
                    pxVar5 = pxRam000000011d81cd50;
                    if (((((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0)) &&
                         ((*(uint2 *)*pxRam000000011d81cd60 & 8) != 0)) &&
                        ((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 && ((*(uint2 *)*pxVar5 & 2) != 0))))
                       && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      xVar16 = 0x359;
code_r0x00011d801904:
                      (*pcVar19)(xRam000000011d81cdc0,xStack_58,xRam000000011d81cd70,xVar16);
                      iVar11 = 0xe;
                      goto code_r0x00011d8005e0;
                    }
                  }
                  goto code_r0x00011d8018ec;
                }
                func_0x00011d846360(0,0);
                func_0x00011da46b50();
                iVar11 = func_0x00011da32e30(xVar31,0x800000,0x20,puStack_d0,0);
                pxVar5 = pxRam000000011d81cd50;
                if (iVar11 == 0xc) {
                  if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) &&
                      ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
                     ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)
                      ))) {
                    if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) &&
                       (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      (*pcVar19)(xRam000000011d81cf38,xStack_58,xRam000000011d81cd70,0x371);
                    }
                    iVar4 = *(int2 *)*pxRam000000011d81cd68;
                    if (iVar4 != -1) {
                      *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
                    }
                  }
                  uVar20 = *puRam000000011d81cf40;
                  *puRam000000011d81cf40 = uVar20 + 1;
                  if (1 < uVar20 + 1) {
                    func_0x00011d7fdda8();
                  }
                  iVar11 = func_0x00011d3ff560(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8),1);
                  pxVar5 = pxRam000000011d81cd50;
                  if (((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) &&
                       ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) && (*(int2 *)*pxRam000000011d81cd68 != 0))
                     && (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) {
                    if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) &&
                       (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      (*pcVar19)(xRam000000011d81cf48,xStack_58,xRam000000011d81cd70,0x376);
                    }
                    iVar4 = *(int2 *)*pxRam000000011d81cd68;
                    if (iVar4 != -1) {
                      *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
                    }
                  }
                  if (iVar11 == 0) goto code_r0x00011d806b64;
                  iVar18 = func_0x00011d418ed0(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8));
                  func_0x00011d7ff510(pxVar27,0x2000001,uStack_84,&xStack_80);
                  pxVar5 = pxRam000000011d81cd50;
                  if (iVar18 == 0) {
                    if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                      if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                          (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                         (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                          (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                        if (iVar11 == 1) {
                          xVar16 = xRam000000011d81cb30;
                        }
                        else if (iVar11 == 2) {
                          xVar16 = xRam000000011d81cb28;
                        }
                        else if (iVar11 == 3) {
                          xVar16 = xRam000000011d81cb38;
                        }
                        else if (iVar11 == 4) {
                          xVar16 = xRam000000011d81cb40;
                        }
                        else if (iVar11 == 5) {
                          xVar16 = xRam000000011d81cb48;
                        }
                        else if (iVar11 == 6) {
                          xVar16 = xRam000000011d81cb50;
                        }
                        else if (iVar11 == 7) {
                          xVar16 = xRam000000011d81cb58;
                        }
                        else if (iVar11 == 8) {
                          xVar16 = xRam000000011d81cb60;
                        }
                        else if (iVar11 == 9) {
                          xVar16 = xRam000000011d81cb68;
                        }
                        else if (iVar11 == 10) {
                          xVar16 = xRam000000011d81cb70;
                        }
                        else if (iVar11 == 0x101) {
                          xVar16 = xRam000000011d81cb78;
                        }
                        else if (iVar11 == 0x102) {
                          xVar16 = xRam000000011d81cb80;
                        }
                        else if (iVar11 == 0x103) {
                          xVar16 = xRam000000011d81cb88;
                        }
                        else {
                          xVar16 = xRam000000011d81cb90;
                          if (iVar11 != 0x104) {
                            xVar16 = xRam000000011d81caf8;
                          }
                        }
                        (*pcVar19)(xRam000000011d81cf50,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x37e,
                                   xVar16,xRam000000011d81cba8);
                      }
                      *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                    }
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cb30;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb28;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cb38;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cb40;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cb48;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cb50;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cb58;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cb60;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cb68;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cb70;
                    }
                    else if (iVar11 == 0x101) {
                      xVar16 = xRam000000011d81cb78;
                    }
                    else if (iVar11 == 0x102) {
                      xVar16 = xRam000000011d81cb80;
                    }
                    else if (iVar11 == 0x103) {
                      xVar16 = xRam000000011d81cb88;
                    }
                    else {
                      xVar16 = xRam000000011d81cb90;
                      if (iVar11 != 0x104) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                    xVar25 = 0x37e;
                    xVar17 = xRam000000011d81cf58;
                    goto code_r0x00011d80282c;
                  }
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                    if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                         (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                        ((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0)) &&
                       (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cb30;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb28;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cb38;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cb40;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cb48;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cb50;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cb58;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cb60;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cb68;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cb70;
                      }
                      else if (iVar11 == 0x101) {
                        xVar16 = xRam000000011d81cb78;
                      }
                      else if (iVar11 == 0x102) {
                        xVar16 = xRam000000011d81cb80;
                      }
                      else if (iVar11 == 0x103) {
                        xVar16 = xRam000000011d81cb88;
                      }
                      else {
                        xVar16 = xRam000000011d81cb90;
                        if (iVar11 != 0x104) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar19)(xRam000000011d81ce30,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x37c,xVar16,
                                 iVar18 + 2,iVar18 + 0x22,iVar18 + 0x42,xStack_80);
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                  }
                  iStack_d8 = iVar18 + 0x42;
                  if (iVar11 == 1) {
                    xVar16 = xRam000000011d81cb30;
                  }
                  else if (iVar11 == 2) {
                    xVar16 = xRam000000011d81cb28;
                  }
                  else if (iVar11 == 3) {
                    xVar16 = xRam000000011d81cb38;
                  }
                  else if (iVar11 == 4) {
                    xVar16 = xRam000000011d81cb40;
                  }
                  else if (iVar11 == 5) {
                    xVar16 = xRam000000011d81cb48;
                  }
                  else if (iVar11 == 6) {
                    xVar16 = xRam000000011d81cb50;
                  }
                  else if (iVar11 == 7) {
                    xVar16 = xRam000000011d81cb58;
                  }
                  else if (iVar11 == 8) {
                    xVar16 = xRam000000011d81cb60;
                  }
                  else if (iVar11 == 9) {
                    xVar16 = xRam000000011d81cb68;
                  }
                  else if (iVar11 == 10) {
                    xVar16 = xRam000000011d81cb70;
                  }
                  else if (iVar11 == 0x101) {
                    xVar16 = xRam000000011d81cb78;
                  }
                  else if (iVar11 == 0x102) {
                    xVar16 = xRam000000011d81cb80;
                  }
                  else if (iVar11 == 0x103) {
                    xVar16 = xRam000000011d81cb88;
                  }
                  else {
                    xVar16 = xRam000000011d81cb90;
                    if (iVar11 != 0x104) {
                      xVar16 = xRam000000011d81caf8;
                    }
                  }
                  iVar11 = 3;
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x37c,xRam000000011d81ce38,xVar16,iVar18 + 2,
                                      iVar18 + 0x22,iStack_d8,xStack_80);
                }
                else {
                  if (*(char *)(param_2 + 0x1c) != '\0') {
                    if ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0) {
                      if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
                          (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                         (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                          (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                        (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x367,xRam000000011d81cc00);
                      }
                      *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
                      pxVar5 = pxRam000000011d81cd50;
                      if (((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0)) &&
                         (((*(uint2 *)*pxRam000000011d81cd60 & 8) != 0 &&
                          (((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 && ((*(uint2 *)*pxVar5 & 2) != 0))
                           && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))))) {
                        xVar16 = 0x367;
                        goto code_r0x00011d801904;
                      }
                    }
                    goto code_r0x00011d8018ec;
                  }
                  *(xunknown1 *)(pxVar26 + 4) = 1;
                  func_0x00011d7fdf38(param_2);
                  iVar11 = 0x33;
                }
              }
              else {
                iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
                iVar28 = func_0x00011d418ed0(*(xunknown2 *)(iVar18 + 8));
                func_0x00011d7ff510(pxVar27,0x2000001,uStack_84,&xStack_80);
                pxVar5 = pxRam000000011d81cd50;
                if (iVar28 == 0) {
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                    if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                        (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                       (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                        (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                      iVar18 = *(int8 *)(iVar18 + 0x318);
                      (*pcVar19)(xRam000000011d81ce40,xStack_58,xRam000000011d81cd70,0x2a3,
                                 *(xunknown4 *)(iVar18 + 0xb00),*(xunknown4 *)(iVar18 + 0xb04),
                                 *(xunknown4 *)(iVar18 + 0xba4),*(xunknown4 *)(iVar18 + 0xba8));
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                  }
                  xVar16 = 0x2a3;
                  iVar18 = *(int8 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x318);
                  xVar15 = *(xunknown4 *)(iVar18 + 0xb00);
                  xVar12 = *(xunknown4 *)(iVar18 + 0xb04);
                  xVar2 = *(xunknown4 *)(iVar18 + 0xba4);
                  xVar3 = *(xunknown4 *)(iVar18 + 0xba8);
                  goto code_r0x00011d804374;
                }
                if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                  if ((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) &&
                      (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                     (((*(uint2 *)*pxRam000000011d81cd50 & 2) != 0 &&
                      (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cb30;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb28;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cb38;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cb40;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cb48;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cb50;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cb58;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cb60;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cb68;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cb70;
                    }
                    else if (iVar11 == 0x101) {
                      xVar16 = xRam000000011d81cb78;
                    }
                    else if (iVar11 == 0x102) {
                      xVar16 = xRam000000011d81cb80;
                    }
                    else if (iVar11 == 0x103) {
                      xVar16 = xRam000000011d81cb88;
                    }
                    else {
                      xVar16 = xRam000000011d81cb90;
                      if (iVar11 != 0x104) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                    (*pcVar19)(xRam000000011d81ce30,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x2a1,xVar16,
                               iVar28 + 2,iVar28 + 0x22,iVar28 + 0x42,xStack_80);
                  }
                  *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                }
                iStack_d8 = iVar28 + 0x42;
                if (iVar11 == 1) {
                  xVar16 = xRam000000011d81cb30;
                }
                else if (iVar11 == 2) {
                  xVar16 = xRam000000011d81cb28;
                }
                else if (iVar11 == 3) {
                  xVar16 = xRam000000011d81cb38;
                }
                else if (iVar11 == 4) {
                  xVar16 = xRam000000011d81cb40;
                }
                else if (iVar11 == 5) {
                  xVar16 = xRam000000011d81cb48;
                }
                else if (iVar11 == 6) {
                  xVar16 = xRam000000011d81cb50;
                }
                else if (iVar11 == 7) {
                  xVar16 = xRam000000011d81cb58;
                }
                else if (iVar11 == 8) {
                  xVar16 = xRam000000011d81cb60;
                }
                else if (iVar11 == 9) {
                  xVar16 = xRam000000011d81cb68;
                }
                else if (iVar11 == 10) {
                  xVar16 = xRam000000011d81cb70;
                }
                else if (iVar11 == 0x101) {
                  xVar16 = xRam000000011d81cb78;
                }
                else if (iVar11 == 0x102) {
                  xVar16 = xRam000000011d81cb80;
                }
                else if (iVar11 == 0x103) {
                  xVar16 = xRam000000011d81cb88;
                }
                else {
                  xVar16 = xRam000000011d81cb90;
                  if (iVar11 != 0x104) {
                    xVar16 = xRam000000011d81caf8;
                  }
                }
                iVar11 = 3;
                func_0x00011ca37134(0,xRam000000011d81cd98,0x2a1,xRam000000011d81ce38,xVar16,iVar28 + 2,iVar28 + 0x22,
                                    iStack_d8,xStack_80);
              }
            }
            else {
              if (((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) == 0) || (*(int2 *)*pxRam000000011d81cd68 == 0)) {
                if (iVar11 == 0) goto code_r0x00011d802bb0;
              }
              else {
                iVar10 = func_0x00011da31800(&xStack_58);
                if (iVar10 == 0) {
                  if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) &&
                     (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                    (*pcVar19)(xRam000000011d81ce28,xStack_58,xRam000000011d81cd70,0x28b);
                  }
                  iVar4 = *(int2 *)*pxRam000000011d81cd68;
                  if (iVar4 != -1) {
                    *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
                  }
                }
                if (iVar11 == 0) {
                  if ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) == 0) goto code_r0x00011d802bdc;
code_r0x00011d802bb0:
                  if ((((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0) && (*(int2 *)*pxRam000000011d81cd68 != 0))
                     && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) {
                    if (((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0) &&
                       (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      (*pcVar19)(xRam000000011d81ce50,xStack_58,xRam000000011d81cd70,0x298);
                    }
                    iVar4 = *(int2 *)*pxRam000000011d81cd68;
                    if (iVar4 != -1) {
                      *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
                    }
                  }
                  goto code_r0x00011d802bdc;
                }
              }
code_r0x00011d803ec8:
              iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
              iVar28 = func_0x00011d418ed0(*(xunknown2 *)(iVar18 + 8));
              func_0x00011d7ff510(pxVar27,0x2000001,uStack_84,&xStack_80);
              pxVar5 = pxRam000000011d81cd50;
              if (iVar28 == 0) {
                if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                  if (((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) &&
                       (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) && ((*(uint2 *)*pxVar5 & 2) != 0)) &&
                     (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                    iVar18 = *(int8 *)(iVar18 + 0x318);
                    (*pcVar19)(xRam000000011d81ce40,xStack_58,xRam000000011d81cd70,0x294,
                               *(xunknown4 *)(iVar18 + 0xb00),*(xunknown4 *)(iVar18 + 0xb04),
                               *(xunknown4 *)(iVar18 + 0xba4),*(xunknown4 *)(iVar18 + 0xba8));
                  }
                  *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                }
                xVar16 = 0x294;
                iVar18 = *(int8 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x318);
                xVar15 = *(xunknown4 *)(iVar18 + 0xb00);
                xVar12 = *(xunknown4 *)(iVar18 + 0xb04);
                xVar2 = *(xunknown4 *)(iVar18 + 0xba4);
                xVar3 = *(xunknown4 *)(iVar18 + 0xba8);
code_r0x00011d804374:
                func_0x00011ca37134(0,xRam000000011d81cd98,xVar16,xRam000000011d81ce48,xVar15,xVar12,xVar2,xVar3);
code_r0x00011d804384:
                iVar11 = 3;
              }
              else {
                if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                  if ((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) &&
                      (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                     (((*(uint2 *)*pxRam000000011d81cd50 & 2) != 0 &&
                      (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                    if (iVar11 == 1) {
                      xVar16 = xRam000000011d81cb30;
                    }
                    else if (iVar11 == 2) {
                      xVar16 = xRam000000011d81cb28;
                    }
                    else if (iVar11 == 3) {
                      xVar16 = xRam000000011d81cb38;
                    }
                    else if (iVar11 == 4) {
                      xVar16 = xRam000000011d81cb40;
                    }
                    else if (iVar11 == 5) {
                      xVar16 = xRam000000011d81cb48;
                    }
                    else if (iVar11 == 6) {
                      xVar16 = xRam000000011d81cb50;
                    }
                    else if (iVar11 == 7) {
                      xVar16 = xRam000000011d81cb58;
                    }
                    else if (iVar11 == 8) {
                      xVar16 = xRam000000011d81cb60;
                    }
                    else if (iVar11 == 9) {
                      xVar16 = xRam000000011d81cb68;
                    }
                    else if (iVar11 == 10) {
                      xVar16 = xRam000000011d81cb70;
                    }
                    else if (iVar11 == 0x101) {
                      xVar16 = xRam000000011d81cb78;
                    }
                    else if (iVar11 == 0x102) {
                      xVar16 = xRam000000011d81cb80;
                    }
                    else if (iVar11 == 0x103) {
                      xVar16 = xRam000000011d81cb88;
                    }
                    else {
                      xVar16 = xRam000000011d81cb90;
                      if (iVar11 != 0x104) {
                        xVar16 = xRam000000011d81caf8;
                      }
                    }
                    (*pcVar19)(xRam000000011d81ce30,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x292,xVar16,
                               iVar28 + 2,iVar28 + 0x22,iVar28 + 0x42,xStack_80);
                  }
                  *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                }
                iStack_d8 = iVar28 + 0x42;
                if (iVar11 == 1) {
                  xVar16 = xRam000000011d81cb30;
                }
                else if (iVar11 == 2) {
                  xVar16 = xRam000000011d81cb28;
                }
                else if (iVar11 == 3) {
                  xVar16 = xRam000000011d81cb38;
                }
                else if (iVar11 == 4) {
                  xVar16 = xRam000000011d81cb40;
                }
                else if (iVar11 == 5) {
                  xVar16 = xRam000000011d81cb48;
                }
                else if (iVar11 == 6) {
                  xVar16 = xRam000000011d81cb50;
                }
                else if (iVar11 == 7) {
                  xVar16 = xRam000000011d81cb58;
                }
                else if (iVar11 == 8) {
                  xVar16 = xRam000000011d81cb60;
                }
                else if (iVar11 == 9) {
                  xVar16 = xRam000000011d81cb68;
                }
                else if (iVar11 == 10) {
                  xVar16 = xRam000000011d81cb70;
                }
                else if (iVar11 == 0x101) {
                  xVar16 = xRam000000011d81cb78;
                }
                else if (iVar11 == 0x102) {
                  xVar16 = xRam000000011d81cb80;
                }
                else if (iVar11 == 0x103) {
                  xVar16 = xRam000000011d81cb88;
                }
                else {
                  xVar16 = xRam000000011d81cb90;
                  if (iVar11 != 0x104) {
                    xVar16 = xRam000000011d81caf8;
                  }
                }
                iVar11 = 3;
                func_0x00011ca37134(0,xRam000000011d81cd98,0x292,xRam000000011d81ce38,xVar16,iVar28 + 2,iVar28 + 0x22,
                                    iStack_d8,xStack_80);
              }
            }
          }
        }
      }
      goto code_r0x00011d8005e0;
    }
    if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
       && ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)))) {
      if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cf60,xStack_58,xRam000000011d81cd70,0x387);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    *pxRam000000011d81cde0 = 1;
    func_0x00011d7fdcc0(1);
    if (cVar7 == '\0') {
      func_0x00011d7fdd00(0);
    }
    else {
      func_0x00011d7fdd00(1);
    }
    *piRam000000011d81cde8 = *piRam000000011d81cde8 + 1;
    func_0x00011da32910(xVar15,0xfffbffff);
    pxVar5 = pxRam000000011d81cd50;
    if (((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
        && (*(int2 *)*pxRam000000011d81cd68 != 0)) && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) {
      if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cf68,xStack_58,xRam000000011d81cd70,0x39f);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    iVar11 = func_0x00011d7a8dc0(pxVar27,0,1,0);
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
           (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))))
        {
          if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cd80,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x3a2,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar11 == 1) {
        xVar16 = xRam000000011d81cba0;
      }
      else if (iVar11 == 2) {
        xVar16 = xRam000000011d81cb98;
      }
      else if (iVar11 == 3) {
        xVar16 = xRam000000011d81cba8;
      }
      else if (iVar11 == 4) {
        xVar16 = xRam000000011d81cbb0;
      }
      else if (iVar11 == 5) {
        xVar16 = xRam000000011d81cbb8;
      }
      else if (iVar11 == 6) {
        xVar16 = xRam000000011d81cbc0;
      }
      else if (iVar11 == 7) {
        xVar16 = xRam000000011d81cbc8;
      }
      else if (iVar11 == 8) {
        xVar16 = xRam000000011d81cbd0;
      }
      else if (iVar11 == 9) {
        xVar16 = xRam000000011d81cbd8;
      }
      else if (iVar11 == 10) {
        xVar16 = xRam000000011d81cbe0;
      }
      else if (iVar11 == 0xb) {
        xVar16 = xRam000000011d81cbe8;
      }
      else if (iVar11 == 0xc) {
        xVar16 = xRam000000011d81cbf0;
      }
      else if (iVar11 == 0xd) {
        xVar16 = xRam000000011d81cbf8;
      }
      else if (iVar11 == 0xe) {
        xVar16 = xRam000000011d81cc00;
      }
      else if (iVar11 == 0xf) {
        xVar16 = xRam000000011d81cc08;
      }
      else if (iVar11 == 0x10) {
        xVar16 = xRam000000011d81cc10;
      }
      else if (iVar11 == 0x11) {
        xVar16 = xRam000000011d81cc18;
      }
      else if (iVar11 == 0x12) {
        xVar16 = xRam000000011d81cc20;
      }
      else if (iVar11 == 0x13) {
        xVar16 = xRam000000011d81cc28;
      }
      else if (iVar11 == 0x14) {
        xVar16 = xRam000000011d81cc30;
      }
      else if (iVar11 == 0x15) {
        xVar16 = xRam000000011d81cc38;
      }
      else if (iVar11 == 0x16) {
        xVar16 = xRam000000011d81cc40;
      }
      else if (iVar11 == 0x17) {
        xVar16 = xRam000000011d81cc48;
      }
      else if (iVar11 == 0x18) {
        xVar16 = xRam000000011d81cc50;
      }
      else if (iVar11 == 0x19) {
        xVar16 = xRam000000011d81cc58;
      }
      else if (iVar11 == 0x1a) {
        xVar16 = xRam000000011d81cc60;
      }
      else if (iVar11 == 0x1b) {
        xVar16 = xRam000000011d81cc68;
      }
      else if (iVar11 == 0x1c) {
        xVar16 = xRam000000011d81cc70;
      }
      else if (iVar11 == 0x1d) {
        xVar16 = xRam000000011d81cc78;
      }
      else if (iVar11 == 0x1e) {
        xVar16 = xRam000000011d81cc80;
      }
      else if (iVar11 == 0x1f) {
        xVar16 = xRam000000011d81cc88;
      }
      else if (iVar11 == 0x20) {
        xVar16 = xRam000000011d81cc90;
      }
      else if (iVar11 == 0x21) {
        xVar16 = xRam000000011d81cc98;
      }
      else if (iVar11 == 0x22) {
        xVar16 = xRam000000011d81cca0;
      }
      else if (iVar11 == 0x23) {
        xVar16 = xRam000000011d81cca8;
      }
      else if (iVar11 == 0x24) {
        xVar16 = xRam000000011d81ccb0;
      }
      else if (iVar11 == 0x25) {
        xVar16 = xRam000000011d81ccb8;
      }
      else if (iVar11 == 0x26) {
        xVar16 = xRam000000011d81ccc0;
      }
      else if (iVar11 == 0x27) {
        xVar16 = xRam000000011d81ccc8;
      }
      else if (iVar11 == 0x28) {
        xVar16 = xRam000000011d81ccd0;
      }
      else if (iVar11 == 0x29) {
        xVar16 = xRam000000011d81ccd8;
      }
      else if (iVar11 == 0x2a) {
        xVar16 = xRam000000011d81cce0;
      }
      else if (iVar11 == 0x2b) {
        xVar16 = xRam000000011d81cce8;
      }
      else if (iVar11 == 0x2c) {
        xVar16 = xRam000000011d81ccf0;
      }
      else if (iVar11 == 0x2d) {
        xVar16 = xRam000000011d81ccf8;
      }
      else if (iVar11 == 0x2e) {
        xVar16 = xRam000000011d81cd00;
      }
      else if (iVar11 == 0x2f) {
        xVar16 = xRam000000011d81cd08;
      }
      else if (iVar11 == 0x30) {
        xVar16 = xRam000000011d81cd10;
      }
      else if (iVar11 == 0x31) {
        xVar16 = xRam000000011d81cd18;
      }
      else if (iVar11 == 0x32) {
        xVar16 = xRam000000011d81cd20;
      }
      else if (iVar11 == 0x33) {
        xVar16 = xRam000000011d81cd28;
      }
      else {
        xVar16 = xRam000000011d81cd30;
        if (iVar11 != 0x34) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x3a2,xRam000000011d81cd90,xVar16);
      goto code_r0x00011d8005e0;
    }
    iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
    if ((*(int8 *)(iVar18 + 0x918) != 0) &&
       (((iVar18 = *(int8 *)(iVar18 + 0x318), *(char *)(iVar18 + 0xb7a) != '\0' || (*(char *)(iVar18 + 0xb71) != '\0')
         ) && (*(char *)(iVar18 + 0xb69) == '\0')))) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
           (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))))
        {
          (*pcVar19)(xRam000000011d81ce10,xStack_58,xRam000000011d81cd70,0x3a8,xRam000000011d81cd38);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x3a8,xRam000000011d81ce18,xRam000000011d81cd38);
    }
    func_0x00011d70de40(pxVar27);
    func_0x00011d70f560(pxVar27);
    func_0x00011d6fb960(pxVar27);
    func_0x00011d6fbee0(pxVar27);
    pxVar5 = pxRam000000011d81cd50;
    if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
       && ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)))) {
      if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cf70,xStack_58,xRam000000011d81cd70,0x3b1);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    iVar11 = func_0x00011d400b70(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8),xRam000000011d81ce60,
                                 pxVar27);
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
             (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
            ((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0)) &&
           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
          if (iVar11 == 1) {
            xVar16 = xRam000000011d81cb30;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb28;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cb38;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cb40;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cb48;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cb50;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cb58;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cb60;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cb68;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cb70;
          }
          else if (iVar11 == 0x101) {
            xVar16 = xRam000000011d81cb78;
          }
          else if (iVar11 == 0x102) {
            xVar16 = xRam000000011d81cb80;
          }
          else if (iVar11 == 0x103) {
            xVar16 = xRam000000011d81cb88;
          }
          else {
            xVar16 = xRam000000011d81cb90;
            if (iVar11 != 0x104) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cf78,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x3b5,xVar16,
                     xRam000000011d81cba8);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar11 == 1) {
        xVar16 = xRam000000011d81cb30;
      }
      else if (iVar11 == 2) {
        xVar16 = xRam000000011d81cb28;
      }
      else if (iVar11 == 3) {
        xVar16 = xRam000000011d81cb38;
      }
      else if (iVar11 == 4) {
        xVar16 = xRam000000011d81cb40;
      }
      else if (iVar11 == 5) {
        xVar16 = xRam000000011d81cb48;
      }
      else if (iVar11 == 6) {
        xVar16 = xRam000000011d81cb50;
      }
      else if (iVar11 == 7) {
        xVar16 = xRam000000011d81cb58;
      }
      else if (iVar11 == 8) {
        xVar16 = xRam000000011d81cb60;
      }
      else if (iVar11 == 9) {
        xVar16 = xRam000000011d81cb68;
      }
      else if (iVar11 == 10) {
        xVar16 = xRam000000011d81cb70;
      }
      else if (iVar11 == 0x101) {
        xVar16 = xRam000000011d81cb78;
      }
      else if (iVar11 == 0x102) {
        xVar16 = xRam000000011d81cb80;
      }
      else if (iVar11 == 0x103) {
        xVar16 = xRam000000011d81cb88;
      }
      else {
        xVar16 = xRam000000011d81cb90;
        if (iVar11 != 0x104) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      xVar25 = 0x3b5;
      xVar17 = xRam000000011d81cf80;
code_r0x00011d80282c:
      func_0x00011ca37134(0,xRam000000011d81cd98,xVar25,xVar17,xVar16,xRam000000011d81cba8);
      iVar11 = 3;
      goto code_r0x00011d8005e0;
    }
    if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
       && ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)))) {
      if (((*(uint2 *)*pxVar5 & 2) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cf88,xStack_58,xRam000000011d81cd70,0x3bb);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    iVar11 = func_0x00011da32e30(xVar31,0x40000,0,&uStack_84,1000);
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
             (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
          if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cd80,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x3be,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar11 == 1) {
        xVar16 = xRam000000011d81cba0;
      }
      else if (iVar11 == 2) {
        xVar16 = xRam000000011d81cb98;
      }
      else if (iVar11 == 3) {
        xVar16 = xRam000000011d81cba8;
      }
      else if (iVar11 == 4) {
        xVar16 = xRam000000011d81cbb0;
      }
      else if (iVar11 == 5) {
        xVar16 = xRam000000011d81cbb8;
      }
      else if (iVar11 == 6) {
        xVar16 = xRam000000011d81cbc0;
      }
      else if (iVar11 == 7) {
        xVar16 = xRam000000011d81cbc8;
      }
      else if (iVar11 == 8) {
        xVar16 = xRam000000011d81cbd0;
      }
      else if (iVar11 == 9) {
        xVar16 = xRam000000011d81cbd8;
      }
      else if (iVar11 == 10) {
        xVar16 = xRam000000011d81cbe0;
      }
      else if (iVar11 == 0xb) {
        xVar16 = xRam000000011d81cbe8;
      }
      else if (iVar11 == 0xc) {
        xVar16 = xRam000000011d81cbf0;
      }
      else if (iVar11 == 0xd) {
        xVar16 = xRam000000011d81cbf8;
      }
      else if (iVar11 == 0xe) {
        xVar16 = xRam000000011d81cc00;
      }
      else if (iVar11 == 0xf) {
        xVar16 = xRam000000011d81cc08;
      }
      else if (iVar11 == 0x10) {
        xVar16 = xRam000000011d81cc10;
      }
      else if (iVar11 == 0x11) {
        xVar16 = xRam000000011d81cc18;
      }
      else if (iVar11 == 0x12) {
        xVar16 = xRam000000011d81cc20;
      }
      else if (iVar11 == 0x13) {
        xVar16 = xRam000000011d81cc28;
      }
      else if (iVar11 == 0x14) {
        xVar16 = xRam000000011d81cc30;
      }
      else if (iVar11 == 0x15) {
        xVar16 = xRam000000011d81cc38;
      }
      else if (iVar11 == 0x16) {
        xVar16 = xRam000000011d81cc40;
      }
      else if (iVar11 == 0x17) {
        xVar16 = xRam000000011d81cc48;
      }
      else if (iVar11 == 0x18) {
        xVar16 = xRam000000011d81cc50;
      }
      else if (iVar11 == 0x19) {
        xVar16 = xRam000000011d81cc58;
      }
      else if (iVar11 == 0x1a) {
        xVar16 = xRam000000011d81cc60;
      }
      else if (iVar11 == 0x1b) {
        xVar16 = xRam000000011d81cc68;
      }
      else if (iVar11 == 0x1c) {
        xVar16 = xRam000000011d81cc70;
      }
      else if (iVar11 == 0x1d) {
        xVar16 = xRam000000011d81cc78;
      }
      else if (iVar11 == 0x1e) {
        xVar16 = xRam000000011d81cc80;
      }
      else if (iVar11 == 0x1f) {
        xVar16 = xRam000000011d81cc88;
      }
      else if (iVar11 == 0x20) {
        xVar16 = xRam000000011d81cc90;
      }
      else if (iVar11 == 0x21) {
        xVar16 = xRam000000011d81cc98;
      }
      else if (iVar11 == 0x22) {
        xVar16 = xRam000000011d81cca0;
      }
      else if (iVar11 == 0x23) {
        xVar16 = xRam000000011d81cca8;
      }
      else if (iVar11 == 0x24) {
        xVar16 = xRam000000011d81ccb0;
      }
      else if (iVar11 == 0x25) {
        xVar16 = xRam000000011d81ccb8;
      }
      else if (iVar11 == 0x26) {
        xVar16 = xRam000000011d81ccc0;
      }
      else if (iVar11 == 0x27) {
        xVar16 = xRam000000011d81ccc8;
      }
      else if (iVar11 == 0x28) {
        xVar16 = xRam000000011d81ccd0;
      }
      else if (iVar11 == 0x29) {
        xVar16 = xRam000000011d81ccd8;
      }
      else if (iVar11 == 0x2a) {
        xVar16 = xRam000000011d81cce0;
      }
      else if (iVar11 == 0x2b) {
        xVar16 = xRam000000011d81cce8;
      }
      else if (iVar11 == 0x2c) {
        xVar16 = xRam000000011d81ccf0;
      }
      else if (iVar11 == 0x2d) {
        xVar16 = xRam000000011d81ccf8;
      }
      else if (iVar11 == 0x2e) {
        xVar16 = xRam000000011d81cd00;
      }
      else if (iVar11 == 0x2f) {
        xVar16 = xRam000000011d81cd08;
      }
      else if (iVar11 == 0x30) {
        xVar16 = xRam000000011d81cd10;
      }
      else if (iVar11 == 0x31) {
        xVar16 = xRam000000011d81cd18;
      }
      else if (iVar11 == 0x32) {
        xVar16 = xRam000000011d81cd20;
      }
      else if (iVar11 == 0x33) {
        xVar16 = xRam000000011d81cd28;
      }
      else {
        xVar16 = xRam000000011d81cd30;
        if (iVar11 != 0x34) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x3be,xRam000000011d81cd90,xVar16);
      goto code_r0x00011d8005e0;
    }
    if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
       && ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)))) {
      if (((*(uint2 *)*pxVar5 & 2) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cf90,xStack_58,xRam000000011d81cd70,0x3c2);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    xStack_86 = 0x101;
    func_0x00011d7fdc50(xVar31,&xStack_86);
    pxVar5 = pxRam000000011d81cd50;
    if (*(char *)(param_2 + 0x1c) != '\0') {
      iVar11 = 0xe;
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
             (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
          (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x3cb,xRam000000011d81cc00);
        }
        *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
        pxVar5 = pxRam000000011d81cd50;
        if ((((*piRam000000011d81cdb8 != 8) || ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0)) ||
            (((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) == 0 ||
             ((iVar11 = func_0x00011da31800(&xStack_58), iVar11 != 0 || ((*(uint2 *)*pxVar5 >> 1 & 1) == 0)))))) ||
           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 == (code *)0x0)) goto code_r0x00011d8018ec;
        xVar16 = 0x3cb;
        goto code_r0x00011d801904;
      }
      goto code_r0x00011d8005e0;
    }
    xStack_68 = CONCAT44(xVar31,*(xunknown4 *)(iRam000000011d81cda0 + uVar30 * 0xa18));
    pxStack_60 = pxVar27;
    func_0x00011d7fad20(&xStack_68);
    iVar11 = func_0x00011da32e30(xVar31,0x800000,0x20,&uStack_84,0);
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0xc) {
      if (*(char *)(param_2 + 0x1c) == '\0') {
        *(xunknown1 *)(pxRam000000011d81cdf0 + 4) = 1;
        func_0x00011d7fdf38(param_2);
        iVar11 = 0x33;
        goto code_r0x00011d8005e0;
      }
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
             (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
          (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x3dd,xRam000000011d81cc00);
        }
        *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
        pxVar5 = pxRam000000011d81cd50;
        if (((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0)) &&
           ((((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0 &&
             ((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)))) &&
            (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
          xVar16 = 0x3dd;
          goto code_r0x00011d801904;
        }
      }
      goto code_r0x00011d8018ec;
    }
    if (((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
        && (*(int2 *)*pxRam000000011d81cd68 != 0)) && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) {
      if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cf98,xStack_58,xRam000000011d81cd70,0x3e5);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    uVar20 = *puRam000000011d81cf40;
    *puRam000000011d81cf40 = uVar20 + 1;
    if (1 < uVar20 + 1) {
      func_0x00011d7fdda8();
    }
    iVar11 = func_0x00011d4012f0(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8),0,*piRam000000011d81cde8);
    pxVar5 = pxRam000000011d81cd50;
    if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
      if (((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) == 0) || (*(int2 *)*pxRam000000011d81cd68 == 0)) {
        if (iVar11 == 0) goto code_r0x00011d80467c;
      }
      else {
        iVar10 = func_0x00011da31800(&xStack_58);
        if (iVar10 == 0) {
          if (((*(uint2 *)*pxVar5 & 2) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
            (*pcVar19)(xRam000000011d81cfa0,xStack_58,xRam000000011d81cd70,0x3f0);
          }
          iVar4 = *(int2 *)*pxRam000000011d81cd68;
          if (iVar4 != -1) {
            *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
          }
        }
        if (iVar11 == 0) {
          if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) goto code_r0x00011d804514;
code_r0x00011d80467c:
          if ((((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0) && (*(int2 *)*pxRam000000011d81cd68 != 0)) &&
             (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) {
            if (((*(uint2 *)*pxRam000000011d81cd50 & 2) != 0) &&
               (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
              (*pcVar19)(xRam000000011d81cfb8,xStack_58,xRam000000011d81cd70,0x3fe);
            }
            iVar4 = *(int2 *)*pxRam000000011d81cd68;
            if (iVar4 != -1) {
              *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
            }
          }
          goto code_r0x00011d804514;
        }
      }
code_r0x00011d803d44:
      iVar18 = func_0x00011d418ed0(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8));
      func_0x00011d7ff510(pxVar27,0x2000001,uStack_84,&xStack_80);
      pxVar5 = pxRam000000011d81cd50;
      if (iVar18 != 0) {
        if ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0) {
          if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
              (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
             (((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0 &&
              (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
            if (iVar11 == 1) {
              xVar16 = xRam000000011d81cb30;
            }
            else if (iVar11 == 2) {
              xVar16 = xRam000000011d81cb28;
            }
            else if (iVar11 == 3) {
              xVar16 = xRam000000011d81cb38;
            }
            else if (iVar11 == 4) {
              xVar16 = xRam000000011d81cb40;
            }
            else if (iVar11 == 5) {
              xVar16 = xRam000000011d81cb48;
            }
            else if (iVar11 == 6) {
              xVar16 = xRam000000011d81cb50;
            }
            else if (iVar11 == 7) {
              xVar16 = xRam000000011d81cb58;
            }
            else if (iVar11 == 8) {
              xVar16 = xRam000000011d81cb60;
            }
            else if (iVar11 == 9) {
              xVar16 = xRam000000011d81cb68;
            }
            else if (iVar11 == 10) {
              xVar16 = xRam000000011d81cb70;
            }
            else if (iVar11 == 0x101) {
              xVar16 = xRam000000011d81cb78;
            }
            else if (iVar11 == 0x102) {
              xVar16 = xRam000000011d81cb80;
            }
            else if (iVar11 == 0x103) {
              xVar16 = xRam000000011d81cb88;
            }
            else {
              xVar16 = xRam000000011d81cb90;
              if (iVar11 != 0x104) {
                xVar16 = xRam000000011d81caf8;
              }
            }
            (*pcVar19)(xRam000000011d81ce30,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x3f6,xVar16,iVar18 + 2
                       ,iVar18 + 0x22,iVar18 + 0x42,xStack_80);
          }
          *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        }
        iStack_d8 = iVar18 + 0x42;
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cb30;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb28;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cb38;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cb40;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cb48;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cb50;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cb58;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cb60;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cb68;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cb70;
        }
        else if (iVar11 == 0x101) {
          xVar16 = xRam000000011d81cb78;
        }
        else if (iVar11 == 0x102) {
          xVar16 = xRam000000011d81cb80;
        }
        else if (iVar11 == 0x103) {
          xVar16 = xRam000000011d81cb88;
        }
        else {
          xVar16 = xRam000000011d81cb90;
          if (iVar11 != 0x104) {
            xVar16 = xRam000000011d81caf8;
          }
        }
        iVar11 = 0xd;
        func_0x00011ca37134(0,xRam000000011d81cd98,0x3f6,xRam000000011d81ce38,xVar16,iVar18 + 2,iVar18 + 0x22,
                            iStack_d8,xStack_80);
        goto code_r0x00011d8005e0;
      }
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
             (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
          if (iVar11 == 1) {
            xVar16 = xRam000000011d81cb30;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb28;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cb38;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cb40;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cb48;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cb50;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cb58;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cb60;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cb68;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cb70;
          }
          else if (iVar11 == 0x101) {
            xVar16 = xRam000000011d81cb78;
          }
          else if (iVar11 == 0x102) {
            xVar16 = xRam000000011d81cb80;
          }
          else if (iVar11 == 0x103) {
            xVar16 = xRam000000011d81cb88;
          }
          else {
            xVar16 = xRam000000011d81cb90;
            if (iVar11 != 0x104) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cfa8,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x3f8,xVar16,
                     xRam000000011d81cbf8);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar11 == 1) {
        xVar16 = xRam000000011d81cb30;
      }
      else if (iVar11 == 2) {
        xVar16 = xRam000000011d81cb28;
      }
      else if (iVar11 == 3) {
        xVar16 = xRam000000011d81cb38;
      }
      else if (iVar11 == 4) {
        xVar16 = xRam000000011d81cb40;
      }
      else if (iVar11 == 5) {
        xVar16 = xRam000000011d81cb48;
      }
      else if (iVar11 == 6) {
        xVar16 = xRam000000011d81cb50;
      }
      else if (iVar11 == 7) {
        xVar16 = xRam000000011d81cb58;
      }
      else if (iVar11 == 8) {
        xVar16 = xRam000000011d81cb60;
      }
      else if (iVar11 == 9) {
        xVar16 = xRam000000011d81cb68;
      }
      else if (iVar11 == 10) {
        xVar16 = xRam000000011d81cb70;
      }
      else if (iVar11 == 0x101) {
        xVar16 = xRam000000011d81cb78;
      }
      else if (iVar11 == 0x102) {
        xVar16 = xRam000000011d81cb80;
      }
      else if (iVar11 == 0x103) {
        xVar16 = xRam000000011d81cb88;
      }
      else {
        xVar16 = xRam000000011d81cb90;
        if (iVar11 != 0x104) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      xVar25 = 0x3f8;
      xVar17 = xRam000000011d81cfb0;
code_r0x00011d804888:
      func_0x00011ca37134(0,xRam000000011d81cd98,xVar25,xVar17,xVar16,xRam000000011d81cbf8);
      iVar11 = 0xd;
      goto code_r0x00011d8005e0;
    }
    if (iVar11 != 0) goto code_r0x00011d803d44;
code_r0x00011d804514:
    iVar11 = func_0x00011d4012f0(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8),0xffff8001,
                                 *piRam000000011d81cde8);
    pxVar5 = pxRam000000011d81cd50;
    if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
       && ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)))) {
      if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cfc0,xStack_58,xRam000000011d81cd70,0x408);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      iVar18 = func_0x00011d418ed0(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8));
      func_0x00011d7ff510(pxVar27,0x2000001,uStack_84,&xStack_80);
      pxVar5 = pxRam000000011d81cd50;
      if (iVar18 == 0) {
        if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
               (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
             (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
            if (iVar11 == 1) {
              xVar16 = xRam000000011d81cb30;
            }
            else if (iVar11 == 2) {
              xVar16 = xRam000000011d81cb28;
            }
            else if (iVar11 == 3) {
              xVar16 = xRam000000011d81cb38;
            }
            else if (iVar11 == 4) {
              xVar16 = xRam000000011d81cb40;
            }
            else if (iVar11 == 5) {
              xVar16 = xRam000000011d81cb48;
            }
            else if (iVar11 == 6) {
              xVar16 = xRam000000011d81cb50;
            }
            else if (iVar11 == 7) {
              xVar16 = xRam000000011d81cb58;
            }
            else if (iVar11 == 8) {
              xVar16 = xRam000000011d81cb60;
            }
            else if (iVar11 == 9) {
              xVar16 = xRam000000011d81cb68;
            }
            else if (iVar11 == 10) {
              xVar16 = xRam000000011d81cb70;
            }
            else if (iVar11 == 0x101) {
              xVar16 = xRam000000011d81cb78;
            }
            else if (iVar11 == 0x102) {
              xVar16 = xRam000000011d81cb80;
            }
            else if (iVar11 == 0x103) {
              xVar16 = xRam000000011d81cb88;
            }
            else {
              xVar16 = xRam000000011d81cb90;
              if (iVar11 != 0x104) {
                xVar16 = xRam000000011d81caf8;
              }
            }
            (*pcVar19)(xRam000000011d81cf50,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x410,xVar16,
                       xRam000000011d81cba8);
          }
          *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        }
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cb30;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb28;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cb38;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cb40;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cb48;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cb50;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cb58;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cb60;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cb68;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cb70;
        }
        else if (iVar11 == 0x101) {
          xVar16 = xRam000000011d81cb78;
        }
        else if (iVar11 == 0x102) {
          xVar16 = xRam000000011d81cb80;
        }
        else if (iVar11 == 0x103) {
          xVar16 = xRam000000011d81cb88;
        }
        else {
          xVar16 = xRam000000011d81cb90;
          if (iVar11 != 0x104) {
            xVar16 = xRam000000011d81caf8;
          }
        }
        xVar25 = 0x410;
        xVar17 = xRam000000011d81cf58;
        goto code_r0x00011d80282c;
      }
      if ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
           (((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0 &&
            (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
          if (iVar11 == 1) {
            xVar16 = xRam000000011d81cb30;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb28;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cb38;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cb40;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cb48;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cb50;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cb58;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cb60;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cb68;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cb70;
          }
          else if (iVar11 == 0x101) {
            xVar16 = xRam000000011d81cb78;
          }
          else if (iVar11 == 0x102) {
            xVar16 = xRam000000011d81cb80;
          }
          else if (iVar11 == 0x103) {
            xVar16 = xRam000000011d81cb88;
          }
          else {
            xVar16 = xRam000000011d81cb90;
            if (iVar11 != 0x104) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81ce30,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x40e,xVar16,iVar18 + 2,
                     iVar18 + 0x22,iVar18 + 0x42,xStack_80);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      iStack_d8 = iVar18 + 0x42;
      if (iVar11 == 1) {
        xVar16 = xRam000000011d81cb30;
      }
      else if (iVar11 == 2) {
        xVar16 = xRam000000011d81cb28;
      }
      else if (iVar11 == 3) {
        xVar16 = xRam000000011d81cb38;
      }
      else if (iVar11 == 4) {
        xVar16 = xRam000000011d81cb40;
      }
      else if (iVar11 == 5) {
        xVar16 = xRam000000011d81cb48;
      }
      else if (iVar11 == 6) {
        xVar16 = xRam000000011d81cb50;
      }
      else if (iVar11 == 7) {
        xVar16 = xRam000000011d81cb58;
      }
      else if (iVar11 == 8) {
        xVar16 = xRam000000011d81cb60;
      }
      else if (iVar11 == 9) {
        xVar16 = xRam000000011d81cb68;
      }
      else if (iVar11 == 10) {
        xVar16 = xRam000000011d81cb70;
      }
      else if (iVar11 == 0x101) {
        xVar16 = xRam000000011d81cb78;
      }
      else if (iVar11 == 0x102) {
        xVar16 = xRam000000011d81cb80;
      }
      else if (iVar11 == 0x103) {
        xVar16 = xRam000000011d81cb88;
      }
      else {
        xVar16 = xRam000000011d81cb90;
        if (iVar11 != 0x104) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      iVar11 = 3;
      func_0x00011ca37134(0,xRam000000011d81cd98,0x40e,xRam000000011d81ce38,xVar16,iVar18 + 2,iVar18 + 0x22,iStack_d8,
                          xStack_80);
      goto code_r0x00011d8005e0;
    }
    if (*(char *)(param_2 + 0x1c) != '\0') {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
            (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
           (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))))
        {
          (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x418,xRam000000011d81cc00);
        }
        *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
        pxVar5 = pxRam000000011d81cd50;
        if ((((*piRam000000011d81cdb8 != 8) || ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0)) ||
            ((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) == 0)) ||
           (((iVar11 = func_0x00011da31800(&xStack_58), iVar11 != 0 || ((*(uint2 *)*pxVar5 >> 1 & 1) == 0)) ||
            (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 == (code *)0x0)))) goto code_r0x00011d8018ec;
        xVar16 = 0x418;
        goto code_r0x00011d801904;
      }
code_r0x00011d8018ec:
      iVar11 = 0xe;
      goto code_r0x00011d8005e0;
    }
    iVar11 = func_0x00011da32e30(xVar31,0x800000,0x20,&uStack_84,0);
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0xc) {
      if (*(char *)(param_2 + 0x1c) != '\0') {
        if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
              (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
             (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))
             )) {
            (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x422,xRam000000011d81cc00);
          }
          *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
          pxVar5 = pxRam000000011d81cd50;
          if ((((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0)) &&
              ((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0)) &&
             (((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
              (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
            xVar16 = 0x422;
            goto code_r0x00011d801904;
          }
        }
        goto code_r0x00011d8018ec;
      }
code_r0x00011d814d58:
      *(xunknown1 *)(pxRam000000011d81cdf0 + 4) = 1;
      func_0x00011d7fdf38(param_2);
      iVar11 = 0x33;
      goto code_r0x00011d8005e0;
    }
    if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
       && ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)))) {
      if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cfc8,xStack_58,xRam000000011d81cd70,0x42c);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    iVar11 = func_0x00011d728350(pxVar27,iStack_dc);
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) && (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)
             ) && ((*(uint2 *)*pxVar5 & 2) != 0)) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)
           ) {
          if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cd80,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x42f,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar11 == 1) {
        xVar16 = xRam000000011d81cba0;
      }
      else if (iVar11 == 2) {
        xVar16 = xRam000000011d81cb98;
      }
      else if (iVar11 == 3) {
        xVar16 = xRam000000011d81cba8;
      }
      else if (iVar11 == 4) {
        xVar16 = xRam000000011d81cbb0;
      }
      else if (iVar11 == 5) {
        xVar16 = xRam000000011d81cbb8;
      }
      else if (iVar11 == 6) {
        xVar16 = xRam000000011d81cbc0;
      }
      else if (iVar11 == 7) {
        xVar16 = xRam000000011d81cbc8;
      }
      else if (iVar11 == 8) {
        xVar16 = xRam000000011d81cbd0;
      }
      else if (iVar11 == 9) {
        xVar16 = xRam000000011d81cbd8;
      }
      else if (iVar11 == 10) {
        xVar16 = xRam000000011d81cbe0;
      }
      else if (iVar11 == 0xb) {
        xVar16 = xRam000000011d81cbe8;
      }
      else if (iVar11 == 0xc) {
        xVar16 = xRam000000011d81cbf0;
      }
      else if (iVar11 == 0xd) {
        xVar16 = xRam000000011d81cbf8;
      }
      else if (iVar11 == 0xe) {
        xVar16 = xRam000000011d81cc00;
      }
      else if (iVar11 == 0xf) {
        xVar16 = xRam000000011d81cc08;
      }
      else if (iVar11 == 0x10) {
        xVar16 = xRam000000011d81cc10;
      }
      else if (iVar11 == 0x11) {
        xVar16 = xRam000000011d81cc18;
      }
      else if (iVar11 == 0x12) {
        xVar16 = xRam000000011d81cc20;
      }
      else if (iVar11 == 0x13) {
        xVar16 = xRam000000011d81cc28;
      }
      else if (iVar11 == 0x14) {
        xVar16 = xRam000000011d81cc30;
      }
      else if (iVar11 == 0x15) {
        xVar16 = xRam000000011d81cc38;
      }
      else if (iVar11 == 0x16) {
        xVar16 = xRam000000011d81cc40;
      }
      else if (iVar11 == 0x17) {
        xVar16 = xRam000000011d81cc48;
      }
      else if (iVar11 == 0x18) {
        xVar16 = xRam000000011d81cc50;
      }
      else if (iVar11 == 0x19) {
        xVar16 = xRam000000011d81cc58;
      }
      else if (iVar11 == 0x1a) {
        xVar16 = xRam000000011d81cc60;
      }
      else if (iVar11 == 0x1b) {
        xVar16 = xRam000000011d81cc68;
      }
      else if (iVar11 == 0x1c) {
        xVar16 = xRam000000011d81cc70;
      }
      else if (iVar11 == 0x1d) {
        xVar16 = xRam000000011d81cc78;
      }
      else if (iVar11 == 0x1e) {
        xVar16 = xRam000000011d81cc80;
      }
      else if (iVar11 == 0x1f) {
        xVar16 = xRam000000011d81cc88;
      }
      else if (iVar11 == 0x20) {
        xVar16 = xRam000000011d81cc90;
      }
      else if (iVar11 == 0x21) {
        xVar16 = xRam000000011d81cc98;
      }
      else if (iVar11 == 0x22) {
        xVar16 = xRam000000011d81cca0;
      }
      else if (iVar11 == 0x23) {
        xVar16 = xRam000000011d81cca8;
      }
      else if (iVar11 == 0x24) {
        xVar16 = xRam000000011d81ccb0;
      }
      else if (iVar11 == 0x25) {
        xVar16 = xRam000000011d81ccb8;
      }
      else if (iVar11 == 0x26) {
        xVar16 = xRam000000011d81ccc0;
      }
      else if (iVar11 == 0x27) {
        xVar16 = xRam000000011d81ccc8;
      }
      else if (iVar11 == 0x28) {
        xVar16 = xRam000000011d81ccd0;
      }
      else if (iVar11 == 0x29) {
        xVar16 = xRam000000011d81ccd8;
      }
      else if (iVar11 == 0x2a) {
        xVar16 = xRam000000011d81cce0;
      }
      else if (iVar11 == 0x2b) {
        xVar16 = xRam000000011d81cce8;
      }
      else if (iVar11 == 0x2c) {
        xVar16 = xRam000000011d81ccf0;
      }
      else if (iVar11 == 0x2d) {
        xVar16 = xRam000000011d81ccf8;
      }
      else if (iVar11 == 0x2e) {
        xVar16 = xRam000000011d81cd00;
      }
      else if (iVar11 == 0x2f) {
        xVar16 = xRam000000011d81cd08;
      }
      else if (iVar11 == 0x30) {
        xVar16 = xRam000000011d81cd10;
      }
      else if (iVar11 == 0x31) {
        xVar16 = xRam000000011d81cd18;
      }
      else if (iVar11 == 0x32) {
        xVar16 = xRam000000011d81cd20;
      }
      else if (iVar11 == 0x33) {
        xVar16 = xRam000000011d81cd28;
      }
      else {
        xVar16 = xRam000000011d81cd30;
        if (iVar11 != 0x34) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x42f,xRam000000011d81cd90,xVar16);
      goto code_r0x00011d8005e0;
    }
    iVar11 = func_0x00011d715030(pxVar27,*piRam000000011d81cde8);
    iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
    *(int4 *)(iVar18 + 0x4a0) = iVar11;
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d805620:
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cba0;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb98;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cba8;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cbb0;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cbb8;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cbc0;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cbc8;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cbd0;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cbd8;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cbe0;
        }
        else if (iVar11 == 0xb) {
          xVar16 = xRam000000011d81cbe8;
        }
        else if (iVar11 == 0xc) {
          xVar16 = xRam000000011d81cbf0;
        }
        else if (iVar11 == 0xd) {
          xVar16 = xRam000000011d81cbf8;
        }
        else if (iVar11 == 0xe) {
          xVar16 = xRam000000011d81cc00;
        }
        else if (iVar11 == 0xf) {
          xVar16 = xRam000000011d81cc08;
        }
        else if (iVar11 == 0x10) {
          xVar16 = xRam000000011d81cc10;
        }
        else if (iVar11 == 0x11) {
          xVar16 = xRam000000011d81cc18;
        }
        else if (iVar11 == 0x12) {
          xVar16 = xRam000000011d81cc20;
        }
        else if (iVar11 == 0x13) {
          xVar16 = xRam000000011d81cc28;
        }
        else if (iVar11 == 0x14) {
          xVar16 = xRam000000011d81cc30;
        }
        else if (iVar11 == 0x15) {
          xVar16 = xRam000000011d81cc38;
        }
        else if (iVar11 == 0x16) {
          xVar16 = xRam000000011d81cc40;
        }
        else if (iVar11 == 0x17) {
          xVar16 = xRam000000011d81cc48;
        }
        else if (iVar11 == 0x18) {
          xVar16 = xRam000000011d81cc50;
        }
        else if (iVar11 == 0x19) {
          xVar16 = xRam000000011d81cc58;
        }
        else if (iVar11 == 0x1a) {
          xVar16 = xRam000000011d81cc60;
        }
        else if (iVar11 == 0x1b) {
          xVar16 = xRam000000011d81cc68;
        }
        else if (iVar11 == 0x1c) {
          xVar16 = xRam000000011d81cc70;
        }
        else if (iVar11 == 0x1d) {
          xVar16 = xRam000000011d81cc78;
        }
        else if (iVar11 == 0x1e) {
          xVar16 = xRam000000011d81cc80;
        }
        else if (iVar11 == 0x1f) {
          xVar16 = xRam000000011d81cc88;
        }
        else if (iVar11 == 0x20) {
          xVar16 = xRam000000011d81cc90;
        }
        else if (iVar11 == 0x21) {
          xVar16 = xRam000000011d81cc98;
        }
        else if (iVar11 == 0x22) {
          xVar16 = xRam000000011d81cca0;
        }
        else if (iVar11 == 0x23) {
          xVar16 = xRam000000011d81cca8;
        }
        else if (iVar11 == 0x24) {
          xVar16 = xRam000000011d81ccb0;
        }
        else if (iVar11 == 0x25) {
          xVar16 = xRam000000011d81ccb8;
        }
        else if (iVar11 == 0x26) {
          xVar16 = xRam000000011d81ccc0;
        }
        else if (iVar11 == 0x27) {
          xVar16 = xRam000000011d81ccc8;
        }
        else if (iVar11 == 0x28) {
          xVar16 = xRam000000011d81ccd0;
        }
        else if (iVar11 == 0x29) {
          xVar16 = xRam000000011d81ccd8;
        }
        else if (iVar11 == 0x2a) {
          xVar16 = xRam000000011d81cce0;
        }
        else if (iVar11 == 0x2b) {
          xVar16 = xRam000000011d81cce8;
        }
        else if (iVar11 == 0x2c) {
          xVar16 = xRam000000011d81ccf0;
        }
        else if (iVar11 == 0x2d) {
          xVar16 = xRam000000011d81ccf8;
        }
        else if (iVar11 == 0x2e) {
          xVar16 = xRam000000011d81cd00;
        }
        else if (iVar11 == 0x2f) {
          xVar16 = xRam000000011d81cd08;
        }
        else if (iVar11 == 0x30) {
          xVar16 = xRam000000011d81cd10;
        }
        else if (iVar11 == 0x31) {
          xVar16 = xRam000000011d81cd18;
        }
        else if (iVar11 == 0x32) {
          xVar16 = xRam000000011d81cd20;
        }
        else if (iVar11 == 0x33) {
          xVar16 = xRam000000011d81cd28;
        }
        else {
          xVar16 = xRam000000011d81cd30;
          if (iVar11 != 0x34) {
            xVar16 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if ((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0))
           && (((*(uint2 *)*pxVar5 & 2) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
          iVar11 = *(int4 *)(iVar18 + 0x4a0);
          if (iVar11 == 0) {
            xVar16 = xRam000000011d81cd38;
          }
          else if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81ceb0,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x436,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4a0);
        if (iVar11 != 0) goto code_r0x00011d805620;
        xVar16 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x436,xRam000000011d81ceb8,xVar16);
    }
    iVar11 = func_0x00011d716cd0(pxVar27,*piRam000000011d81cde8);
    iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
    *(int4 *)(iVar18 + 0x4a4) = iVar11;
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d80586c:
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cba0;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb98;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cba8;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cbb0;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cbb8;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cbc0;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cbc8;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cbd0;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cbd8;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cbe0;
        }
        else if (iVar11 == 0xb) {
          xVar16 = xRam000000011d81cbe8;
        }
        else if (iVar11 == 0xc) {
          xVar16 = xRam000000011d81cbf0;
        }
        else if (iVar11 == 0xd) {
          xVar16 = xRam000000011d81cbf8;
        }
        else if (iVar11 == 0xe) {
          xVar16 = xRam000000011d81cc00;
        }
        else if (iVar11 == 0xf) {
          xVar16 = xRam000000011d81cc08;
        }
        else if (iVar11 == 0x10) {
          xVar16 = xRam000000011d81cc10;
        }
        else if (iVar11 == 0x11) {
          xVar16 = xRam000000011d81cc18;
        }
        else if (iVar11 == 0x12) {
          xVar16 = xRam000000011d81cc20;
        }
        else if (iVar11 == 0x13) {
          xVar16 = xRam000000011d81cc28;
        }
        else if (iVar11 == 0x14) {
          xVar16 = xRam000000011d81cc30;
        }
        else if (iVar11 == 0x15) {
          xVar16 = xRam000000011d81cc38;
        }
        else if (iVar11 == 0x16) {
          xVar16 = xRam000000011d81cc40;
        }
        else if (iVar11 == 0x17) {
          xVar16 = xRam000000011d81cc48;
        }
        else if (iVar11 == 0x18) {
          xVar16 = xRam000000011d81cc50;
        }
        else if (iVar11 == 0x19) {
          xVar16 = xRam000000011d81cc58;
        }
        else if (iVar11 == 0x1a) {
          xVar16 = xRam000000011d81cc60;
        }
        else if (iVar11 == 0x1b) {
          xVar16 = xRam000000011d81cc68;
        }
        else if (iVar11 == 0x1c) {
          xVar16 = xRam000000011d81cc70;
        }
        else if (iVar11 == 0x1d) {
          xVar16 = xRam000000011d81cc78;
        }
        else if (iVar11 == 0x1e) {
          xVar16 = xRam000000011d81cc80;
        }
        else if (iVar11 == 0x1f) {
          xVar16 = xRam000000011d81cc88;
        }
        else if (iVar11 == 0x20) {
          xVar16 = xRam000000011d81cc90;
        }
        else if (iVar11 == 0x21) {
          xVar16 = xRam000000011d81cc98;
        }
        else if (iVar11 == 0x22) {
          xVar16 = xRam000000011d81cca0;
        }
        else if (iVar11 == 0x23) {
          xVar16 = xRam000000011d81cca8;
        }
        else if (iVar11 == 0x24) {
          xVar16 = xRam000000011d81ccb0;
        }
        else if (iVar11 == 0x25) {
          xVar16 = xRam000000011d81ccb8;
        }
        else if (iVar11 == 0x26) {
          xVar16 = xRam000000011d81ccc0;
        }
        else if (iVar11 == 0x27) {
          xVar16 = xRam000000011d81ccc8;
        }
        else if (iVar11 == 0x28) {
          xVar16 = xRam000000011d81ccd0;
        }
        else if (iVar11 == 0x29) {
          xVar16 = xRam000000011d81ccd8;
        }
        else if (iVar11 == 0x2a) {
          xVar16 = xRam000000011d81cce0;
        }
        else if (iVar11 == 0x2b) {
          xVar16 = xRam000000011d81cce8;
        }
        else if (iVar11 == 0x2c) {
          xVar16 = xRam000000011d81ccf0;
        }
        else if (iVar11 == 0x2d) {
          xVar16 = xRam000000011d81ccf8;
        }
        else if (iVar11 == 0x2e) {
          xVar16 = xRam000000011d81cd00;
        }
        else if (iVar11 == 0x2f) {
          xVar16 = xRam000000011d81cd08;
        }
        else if (iVar11 == 0x30) {
          xVar16 = xRam000000011d81cd10;
        }
        else if (iVar11 == 0x31) {
          xVar16 = xRam000000011d81cd18;
        }
        else if (iVar11 == 0x32) {
          xVar16 = xRam000000011d81cd20;
        }
        else if (iVar11 == 0x33) {
          xVar16 = xRam000000011d81cd28;
        }
        else {
          xVar16 = xRam000000011d81cd30;
          if (iVar11 != 0x34) {
            xVar16 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if ((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0))
           && (((*(uint2 *)*pxVar5 & 2) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
          iVar11 = *(int4 *)(iVar18 + 0x4a4);
          if (iVar11 == 0) {
            xVar16 = xRam000000011d81cd38;
          }
          else if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cec0,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x43c,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4a4);
        if (iVar11 != 0) goto code_r0x00011d80586c;
        xVar16 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x43c,xRam000000011d81cec8,xVar16);
    }
    iVar11 = func_0x00011d719050(pxVar27,*piRam000000011d81cde8);
    iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
    *(int4 *)(iVar18 + 0x4a8) = iVar11;
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d805ab8:
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cba0;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb98;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cba8;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cbb0;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cbb8;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cbc0;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cbc8;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cbd0;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cbd8;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cbe0;
        }
        else if (iVar11 == 0xb) {
          xVar16 = xRam000000011d81cbe8;
        }
        else if (iVar11 == 0xc) {
          xVar16 = xRam000000011d81cbf0;
        }
        else if (iVar11 == 0xd) {
          xVar16 = xRam000000011d81cbf8;
        }
        else if (iVar11 == 0xe) {
          xVar16 = xRam000000011d81cc00;
        }
        else if (iVar11 == 0xf) {
          xVar16 = xRam000000011d81cc08;
        }
        else if (iVar11 == 0x10) {
          xVar16 = xRam000000011d81cc10;
        }
        else if (iVar11 == 0x11) {
          xVar16 = xRam000000011d81cc18;
        }
        else if (iVar11 == 0x12) {
          xVar16 = xRam000000011d81cc20;
        }
        else if (iVar11 == 0x13) {
          xVar16 = xRam000000011d81cc28;
        }
        else if (iVar11 == 0x14) {
          xVar16 = xRam000000011d81cc30;
        }
        else if (iVar11 == 0x15) {
          xVar16 = xRam000000011d81cc38;
        }
        else if (iVar11 == 0x16) {
          xVar16 = xRam000000011d81cc40;
        }
        else if (iVar11 == 0x17) {
          xVar16 = xRam000000011d81cc48;
        }
        else if (iVar11 == 0x18) {
          xVar16 = xRam000000011d81cc50;
        }
        else if (iVar11 == 0x19) {
          xVar16 = xRam000000011d81cc58;
        }
        else if (iVar11 == 0x1a) {
          xVar16 = xRam000000011d81cc60;
        }
        else if (iVar11 == 0x1b) {
          xVar16 = xRam000000011d81cc68;
        }
        else if (iVar11 == 0x1c) {
          xVar16 = xRam000000011d81cc70;
        }
        else if (iVar11 == 0x1d) {
          xVar16 = xRam000000011d81cc78;
        }
        else if (iVar11 == 0x1e) {
          xVar16 = xRam000000011d81cc80;
        }
        else if (iVar11 == 0x1f) {
          xVar16 = xRam000000011d81cc88;
        }
        else if (iVar11 == 0x20) {
          xVar16 = xRam000000011d81cc90;
        }
        else if (iVar11 == 0x21) {
          xVar16 = xRam000000011d81cc98;
        }
        else if (iVar11 == 0x22) {
          xVar16 = xRam000000011d81cca0;
        }
        else if (iVar11 == 0x23) {
          xVar16 = xRam000000011d81cca8;
        }
        else if (iVar11 == 0x24) {
          xVar16 = xRam000000011d81ccb0;
        }
        else if (iVar11 == 0x25) {
          xVar16 = xRam000000011d81ccb8;
        }
        else if (iVar11 == 0x26) {
          xVar16 = xRam000000011d81ccc0;
        }
        else if (iVar11 == 0x27) {
          xVar16 = xRam000000011d81ccc8;
        }
        else if (iVar11 == 0x28) {
          xVar16 = xRam000000011d81ccd0;
        }
        else if (iVar11 == 0x29) {
          xVar16 = xRam000000011d81ccd8;
        }
        else if (iVar11 == 0x2a) {
          xVar16 = xRam000000011d81cce0;
        }
        else if (iVar11 == 0x2b) {
          xVar16 = xRam000000011d81cce8;
        }
        else if (iVar11 == 0x2c) {
          xVar16 = xRam000000011d81ccf0;
        }
        else if (iVar11 == 0x2d) {
          xVar16 = xRam000000011d81ccf8;
        }
        else if (iVar11 == 0x2e) {
          xVar16 = xRam000000011d81cd00;
        }
        else if (iVar11 == 0x2f) {
          xVar16 = xRam000000011d81cd08;
        }
        else if (iVar11 == 0x30) {
          xVar16 = xRam000000011d81cd10;
        }
        else if (iVar11 == 0x31) {
          xVar16 = xRam000000011d81cd18;
        }
        else if (iVar11 == 0x32) {
          xVar16 = xRam000000011d81cd20;
        }
        else if (iVar11 == 0x33) {
          xVar16 = xRam000000011d81cd28;
        }
        else {
          xVar16 = xRam000000011d81cd30;
          if (iVar11 != 0x34) {
            xVar16 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if (((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)
             ) && ((*(uint2 *)*pxVar5 & 2) != 0)) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)
           ) {
          iVar11 = *(int4 *)(iVar18 + 0x4a8);
          if (iVar11 == 0) {
            xVar16 = xRam000000011d81cd38;
          }
          else if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81ced0,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x442,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4a8);
        if (iVar11 != 0) goto code_r0x00011d805ab8;
        xVar16 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x442,xRam000000011d81ced8,xVar16);
    }
    iVar11 = func_0x00011d71e910(pxVar27);
    iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
    *(int4 *)(iVar18 + 0x4ac) = iVar11;
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d805cf8:
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cba0;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb98;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cba8;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cbb0;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cbb8;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cbc0;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cbc8;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cbd0;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cbd8;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cbe0;
        }
        else if (iVar11 == 0xb) {
          xVar16 = xRam000000011d81cbe8;
        }
        else if (iVar11 == 0xc) {
          xVar16 = xRam000000011d81cbf0;
        }
        else if (iVar11 == 0xd) {
          xVar16 = xRam000000011d81cbf8;
        }
        else if (iVar11 == 0xe) {
          xVar16 = xRam000000011d81cc00;
        }
        else if (iVar11 == 0xf) {
          xVar16 = xRam000000011d81cc08;
        }
        else if (iVar11 == 0x10) {
          xVar16 = xRam000000011d81cc10;
        }
        else if (iVar11 == 0x11) {
          xVar16 = xRam000000011d81cc18;
        }
        else if (iVar11 == 0x12) {
          xVar16 = xRam000000011d81cc20;
        }
        else if (iVar11 == 0x13) {
          xVar16 = xRam000000011d81cc28;
        }
        else if (iVar11 == 0x14) {
          xVar16 = xRam000000011d81cc30;
        }
        else if (iVar11 == 0x15) {
          xVar16 = xRam000000011d81cc38;
        }
        else if (iVar11 == 0x16) {
          xVar16 = xRam000000011d81cc40;
        }
        else if (iVar11 == 0x17) {
          xVar16 = xRam000000011d81cc48;
        }
        else if (iVar11 == 0x18) {
          xVar16 = xRam000000011d81cc50;
        }
        else if (iVar11 == 0x19) {
          xVar16 = xRam000000011d81cc58;
        }
        else if (iVar11 == 0x1a) {
          xVar16 = xRam000000011d81cc60;
        }
        else if (iVar11 == 0x1b) {
          xVar16 = xRam000000011d81cc68;
        }
        else if (iVar11 == 0x1c) {
          xVar16 = xRam000000011d81cc70;
        }
        else if (iVar11 == 0x1d) {
          xVar16 = xRam000000011d81cc78;
        }
        else if (iVar11 == 0x1e) {
          xVar16 = xRam000000011d81cc80;
        }
        else if (iVar11 == 0x1f) {
          xVar16 = xRam000000011d81cc88;
        }
        else if (iVar11 == 0x20) {
          xVar16 = xRam000000011d81cc90;
        }
        else if (iVar11 == 0x21) {
          xVar16 = xRam000000011d81cc98;
        }
        else if (iVar11 == 0x22) {
          xVar16 = xRam000000011d81cca0;
        }
        else if (iVar11 == 0x23) {
          xVar16 = xRam000000011d81cca8;
        }
        else if (iVar11 == 0x24) {
          xVar16 = xRam000000011d81ccb0;
        }
        else if (iVar11 == 0x25) {
          xVar16 = xRam000000011d81ccb8;
        }
        else if (iVar11 == 0x26) {
          xVar16 = xRam000000011d81ccc0;
        }
        else if (iVar11 == 0x27) {
          xVar16 = xRam000000011d81ccc8;
        }
        else if (iVar11 == 0x28) {
          xVar16 = xRam000000011d81ccd0;
        }
        else if (iVar11 == 0x29) {
          xVar16 = xRam000000011d81ccd8;
        }
        else if (iVar11 == 0x2a) {
          xVar16 = xRam000000011d81cce0;
        }
        else if (iVar11 == 0x2b) {
          xVar16 = xRam000000011d81cce8;
        }
        else if (iVar11 == 0x2c) {
          xVar16 = xRam000000011d81ccf0;
        }
        else if (iVar11 == 0x2d) {
          xVar16 = xRam000000011d81ccf8;
        }
        else if (iVar11 == 0x2e) {
          xVar16 = xRam000000011d81cd00;
        }
        else if (iVar11 == 0x2f) {
          xVar16 = xRam000000011d81cd08;
        }
        else if (iVar11 == 0x30) {
          xVar16 = xRam000000011d81cd10;
        }
        else if (iVar11 == 0x31) {
          xVar16 = xRam000000011d81cd18;
        }
        else if (iVar11 == 0x32) {
          xVar16 = xRam000000011d81cd20;
        }
        else if (iVar11 == 0x33) {
          xVar16 = xRam000000011d81cd28;
        }
        else {
          xVar16 = xRam000000011d81cd30;
          if (iVar11 != 0x34) {
            xVar16 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if ((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0))
           && (((*(uint2 *)*pxVar5 & 2) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
          iVar11 = *(int4 *)(iVar18 + 0x4ac);
          if (iVar11 == 0) {
            xVar16 = xRam000000011d81cd38;
          }
          else if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cee0,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x448,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4ac);
        if (iVar11 != 0) goto code_r0x00011d805cf8;
        xVar16 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x448,xRam000000011d81cee8,xVar16);
    }
    iVar11 = func_0x00011d7188b0(pxVar27);
    iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
    *(int4 *)(iVar18 + 0x4b0) = iVar11;
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d805f38:
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cba0;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb98;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cba8;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cbb0;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cbb8;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cbc0;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cbc8;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cbd0;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cbd8;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cbe0;
        }
        else if (iVar11 == 0xb) {
          xVar16 = xRam000000011d81cbe8;
        }
        else if (iVar11 == 0xc) {
          xVar16 = xRam000000011d81cbf0;
        }
        else if (iVar11 == 0xd) {
          xVar16 = xRam000000011d81cbf8;
        }
        else if (iVar11 == 0xe) {
          xVar16 = xRam000000011d81cc00;
        }
        else if (iVar11 == 0xf) {
          xVar16 = xRam000000011d81cc08;
        }
        else if (iVar11 == 0x10) {
          xVar16 = xRam000000011d81cc10;
        }
        else if (iVar11 == 0x11) {
          xVar16 = xRam000000011d81cc18;
        }
        else if (iVar11 == 0x12) {
          xVar16 = xRam000000011d81cc20;
        }
        else if (iVar11 == 0x13) {
          xVar16 = xRam000000011d81cc28;
        }
        else if (iVar11 == 0x14) {
          xVar16 = xRam000000011d81cc30;
        }
        else if (iVar11 == 0x15) {
          xVar16 = xRam000000011d81cc38;
        }
        else if (iVar11 == 0x16) {
          xVar16 = xRam000000011d81cc40;
        }
        else if (iVar11 == 0x17) {
          xVar16 = xRam000000011d81cc48;
        }
        else if (iVar11 == 0x18) {
          xVar16 = xRam000000011d81cc50;
        }
        else if (iVar11 == 0x19) {
          xVar16 = xRam000000011d81cc58;
        }
        else if (iVar11 == 0x1a) {
          xVar16 = xRam000000011d81cc60;
        }
        else if (iVar11 == 0x1b) {
          xVar16 = xRam000000011d81cc68;
        }
        else if (iVar11 == 0x1c) {
          xVar16 = xRam000000011d81cc70;
        }
        else if (iVar11 == 0x1d) {
          xVar16 = xRam000000011d81cc78;
        }
        else if (iVar11 == 0x1e) {
          xVar16 = xRam000000011d81cc80;
        }
        else if (iVar11 == 0x1f) {
          xVar16 = xRam000000011d81cc88;
        }
        else if (iVar11 == 0x20) {
          xVar16 = xRam000000011d81cc90;
        }
        else if (iVar11 == 0x21) {
          xVar16 = xRam000000011d81cc98;
        }
        else if (iVar11 == 0x22) {
          xVar16 = xRam000000011d81cca0;
        }
        else if (iVar11 == 0x23) {
          xVar16 = xRam000000011d81cca8;
        }
        else if (iVar11 == 0x24) {
          xVar16 = xRam000000011d81ccb0;
        }
        else if (iVar11 == 0x25) {
          xVar16 = xRam000000011d81ccb8;
        }
        else if (iVar11 == 0x26) {
          xVar16 = xRam000000011d81ccc0;
        }
        else if (iVar11 == 0x27) {
          xVar16 = xRam000000011d81ccc8;
        }
        else if (iVar11 == 0x28) {
          xVar16 = xRam000000011d81ccd0;
        }
        else if (iVar11 == 0x29) {
          xVar16 = xRam000000011d81ccd8;
        }
        else if (iVar11 == 0x2a) {
          xVar16 = xRam000000011d81cce0;
        }
        else if (iVar11 == 0x2b) {
          xVar16 = xRam000000011d81cce8;
        }
        else if (iVar11 == 0x2c) {
          xVar16 = xRam000000011d81ccf0;
        }
        else if (iVar11 == 0x2d) {
          xVar16 = xRam000000011d81ccf8;
        }
        else if (iVar11 == 0x2e) {
          xVar16 = xRam000000011d81cd00;
        }
        else if (iVar11 == 0x2f) {
          xVar16 = xRam000000011d81cd08;
        }
        else if (iVar11 == 0x30) {
          xVar16 = xRam000000011d81cd10;
        }
        else if (iVar11 == 0x31) {
          xVar16 = xRam000000011d81cd18;
        }
        else if (iVar11 == 0x32) {
          xVar16 = xRam000000011d81cd20;
        }
        else if (iVar11 == 0x33) {
          xVar16 = xRam000000011d81cd28;
        }
        else {
          xVar16 = xRam000000011d81cd30;
          if (iVar11 != 0x34) {
            xVar16 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if ((((*(uint2 *)*pxRam000000011d81cd60 & 2) != 0) && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0))
           && (((*(uint2 *)*pxVar5 & 2) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
          iVar11 = *(int4 *)(iVar18 + 0x4b0);
          if (iVar11 == 0) {
            xVar16 = xRam000000011d81cd38;
          }
          else if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cef0,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x44e,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4b0);
        if (iVar11 != 0) goto code_r0x00011d805f38;
        xVar16 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x44e,xRam000000011d81cef8,xVar16);
    }
    iVar11 = func_0x00011d724e80(pxVar27);
    iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
    *(int4 *)(iVar18 + 0x4b4) = iVar11;
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d806174:
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cba0;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb98;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cba8;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cbb0;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cbb8;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cbc0;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cbc8;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cbd0;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cbd8;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cbe0;
        }
        else if (iVar11 == 0xb) {
          xVar16 = xRam000000011d81cbe8;
        }
        else if (iVar11 == 0xc) {
          xVar16 = xRam000000011d81cbf0;
        }
        else if (iVar11 == 0xd) {
          xVar16 = xRam000000011d81cbf8;
        }
        else if (iVar11 == 0xe) {
          xVar16 = xRam000000011d81cc00;
        }
        else if (iVar11 == 0xf) {
          xVar16 = xRam000000011d81cc08;
        }
        else if (iVar11 == 0x10) {
          xVar16 = xRam000000011d81cc10;
        }
        else if (iVar11 == 0x11) {
          xVar16 = xRam000000011d81cc18;
        }
        else if (iVar11 == 0x12) {
          xVar16 = xRam000000011d81cc20;
        }
        else if (iVar11 == 0x13) {
          xVar16 = xRam000000011d81cc28;
        }
        else if (iVar11 == 0x14) {
          xVar16 = xRam000000011d81cc30;
        }
        else if (iVar11 == 0x15) {
          xVar16 = xRam000000011d81cc38;
        }
        else if (iVar11 == 0x16) {
          xVar16 = xRam000000011d81cc40;
        }
        else if (iVar11 == 0x17) {
          xVar16 = xRam000000011d81cc48;
        }
        else if (iVar11 == 0x18) {
          xVar16 = xRam000000011d81cc50;
        }
        else if (iVar11 == 0x19) {
          xVar16 = xRam000000011d81cc58;
        }
        else if (iVar11 == 0x1a) {
          xVar16 = xRam000000011d81cc60;
        }
        else if (iVar11 == 0x1b) {
          xVar16 = xRam000000011d81cc68;
        }
        else if (iVar11 == 0x1c) {
          xVar16 = xRam000000011d81cc70;
        }
        else if (iVar11 == 0x1d) {
          xVar16 = xRam000000011d81cc78;
        }
        else if (iVar11 == 0x1e) {
          xVar16 = xRam000000011d81cc80;
        }
        else if (iVar11 == 0x1f) {
          xVar16 = xRam000000011d81cc88;
        }
        else if (iVar11 == 0x20) {
          xVar16 = xRam000000011d81cc90;
        }
        else if (iVar11 == 0x21) {
          xVar16 = xRam000000011d81cc98;
        }
        else if (iVar11 == 0x22) {
          xVar16 = xRam000000011d81cca0;
        }
        else if (iVar11 == 0x23) {
          xVar16 = xRam000000011d81cca8;
        }
        else if (iVar11 == 0x24) {
          xVar16 = xRam000000011d81ccb0;
        }
        else if (iVar11 == 0x25) {
          xVar16 = xRam000000011d81ccb8;
        }
        else if (iVar11 == 0x26) {
          xVar16 = xRam000000011d81ccc0;
        }
        else if (iVar11 == 0x27) {
          xVar16 = xRam000000011d81ccc8;
        }
        else if (iVar11 == 0x28) {
          xVar16 = xRam000000011d81ccd0;
        }
        else if (iVar11 == 0x29) {
          xVar16 = xRam000000011d81ccd8;
        }
        else if (iVar11 == 0x2a) {
          xVar16 = xRam000000011d81cce0;
        }
        else if (iVar11 == 0x2b) {
          xVar16 = xRam000000011d81cce8;
        }
        else if (iVar11 == 0x2c) {
          xVar16 = xRam000000011d81ccf0;
        }
        else if (iVar11 == 0x2d) {
          xVar16 = xRam000000011d81ccf8;
        }
        else if (iVar11 == 0x2e) {
          xVar16 = xRam000000011d81cd00;
        }
        else if (iVar11 == 0x2f) {
          xVar16 = xRam000000011d81cd08;
        }
        else if (iVar11 == 0x30) {
          xVar16 = xRam000000011d81cd10;
        }
        else if (iVar11 == 0x31) {
          xVar16 = xRam000000011d81cd18;
        }
        else if (iVar11 == 0x32) {
          xVar16 = xRam000000011d81cd20;
        }
        else if (iVar11 == 0x33) {
          xVar16 = xRam000000011d81cd28;
        }
        else {
          xVar16 = xRam000000011d81cd30;
          if (iVar11 != 0x34) {
            xVar16 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
             (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
          iVar11 = *(int4 *)(iVar18 + 0x4b4);
          if (iVar11 == 0) {
            xVar16 = xRam000000011d81cd38;
          }
          else if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cf00,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x454,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4b4);
        if (iVar11 != 0) goto code_r0x00011d806174;
        xVar16 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x454,xRam000000011d81cf08,xVar16);
    }
    iVar11 = func_0x00011d72e290(pxVar27);
    iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
    *(int4 *)(iVar18 + 0x4b8) = iVar11;
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d8063b0:
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cba0;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb98;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cba8;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cbb0;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cbb8;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cbc0;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cbc8;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cbd0;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cbd8;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cbe0;
        }
        else if (iVar11 == 0xb) {
          xVar16 = xRam000000011d81cbe8;
        }
        else if (iVar11 == 0xc) {
          xVar16 = xRam000000011d81cbf0;
        }
        else if (iVar11 == 0xd) {
          xVar16 = xRam000000011d81cbf8;
        }
        else if (iVar11 == 0xe) {
          xVar16 = xRam000000011d81cc00;
        }
        else if (iVar11 == 0xf) {
          xVar16 = xRam000000011d81cc08;
        }
        else if (iVar11 == 0x10) {
          xVar16 = xRam000000011d81cc10;
        }
        else if (iVar11 == 0x11) {
          xVar16 = xRam000000011d81cc18;
        }
        else if (iVar11 == 0x12) {
          xVar16 = xRam000000011d81cc20;
        }
        else if (iVar11 == 0x13) {
          xVar16 = xRam000000011d81cc28;
        }
        else if (iVar11 == 0x14) {
          xVar16 = xRam000000011d81cc30;
        }
        else if (iVar11 == 0x15) {
          xVar16 = xRam000000011d81cc38;
        }
        else if (iVar11 == 0x16) {
          xVar16 = xRam000000011d81cc40;
        }
        else if (iVar11 == 0x17) {
          xVar16 = xRam000000011d81cc48;
        }
        else if (iVar11 == 0x18) {
          xVar16 = xRam000000011d81cc50;
        }
        else if (iVar11 == 0x19) {
          xVar16 = xRam000000011d81cc58;
        }
        else if (iVar11 == 0x1a) {
          xVar16 = xRam000000011d81cc60;
        }
        else if (iVar11 == 0x1b) {
          xVar16 = xRam000000011d81cc68;
        }
        else if (iVar11 == 0x1c) {
          xVar16 = xRam000000011d81cc70;
        }
        else if (iVar11 == 0x1d) {
          xVar16 = xRam000000011d81cc78;
        }
        else if (iVar11 == 0x1e) {
          xVar16 = xRam000000011d81cc80;
        }
        else if (iVar11 == 0x1f) {
          xVar16 = xRam000000011d81cc88;
        }
        else if (iVar11 == 0x20) {
          xVar16 = xRam000000011d81cc90;
        }
        else if (iVar11 == 0x21) {
          xVar16 = xRam000000011d81cc98;
        }
        else if (iVar11 == 0x22) {
          xVar16 = xRam000000011d81cca0;
        }
        else if (iVar11 == 0x23) {
          xVar16 = xRam000000011d81cca8;
        }
        else if (iVar11 == 0x24) {
          xVar16 = xRam000000011d81ccb0;
        }
        else if (iVar11 == 0x25) {
          xVar16 = xRam000000011d81ccb8;
        }
        else if (iVar11 == 0x26) {
          xVar16 = xRam000000011d81ccc0;
        }
        else if (iVar11 == 0x27) {
          xVar16 = xRam000000011d81ccc8;
        }
        else if (iVar11 == 0x28) {
          xVar16 = xRam000000011d81ccd0;
        }
        else if (iVar11 == 0x29) {
          xVar16 = xRam000000011d81ccd8;
        }
        else if (iVar11 == 0x2a) {
          xVar16 = xRam000000011d81cce0;
        }
        else if (iVar11 == 0x2b) {
          xVar16 = xRam000000011d81cce8;
        }
        else if (iVar11 == 0x2c) {
          xVar16 = xRam000000011d81ccf0;
        }
        else if (iVar11 == 0x2d) {
          xVar16 = xRam000000011d81ccf8;
        }
        else if (iVar11 == 0x2e) {
          xVar16 = xRam000000011d81cd00;
        }
        else if (iVar11 == 0x2f) {
          xVar16 = xRam000000011d81cd08;
        }
        else if (iVar11 == 0x30) {
          xVar16 = xRam000000011d81cd10;
        }
        else if (iVar11 == 0x31) {
          xVar16 = xRam000000011d81cd18;
        }
        else if (iVar11 == 0x32) {
          xVar16 = xRam000000011d81cd20;
        }
        else if (iVar11 == 0x33) {
          xVar16 = xRam000000011d81cd28;
        }
        else {
          xVar16 = xRam000000011d81cd30;
          if (iVar11 != 0x34) {
            xVar16 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
           (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))))
        {
          iVar11 = *(int4 *)(iVar18 + 0x4b8);
          if (iVar11 == 0) {
            xVar16 = xRam000000011d81cd38;
          }
          else if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cf10,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x45a,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4b8);
        if (iVar11 != 0) goto code_r0x00011d8063b0;
        xVar16 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x45a,xRam000000011d81cf18,xVar16);
    }
    iVar11 = func_0x00011d719530(pxVar27);
    iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
    *(int4 *)(iVar18 + 0x4bc) = iVar11;
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
code_r0x00011d8065ec:
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cba0;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb98;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cba8;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cbb0;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cbb8;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cbc0;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cbc8;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cbd0;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cbd8;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cbe0;
        }
        else if (iVar11 == 0xb) {
          xVar16 = xRam000000011d81cbe8;
        }
        else if (iVar11 == 0xc) {
          xVar16 = xRam000000011d81cbf0;
        }
        else if (iVar11 == 0xd) {
          xVar16 = xRam000000011d81cbf8;
        }
        else if (iVar11 == 0xe) {
          xVar16 = xRam000000011d81cc00;
        }
        else if (iVar11 == 0xf) {
          xVar16 = xRam000000011d81cc08;
        }
        else if (iVar11 == 0x10) {
          xVar16 = xRam000000011d81cc10;
        }
        else if (iVar11 == 0x11) {
          xVar16 = xRam000000011d81cc18;
        }
        else if (iVar11 == 0x12) {
          xVar16 = xRam000000011d81cc20;
        }
        else if (iVar11 == 0x13) {
          xVar16 = xRam000000011d81cc28;
        }
        else if (iVar11 == 0x14) {
          xVar16 = xRam000000011d81cc30;
        }
        else if (iVar11 == 0x15) {
          xVar16 = xRam000000011d81cc38;
        }
        else if (iVar11 == 0x16) {
          xVar16 = xRam000000011d81cc40;
        }
        else if (iVar11 == 0x17) {
          xVar16 = xRam000000011d81cc48;
        }
        else if (iVar11 == 0x18) {
          xVar16 = xRam000000011d81cc50;
        }
        else if (iVar11 == 0x19) {
          xVar16 = xRam000000011d81cc58;
        }
        else if (iVar11 == 0x1a) {
          xVar16 = xRam000000011d81cc60;
        }
        else if (iVar11 == 0x1b) {
          xVar16 = xRam000000011d81cc68;
        }
        else if (iVar11 == 0x1c) {
          xVar16 = xRam000000011d81cc70;
        }
        else if (iVar11 == 0x1d) {
          xVar16 = xRam000000011d81cc78;
        }
        else if (iVar11 == 0x1e) {
          xVar16 = xRam000000011d81cc80;
        }
        else if (iVar11 == 0x1f) {
          xVar16 = xRam000000011d81cc88;
        }
        else if (iVar11 == 0x20) {
          xVar16 = xRam000000011d81cc90;
        }
        else if (iVar11 == 0x21) {
          xVar16 = xRam000000011d81cc98;
        }
        else if (iVar11 == 0x22) {
          xVar16 = xRam000000011d81cca0;
        }
        else if (iVar11 == 0x23) {
          xVar16 = xRam000000011d81cca8;
        }
        else if (iVar11 == 0x24) {
          xVar16 = xRam000000011d81ccb0;
        }
        else if (iVar11 == 0x25) {
          xVar16 = xRam000000011d81ccb8;
        }
        else if (iVar11 == 0x26) {
          xVar16 = xRam000000011d81ccc0;
        }
        else if (iVar11 == 0x27) {
          xVar16 = xRam000000011d81ccc8;
        }
        else if (iVar11 == 0x28) {
          xVar16 = xRam000000011d81ccd0;
        }
        else if (iVar11 == 0x29) {
          xVar16 = xRam000000011d81ccd8;
        }
        else if (iVar11 == 0x2a) {
          xVar16 = xRam000000011d81cce0;
        }
        else if (iVar11 == 0x2b) {
          xVar16 = xRam000000011d81cce8;
        }
        else if (iVar11 == 0x2c) {
          xVar16 = xRam000000011d81ccf0;
        }
        else if (iVar11 == 0x2d) {
          xVar16 = xRam000000011d81ccf8;
        }
        else if (iVar11 == 0x2e) {
          xVar16 = xRam000000011d81cd00;
        }
        else if (iVar11 == 0x2f) {
          xVar16 = xRam000000011d81cd08;
        }
        else if (iVar11 == 0x30) {
          xVar16 = xRam000000011d81cd10;
        }
        else if (iVar11 == 0x31) {
          xVar16 = xRam000000011d81cd18;
        }
        else if (iVar11 == 0x32) {
          xVar16 = xRam000000011d81cd20;
        }
        else if (iVar11 == 0x33) {
          xVar16 = xRam000000011d81cd28;
        }
        else {
          xVar16 = xRam000000011d81cd30;
          if (iVar11 != 0x34) {
            xVar16 = xRam000000011d81caf8;
          }
        }
      }
      else {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
           (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))))
        {
          iVar11 = *(int4 *)(iVar18 + 0x4bc);
          if (iVar11 == 0) {
            xVar16 = xRam000000011d81cd38;
          }
          else if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cf20,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x460,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        iVar11 = *(int4 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x4bc);
        if (iVar11 != 0) goto code_r0x00011d8065ec;
        xVar16 = xRam000000011d81cd38;
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x460,xRam000000011d81cf28,xVar16);
    }
    uVar20 = *puRam000000011d81cf30;
    *puRam000000011d81cf30 = uVar20 + 1;
    if (1 < uVar20 + 1) {
      func_0x00011d7fde70();
    }
    iVar11 = func_0x00011da32e30(xVar31,0x800000,0x20,&uStack_84,0);
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0xc) {
      if (*(char *)(param_2 + 0x1c) != '\0') {
        if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
               (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
             (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
            (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x46a,xRam000000011d81cc00);
          }
          *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
          pxVar5 = pxRam000000011d81cd50;
          if ((((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0)) &&
              (((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0 &&
               ((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)))))) &&
             (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
            xVar16 = 0x46a;
            goto code_r0x00011d801904;
          }
        }
        goto code_r0x00011d8018ec;
      }
      goto code_r0x00011d814d58;
    }
    if (((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
        && (*(int2 *)*pxRam000000011d81cd68 != 0)) && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) {
      if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cfd0,xStack_58,xRam000000011d81cd70,0x474);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    iVar11 = func_0x00011d405420(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8));
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
           (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))))
        {
          if (iVar11 == 1) {
            xVar16 = xRam000000011d81cb30;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb28;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cb38;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cb40;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cb48;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cb50;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cb58;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cb60;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cb68;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cb70;
          }
          else if (iVar11 == 0x101) {
            xVar16 = xRam000000011d81cb78;
          }
          else if (iVar11 == 0x102) {
            xVar16 = xRam000000011d81cb80;
          }
          else if (iVar11 == 0x103) {
            xVar16 = xRam000000011d81cb88;
          }
          else {
            xVar16 = xRam000000011d81cb90;
            if (iVar11 != 0x104) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cfd8,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x480,xVar16,
                     xRam000000011d81cbf8);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar11 == 1) {
        xVar16 = xRam000000011d81cb30;
      }
      else if (iVar11 == 2) {
        xVar16 = xRam000000011d81cb28;
      }
      else if (iVar11 == 3) {
        xVar16 = xRam000000011d81cb38;
      }
      else if (iVar11 == 4) {
        xVar16 = xRam000000011d81cb40;
      }
      else if (iVar11 == 5) {
        xVar16 = xRam000000011d81cb48;
      }
      else if (iVar11 == 6) {
        xVar16 = xRam000000011d81cb50;
      }
      else if (iVar11 == 7) {
        xVar16 = xRam000000011d81cb58;
      }
      else if (iVar11 == 8) {
        xVar16 = xRam000000011d81cb60;
      }
      else if (iVar11 == 9) {
        xVar16 = xRam000000011d81cb68;
      }
      else if (iVar11 == 10) {
        xVar16 = xRam000000011d81cb70;
      }
      else if (iVar11 == 0x101) {
        xVar16 = xRam000000011d81cb78;
      }
      else if (iVar11 == 0x102) {
        xVar16 = xRam000000011d81cb80;
      }
      else if (iVar11 == 0x103) {
        xVar16 = xRam000000011d81cb88;
      }
      else {
        xVar16 = xRam000000011d81cb90;
        if (iVar11 != 0x104) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      xVar25 = 0x480;
      xVar17 = xRam000000011d81cfe0;
      goto code_r0x00011d804888;
    }
code_r0x00011d806b64:
    puStack_d0 = &uStack_84;
    func_0x00011d7b5610(*(xunknown2 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 8));
    pxVar5 = pxRam000000011d81cd50;
    if (((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
        && (*(int2 *)*pxRam000000011d81cd68 != 0)) && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) {
      if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cfe8,xStack_58,xRam000000011d81cd70,0x48a);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    iVar11 = func_0x00011da32e30(xVar31,2,0,puStack_d0,0);
    pxVar5 = pxRam000000011d81cd50;
    if (*(char *)(param_2 + 0x1c) != '\0') {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
            (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
           (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))))
        {
          (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x48e,xRam000000011d81cc00);
        }
        *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
        pxVar5 = pxRam000000011d81cd50;
        if (((((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0)) &&
             ((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0)) &&
            ((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)))) &&
           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
          xVar16 = 0x48e;
          goto code_r0x00011d801904;
        }
      }
      goto code_r0x00011d8018ec;
    }
    if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
       && ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)))) {
      if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81cff0,xStack_58,xRam000000011d81cd70,0x490);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    if (iVar11 == 0xc) {
      if (*(char *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x7fc) == '\0') {
        iVar11 = func_0x00011da32e30(xVar31,1,0,puStack_d0,0);
        pxVar5 = pxRam000000011d81cd50;
        if (*(char *)(param_2 + 0x1c) != '\0') {
          if ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0) {
            if (((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
                 (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
               (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
              (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x498,xRam000000011d81cc00);
            }
            *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
            pxVar5 = pxRam000000011d81cd50;
            if ((((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0)) &&
                (((*(uint2 *)*pxRam000000011d81cd60 & 8) != 0 &&
                 ((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 && ((*(uint2 *)*pxVar5 & 2) != 0)))))) &&
               (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
              xVar16 = 0x498;
              goto code_r0x00011d801904;
            }
          }
          goto code_r0x00011d8018ec;
        }
        if ((iVar11 != 0xc) && (iVar11 = func_0x00011da46f40(), iVar11 != 0)) {
          *(xunknown1 *)(pxRam000000011d81cdf0 + 4) = 1;
          func_0x00011d846360(0,1);
          pxVar5 = pxRam000000011d81cd50;
          if ((*(uint2 *)*pxRam000000011d81cff8 & 1) == 0) {
            if (((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) &&
                 ((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0)) &&
                (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
               (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
              (*pcVar19)(xRam000000011d81d000,xStack_58,xRam000000011d81cd70,0x4a6);
            }
          }
          else {
            if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
              if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                  (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
                 (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                  (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                (*pcVar19)(xRam000000011d81d000,xStack_58,xRam000000011d81cd70,0x4a4);
              }
              *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
            }
            func_0x00011ca37134(0,xRam000000011d81cd98,0x4a4,xRam000000011d81d008);
          }
          *(xunknown4 *)(param_2 + 0x10) = 8;
          iVar11 = func_0x00011d82a090(0,param_2,0x33);
          pxVar5 = pxRam000000011d81cd50;
          if (iVar11 == 0) {
            iVar11 = 0x33;
          }
          else {
            if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
              if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                   (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
                 (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                if (iVar11 == 1) {
                  xVar16 = xRam000000011d81cba0;
                }
                else if (iVar11 == 2) {
                  xVar16 = xRam000000011d81cb98;
                }
                else if (iVar11 == 3) {
                  xVar16 = xRam000000011d81cba8;
                }
                else if (iVar11 == 4) {
                  xVar16 = xRam000000011d81cbb0;
                }
                else if (iVar11 == 5) {
                  xVar16 = xRam000000011d81cbb8;
                }
                else if (iVar11 == 6) {
                  xVar16 = xRam000000011d81cbc0;
                }
                else if (iVar11 == 7) {
                  xVar16 = xRam000000011d81cbc8;
                }
                else if (iVar11 == 8) {
                  xVar16 = xRam000000011d81cbd0;
                }
                else if (iVar11 == 9) {
                  xVar16 = xRam000000011d81cbd8;
                }
                else if (iVar11 == 10) {
                  xVar16 = xRam000000011d81cbe0;
                }
                else if (iVar11 == 0xb) {
                  xVar16 = xRam000000011d81cbe8;
                }
                else if (iVar11 == 0xc) {
                  xVar16 = xRam000000011d81cbf0;
                }
                else if (iVar11 == 0xd) {
                  xVar16 = xRam000000011d81cbf8;
                }
                else if (iVar11 == 0xe) {
                  xVar16 = xRam000000011d81cc00;
                }
                else if (iVar11 == 0xf) {
                  xVar16 = xRam000000011d81cc08;
                }
                else if (iVar11 == 0x10) {
                  xVar16 = xRam000000011d81cc10;
                }
                else if (iVar11 == 0x11) {
                  xVar16 = xRam000000011d81cc18;
                }
                else if (iVar11 == 0x12) {
                  xVar16 = xRam000000011d81cc20;
                }
                else if (iVar11 == 0x13) {
                  xVar16 = xRam000000011d81cc28;
                }
                else if (iVar11 == 0x14) {
                  xVar16 = xRam000000011d81cc30;
                }
                else if (iVar11 == 0x15) {
                  xVar16 = xRam000000011d81cc38;
                }
                else if (iVar11 == 0x16) {
                  xVar16 = xRam000000011d81cc40;
                }
                else if (iVar11 == 0x17) {
                  xVar16 = xRam000000011d81cc48;
                }
                else if (iVar11 == 0x18) {
                  xVar16 = xRam000000011d81cc50;
                }
                else if (iVar11 == 0x19) {
                  xVar16 = xRam000000011d81cc58;
                }
                else if (iVar11 == 0x1a) {
                  xVar16 = xRam000000011d81cc60;
                }
                else if (iVar11 == 0x1b) {
                  xVar16 = xRam000000011d81cc68;
                }
                else if (iVar11 == 0x1c) {
                  xVar16 = xRam000000011d81cc70;
                }
                else if (iVar11 == 0x1d) {
                  xVar16 = xRam000000011d81cc78;
                }
                else if (iVar11 == 0x1e) {
                  xVar16 = xRam000000011d81cc80;
                }
                else if (iVar11 == 0x1f) {
                  xVar16 = xRam000000011d81cc88;
                }
                else if (iVar11 == 0x20) {
                  xVar16 = xRam000000011d81cc90;
                }
                else if (iVar11 == 0x21) {
                  xVar16 = xRam000000011d81cc98;
                }
                else if (iVar11 == 0x22) {
                  xVar16 = xRam000000011d81cca0;
                }
                else if (iVar11 == 0x23) {
                  xVar16 = xRam000000011d81cca8;
                }
                else if (iVar11 == 0x24) {
                  xVar16 = xRam000000011d81ccb0;
                }
                else if (iVar11 == 0x25) {
                  xVar16 = xRam000000011d81ccb8;
                }
                else if (iVar11 == 0x26) {
                  xVar16 = xRam000000011d81ccc0;
                }
                else if (iVar11 == 0x27) {
                  xVar16 = xRam000000011d81ccc8;
                }
                else if (iVar11 == 0x28) {
                  xVar16 = xRam000000011d81ccd0;
                }
                else if (iVar11 == 0x29) {
                  xVar16 = xRam000000011d81ccd8;
                }
                else if (iVar11 == 0x2a) {
                  xVar16 = xRam000000011d81cce0;
                }
                else if (iVar11 == 0x2b) {
                  xVar16 = xRam000000011d81cce8;
                }
                else if (iVar11 == 0x2c) {
                  xVar16 = xRam000000011d81ccf0;
                }
                else if (iVar11 == 0x2d) {
                  xVar16 = xRam000000011d81ccf8;
                }
                else if (iVar11 == 0x2e) {
                  xVar16 = xRam000000011d81cd00;
                }
                else if (iVar11 == 0x2f) {
                  xVar16 = xRam000000011d81cd08;
                }
                else if (iVar11 == 0x30) {
                  xVar16 = xRam000000011d81cd10;
                }
                else if (iVar11 == 0x31) {
                  xVar16 = xRam000000011d81cd18;
                }
                else if (iVar11 == 0x32) {
                  xVar16 = xRam000000011d81cd20;
                }
                else if (iVar11 == 0x33) {
                  xVar16 = xRam000000011d81cd28;
                }
                else {
                  xVar16 = xRam000000011d81cd30;
                  if (iVar11 != 0x34) {
                    xVar16 = xRam000000011d81caf8;
                  }
                }
                (*pcVar19)(xRam000000011d81d010,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x4b0,xVar16);
              }
              *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
            }
            if (iVar11 == 1) {
              xVar16 = xRam000000011d81cba0;
            }
            else if (iVar11 == 2) {
              xVar16 = xRam000000011d81cb98;
            }
            else if (iVar11 == 3) {
              xVar16 = xRam000000011d81cba8;
            }
            else if (iVar11 == 4) {
              xVar16 = xRam000000011d81cbb0;
            }
            else if (iVar11 == 5) {
              xVar16 = xRam000000011d81cbb8;
            }
            else if (iVar11 == 6) {
              xVar16 = xRam000000011d81cbc0;
            }
            else if (iVar11 == 7) {
              xVar16 = xRam000000011d81cbc8;
            }
            else if (iVar11 == 8) {
              xVar16 = xRam000000011d81cbd0;
            }
            else if (iVar11 == 9) {
              xVar16 = xRam000000011d81cbd8;
            }
            else if (iVar11 == 10) {
              xVar16 = xRam000000011d81cbe0;
            }
            else if (iVar11 == 0xb) {
              xVar16 = xRam000000011d81cbe8;
            }
            else if (iVar11 == 0xc) {
              xVar16 = xRam000000011d81cbf0;
            }
            else if (iVar11 == 0xd) {
              xVar16 = xRam000000011d81cbf8;
            }
            else if (iVar11 == 0xe) {
              xVar16 = xRam000000011d81cc00;
            }
            else if (iVar11 == 0xf) {
              xVar16 = xRam000000011d81cc08;
            }
            else if (iVar11 == 0x10) {
              xVar16 = xRam000000011d81cc10;
            }
            else if (iVar11 == 0x11) {
              xVar16 = xRam000000011d81cc18;
            }
            else if (iVar11 == 0x12) {
              xVar16 = xRam000000011d81cc20;
            }
            else if (iVar11 == 0x13) {
              xVar16 = xRam000000011d81cc28;
            }
            else if (iVar11 == 0x14) {
              xVar16 = xRam000000011d81cc30;
            }
            else if (iVar11 == 0x15) {
              xVar16 = xRam000000011d81cc38;
            }
            else if (iVar11 == 0x16) {
              xVar16 = xRam000000011d81cc40;
            }
            else if (iVar11 == 0x17) {
              xVar16 = xRam000000011d81cc48;
            }
            else if (iVar11 == 0x18) {
              xVar16 = xRam000000011d81cc50;
            }
            else if (iVar11 == 0x19) {
              xVar16 = xRam000000011d81cc58;
            }
            else if (iVar11 == 0x1a) {
              xVar16 = xRam000000011d81cc60;
            }
            else if (iVar11 == 0x1b) {
              xVar16 = xRam000000011d81cc68;
            }
            else if (iVar11 == 0x1c) {
              xVar16 = xRam000000011d81cc70;
            }
            else if (iVar11 == 0x1d) {
              xVar16 = xRam000000011d81cc78;
            }
            else if (iVar11 == 0x1e) {
              xVar16 = xRam000000011d81cc80;
            }
            else if (iVar11 == 0x1f) {
              xVar16 = xRam000000011d81cc88;
            }
            else if (iVar11 == 0x20) {
              xVar16 = xRam000000011d81cc90;
            }
            else if (iVar11 == 0x21) {
              xVar16 = xRam000000011d81cc98;
            }
            else if (iVar11 == 0x22) {
              xVar16 = xRam000000011d81cca0;
            }
            else if (iVar11 == 0x23) {
              xVar16 = xRam000000011d81cca8;
            }
            else if (iVar11 == 0x24) {
              xVar16 = xRam000000011d81ccb0;
            }
            else if (iVar11 == 0x25) {
              xVar16 = xRam000000011d81ccb8;
            }
            else if (iVar11 == 0x26) {
              xVar16 = xRam000000011d81ccc0;
            }
            else if (iVar11 == 0x27) {
              xVar16 = xRam000000011d81ccc8;
            }
            else if (iVar11 == 0x28) {
              xVar16 = xRam000000011d81ccd0;
            }
            else if (iVar11 == 0x29) {
              xVar16 = xRam000000011d81ccd8;
            }
            else if (iVar11 == 0x2a) {
              xVar16 = xRam000000011d81cce0;
            }
            else if (iVar11 == 0x2b) {
              xVar16 = xRam000000011d81cce8;
            }
            else if (iVar11 == 0x2c) {
              xVar16 = xRam000000011d81ccf0;
            }
            else if (iVar11 == 0x2d) {
              xVar16 = xRam000000011d81ccf8;
            }
            else if (iVar11 == 0x2e) {
              xVar16 = xRam000000011d81cd00;
            }
            else if (iVar11 == 0x2f) {
              xVar16 = xRam000000011d81cd08;
            }
            else if (iVar11 == 0x30) {
              xVar16 = xRam000000011d81cd10;
            }
            else if (iVar11 == 0x31) {
              xVar16 = xRam000000011d81cd18;
            }
            else if (iVar11 == 0x32) {
              xVar16 = xRam000000011d81cd20;
            }
            else if (iVar11 == 0x33) {
              xVar16 = xRam000000011d81cd28;
            }
            else {
              xVar16 = xRam000000011d81cd30;
              if (iVar11 != 0x34) {
                xVar16 = xRam000000011d81caf8;
              }
            }
            func_0x00011ca37134(0,xRam000000011d81cd98,0x4b0,xRam000000011d81d018,xVar16);
            iVar11 = 0x33;
          }
          goto code_r0x00011d8005e0;
        }
      }
    }
    else {
      iVar11 = func_0x00011da32e30(xVar31,1,0,puStack_d0,0);
      pxVar5 = pxRam000000011d81cd50;
      if (*(char *)(param_2 + 0x1c) != '\0') {
        if ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0) {
          if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
              (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
             (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))
             )) {
            (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x4bc,xRam000000011d81cc00);
          }
          *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
          pxVar5 = pxRam000000011d81cd50;
          if (((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 & 0x1000) != 0)) &&
             (((*(uint2 *)*pxRam000000011d81cd60 & 8) != 0 &&
              (((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 && ((*(uint2 *)*pxVar5 & 2) != 0)) &&
               (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))))) {
            xVar16 = 0x4bc;
            goto code_r0x00011d801904;
          }
        }
        goto code_r0x00011d8018ec;
      }
      if (iVar11 == 0xc) {
        func_0x00011da32910(xVar31,0xfffffffd);
        xStack_86 = 0x101;
        func_0x00011d7fdc50(xVar31,&xStack_86);
      }
      else {
        if (iVar11 != 0) {
          if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
               (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
              if (iVar11 == 1) {
                xVar16 = xRam000000011d81cba0;
              }
              else if (iVar11 == 2) {
                xVar16 = xRam000000011d81cb98;
              }
              else if (iVar11 == 3) {
                xVar16 = xRam000000011d81cba8;
              }
              else if (iVar11 == 4) {
                xVar16 = xRam000000011d81cbb0;
              }
              else if (iVar11 == 5) {
                xVar16 = xRam000000011d81cbb8;
              }
              else if (iVar11 == 6) {
                xVar16 = xRam000000011d81cbc0;
              }
              else if (iVar11 == 7) {
                xVar16 = xRam000000011d81cbc8;
              }
              else if (iVar11 == 8) {
                xVar16 = xRam000000011d81cbd0;
              }
              else if (iVar11 == 9) {
                xVar16 = xRam000000011d81cbd8;
              }
              else if (iVar11 == 10) {
                xVar16 = xRam000000011d81cbe0;
              }
              else if (iVar11 == 0xb) {
                xVar16 = xRam000000011d81cbe8;
              }
              else if (iVar11 == 0xd) {
                xVar16 = xRam000000011d81cbf8;
              }
              else if (iVar11 == 0xe) {
                xVar16 = xRam000000011d81cc00;
              }
              else if (iVar11 == 0xf) {
                xVar16 = xRam000000011d81cc08;
              }
              else if (iVar11 == 0x10) {
                xVar16 = xRam000000011d81cc10;
              }
              else if (iVar11 == 0x11) {
                xVar16 = xRam000000011d81cc18;
              }
              else if (iVar11 == 0x12) {
                xVar16 = xRam000000011d81cc20;
              }
              else if (iVar11 == 0x13) {
                xVar16 = xRam000000011d81cc28;
              }
              else if (iVar11 == 0x14) {
                xVar16 = xRam000000011d81cc30;
              }
              else if (iVar11 == 0x15) {
                xVar16 = xRam000000011d81cc38;
              }
              else if (iVar11 == 0x16) {
                xVar16 = xRam000000011d81cc40;
              }
              else if (iVar11 == 0x17) {
                xVar16 = xRam000000011d81cc48;
              }
              else if (iVar11 == 0x18) {
                xVar16 = xRam000000011d81cc50;
              }
              else if (iVar11 == 0x19) {
                xVar16 = xRam000000011d81cc58;
              }
              else if (iVar11 == 0x1a) {
                xVar16 = xRam000000011d81cc60;
              }
              else if (iVar11 == 0x1b) {
                xVar16 = xRam000000011d81cc68;
              }
              else if (iVar11 == 0x1c) {
                xVar16 = xRam000000011d81cc70;
              }
              else if (iVar11 == 0x1d) {
                xVar16 = xRam000000011d81cc78;
              }
              else if (iVar11 == 0x1e) {
                xVar16 = xRam000000011d81cc80;
              }
              else if (iVar11 == 0x1f) {
                xVar16 = xRam000000011d81cc88;
              }
              else if (iVar11 == 0x20) {
                xVar16 = xRam000000011d81cc90;
              }
              else if (iVar11 == 0x21) {
                xVar16 = xRam000000011d81cc98;
              }
              else if (iVar11 == 0x22) {
                xVar16 = xRam000000011d81cca0;
              }
              else if (iVar11 == 0x23) {
                xVar16 = xRam000000011d81cca8;
              }
              else if (iVar11 == 0x24) {
                xVar16 = xRam000000011d81ccb0;
              }
              else if (iVar11 == 0x25) {
                xVar16 = xRam000000011d81ccb8;
              }
              else if (iVar11 == 0x26) {
                xVar16 = xRam000000011d81ccc0;
              }
              else if (iVar11 == 0x27) {
                xVar16 = xRam000000011d81ccc8;
              }
              else if (iVar11 == 0x28) {
                xVar16 = xRam000000011d81ccd0;
              }
              else if (iVar11 == 0x29) {
                xVar16 = xRam000000011d81ccd8;
              }
              else if (iVar11 == 0x2a) {
                xVar16 = xRam000000011d81cce0;
              }
              else if (iVar11 == 0x2b) {
                xVar16 = xRam000000011d81cce8;
              }
              else if (iVar11 == 0x2c) {
                xVar16 = xRam000000011d81ccf0;
              }
              else if (iVar11 == 0x2d) {
                xVar16 = xRam000000011d81ccf8;
              }
              else if (iVar11 == 0x2e) {
                xVar16 = xRam000000011d81cd00;
              }
              else if (iVar11 == 0x2f) {
                xVar16 = xRam000000011d81cd08;
              }
              else if (iVar11 == 0x30) {
                xVar16 = xRam000000011d81cd10;
              }
              else if (iVar11 == 0x31) {
                xVar16 = xRam000000011d81cd18;
              }
              else if (iVar11 == 0x32) {
                xVar16 = xRam000000011d81cd20;
              }
              else if (iVar11 == 0x33) {
                xVar16 = xRam000000011d81cd28;
              }
              else {
                xVar16 = xRam000000011d81cd30;
                if (iVar11 != 0x34) {
                  xVar16 = xRam000000011d81caf8;
                }
              }
              (*pcVar19)(xRam000000011d81cd80,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x4c8,xVar16);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x4c8,xRam000000011d81cd90,xVar16);
          goto code_r0x00011d8005e0;
        }
        if ((*(uint2 *)*pxRam000000011d81cff8 & 1) == 0) {
          if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) &&
              ((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0)) &&
             ((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 &&
              (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)
               ))))) {
            xVar16 = xRam000000011d81cd48;
            if (iStack_dc != 3) {
              xVar16 = xRam000000011d81cd40;
            }
            (*pcVar19)(xRam000000011d81d020,xStack_58,xRam000000011d81cd70,0x4d5,xVar16);
          }
        }
        else {
          if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
            if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                 (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
               (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
              xVar16 = xRam000000011d81cd48;
              if (iStack_dc != 3) {
                xVar16 = xRam000000011d81cd40;
              }
              (*pcVar19)(xRam000000011d81d020,xStack_58,xRam000000011d81cd70,0x4d3,xVar16);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          xVar16 = xRam000000011d81cd48;
          if (iStack_dc != 3) {
            xVar16 = xRam000000011d81cd40;
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x4d3,xRam000000011d81d028,xVar16);
        }
      }
    }
    *(char *)((int8)pxRam000000011d81cdf0 + 5) = *(char *)((int8)pxRam000000011d81cdf0 + 5) + '\x01';
    func_0x00011d829ba0(iStack_dc,2);
    func_0x00011da349f0(7);
    if ((*(int8 *)(param_2 + 0x48) != 0) && (*(int8 *)(param_2 + 200) != 0)) {
      func_0x00011d72fe90(*(xunknown4 *)(*(int8 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x318) + 0xbd8),
                          *(int8 *)(param_2 + 0x40) + 0xaf8,*(int8 *)(param_2 + 0x40) + 0xba4,&xStack_70);
      **(xunknown4 **)(param_2 + 200) = **(xunknown4 **)(param_2 + 0x48);
      *(xunknown4 *)(*(int8 *)(param_2 + 200) + 4) = *(xunknown4 *)(*(int8 *)(param_2 + 0x48) + 4);
      func_0x00011ca370a4(*(int8 *)(param_2 + 200) + 8,*(int8 *)(param_2 + 0x48) + 0x10,0x178);
      uVar20 = (uint4)xStack_70._2_2_;
      uVar23 = (uint4)(uint2)xStack_70;
      *(uint4 *)(*(int8 *)(param_2 + 200) + 0x164) = *(int4 *)(*(int8 *)(param_2 + 200) + 0x164) + uVar23 + uVar20;
      uVar21 = (uint4)xStack_70._6_2_;
      uVar24 = (uint4)xStack_70._4_2_;
      *(uint4 *)(*(int8 *)(param_2 + 200) + 0x168) = *(int4 *)(*(int8 *)(param_2 + 200) + 0x168) + uVar24 + uVar21;
      *(xunknown8 *)(*(int8 *)(param_2 + 200) + 0x170) = xStack_70;
      func_0x00011ca370a4(*(int8 *)(param_2 + 200) + 0x180,*(int8 *)(param_2 + 0x48) + 0x188,0x178);
      *(uint4 *)(*(int8 *)(param_2 + 200) + 0x2dc) = *(int4 *)(*(int8 *)(param_2 + 200) + 0x2dc) + uVar23 + uVar20;
      *(uint4 *)(*(int8 *)(param_2 + 200) + 0x2e0) = *(int4 *)(*(int8 *)(param_2 + 200) + 0x2e0) + uVar24 + uVar21;
      *(xunknown8 *)(*(int8 *)(param_2 + 200) + 0x2e8) = xStack_70;
      iVar18 = *(int8 *)(param_2 + 200);
      xVar16 = *(xunknown8 *)(*(int8 *)(param_2 + 0x40) + 0xb00);
      *(xunknown8 *)(iVar18 + 0x2f8) = *(xunknown8 *)(*(int8 *)(param_2 + 0x40) + 0xaf8);
      *(xunknown8 *)(iVar18 + 0x300) = xVar16;
      iVar18 = *(int8 *)(param_2 + 200);
      xVar16 = *(xunknown8 *)(*(int8 *)(param_2 + 0x40) + 0xb00);
      *(xunknown8 *)(iVar18 + 0x308) = *(xunknown8 *)(*(int8 *)(param_2 + 0x40) + 0xaf8);
      *(xunknown8 *)(iVar18 + 0x310) = xVar16;
    }
    if ((*(int8 *)(param_2 + 0x50) != 0) && (*(int8 *)(param_2 + 0xd0) != 0)) {
      func_0x00011d72feb0(*(xunknown4 *)(*(int8 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x318) + 0xbd8),&xStack_70)
      ;
      **(xunknown4 **)(param_2 + 0xd0) = **(xunknown4 **)(param_2 + 0x50);
      *(xunknown4 *)(*(int8 *)(param_2 + 0xd0) + 4) = *(xunknown4 *)(*(int8 *)(param_2 + 0x50) + 4);
      iVar18 = *(int8 *)(param_2 + 0x50);
      iVar28 = *(int8 *)(param_2 + 0xd0);
      xVar16 = *(xunknown8 *)(iVar18 + 0x18);
      *(xunknown8 *)(iVar28 + 8) = *(xunknown8 *)(iVar18 + 0x10);
      *(xunknown8 *)(iVar28 + 0x10) = xVar16;
      xVar16 = *(xunknown8 *)(iVar18 + 0x28);
      *(xunknown8 *)(iVar28 + 0x18) = *(xunknown8 *)(iVar18 + 0x20);
      *(xunknown8 *)(iVar28 + 0x20) = xVar16;
      xVar16 = *(xunknown8 *)(iVar18 + 0x38);
      *(xunknown8 *)(iVar28 + 0x28) = *(xunknown8 *)(iVar18 + 0x30);
      *(xunknown8 *)(iVar28 + 0x30) = xVar16;
      xVar16 = *(xunknown8 *)(iVar18 + 0x48);
      *(xunknown8 *)(iVar28 + 0x38) = *(xunknown8 *)(iVar18 + 0x40);
      *(xunknown8 *)(iVar28 + 0x40) = xVar16;
      xVar16 = *(xunknown8 *)(iVar18 + 0x58);
      *(xunknown8 *)(iVar28 + 0x48) = *(xunknown8 *)(iVar18 + 0x50);
      *(xunknown8 *)(iVar28 + 0x50) = xVar16;
      *(xunknown8 *)(iVar28 + 0x58) = *(xunknown8 *)(iVar18 + 0x60);
      *(uint4 *)(*(int8 *)(param_2 + 0xd0) + 0x48) =
           *(int4 *)(*(int8 *)(param_2 + 0xd0) + 0x48) + (uint4)(uint2)xStack_70 + (uint4)xStack_70._2_2_;
      *(uint4 *)(*(int8 *)(param_2 + 0xd0) + 0x4c) =
           *(int4 *)(*(int8 *)(param_2 + 0xd0) + 0x4c) + (uint4)xStack_70._4_2_ + (uint4)xStack_70._6_2_;
      *(xunknown8 *)(*(int8 *)(param_2 + 0xd0) + 0x50) = xStack_70;
      iVar18 = *(int8 *)(param_2 + 0x50);
      iVar28 = *(int8 *)(param_2 + 0xd0);
      xVar16 = *(xunknown8 *)(iVar18 + 0x70);
      *(xunknown8 *)(iVar28 + 0x60) = *(xunknown8 *)(iVar18 + 0x68);
      *(xunknown8 *)(iVar28 + 0x68) = xVar16;
      xVar16 = *(xunknown8 *)(iVar18 + 0x80);
      *(xunknown8 *)(iVar28 + 0x70) = *(xunknown8 *)(iVar18 + 0x78);
      *(xunknown8 *)(iVar28 + 0x78) = xVar16;
      xVar16 = *(xunknown8 *)(iVar18 + 0x90);
      *(xunknown8 *)(iVar28 + 0x80) = *(xunknown8 *)(iVar18 + 0x88);
      *(xunknown8 *)(iVar28 + 0x88) = xVar16;
      xVar16 = *(xunknown8 *)(iVar18 + 0xa0);
      *(xunknown8 *)(iVar28 + 0x90) = *(xunknown8 *)(iVar18 + 0x98);
      *(xunknown8 *)(iVar28 + 0x98) = xVar16;
      xVar16 = *(xunknown8 *)(iVar18 + 0xb0);
      *(xunknown8 *)(iVar28 + 0xa0) = *(xunknown8 *)(iVar18 + 0xa8);
      *(xunknown8 *)(iVar28 + 0xa8) = xVar16;
      *(xunknown8 *)(iVar28 + 0xb0) = *(xunknown8 *)(iVar18 + 0xb8);
      *(uint4 *)(*(int8 *)(param_2 + 0xd0) + 0xa0) =
           *(int4 *)(*(int8 *)(param_2 + 0xd0) + 0xa0) + (uint4)(uint2)xStack_70 + (uint4)xStack_70._2_2_;
      *(uint4 *)(*(int8 *)(param_2 + 0xd0) + 0xa4) =
           *(int4 *)(*(int8 *)(param_2 + 0xd0) + 0xa4) + (uint4)xStack_70._4_2_ + (uint4)xStack_70._6_2_;
      *(xunknown8 *)(*(int8 *)(param_2 + 0xd0) + 0xa8) = xStack_70;
      iVar18 = *(int8 *)(param_2 + 0xd0);
      xVar16 = *(xunknown8 *)(*(int8 *)(param_2 + 0x40) + 0xb00);
      *(xunknown8 *)(iVar18 + 0xb8) = *(xunknown8 *)(*(int8 *)(param_2 + 0x40) + 0xaf8);
      *(xunknown8 *)(iVar18 + 0xc0) = xVar16;
    }
    if ((*(int8 *)(param_2 + 0x58) != 0) && (*(int8 *)(param_2 + 0xd8) != 0)) {
      iVar22 = iRam000000011d81cda0 + uVar30 * 0xa18;
      iVar18 = *(int8 *)(iVar22 + 0x318);
      func_0x00011d72fe90(*(xunknown4 *)(iVar18 + 0xbd8),iVar18 + 0xaf8,iVar18 + 0xba4,&xStack_70);
      **(xunknown4 **)(param_2 + 0xd8) = **(xunknown4 **)(param_2 + 0x58);
      *(xunknown4 *)(*(int8 *)(param_2 + 0xd8) + 4) = *(xunknown4 *)(*(int8 *)(param_2 + 0x58) + 4);
      iVar18 = *(int8 *)(param_2 + 0x58);
      iVar28 = *(int8 *)(param_2 + 0xd8);
      xVar16 = *(xunknown8 *)(iVar18 + 0x18);
      *(xunknown8 *)(iVar28 + 8) = *(xunknown8 *)(iVar18 + 0x10);
      *(xunknown8 *)(iVar28 + 0x10) = xVar16;
      xVar16 = *(xunknown8 *)(iVar18 + 0x28);
      *(xunknown8 *)(iVar28 + 0x18) = *(xunknown8 *)(iVar18 + 0x20);
      *(xunknown8 *)(iVar28 + 0x20) = xVar16;
      xVar16 = *(xunknown8 *)(iVar18 + 0x38);
      *(xunknown8 *)(iVar28 + 0x28) = *(xunknown8 *)(iVar18 + 0x30);
      *(xunknown8 *)(iVar28 + 0x30) = xVar16;
      xVar16 = *(xunknown8 *)(iVar18 + 0x48);
      *(xunknown8 *)(iVar28 + 0x38) = *(xunknown8 *)(iVar18 + 0x40);
      *(xunknown8 *)(iVar28 + 0x40) = xVar16;
      *(uint4 *)(*(int8 *)(param_2 + 0xd8) + 0x30) =
           *(int4 *)(*(int8 *)(iVar22 + 0x318) + 0xaf8) - (uint4)(uint2)xStack_70;
      *(uint4 *)(*(int8 *)(param_2 + 0xd8) + 0x34) =
           *(int4 *)(*(int8 *)(iVar22 + 0x318) + 0xafc) - (uint4)xStack_70._4_2_;
      *(uint4 *)(*(int8 *)(param_2 + 0xd8) + 0x38) =
           *(int4 *)(*(int8 *)(iVar22 + 0x318) + 0xb00) + (uint4)xStack_70._2_2_ + (uint4)(uint2)xStack_70;
      *(uint4 *)(*(int8 *)(param_2 + 0xd8) + 0x3c) =
           *(int4 *)(*(int8 *)(iVar22 + 0x318) + 0xb04) + (uint4)xStack_70._6_2_ + (uint4)xStack_70._4_2_;
    }
    if ((*(int8 *)(param_2 + 0x60) != 0) && (*(int8 *)(param_2 + 0xe0) != 0)) {
      func_0x00011d72feb0(*(xunknown4 *)(*(int8 *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0x318) + 0xbd8),&xStack_70)
      ;
      **(xunknown4 **)(param_2 + 0xe0) = **(xunknown4 **)(param_2 + 0x60);
      *(xunknown4 *)(*(int8 *)(param_2 + 0xe0) + 4) = *(xunknown4 *)(*(int8 *)(param_2 + 0x60) + 4);
      *(xunknown4 *)(*(int8 *)(param_2 + 0xe0) + 8) = *(xunknown4 *)(*(int8 *)(param_2 + 0x60) + 0x10);
      *(xunknown8 *)(*(int8 *)(param_2 + 0xe0) + 0x10) = *(xunknown8 *)(*(int8 *)(param_2 + 0x60) + 0x18);
      *(xunknown4 *)(*(int8 *)(param_2 + 0xe0) + 0x18) = *(xunknown4 *)(*(int8 *)(param_2 + 0x60) + 0x20);
      *(uint4 *)(*(int8 *)(param_2 + 0xe0) + 0x1c) =
           (uint4)(xStack_70._2_2_ >> 1) + (uint4)((uint2)xStack_70 >> 1) +
           *(int4 *)(*(int8 *)(param_2 + 0x60) + 0x24);
      *(uint4 *)(*(int8 *)(param_2 + 0xe0) + 0x20) =
           (uint4)(xStack_70._6_2_ >> 1) + (uint4)(xStack_70._4_2_ >> 1) + *(int4 *)(*(int8 *)(param_2 + 0x60) + 0x28)
      ;
    }
    if ((*(int8 *)(param_2 + 0x90) != 0) && (*(int8 *)(param_2 + 0x110) != 0)) {
      iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
      func_0x00011d728140(*(xunknown8 *)(iVar18 + 0x368),*(xunknown8 *)(iVar18 + 1000));
    }
    iVar11 = func_0x00011d82a090(0,param_2,0);
    pxVar5 = pxRam000000011d81cd50;
    if (iVar11 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
             (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
          if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81cd80,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x52b,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar11 == 1) {
        xVar16 = xRam000000011d81cba0;
      }
      else if (iVar11 == 2) {
        xVar16 = xRam000000011d81cb98;
      }
      else if (iVar11 == 3) {
        xVar16 = xRam000000011d81cba8;
      }
      else if (iVar11 == 4) {
        xVar16 = xRam000000011d81cbb0;
      }
      else if (iVar11 == 5) {
        xVar16 = xRam000000011d81cbb8;
      }
      else if (iVar11 == 6) {
        xVar16 = xRam000000011d81cbc0;
      }
      else if (iVar11 == 7) {
        xVar16 = xRam000000011d81cbc8;
      }
      else if (iVar11 == 8) {
        xVar16 = xRam000000011d81cbd0;
      }
      else if (iVar11 == 9) {
        xVar16 = xRam000000011d81cbd8;
      }
      else if (iVar11 == 10) {
        xVar16 = xRam000000011d81cbe0;
      }
      else if (iVar11 == 0xb) {
        xVar16 = xRam000000011d81cbe8;
      }
      else if (iVar11 == 0xc) {
        xVar16 = xRam000000011d81cbf0;
      }
      else if (iVar11 == 0xd) {
        xVar16 = xRam000000011d81cbf8;
      }
      else if (iVar11 == 0xe) {
        xVar16 = xRam000000011d81cc00;
      }
      else if (iVar11 == 0xf) {
        xVar16 = xRam000000011d81cc08;
      }
      else if (iVar11 == 0x10) {
        xVar16 = xRam000000011d81cc10;
      }
      else if (iVar11 == 0x11) {
        xVar16 = xRam000000011d81cc18;
      }
      else if (iVar11 == 0x12) {
        xVar16 = xRam000000011d81cc20;
      }
      else if (iVar11 == 0x13) {
        xVar16 = xRam000000011d81cc28;
      }
      else if (iVar11 == 0x14) {
        xVar16 = xRam000000011d81cc30;
      }
      else if (iVar11 == 0x15) {
        xVar16 = xRam000000011d81cc38;
      }
      else if (iVar11 == 0x16) {
        xVar16 = xRam000000011d81cc40;
      }
      else if (iVar11 == 0x17) {
        xVar16 = xRam000000011d81cc48;
      }
      else if (iVar11 == 0x18) {
        xVar16 = xRam000000011d81cc50;
      }
      else if (iVar11 == 0x19) {
        xVar16 = xRam000000011d81cc58;
      }
      else if (iVar11 == 0x1a) {
        xVar16 = xRam000000011d81cc60;
      }
      else if (iVar11 == 0x1b) {
        xVar16 = xRam000000011d81cc68;
      }
      else if (iVar11 == 0x1c) {
        xVar16 = xRam000000011d81cc70;
      }
      else if (iVar11 == 0x1d) {
        xVar16 = xRam000000011d81cc78;
      }
      else if (iVar11 == 0x1e) {
        xVar16 = xRam000000011d81cc80;
      }
      else if (iVar11 == 0x1f) {
        xVar16 = xRam000000011d81cc88;
      }
      else if (iVar11 == 0x20) {
        xVar16 = xRam000000011d81cc90;
      }
      else if (iVar11 == 0x21) {
        xVar16 = xRam000000011d81cc98;
      }
      else if (iVar11 == 0x22) {
        xVar16 = xRam000000011d81cca0;
      }
      else if (iVar11 == 0x23) {
        xVar16 = xRam000000011d81cca8;
      }
      else if (iVar11 == 0x24) {
        xVar16 = xRam000000011d81ccb0;
      }
      else if (iVar11 == 0x25) {
        xVar16 = xRam000000011d81ccb8;
      }
      else if (iVar11 == 0x26) {
        xVar16 = xRam000000011d81ccc0;
      }
      else if (iVar11 == 0x27) {
        xVar16 = xRam000000011d81ccc8;
      }
      else if (iVar11 == 0x28) {
        xVar16 = xRam000000011d81ccd0;
      }
      else if (iVar11 == 0x29) {
        xVar16 = xRam000000011d81ccd8;
      }
      else if (iVar11 == 0x2a) {
        xVar16 = xRam000000011d81cce0;
      }
      else if (iVar11 == 0x2b) {
        xVar16 = xRam000000011d81cce8;
      }
      else if (iVar11 == 0x2c) {
        xVar16 = xRam000000011d81ccf0;
      }
      else if (iVar11 == 0x2d) {
        xVar16 = xRam000000011d81ccf8;
      }
      else if (iVar11 == 0x2e) {
        xVar16 = xRam000000011d81cd00;
      }
      else if (iVar11 == 0x2f) {
        xVar16 = xRam000000011d81cd08;
      }
      else if (iVar11 == 0x30) {
        xVar16 = xRam000000011d81cd10;
      }
      else if (iVar11 == 0x31) {
        xVar16 = xRam000000011d81cd18;
      }
      else if (iVar11 == 0x32) {
        xVar16 = xRam000000011d81cd20;
      }
      else if (iVar11 == 0x33) {
        xVar16 = xRam000000011d81cd28;
      }
      else {
        xVar16 = xRam000000011d81cd30;
        if (iVar11 != 0x34) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x52b,xRam000000011d81cd90,xVar16);
      goto code_r0x00011d800050;
    }
    if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0))
       && ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)))) {
      if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
        (*pcVar19)(xRam000000011d81d030,xStack_58,xRam000000011d81cd70,0x531);
      }
      iVar4 = *(int2 *)*pxRam000000011d81cd68;
      if (iVar4 != -1) {
        *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
      }
    }
    iVar11 = func_0x00011da32e30(xVar31,0x800001,0x21,puStack_d0,1000);
    pxVar5 = pxRam000000011d81cd50;
    if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) {
      if (iVar11 != 0) goto code_r0x00011d807658;
      if ((uStack_84 >> 0x17 & 1) != 0) goto code_r0x00011d807838;
code_r0x00011d807940:
      iVar11 = func_0x00011da32e30(xVar31,2,0x20,puStack_d0,1000);
      pxVar5 = pxRam000000011d81cd50;
      if (iVar11 == 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) &&
            ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
           ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)))) {
          if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)
             ) {
            (*pcVar19)(xRam000000011d81cff0,xStack_58,xRam000000011d81cd70,0x54f);
          }
          iVar4 = *(int2 *)*pxRam000000011d81cd68;
          if (iVar4 != -1) {
            *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
          }
        }
        if (cVar7 == '\0') {
          func_0x00011d829f50(xStack_c4,&xStack_20);
          if (1 < xStack_20._4_4_ - 1U) {
            func_0x00011d7fdcc0(0);
          }
        }
        xStack_86 = 0x101;
        func_0x00011d7fdc50(xVar31,&xStack_86);
        iVar11 = func_0x00011da32e30(xVar31,0x2000001,1,puStack_d0,1000);
        if (iVar11 == 0) {
          if ((uStack_84 >> 0x19 & 1) == 0) goto code_r0x00011d807bfc;
          func_0x00011d829ba0(iStack_dc,3);
          func_0x00011da31390(xVar29,iVar14 + 2);
          iVar18 = iRam000000011d81cda0 + uVar30 * 0xa18;
          *(char *)(iVar18 + 0x14) = *(char *)(iVar18 + 0x14) + -1;
          uVar20 = 0;
code_r0x00011d807edc:
          iVar11 = func_0x00011da32e30(xVar31,uVar1 | 2,0x21,puStack_d0,1000);
          pxVar5 = pxRam000000011d81cd50;
          if (iVar11 == 0) {
            uVar20 = uVar20 | uStack_84;
            if (*(char *)(param_2 + 0x1c) == '\0') {
              do {
                iVar11 = func_0x00011d78f2c0(pxVar27,uVar1 & uStack_84,param_2);
                pxVar5 = pxRam000000011d81cd50;
                if (iVar11 != 0) {
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                    if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                         (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                        ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
                       (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xc) {
                        xVar16 = xRam000000011d81cbf0;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar19)(xRam000000011d81d060,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x5d4,xVar16,
                                 uVar1,uVar20);
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                  }
                  if (iVar11 == 1) {
                    xVar16 = xRam000000011d81cba0;
                  }
                  else if (iVar11 == 2) {
                    xVar16 = xRam000000011d81cb98;
                  }
                  else if (iVar11 == 3) {
                    xVar16 = xRam000000011d81cba8;
                  }
                  else if (iVar11 == 4) {
                    xVar16 = xRam000000011d81cbb0;
                  }
                  else if (iVar11 == 5) {
                    xVar16 = xRam000000011d81cbb8;
                  }
                  else if (iVar11 == 6) {
                    xVar16 = xRam000000011d81cbc0;
                  }
                  else if (iVar11 == 7) {
                    xVar16 = xRam000000011d81cbc8;
                  }
                  else if (iVar11 == 8) {
                    xVar16 = xRam000000011d81cbd0;
                  }
                  else if (iVar11 == 9) {
                    xVar16 = xRam000000011d81cbd8;
                  }
                  else if (iVar11 == 10) {
                    xVar16 = xRam000000011d81cbe0;
                  }
                  else if (iVar11 == 0xb) {
                    xVar16 = xRam000000011d81cbe8;
                  }
                  else if (iVar11 == 0xc) {
                    xVar16 = xRam000000011d81cbf0;
                  }
                  else if (iVar11 == 0xd) {
                    xVar16 = xRam000000011d81cbf8;
                  }
                  else if (iVar11 == 0xe) {
                    xVar16 = xRam000000011d81cc00;
                  }
                  else if (iVar11 == 0xf) {
                    xVar16 = xRam000000011d81cc08;
                  }
                  else if (iVar11 == 0x10) {
                    xVar16 = xRam000000011d81cc10;
                  }
                  else if (iVar11 == 0x11) {
                    xVar16 = xRam000000011d81cc18;
                  }
                  else if (iVar11 == 0x12) {
                    xVar16 = xRam000000011d81cc20;
                  }
                  else if (iVar11 == 0x13) {
                    xVar16 = xRam000000011d81cc28;
                  }
                  else if (iVar11 == 0x14) {
                    xVar16 = xRam000000011d81cc30;
                  }
                  else if (iVar11 == 0x15) {
                    xVar16 = xRam000000011d81cc38;
                  }
                  else if (iVar11 == 0x16) {
                    xVar16 = xRam000000011d81cc40;
                  }
                  else if (iVar11 == 0x17) {
                    xVar16 = xRam000000011d81cc48;
                  }
                  else if (iVar11 == 0x18) {
                    xVar16 = xRam000000011d81cc50;
                  }
                  else if (iVar11 == 0x19) {
                    xVar16 = xRam000000011d81cc58;
                  }
                  else if (iVar11 == 0x1a) {
                    xVar16 = xRam000000011d81cc60;
                  }
                  else if (iVar11 == 0x1b) {
                    xVar16 = xRam000000011d81cc68;
                  }
                  else if (iVar11 == 0x1c) {
                    xVar16 = xRam000000011d81cc70;
                  }
                  else if (iVar11 == 0x1d) {
                    xVar16 = xRam000000011d81cc78;
                  }
                  else if (iVar11 == 0x1e) {
                    xVar16 = xRam000000011d81cc80;
                  }
                  else if (iVar11 == 0x1f) {
                    xVar16 = xRam000000011d81cc88;
                  }
                  else if (iVar11 == 0x20) {
                    xVar16 = xRam000000011d81cc90;
                  }
                  else if (iVar11 == 0x21) {
                    xVar16 = xRam000000011d81cc98;
                  }
                  else if (iVar11 == 0x22) {
                    xVar16 = xRam000000011d81cca0;
                  }
                  else if (iVar11 == 0x23) {
                    xVar16 = xRam000000011d81cca8;
                  }
                  else if (iVar11 == 0x24) {
                    xVar16 = xRam000000011d81ccb0;
                  }
                  else if (iVar11 == 0x25) {
                    xVar16 = xRam000000011d81ccb8;
                  }
                  else if (iVar11 == 0x26) {
                    xVar16 = xRam000000011d81ccc0;
                  }
                  else if (iVar11 == 0x27) {
                    xVar16 = xRam000000011d81ccc8;
                  }
                  else if (iVar11 == 0x28) {
                    xVar16 = xRam000000011d81ccd0;
                  }
                  else if (iVar11 == 0x29) {
                    xVar16 = xRam000000011d81ccd8;
                  }
                  else if (iVar11 == 0x2a) {
                    xVar16 = xRam000000011d81cce0;
                  }
                  else if (iVar11 == 0x2b) {
                    xVar16 = xRam000000011d81cce8;
                  }
                  else if (iVar11 == 0x2c) {
                    xVar16 = xRam000000011d81ccf0;
                  }
                  else if (iVar11 == 0x2d) {
                    xVar16 = xRam000000011d81ccf8;
                  }
                  else if (iVar11 == 0x2e) {
                    xVar16 = xRam000000011d81cd00;
                  }
                  else if (iVar11 == 0x2f) {
                    xVar16 = xRam000000011d81cd08;
                  }
                  else if (iVar11 == 0x30) {
                    xVar16 = xRam000000011d81cd10;
                  }
                  else if (iVar11 == 0x31) {
                    xVar16 = xRam000000011d81cd18;
                  }
                  else if (iVar11 == 0x32) {
                    xVar16 = xRam000000011d81cd20;
                  }
                  else if (iVar11 == 0x33) {
                    xVar16 = xRam000000011d81cd28;
                  }
                  else {
                    xVar16 = xRam000000011d81cd30;
                    if (iVar11 != 0x34) {
                      xVar16 = xRam000000011d81caf8;
                    }
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x5d4,xRam000000011d81d068,xVar16,uVar1,uVar20);
                  goto code_r0x00011d800050;
                }
                if ((uVar1 & (uVar20 ^ 0xffffffff)) == 0) {
                  uStack_84 = 0;
                  if (*(int8 *)(param_2 + 0x68) != 0) {
                    uStack_84 = 0x80;
                  }
                  if (*(int8 *)(param_2 + 0x78) != 0) {
                    uStack_84 = uStack_84 | 0x200;
                  }
                  if (((*(int8 *)(param_2 + 0x88) != 0) &&
                      (*(char *)(iRam000000011d81cda0 + uVar30 * 0xa18 + 0xa10) != '\0')) &&
                     ((*(int8 *)(param_2 + 0x188) != 0 && (*(int8 *)(*(int8 *)(param_2 + 0x188) + 8) != 0)))) {
                    uStack_84 = uStack_84 | 0x800;
                  }
                  if (*(int8 *)(param_2 + 0x98) != 0) {
                    uStack_84 = uStack_84 | 0x1000;
                  }
                  if (*(int8 *)(param_2 + 0xa0) != 0) {
                    uStack_84 = uStack_84 | 0x2000;
                  }
                  if (*(int8 *)(param_2 + 0xa8) != 0) {
                    uStack_84 = uStack_84 | 0x4000;
                  }
                  if (*(int8 *)(param_2 + 0xb0) != 0) {
                    uStack_84 = uStack_84 | 0x8000;
                  }
                  if (((*(int8 *)(param_2 + 0xb8) != 0) && (*(int8 *)(param_2 + 0x1b8) != 0)) &&
                     (*(int8 *)(*(int8 *)(param_2 + 0x1b8) + 8) != 0)) {
                    uStack_84 = uStack_84 | 0x10000;
                  }
                  iVar18 = *(int8 *)(param_2 + 0xc0);
                  if (iVar18 == 0) {
code_r0x00011d808d18:
                    if (*(int8 *)(param_2 + 0x90) != 0) {
code_r0x00011d808cb4:
                      uStack_84 = uStack_84 | 0x20000;
                      goto code_r0x00011d808cbc;
                    }
                    if (uStack_84 != 0) goto code_r0x00011d808cbc;
                  }
                  else {
                    if (((*(int4 *)(iVar18 + 0x14) != 0) && (*(int4 *)(iVar18 + 0x18) != 0)) &&
                       ((*(uint4 *)(iVar18 + 8) & 1) != 0)) {
                      uStack_84 = uStack_84 | 0x80000;
                    }
                    if (((((*(int4 *)(iVar18 + 0x24) == 0) || (*(int4 *)(iVar18 + 0x28) == 0)) &&
                         ((*(int4 *)(iVar18 + 0x34) == 0 || (*(int4 *)(iVar18 + 0x38) == 0)))) &&
                        ((*(int4 *)(iVar18 + 0x44) == 0 || (*(int4 *)(iVar18 + 0x48) == 0)))) ||
                       ((*(uint4 *)(iVar18 + 8) & 0x1e) == 0)) goto code_r0x00011d808d18;
                    uStack_84 = uStack_84 | 0x100000;
                    if (*(int8 *)(param_2 + 0x90) != 0) goto code_r0x00011d808cb4;
code_r0x00011d808cbc:
                    iVar11 = func_0x00011d78f2c0(pxVar27,uStack_84,param_2);
                  }
                  *(char *)((int8)pxRam000000011d81cdf0 + 6) = *(char *)((int8)pxRam000000011d81cdf0 + 6) + '\x01';
                  func_0x00011da31390(xVar29,iVar14 + 3);
                  if (cVar7 == '\0') {
                    func_0x00011da32e30(xVar31,0x200000,0x21,puStack_d0,0xffffffff);
                  }
                  else {
                    func_0x00011da32e30(xVar31,0x200001,0x21,puStack_d0,1000);
                  }
                  if (iVar11 == 0) goto joined_r0x00011d800068;
                  goto code_r0x00011d800050;
                }
                if ((uVar20 >> 1 & 1) == 0) goto code_r0x00011d807edc;
                iVar11 = func_0x00011da32e30(xVar31,uVar1,0x21,puStack_d0,0);
                if (iVar11 != 0) {
                  func_0x00011d846360(0,1);
                  uVar21 = uVar1 & (uVar20 ^ 0xffffffff);
                  iVar11 = func_0x00011d8463b0(uVar21);
                  *(uint4 *)(param_2 + 0x1f8) = uVar21;
                  func_0x00011d7ff510(pxVar27,uVar1,uVar20,&xStack_80);
                  pxVar5 = pxRam000000011d81cd50;
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                    if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                         (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                        ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
                       (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                      (*pcVar19)(xRam000000011d81d050,xStack_58,xRam000000011d81cd70,0x638,iVar11,xStack_80);
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                  }
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x638,xRam000000011d81d058,iVar11,xStack_80);
                  pxVar5 = pxRam000000011d81cd50;
                  if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                    if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                        (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
                       (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                        (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
                      if (iVar11 == 0) {
                        xVar16 = xRam000000011d81cd38;
                      }
                      else if (iVar11 == 1) {
                        xVar16 = xRam000000011d81cba0;
                      }
                      else if (iVar11 == 2) {
                        xVar16 = xRam000000011d81cb98;
                      }
                      else if (iVar11 == 3) {
                        xVar16 = xRam000000011d81cba8;
                      }
                      else if (iVar11 == 4) {
                        xVar16 = xRam000000011d81cbb0;
                      }
                      else if (iVar11 == 5) {
                        xVar16 = xRam000000011d81cbb8;
                      }
                      else if (iVar11 == 6) {
                        xVar16 = xRam000000011d81cbc0;
                      }
                      else if (iVar11 == 7) {
                        xVar16 = xRam000000011d81cbc8;
                      }
                      else if (iVar11 == 8) {
                        xVar16 = xRam000000011d81cbd0;
                      }
                      else if (iVar11 == 9) {
                        xVar16 = xRam000000011d81cbd8;
                      }
                      else if (iVar11 == 10) {
                        xVar16 = xRam000000011d81cbe0;
                      }
                      else if (iVar11 == 0xb) {
                        xVar16 = xRam000000011d81cbe8;
                      }
                      else if (iVar11 == 0xc) {
                        xVar16 = xRam000000011d81cbf0;
                      }
                      else if (iVar11 == 0xd) {
                        xVar16 = xRam000000011d81cbf8;
                      }
                      else if (iVar11 == 0xe) {
                        xVar16 = xRam000000011d81cc00;
                      }
                      else if (iVar11 == 0xf) {
                        xVar16 = xRam000000011d81cc08;
                      }
                      else if (iVar11 == 0x10) {
                        xVar16 = xRam000000011d81cc10;
                      }
                      else if (iVar11 == 0x11) {
                        xVar16 = xRam000000011d81cc18;
                      }
                      else if (iVar11 == 0x12) {
                        xVar16 = xRam000000011d81cc20;
                      }
                      else if (iVar11 == 0x13) {
                        xVar16 = xRam000000011d81cc28;
                      }
                      else if (iVar11 == 0x14) {
                        xVar16 = xRam000000011d81cc30;
                      }
                      else if (iVar11 == 0x15) {
                        xVar16 = xRam000000011d81cc38;
                      }
                      else if (iVar11 == 0x16) {
                        xVar16 = xRam000000011d81cc40;
                      }
                      else if (iVar11 == 0x17) {
                        xVar16 = xRam000000011d81cc48;
                      }
                      else if (iVar11 == 0x18) {
                        xVar16 = xRam000000011d81cc50;
                      }
                      else if (iVar11 == 0x19) {
                        xVar16 = xRam000000011d81cc58;
                      }
                      else if (iVar11 == 0x1a) {
                        xVar16 = xRam000000011d81cc60;
                      }
                      else if (iVar11 == 0x1b) {
                        xVar16 = xRam000000011d81cc68;
                      }
                      else if (iVar11 == 0x1c) {
                        xVar16 = xRam000000011d81cc70;
                      }
                      else if (iVar11 == 0x1d) {
                        xVar16 = xRam000000011d81cc78;
                      }
                      else if (iVar11 == 0x1e) {
                        xVar16 = xRam000000011d81cc80;
                      }
                      else if (iVar11 == 0x1f) {
                        xVar16 = xRam000000011d81cc88;
                      }
                      else if (iVar11 == 0x20) {
                        xVar16 = xRam000000011d81cc90;
                      }
                      else if (iVar11 == 0x21) {
                        xVar16 = xRam000000011d81cc98;
                      }
                      else if (iVar11 == 0x22) {
                        xVar16 = xRam000000011d81cca0;
                      }
                      else if (iVar11 == 0x23) {
                        xVar16 = xRam000000011d81cca8;
                      }
                      else if (iVar11 == 0x24) {
                        xVar16 = xRam000000011d81ccb0;
                      }
                      else if (iVar11 == 0x25) {
                        xVar16 = xRam000000011d81ccb8;
                      }
                      else if (iVar11 == 0x26) {
                        xVar16 = xRam000000011d81ccc0;
                      }
                      else if (iVar11 == 0x27) {
                        xVar16 = xRam000000011d81ccc8;
                      }
                      else if (iVar11 == 0x28) {
                        xVar16 = xRam000000011d81ccd0;
                      }
                      else if (iVar11 == 0x29) {
                        xVar16 = xRam000000011d81ccd8;
                      }
                      else if (iVar11 == 0x2a) {
                        xVar16 = xRam000000011d81cce0;
                      }
                      else if (iVar11 == 0x2b) {
                        xVar16 = xRam000000011d81cce8;
                      }
                      else if (iVar11 == 0x2c) {
                        xVar16 = xRam000000011d81ccf0;
                      }
                      else if (iVar11 == 0x2d) {
                        xVar16 = xRam000000011d81ccf8;
                      }
                      else if (iVar11 == 0x2e) {
                        xVar16 = xRam000000011d81cd00;
                      }
                      else if (iVar11 == 0x2f) {
                        xVar16 = xRam000000011d81cd08;
                      }
                      else if (iVar11 == 0x30) {
                        xVar16 = xRam000000011d81cd10;
                      }
                      else if (iVar11 == 0x31) {
                        xVar16 = xRam000000011d81cd18;
                      }
                      else if (iVar11 == 0x32) {
                        xVar16 = xRam000000011d81cd20;
                      }
                      else if (iVar11 == 0x33) {
                        xVar16 = xRam000000011d81cd28;
                      }
                      else {
                        xVar16 = xRam000000011d81cd30;
                        if (iVar11 != 0x34) {
                          xVar16 = xRam000000011d81caf8;
                        }
                      }
                      (*pcVar19)(xRam000000011d81d060,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x639,xVar16,
                                 uVar1,uVar20);
                    }
                    *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
                  }
                  if (iVar11 == 0) {
                    xVar16 = xRam000000011d81cd38;
                  }
                  else if (iVar11 == 1) {
                    xVar16 = xRam000000011d81cba0;
                  }
                  else if (iVar11 == 2) {
                    xVar16 = xRam000000011d81cb98;
                  }
                  else if (iVar11 == 3) {
                    xVar16 = xRam000000011d81cba8;
                  }
                  else if (iVar11 == 4) {
                    xVar16 = xRam000000011d81cbb0;
                  }
                  else if (iVar11 == 5) {
                    xVar16 = xRam000000011d81cbb8;
                  }
                  else if (iVar11 == 6) {
                    xVar16 = xRam000000011d81cbc0;
                  }
                  else if (iVar11 == 7) {
                    xVar16 = xRam000000011d81cbc8;
                  }
                  else if (iVar11 == 8) {
                    xVar16 = xRam000000011d81cbd0;
                  }
                  else if (iVar11 == 9) {
                    xVar16 = xRam000000011d81cbd8;
                  }
                  else if (iVar11 == 10) {
                    xVar16 = xRam000000011d81cbe0;
                  }
                  else if (iVar11 == 0xb) {
                    xVar16 = xRam000000011d81cbe8;
                  }
                  else if (iVar11 == 0xc) {
                    xVar16 = xRam000000011d81cbf0;
                  }
                  else if (iVar11 == 0xd) {
                    xVar16 = xRam000000011d81cbf8;
                  }
                  else if (iVar11 == 0xe) {
                    xVar16 = xRam000000011d81cc00;
                  }
                  else if (iVar11 == 0xf) {
                    xVar16 = xRam000000011d81cc08;
                  }
                  else if (iVar11 == 0x10) {
                    xVar16 = xRam000000011d81cc10;
                  }
                  else if (iVar11 == 0x11) {
                    xVar16 = xRam000000011d81cc18;
                  }
                  else if (iVar11 == 0x12) {
                    xVar16 = xRam000000011d81cc20;
                  }
                  else if (iVar11 == 0x13) {
                    xVar16 = xRam000000011d81cc28;
                  }
                  else if (iVar11 == 0x14) {
                    xVar16 = xRam000000011d81cc30;
                  }
                  else if (iVar11 == 0x15) {
                    xVar16 = xRam000000011d81cc38;
                  }
                  else if (iVar11 == 0x16) {
                    xVar16 = xRam000000011d81cc40;
                  }
                  else if (iVar11 == 0x17) {
                    xVar16 = xRam000000011d81cc48;
                  }
                  else if (iVar11 == 0x18) {
                    xVar16 = xRam000000011d81cc50;
                  }
                  else if (iVar11 == 0x19) {
                    xVar16 = xRam000000011d81cc58;
                  }
                  else if (iVar11 == 0x1a) {
                    xVar16 = xRam000000011d81cc60;
                  }
                  else if (iVar11 == 0x1b) {
                    xVar16 = xRam000000011d81cc68;
                  }
                  else if (iVar11 == 0x1c) {
                    xVar16 = xRam000000011d81cc70;
                  }
                  else if (iVar11 == 0x1d) {
                    xVar16 = xRam000000011d81cc78;
                  }
                  else if (iVar11 == 0x1e) {
                    xVar16 = xRam000000011d81cc80;
                  }
                  else if (iVar11 == 0x1f) {
                    xVar16 = xRam000000011d81cc88;
                  }
                  else if (iVar11 == 0x20) {
                    xVar16 = xRam000000011d81cc90;
                  }
                  else if (iVar11 == 0x21) {
                    xVar16 = xRam000000011d81cc98;
                  }
                  else if (iVar11 == 0x22) {
                    xVar16 = xRam000000011d81cca0;
                  }
                  else if (iVar11 == 0x23) {
                    xVar16 = xRam000000011d81cca8;
                  }
                  else if (iVar11 == 0x24) {
                    xVar16 = xRam000000011d81ccb0;
                  }
                  else if (iVar11 == 0x25) {
                    xVar16 = xRam000000011d81ccb8;
                  }
                  else if (iVar11 == 0x26) {
                    xVar16 = xRam000000011d81ccc0;
                  }
                  else if (iVar11 == 0x27) {
                    xVar16 = xRam000000011d81ccc8;
                  }
                  else if (iVar11 == 0x28) {
                    xVar16 = xRam000000011d81ccd0;
                  }
                  else if (iVar11 == 0x29) {
                    xVar16 = xRam000000011d81ccd8;
                  }
                  else if (iVar11 == 0x2a) {
                    xVar16 = xRam000000011d81cce0;
                  }
                  else if (iVar11 == 0x2b) {
                    xVar16 = xRam000000011d81cce8;
                  }
                  else if (iVar11 == 0x2c) {
                    xVar16 = xRam000000011d81ccf0;
                  }
                  else if (iVar11 == 0x2d) {
                    xVar16 = xRam000000011d81ccf8;
                  }
                  else if (iVar11 == 0x2e) {
                    xVar16 = xRam000000011d81cd00;
                  }
                  else if (iVar11 == 0x2f) {
                    xVar16 = xRam000000011d81cd08;
                  }
                  else if (iVar11 == 0x30) {
                    xVar16 = xRam000000011d81cd10;
                  }
                  else if (iVar11 == 0x31) {
                    xVar16 = xRam000000011d81cd18;
                  }
                  else if (iVar11 == 0x32) {
                    xVar16 = xRam000000011d81cd20;
                  }
                  else if (iVar11 == 0x33) {
                    xVar16 = xRam000000011d81cd28;
                  }
                  else {
                    xVar16 = xRam000000011d81cd30;
                    if (iVar11 != 0x34) {
                      xVar16 = xRam000000011d81caf8;
                    }
                  }
                  iVar11 = 0xc;
                  func_0x00011ca37134(0,xRam000000011d81cd98,0x639,xRam000000011d81d068,xVar16,uVar1,uVar20);
                  goto code_r0x00011d800050;
                }
                uVar20 = uVar20 | uStack_84;
              } while( true );
            }
            if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) goto code_r0x00011d807894;
            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
                (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
               (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
              (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x5ce,xRam000000011d81cc00);
            }
            *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
            pxVar5 = pxRam000000011d81cd50;
            if (((((*piRam000000011d81cdb8 != 8) || ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0)) ||
                 ((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) == 0)) ||
                ((iVar11 = func_0x00011da31800(&xStack_58), iVar11 != 0 || ((*(uint2 *)*pxVar5 >> 1 & 1) == 0)))) ||
               (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 == (code *)0x0)) goto code_r0x00011d807894;
            xVar16 = 0x5ce;
            goto code_r0x00011d8096d0;
          }
          iVar10 = iVar11;
          if (iVar11 == 0xc) {
            iVar10 = func_0x00011d8463b0();
            *(uint4 *)(param_2 + 0x1f8) = uVar1 & (uVar20 ^ 0xffffffff);
          }
          func_0x00011d7ff510(pxVar27,uVar1,uVar20,&xStack_80);
          if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                (iVar13 = func_0x00011da31800(&xStack_58), iVar13 == 0)) &&
               (((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0 &&
                (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
              (*pcVar19)(xRam000000011d81d050,xStack_58,xRam000000011d81cd70,0x580,iVar10,xStack_80);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x580,xRam000000011d81d058,iVar10,xStack_80);
          if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
            if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                 (iVar13 = func_0x00011da31800(&xStack_58), iVar13 == 0)) &&
                ((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0)) &&
               (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
              if (iVar10 == 0) {
                xVar16 = xRam000000011d81cd38;
              }
              else if (iVar10 == 1) {
                xVar16 = xRam000000011d81cba0;
              }
              else if (iVar10 == 2) {
                xVar16 = xRam000000011d81cb98;
              }
              else if (iVar10 == 3) {
                xVar16 = xRam000000011d81cba8;
              }
              else if (iVar10 == 4) {
                xVar16 = xRam000000011d81cbb0;
              }
              else if (iVar10 == 5) {
                xVar16 = xRam000000011d81cbb8;
              }
              else if (iVar10 == 6) {
                xVar16 = xRam000000011d81cbc0;
              }
              else if (iVar10 == 7) {
                xVar16 = xRam000000011d81cbc8;
              }
              else if (iVar10 == 8) {
                xVar16 = xRam000000011d81cbd0;
              }
              else if (iVar10 == 9) {
                xVar16 = xRam000000011d81cbd8;
              }
              else if (iVar10 == 10) {
                xVar16 = xRam000000011d81cbe0;
              }
              else if (iVar10 == 0xb) {
                xVar16 = xRam000000011d81cbe8;
              }
              else if (iVar10 == 0xc) {
                xVar16 = xRam000000011d81cbf0;
              }
              else if (iVar10 == 0xd) {
                xVar16 = xRam000000011d81cbf8;
              }
              else if (iVar10 == 0xe) {
                xVar16 = xRam000000011d81cc00;
              }
              else if (iVar10 == 0xf) {
                xVar16 = xRam000000011d81cc08;
              }
              else if (iVar10 == 0x10) {
                xVar16 = xRam000000011d81cc10;
              }
              else if (iVar10 == 0x11) {
                xVar16 = xRam000000011d81cc18;
              }
              else if (iVar10 == 0x12) {
                xVar16 = xRam000000011d81cc20;
              }
              else if (iVar10 == 0x13) {
                xVar16 = xRam000000011d81cc28;
              }
              else if (iVar10 == 0x14) {
                xVar16 = xRam000000011d81cc30;
              }
              else if (iVar10 == 0x15) {
                xVar16 = xRam000000011d81cc38;
              }
              else if (iVar10 == 0x16) {
                xVar16 = xRam000000011d81cc40;
              }
              else if (iVar10 == 0x17) {
                xVar16 = xRam000000011d81cc48;
              }
              else if (iVar10 == 0x18) {
                xVar16 = xRam000000011d81cc50;
              }
              else if (iVar10 == 0x19) {
                xVar16 = xRam000000011d81cc58;
              }
              else if (iVar10 == 0x1a) {
                xVar16 = xRam000000011d81cc60;
              }
              else if (iVar10 == 0x1b) {
                xVar16 = xRam000000011d81cc68;
              }
              else if (iVar10 == 0x1c) {
                xVar16 = xRam000000011d81cc70;
              }
              else if (iVar10 == 0x1d) {
                xVar16 = xRam000000011d81cc78;
              }
              else if (iVar10 == 0x1e) {
                xVar16 = xRam000000011d81cc80;
              }
              else if (iVar10 == 0x1f) {
                xVar16 = xRam000000011d81cc88;
              }
              else if (iVar10 == 0x20) {
                xVar16 = xRam000000011d81cc90;
              }
              else if (iVar10 == 0x21) {
                xVar16 = xRam000000011d81cc98;
              }
              else if (iVar10 == 0x22) {
                xVar16 = xRam000000011d81cca0;
              }
              else if (iVar10 == 0x23) {
                xVar16 = xRam000000011d81cca8;
              }
              else if (iVar10 == 0x24) {
                xVar16 = xRam000000011d81ccb0;
              }
              else if (iVar10 == 0x25) {
                xVar16 = xRam000000011d81ccb8;
              }
              else if (iVar10 == 0x26) {
                xVar16 = xRam000000011d81ccc0;
              }
              else if (iVar10 == 0x27) {
                xVar16 = xRam000000011d81ccc8;
              }
              else if (iVar10 == 0x28) {
                xVar16 = xRam000000011d81ccd0;
              }
              else if (iVar10 == 0x29) {
                xVar16 = xRam000000011d81ccd8;
              }
              else if (iVar10 == 0x2a) {
                xVar16 = xRam000000011d81cce0;
              }
              else if (iVar10 == 0x2b) {
                xVar16 = xRam000000011d81cce8;
              }
              else if (iVar10 == 0x2c) {
                xVar16 = xRam000000011d81ccf0;
              }
              else if (iVar10 == 0x2d) {
                xVar16 = xRam000000011d81ccf8;
              }
              else if (iVar10 == 0x2e) {
                xVar16 = xRam000000011d81cd00;
              }
              else if (iVar10 == 0x2f) {
                xVar16 = xRam000000011d81cd08;
              }
              else if (iVar10 == 0x30) {
                xVar16 = xRam000000011d81cd10;
              }
              else if (iVar10 == 0x31) {
                xVar16 = xRam000000011d81cd18;
              }
              else if (iVar10 == 0x32) {
                xVar16 = xRam000000011d81cd20;
              }
              else if (iVar10 == 0x33) {
                xVar16 = xRam000000011d81cd28;
              }
              else {
                xVar16 = xRam000000011d81cd30;
                if (iVar10 != 0x34) {
                  xVar16 = xRam000000011d81caf8;
                }
              }
              (*pcVar19)(xRam000000011d81d060,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x581,xVar16,uVar1,
                         uVar20);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          if (iVar10 == 0) {
            xVar16 = xRam000000011d81cd38;
          }
          else if (iVar10 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar10 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar10 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar10 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar10 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar10 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar10 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar10 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar10 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar10 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar10 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar10 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar10 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar10 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar10 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar10 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar10 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar10 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar10 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar10 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar10 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar10 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar10 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar10 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar10 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar10 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar10 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar10 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar10 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar10 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar10 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar10 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar10 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar10 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar10 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar10 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar10 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar10 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar10 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar10 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar10 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar10 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar10 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar10 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar10 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar10 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar10 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar10 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar10 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar10 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar10 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar10 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x581,xRam000000011d81d068,xVar16,uVar1,uVar20);
        }
        else {
          if ((uStack_84 >> 0x19 & 1) == 0) {
code_r0x00011d807bfc:
            func_0x00011d846360(0,1);
            iVar11 = 0x1e;
          }
          func_0x00011d7ff510(pxVar27,0x2000001,uStack_84,&xStack_80);
          pxVar5 = pxRam000000011d81cd50;
          if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
               (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
              (*pcVar19)(xRam000000011d81d050,xStack_58,xRam000000011d81cd70,0x567,iVar11,xStack_80);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x567,xRam000000011d81d058,iVar11,xStack_80);
          pxVar5 = pxRam000000011d81cd50;
          if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
            if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
                (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
               (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 &&
                (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
              if (iVar11 == 1) {
                xVar16 = xRam000000011d81cba0;
              }
              else if (iVar11 == 2) {
                xVar16 = xRam000000011d81cb98;
              }
              else if (iVar11 == 3) {
                xVar16 = xRam000000011d81cba8;
              }
              else if (iVar11 == 4) {
                xVar16 = xRam000000011d81cbb0;
              }
              else if (iVar11 == 5) {
                xVar16 = xRam000000011d81cbb8;
              }
              else if (iVar11 == 6) {
                xVar16 = xRam000000011d81cbc0;
              }
              else if (iVar11 == 7) {
                xVar16 = xRam000000011d81cbc8;
              }
              else if (iVar11 == 8) {
                xVar16 = xRam000000011d81cbd0;
              }
              else if (iVar11 == 9) {
                xVar16 = xRam000000011d81cbd8;
              }
              else if (iVar11 == 10) {
                xVar16 = xRam000000011d81cbe0;
              }
              else if (iVar11 == 0xb) {
                xVar16 = xRam000000011d81cbe8;
              }
              else if (iVar11 == 0xc) {
                xVar16 = xRam000000011d81cbf0;
              }
              else if (iVar11 == 0xd) {
                xVar16 = xRam000000011d81cbf8;
              }
              else if (iVar11 == 0xe) {
                xVar16 = xRam000000011d81cc00;
              }
              else if (iVar11 == 0xf) {
                xVar16 = xRam000000011d81cc08;
              }
              else if (iVar11 == 0x10) {
                xVar16 = xRam000000011d81cc10;
              }
              else if (iVar11 == 0x11) {
                xVar16 = xRam000000011d81cc18;
              }
              else if (iVar11 == 0x12) {
                xVar16 = xRam000000011d81cc20;
              }
              else if (iVar11 == 0x13) {
                xVar16 = xRam000000011d81cc28;
              }
              else if (iVar11 == 0x14) {
                xVar16 = xRam000000011d81cc30;
              }
              else if (iVar11 == 0x15) {
                xVar16 = xRam000000011d81cc38;
              }
              else if (iVar11 == 0x16) {
                xVar16 = xRam000000011d81cc40;
              }
              else if (iVar11 == 0x17) {
                xVar16 = xRam000000011d81cc48;
              }
              else if (iVar11 == 0x18) {
                xVar16 = xRam000000011d81cc50;
              }
              else if (iVar11 == 0x19) {
                xVar16 = xRam000000011d81cc58;
              }
              else if (iVar11 == 0x1a) {
                xVar16 = xRam000000011d81cc60;
              }
              else if (iVar11 == 0x1b) {
                xVar16 = xRam000000011d81cc68;
              }
              else if (iVar11 == 0x1c) {
                xVar16 = xRam000000011d81cc70;
              }
              else if (iVar11 == 0x1d) {
                xVar16 = xRam000000011d81cc78;
              }
              else if (iVar11 == 0x1e) {
                xVar16 = xRam000000011d81cc80;
              }
              else if (iVar11 == 0x1f) {
                xVar16 = xRam000000011d81cc88;
              }
              else if (iVar11 == 0x20) {
                xVar16 = xRam000000011d81cc90;
              }
              else if (iVar11 == 0x21) {
                xVar16 = xRam000000011d81cc98;
              }
              else if (iVar11 == 0x22) {
                xVar16 = xRam000000011d81cca0;
              }
              else if (iVar11 == 0x23) {
                xVar16 = xRam000000011d81cca8;
              }
              else if (iVar11 == 0x24) {
                xVar16 = xRam000000011d81ccb0;
              }
              else if (iVar11 == 0x25) {
                xVar16 = xRam000000011d81ccb8;
              }
              else if (iVar11 == 0x26) {
                xVar16 = xRam000000011d81ccc0;
              }
              else if (iVar11 == 0x27) {
                xVar16 = xRam000000011d81ccc8;
              }
              else if (iVar11 == 0x28) {
                xVar16 = xRam000000011d81ccd0;
              }
              else if (iVar11 == 0x29) {
                xVar16 = xRam000000011d81ccd8;
              }
              else if (iVar11 == 0x2a) {
                xVar16 = xRam000000011d81cce0;
              }
              else if (iVar11 == 0x2b) {
                xVar16 = xRam000000011d81cce8;
              }
              else if (iVar11 == 0x2c) {
                xVar16 = xRam000000011d81ccf0;
              }
              else if (iVar11 == 0x2d) {
                xVar16 = xRam000000011d81ccf8;
              }
              else if (iVar11 == 0x2e) {
                xVar16 = xRam000000011d81cd00;
              }
              else if (iVar11 == 0x2f) {
                xVar16 = xRam000000011d81cd08;
              }
              else if (iVar11 == 0x30) {
                xVar16 = xRam000000011d81cd10;
              }
              else if (iVar11 == 0x31) {
                xVar16 = xRam000000011d81cd18;
              }
              else if (iVar11 == 0x32) {
                xVar16 = xRam000000011d81cd20;
              }
              else if (iVar11 == 0x33) {
                xVar16 = xRam000000011d81cd28;
              }
              else {
                xVar16 = xRam000000011d81cd30;
                if (iVar11 != 0x34) {
                  xVar16 = xRam000000011d81caf8;
                }
              }
              (*pcVar19)(xRam000000011d81d040,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x568,xVar16,
                         uStack_84);
            }
            *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
          }
          if (iVar11 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar11 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar11 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar11 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar11 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar11 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar11 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar11 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar11 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar11 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar11 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar11 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar11 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar11 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar11 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar11 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar11 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar11 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar11 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar11 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar11 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar11 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar11 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar11 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar11 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar11 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar11 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar11 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar11 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar11 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar11 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar11 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar11 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar11 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar11 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar11 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar11 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar11 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar11 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar11 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar11 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar11 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar11 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar11 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar11 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar11 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar11 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar11 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar11 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar11 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar11 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar11 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          func_0x00011ca37134(0,xRam000000011d81cd98,0x568,xRam000000011d81d048,xVar16,uStack_84);
        }
      }
      else {
        if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
               (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
             (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
            if (iVar11 == 1) {
              xVar16 = xRam000000011d81cba0;
            }
            else if (iVar11 == 2) {
              xVar16 = xRam000000011d81cb98;
            }
            else if (iVar11 == 3) {
              xVar16 = xRam000000011d81cba8;
            }
            else if (iVar11 == 4) {
              xVar16 = xRam000000011d81cbb0;
            }
            else if (iVar11 == 5) {
              xVar16 = xRam000000011d81cbb8;
            }
            else if (iVar11 == 6) {
              xVar16 = xRam000000011d81cbc0;
            }
            else if (iVar11 == 7) {
              xVar16 = xRam000000011d81cbc8;
            }
            else if (iVar11 == 8) {
              xVar16 = xRam000000011d81cbd0;
            }
            else if (iVar11 == 9) {
              xVar16 = xRam000000011d81cbd8;
            }
            else if (iVar11 == 10) {
              xVar16 = xRam000000011d81cbe0;
            }
            else if (iVar11 == 0xb) {
              xVar16 = xRam000000011d81cbe8;
            }
            else if (iVar11 == 0xc) {
              xVar16 = xRam000000011d81cbf0;
            }
            else if (iVar11 == 0xd) {
              xVar16 = xRam000000011d81cbf8;
            }
            else if (iVar11 == 0xe) {
              xVar16 = xRam000000011d81cc00;
            }
            else if (iVar11 == 0xf) {
              xVar16 = xRam000000011d81cc08;
            }
            else if (iVar11 == 0x10) {
              xVar16 = xRam000000011d81cc10;
            }
            else if (iVar11 == 0x11) {
              xVar16 = xRam000000011d81cc18;
            }
            else if (iVar11 == 0x12) {
              xVar16 = xRam000000011d81cc20;
            }
            else if (iVar11 == 0x13) {
              xVar16 = xRam000000011d81cc28;
            }
            else if (iVar11 == 0x14) {
              xVar16 = xRam000000011d81cc30;
            }
            else if (iVar11 == 0x15) {
              xVar16 = xRam000000011d81cc38;
            }
            else if (iVar11 == 0x16) {
              xVar16 = xRam000000011d81cc40;
            }
            else if (iVar11 == 0x17) {
              xVar16 = xRam000000011d81cc48;
            }
            else if (iVar11 == 0x18) {
              xVar16 = xRam000000011d81cc50;
            }
            else if (iVar11 == 0x19) {
              xVar16 = xRam000000011d81cc58;
            }
            else if (iVar11 == 0x1a) {
              xVar16 = xRam000000011d81cc60;
            }
            else if (iVar11 == 0x1b) {
              xVar16 = xRam000000011d81cc68;
            }
            else if (iVar11 == 0x1c) {
              xVar16 = xRam000000011d81cc70;
            }
            else if (iVar11 == 0x1d) {
              xVar16 = xRam000000011d81cc78;
            }
            else if (iVar11 == 0x1e) {
              xVar16 = xRam000000011d81cc80;
            }
            else if (iVar11 == 0x1f) {
              xVar16 = xRam000000011d81cc88;
            }
            else if (iVar11 == 0x20) {
              xVar16 = xRam000000011d81cc90;
            }
            else if (iVar11 == 0x21) {
              xVar16 = xRam000000011d81cc98;
            }
            else if (iVar11 == 0x22) {
              xVar16 = xRam000000011d81cca0;
            }
            else if (iVar11 == 0x23) {
              xVar16 = xRam000000011d81cca8;
            }
            else if (iVar11 == 0x24) {
              xVar16 = xRam000000011d81ccb0;
            }
            else if (iVar11 == 0x25) {
              xVar16 = xRam000000011d81ccb8;
            }
            else if (iVar11 == 0x26) {
              xVar16 = xRam000000011d81ccc0;
            }
            else if (iVar11 == 0x27) {
              xVar16 = xRam000000011d81ccc8;
            }
            else if (iVar11 == 0x28) {
              xVar16 = xRam000000011d81ccd0;
            }
            else if (iVar11 == 0x29) {
              xVar16 = xRam000000011d81ccd8;
            }
            else if (iVar11 == 0x2a) {
              xVar16 = xRam000000011d81cce0;
            }
            else if (iVar11 == 0x2b) {
              xVar16 = xRam000000011d81cce8;
            }
            else if (iVar11 == 0x2c) {
              xVar16 = xRam000000011d81ccf0;
            }
            else if (iVar11 == 0x2d) {
              xVar16 = xRam000000011d81ccf8;
            }
            else if (iVar11 == 0x2e) {
              xVar16 = xRam000000011d81cd00;
            }
            else if (iVar11 == 0x2f) {
              xVar16 = xRam000000011d81cd08;
            }
            else if (iVar11 == 0x30) {
              xVar16 = xRam000000011d81cd10;
            }
            else if (iVar11 == 0x31) {
              xVar16 = xRam000000011d81cd18;
            }
            else if (iVar11 == 0x32) {
              xVar16 = xRam000000011d81cd20;
            }
            else if (iVar11 == 0x33) {
              xVar16 = xRam000000011d81cd28;
            }
            else {
              xVar16 = xRam000000011d81cd30;
              if (iVar11 != 0x34) {
                xVar16 = xRam000000011d81caf8;
              }
            }
            (*pcVar19)(xRam000000011d81d040,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x54c,xVar16,uStack_84)
            ;
          }
          *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        }
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cba0;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb98;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cba8;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cbb0;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cbb8;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cbc0;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cbc8;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cbd0;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cbd8;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cbe0;
        }
        else if (iVar11 == 0xb) {
          xVar16 = xRam000000011d81cbe8;
        }
        else if (iVar11 == 0xc) {
          xVar16 = xRam000000011d81cbf0;
        }
        else if (iVar11 == 0xd) {
          xVar16 = xRam000000011d81cbf8;
        }
        else if (iVar11 == 0xe) {
          xVar16 = xRam000000011d81cc00;
        }
        else if (iVar11 == 0xf) {
          xVar16 = xRam000000011d81cc08;
        }
        else if (iVar11 == 0x10) {
          xVar16 = xRam000000011d81cc10;
        }
        else if (iVar11 == 0x11) {
          xVar16 = xRam000000011d81cc18;
        }
        else if (iVar11 == 0x12) {
          xVar16 = xRam000000011d81cc20;
        }
        else if (iVar11 == 0x13) {
          xVar16 = xRam000000011d81cc28;
        }
        else if (iVar11 == 0x14) {
          xVar16 = xRam000000011d81cc30;
        }
        else if (iVar11 == 0x15) {
          xVar16 = xRam000000011d81cc38;
        }
        else if (iVar11 == 0x16) {
          xVar16 = xRam000000011d81cc40;
        }
        else if (iVar11 == 0x17) {
          xVar16 = xRam000000011d81cc48;
        }
        else if (iVar11 == 0x18) {
          xVar16 = xRam000000011d81cc50;
        }
        else if (iVar11 == 0x19) {
          xVar16 = xRam000000011d81cc58;
        }
        else if (iVar11 == 0x1a) {
          xVar16 = xRam000000011d81cc60;
        }
        else if (iVar11 == 0x1b) {
          xVar16 = xRam000000011d81cc68;
        }
        else if (iVar11 == 0x1c) {
          xVar16 = xRam000000011d81cc70;
        }
        else if (iVar11 == 0x1d) {
          xVar16 = xRam000000011d81cc78;
        }
        else if (iVar11 == 0x1e) {
          xVar16 = xRam000000011d81cc80;
        }
        else if (iVar11 == 0x1f) {
          xVar16 = xRam000000011d81cc88;
        }
        else if (iVar11 == 0x20) {
          xVar16 = xRam000000011d81cc90;
        }
        else if (iVar11 == 0x21) {
          xVar16 = xRam000000011d81cc98;
        }
        else if (iVar11 == 0x22) {
          xVar16 = xRam000000011d81cca0;
        }
        else if (iVar11 == 0x23) {
          xVar16 = xRam000000011d81cca8;
        }
        else if (iVar11 == 0x24) {
          xVar16 = xRam000000011d81ccb0;
        }
        else if (iVar11 == 0x25) {
          xVar16 = xRam000000011d81ccb8;
        }
        else if (iVar11 == 0x26) {
          xVar16 = xRam000000011d81ccc0;
        }
        else if (iVar11 == 0x27) {
          xVar16 = xRam000000011d81ccc8;
        }
        else if (iVar11 == 0x28) {
          xVar16 = xRam000000011d81ccd0;
        }
        else if (iVar11 == 0x29) {
          xVar16 = xRam000000011d81ccd8;
        }
        else if (iVar11 == 0x2a) {
          xVar16 = xRam000000011d81cce0;
        }
        else if (iVar11 == 0x2b) {
          xVar16 = xRam000000011d81cce8;
        }
        else if (iVar11 == 0x2c) {
          xVar16 = xRam000000011d81ccf0;
        }
        else if (iVar11 == 0x2d) {
          xVar16 = xRam000000011d81ccf8;
        }
        else if (iVar11 == 0x2e) {
          xVar16 = xRam000000011d81cd00;
        }
        else if (iVar11 == 0x2f) {
          xVar16 = xRam000000011d81cd08;
        }
        else if (iVar11 == 0x30) {
          xVar16 = xRam000000011d81cd10;
        }
        else if (iVar11 == 0x31) {
          xVar16 = xRam000000011d81cd18;
        }
        else if (iVar11 == 0x32) {
          xVar16 = xRam000000011d81cd20;
        }
        else if (iVar11 == 0x33) {
          xVar16 = xRam000000011d81cd28;
        }
        else {
          xVar16 = xRam000000011d81cd30;
          if (iVar11 != 0x34) {
            xVar16 = xRam000000011d81caf8;
          }
        }
        func_0x00011ca37134(0,xRam000000011d81cd98,0x54c,xRam000000011d81d048,xVar16,uStack_84);
      }
    }
    else {
      if (((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) == 0) || (*(int2 *)*pxRam000000011d81cd68 == 0)) {
        if (iVar11 == 0) {
          if ((uStack_84 >> 0x17 & 1) != 0) goto code_r0x00011d807838;
          goto code_r0x00011d8078d4;
        }
      }
      else {
        iVar10 = func_0x00011da31800(&xStack_58);
        if (iVar10 == 0) {
          if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)
             ) {
            (*pcVar19)(xRam000000011d81d038,xStack_58,xRam000000011d81cd70,0x535);
          }
          iVar4 = *(int2 *)*pxRam000000011d81cd68;
          if (iVar4 != -1) {
            *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
          }
        }
        if (iVar11 == 0) {
          if ((uStack_84 >> 0x17 & 1) != 0) {
code_r0x00011d807838:
            pxVar5 = pxRam000000011d81cd50;
            if (*(char *)(param_2 + 0x1c) == '\0') {
              *(xunknown1 *)(pxRam000000011d81cdf0 + 4) = 1;
              func_0x00011d7fdf38(param_2);
              iVar11 = 0x33;
            }
            else {
              if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
                if (((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
                     (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0))
                   && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                  (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x53f,xRam000000011d81cc00);
                }
                *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
                pxVar5 = pxRam000000011d81cd50;
                if ((((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0)) &&
                    (((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0 &&
                     ((iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0 && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0))))
                    )) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
                  xVar16 = 0x53f;
code_r0x00011d8096d0:
                  (*pcVar19)(xRam000000011d81cdc0,xStack_58,xRam000000011d81cd70,xVar16);
                }
              }
code_r0x00011d807894:
              iVar11 = 0xe;
            }
            goto code_r0x00011d800050;
          }
          if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) goto code_r0x00011d807940;
code_r0x00011d8078d4:
          if ((((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0) && (*(int2 *)*pxRam000000011d81cd68 != 0)) &&
             (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) {
            if (((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0) &&
               (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
              (*pcVar19)(xRam000000011d81cfe8,xStack_58,xRam000000011d81cd70,0x549);
            }
            iVar4 = *(int2 *)*pxRam000000011d81cd68;
            if (iVar4 != -1) {
              *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
            }
          }
          goto code_r0x00011d807940;
        }
        if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) == 0) goto code_r0x00011d807658;
      }
      if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
          (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)) &&
         (((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0 &&
          (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
        if (iVar11 == 1) {
          xVar16 = xRam000000011d81cba0;
        }
        else if (iVar11 == 2) {
          xVar16 = xRam000000011d81cb98;
        }
        else if (iVar11 == 3) {
          xVar16 = xRam000000011d81cba8;
        }
        else if (iVar11 == 4) {
          xVar16 = xRam000000011d81cbb0;
        }
        else if (iVar11 == 5) {
          xVar16 = xRam000000011d81cbb8;
        }
        else if (iVar11 == 6) {
          xVar16 = xRam000000011d81cbc0;
        }
        else if (iVar11 == 7) {
          xVar16 = xRam000000011d81cbc8;
        }
        else if (iVar11 == 8) {
          xVar16 = xRam000000011d81cbd0;
        }
        else if (iVar11 == 9) {
          xVar16 = xRam000000011d81cbd8;
        }
        else if (iVar11 == 10) {
          xVar16 = xRam000000011d81cbe0;
        }
        else if (iVar11 == 0xb) {
          xVar16 = xRam000000011d81cbe8;
        }
        else if (iVar11 == 0xc) {
          xVar16 = xRam000000011d81cbf0;
        }
        else if (iVar11 == 0xd) {
          xVar16 = xRam000000011d81cbf8;
        }
        else if (iVar11 == 0xe) {
          xVar16 = xRam000000011d81cc00;
        }
        else if (iVar11 == 0xf) {
          xVar16 = xRam000000011d81cc08;
        }
        else if (iVar11 == 0x10) {
          xVar16 = xRam000000011d81cc10;
        }
        else if (iVar11 == 0x11) {
          xVar16 = xRam000000011d81cc18;
        }
        else if (iVar11 == 0x12) {
          xVar16 = xRam000000011d81cc20;
        }
        else if (iVar11 == 0x13) {
          xVar16 = xRam000000011d81cc28;
        }
        else if (iVar11 == 0x14) {
          xVar16 = xRam000000011d81cc30;
        }
        else if (iVar11 == 0x15) {
          xVar16 = xRam000000011d81cc38;
        }
        else if (iVar11 == 0x16) {
          xVar16 = xRam000000011d81cc40;
        }
        else if (iVar11 == 0x17) {
          xVar16 = xRam000000011d81cc48;
        }
        else if (iVar11 == 0x18) {
          xVar16 = xRam000000011d81cc50;
        }
        else if (iVar11 == 0x19) {
          xVar16 = xRam000000011d81cc58;
        }
        else if (iVar11 == 0x1a) {
          xVar16 = xRam000000011d81cc60;
        }
        else if (iVar11 == 0x1b) {
          xVar16 = xRam000000011d81cc68;
        }
        else if (iVar11 == 0x1c) {
          xVar16 = xRam000000011d81cc70;
        }
        else if (iVar11 == 0x1d) {
          xVar16 = xRam000000011d81cc78;
        }
        else if (iVar11 == 0x1e) {
          xVar16 = xRam000000011d81cc80;
        }
        else if (iVar11 == 0x1f) {
          xVar16 = xRam000000011d81cc88;
        }
        else if (iVar11 == 0x20) {
          xVar16 = xRam000000011d81cc90;
        }
        else if (iVar11 == 0x21) {
          xVar16 = xRam000000011d81cc98;
        }
        else if (iVar11 == 0x22) {
          xVar16 = xRam000000011d81cca0;
        }
        else if (iVar11 == 0x23) {
          xVar16 = xRam000000011d81cca8;
        }
        else if (iVar11 == 0x24) {
          xVar16 = xRam000000011d81ccb0;
        }
        else if (iVar11 == 0x25) {
          xVar16 = xRam000000011d81ccb8;
        }
        else if (iVar11 == 0x26) {
          xVar16 = xRam000000011d81ccc0;
        }
        else if (iVar11 == 0x27) {
          xVar16 = xRam000000011d81ccc8;
        }
        else if (iVar11 == 0x28) {
          xVar16 = xRam000000011d81ccd0;
        }
        else if (iVar11 == 0x29) {
          xVar16 = xRam000000011d81ccd8;
        }
        else if (iVar11 == 0x2a) {
          xVar16 = xRam000000011d81cce0;
        }
        else if (iVar11 == 0x2b) {
          xVar16 = xRam000000011d81cce8;
        }
        else if (iVar11 == 0x2c) {
          xVar16 = xRam000000011d81ccf0;
        }
        else if (iVar11 == 0x2d) {
          xVar16 = xRam000000011d81ccf8;
        }
        else if (iVar11 == 0x2e) {
          xVar16 = xRam000000011d81cd00;
        }
        else if (iVar11 == 0x2f) {
          xVar16 = xRam000000011d81cd08;
        }
        else if (iVar11 == 0x30) {
          xVar16 = xRam000000011d81cd10;
        }
        else if (iVar11 == 0x31) {
          xVar16 = xRam000000011d81cd18;
        }
        else if (iVar11 == 0x32) {
          xVar16 = xRam000000011d81cd20;
        }
        else if (iVar11 == 0x33) {
          xVar16 = xRam000000011d81cd28;
        }
        else {
          xVar16 = xRam000000011d81cd30;
          if (iVar11 != 0x34) {
            xVar16 = xRam000000011d81caf8;
          }
        }
        (*pcVar19)(xRam000000011d81cd80,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x537,xVar16);
      }
      *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
code_r0x00011d807658:
      if (iVar11 == 1) {
        xVar16 = xRam000000011d81cba0;
      }
      else if (iVar11 == 2) {
        xVar16 = xRam000000011d81cb98;
      }
      else if (iVar11 == 3) {
        xVar16 = xRam000000011d81cba8;
      }
      else if (iVar11 == 4) {
        xVar16 = xRam000000011d81cbb0;
      }
      else if (iVar11 == 5) {
        xVar16 = xRam000000011d81cbb8;
      }
      else if (iVar11 == 6) {
        xVar16 = xRam000000011d81cbc0;
      }
      else if (iVar11 == 7) {
        xVar16 = xRam000000011d81cbc8;
      }
      else if (iVar11 == 8) {
        xVar16 = xRam000000011d81cbd0;
      }
      else if (iVar11 == 9) {
        xVar16 = xRam000000011d81cbd8;
      }
      else if (iVar11 == 10) {
        xVar16 = xRam000000011d81cbe0;
      }
      else if (iVar11 == 0xb) {
        xVar16 = xRam000000011d81cbe8;
      }
      else if (iVar11 == 0xc) {
        xVar16 = xRam000000011d81cbf0;
      }
      else if (iVar11 == 0xd) {
        xVar16 = xRam000000011d81cbf8;
      }
      else if (iVar11 == 0xe) {
        xVar16 = xRam000000011d81cc00;
      }
      else if (iVar11 == 0xf) {
        xVar16 = xRam000000011d81cc08;
      }
      else if (iVar11 == 0x10) {
        xVar16 = xRam000000011d81cc10;
      }
      else if (iVar11 == 0x11) {
        xVar16 = xRam000000011d81cc18;
      }
      else if (iVar11 == 0x12) {
        xVar16 = xRam000000011d81cc20;
      }
      else if (iVar11 == 0x13) {
        xVar16 = xRam000000011d81cc28;
      }
      else if (iVar11 == 0x14) {
        xVar16 = xRam000000011d81cc30;
      }
      else if (iVar11 == 0x15) {
        xVar16 = xRam000000011d81cc38;
      }
      else if (iVar11 == 0x16) {
        xVar16 = xRam000000011d81cc40;
      }
      else if (iVar11 == 0x17) {
        xVar16 = xRam000000011d81cc48;
      }
      else if (iVar11 == 0x18) {
        xVar16 = xRam000000011d81cc50;
      }
      else if (iVar11 == 0x19) {
        xVar16 = xRam000000011d81cc58;
      }
      else if (iVar11 == 0x1a) {
        xVar16 = xRam000000011d81cc60;
      }
      else if (iVar11 == 0x1b) {
        xVar16 = xRam000000011d81cc68;
      }
      else if (iVar11 == 0x1c) {
        xVar16 = xRam000000011d81cc70;
      }
      else if (iVar11 == 0x1d) {
        xVar16 = xRam000000011d81cc78;
      }
      else if (iVar11 == 0x1e) {
        xVar16 = xRam000000011d81cc80;
      }
      else if (iVar11 == 0x1f) {
        xVar16 = xRam000000011d81cc88;
      }
      else if (iVar11 == 0x20) {
        xVar16 = xRam000000011d81cc90;
      }
      else if (iVar11 == 0x21) {
        xVar16 = xRam000000011d81cc98;
      }
      else if (iVar11 == 0x22) {
        xVar16 = xRam000000011d81cca0;
      }
      else if (iVar11 == 0x23) {
        xVar16 = xRam000000011d81cca8;
      }
      else if (iVar11 == 0x24) {
        xVar16 = xRam000000011d81ccb0;
      }
      else if (iVar11 == 0x25) {
        xVar16 = xRam000000011d81ccb8;
      }
      else if (iVar11 == 0x26) {
        xVar16 = xRam000000011d81ccc0;
      }
      else if (iVar11 == 0x27) {
        xVar16 = xRam000000011d81ccc8;
      }
      else if (iVar11 == 0x28) {
        xVar16 = xRam000000011d81ccd0;
      }
      else if (iVar11 == 0x29) {
        xVar16 = xRam000000011d81ccd8;
      }
      else if (iVar11 == 0x2a) {
        xVar16 = xRam000000011d81cce0;
      }
      else if (iVar11 == 0x2b) {
        xVar16 = xRam000000011d81cce8;
      }
      else if (iVar11 == 0x2c) {
        xVar16 = xRam000000011d81ccf0;
      }
      else if (iVar11 == 0x2d) {
        xVar16 = xRam000000011d81ccf8;
      }
      else if (iVar11 == 0x2e) {
        xVar16 = xRam000000011d81cd00;
      }
      else if (iVar11 == 0x2f) {
        xVar16 = xRam000000011d81cd08;
      }
      else if (iVar11 == 0x30) {
        xVar16 = xRam000000011d81cd10;
      }
      else if (iVar11 == 0x31) {
        xVar16 = xRam000000011d81cd18;
      }
      else if (iVar11 == 0x32) {
        xVar16 = xRam000000011d81cd20;
      }
      else if (iVar11 == 0x33) {
        xVar16 = xRam000000011d81cd28;
      }
      else {
        xVar16 = xRam000000011d81cd30;
        if (iVar11 != 0x34) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x537,xRam000000011d81cd90,xVar16);
    }
code_r0x00011d800050:
    func_0x00011da31390(xVar29,iVar14 + -1);
    func_0x00011da31390(xVar29,iVar14);
  }
  else {
    iVar11 = 0xe;
    if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d81cd60 >> 2 & 1) != 0) &&
          (iVar11 = func_0x00011da31800(&xStack_58), iVar11 == 0)) &&
         (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
        (*pcVar19)(xRam000000011d81cda8,xStack_58,xRam000000011d81cd70,0x176,xRam000000011d81cc00);
      }
      iVar11 = 0xe;
      *(int2 *)*pxRam000000011d81cdb0 = *(int2 *)*pxRam000000011d81cdb0 + 1;
      pxVar5 = pxRam000000011d81cd50;
      if (((*piRam000000011d81cdb8 == 8) && ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0)) &&
         ((*(uint2 *)*pxRam000000011d81cd60 >> 3 & 1) != 0)) {
        iVar11 = func_0x00011da31800(&xStack_58);
        if (((iVar11 == 0) && ((*(uint2 *)*pxVar5 >> 1 & 1) != 0)) &&
           (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
          xVar16 = 0x176;
          goto code_r0x00011d801904;
        }
        goto code_r0x00011d8018ec;
      }
    }
code_r0x00011d8005e0:
    func_0x00011da31390(xVar29,iVar14 + -1);
    func_0x00011da31390(xVar29,iVar14);
    func_0x00011da349f0(7);
  }
joined_r0x00011d800068:
  if (pxVar27 != (xunknown4 *)0x0) {
    func_0x00011da340a0(0xf,0xffffffff);
    pxVar26 = (xunknown4 *)0x0;
    if (*pcRam000000011d81cea8 != '\0') {
      uStack_54 = uStack_54 & 0xffffff00;
      pxVar26 = &xStack_58;
      xStack_58 = *pxVar27;
      xStack_50 = 0;
      xStack_48 = pxVar27[0x265];
    }
    iVar10 = func_0x00011d844b30(0,*(xunknown2 *)(pxVar27 + 2),&cStack_87,pxVar27 + 0x276,0,pxVar26);
    if (cStack_87 == '\0') {
      func_0x00011d846360(0,0);
    }
    func_0x00011da349f0(0xf);
    if (iVar10 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar13 = func_0x00011da31800(&xStack_58), iVar13 == 0)) &&
           (((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0 &&
            (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)))) {
          if (iVar10 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar10 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar10 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar10 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar10 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar10 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar10 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar10 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar10 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar10 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar10 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar10 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar10 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar10 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar10 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar10 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar10 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar10 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar10 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar10 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar10 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar10 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar10 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar10 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar10 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar10 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar10 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar10 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar10 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar10 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar10 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar10 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar10 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar10 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar10 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar10 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar10 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar10 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar10 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar10 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar10 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar10 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar10 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar10 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar10 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar10 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar10 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar10 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar10 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar10 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar10 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar10 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81d070,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x6d1,xVar16,
                     *(xunknown2 *)(pxVar27 + 2));
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar10 == 1) {
        xVar16 = xRam000000011d81cba0;
      }
      else if (iVar10 == 2) {
        xVar16 = xRam000000011d81cb98;
      }
      else if (iVar10 == 3) {
        xVar16 = xRam000000011d81cba8;
      }
      else if (iVar10 == 4) {
        xVar16 = xRam000000011d81cbb0;
      }
      else if (iVar10 == 5) {
        xVar16 = xRam000000011d81cbb8;
      }
      else if (iVar10 == 6) {
        xVar16 = xRam000000011d81cbc0;
      }
      else if (iVar10 == 7) {
        xVar16 = xRam000000011d81cbc8;
      }
      else if (iVar10 == 8) {
        xVar16 = xRam000000011d81cbd0;
      }
      else if (iVar10 == 9) {
        xVar16 = xRam000000011d81cbd8;
      }
      else if (iVar10 == 10) {
        xVar16 = xRam000000011d81cbe0;
      }
      else if (iVar10 == 0xb) {
        xVar16 = xRam000000011d81cbe8;
      }
      else if (iVar10 == 0xc) {
        xVar16 = xRam000000011d81cbf0;
      }
      else if (iVar10 == 0xd) {
        xVar16 = xRam000000011d81cbf8;
      }
      else if (iVar10 == 0xe) {
        xVar16 = xRam000000011d81cc00;
      }
      else if (iVar10 == 0xf) {
        xVar16 = xRam000000011d81cc08;
      }
      else if (iVar10 == 0x10) {
        xVar16 = xRam000000011d81cc10;
      }
      else if (iVar10 == 0x11) {
        xVar16 = xRam000000011d81cc18;
      }
      else if (iVar10 == 0x12) {
        xVar16 = xRam000000011d81cc20;
      }
      else if (iVar10 == 0x13) {
        xVar16 = xRam000000011d81cc28;
      }
      else if (iVar10 == 0x14) {
        xVar16 = xRam000000011d81cc30;
      }
      else if (iVar10 == 0x15) {
        xVar16 = xRam000000011d81cc38;
      }
      else if (iVar10 == 0x16) {
        xVar16 = xRam000000011d81cc40;
      }
      else if (iVar10 == 0x17) {
        xVar16 = xRam000000011d81cc48;
      }
      else if (iVar10 == 0x18) {
        xVar16 = xRam000000011d81cc50;
      }
      else if (iVar10 == 0x19) {
        xVar16 = xRam000000011d81cc58;
      }
      else if (iVar10 == 0x1a) {
        xVar16 = xRam000000011d81cc60;
      }
      else if (iVar10 == 0x1b) {
        xVar16 = xRam000000011d81cc68;
      }
      else if (iVar10 == 0x1c) {
        xVar16 = xRam000000011d81cc70;
      }
      else if (iVar10 == 0x1d) {
        xVar16 = xRam000000011d81cc78;
      }
      else if (iVar10 == 0x1e) {
        xVar16 = xRam000000011d81cc80;
      }
      else if (iVar10 == 0x1f) {
        xVar16 = xRam000000011d81cc88;
      }
      else if (iVar10 == 0x20) {
        xVar16 = xRam000000011d81cc90;
      }
      else if (iVar10 == 0x21) {
        xVar16 = xRam000000011d81cc98;
      }
      else if (iVar10 == 0x22) {
        xVar16 = xRam000000011d81cca0;
      }
      else if (iVar10 == 0x23) {
        xVar16 = xRam000000011d81cca8;
      }
      else if (iVar10 == 0x24) {
        xVar16 = xRam000000011d81ccb0;
      }
      else if (iVar10 == 0x25) {
        xVar16 = xRam000000011d81ccb8;
      }
      else if (iVar10 == 0x26) {
        xVar16 = xRam000000011d81ccc0;
      }
      else if (iVar10 == 0x27) {
        xVar16 = xRam000000011d81ccc8;
      }
      else if (iVar10 == 0x28) {
        xVar16 = xRam000000011d81ccd0;
      }
      else if (iVar10 == 0x29) {
        xVar16 = xRam000000011d81ccd8;
      }
      else if (iVar10 == 0x2a) {
        xVar16 = xRam000000011d81cce0;
      }
      else if (iVar10 == 0x2b) {
        xVar16 = xRam000000011d81cce8;
      }
      else if (iVar10 == 0x2c) {
        xVar16 = xRam000000011d81ccf0;
      }
      else if (iVar10 == 0x2d) {
        xVar16 = xRam000000011d81ccf8;
      }
      else if (iVar10 == 0x2e) {
        xVar16 = xRam000000011d81cd00;
      }
      else if (iVar10 == 0x2f) {
        xVar16 = xRam000000011d81cd08;
      }
      else if (iVar10 == 0x30) {
        xVar16 = xRam000000011d81cd10;
      }
      else if (iVar10 == 0x31) {
        xVar16 = xRam000000011d81cd18;
      }
      else if (iVar10 == 0x32) {
        xVar16 = xRam000000011d81cd20;
      }
      else if (iVar10 == 0x33) {
        xVar16 = xRam000000011d81cd28;
      }
      else {
        xVar16 = xRam000000011d81cd30;
        if (iVar10 != 0x34) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x6d1,xRam000000011d81d078,xVar16,*(xunknown2 *)(pxVar27 + 2));
    }
    if (cStack_87 == '\0') {
      func_0x00011d7ffeb0(*(int8 *)(pxVar27 + 0xc6) + 0xbdc,0);
      *piRam000000011d81cdb8 = 0;
      *puRam000000011d81cf40 = 0;
      *puRam000000011d81cf30 = 0;
      *pxRam000000011d81d080 = 0;
      *pxRam000000011d81d088 = 0;
      *pxRam000000011d81cde0 = 0;
      if (*pcRam000000011d81cea8 != '\0') {
        *pcRam000000011d81cea8 = '\0';
      }
      pcVar6 = pcRam000000011d81ce68;
      if (*pcRam000000011d81ce68 != '\0') {
        func_0x00011daf0850(4,0);
        *pcVar6 = '\0';
      }
      if (cVar7 == '\0') {
        func_0x00011d7fdcc0(1);
        func_0x00011d7fdd00(1);
      }
      iVar10 = func_0x00011d729a90(iStack_dc);
      if (iVar10 != 0) {
        if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
          if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
               (iVar13 = func_0x00011da31800(&xStack_58), iVar13 == 0)) &&
              ((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0)) &&
             (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
            if (iVar10 == 1) {
              xVar16 = xRam000000011d81cba0;
            }
            else if (iVar10 == 2) {
              xVar16 = xRam000000011d81cb98;
            }
            else if (iVar10 == 3) {
              xVar16 = xRam000000011d81cba8;
            }
            else if (iVar10 == 4) {
              xVar16 = xRam000000011d81cbb0;
            }
            else if (iVar10 == 5) {
              xVar16 = xRam000000011d81cbb8;
            }
            else if (iVar10 == 6) {
              xVar16 = xRam000000011d81cbc0;
            }
            else if (iVar10 == 7) {
              xVar16 = xRam000000011d81cbc8;
            }
            else if (iVar10 == 8) {
              xVar16 = xRam000000011d81cbd0;
            }
            else if (iVar10 == 9) {
              xVar16 = xRam000000011d81cbd8;
            }
            else if (iVar10 == 10) {
              xVar16 = xRam000000011d81cbe0;
            }
            else if (iVar10 == 0xb) {
              xVar16 = xRam000000011d81cbe8;
            }
            else if (iVar10 == 0xc) {
              xVar16 = xRam000000011d81cbf0;
            }
            else if (iVar10 == 0xd) {
              xVar16 = xRam000000011d81cbf8;
            }
            else if (iVar10 == 0xe) {
              xVar16 = xRam000000011d81cc00;
            }
            else if (iVar10 == 0xf) {
              xVar16 = xRam000000011d81cc08;
            }
            else if (iVar10 == 0x10) {
              xVar16 = xRam000000011d81cc10;
            }
            else if (iVar10 == 0x11) {
              xVar16 = xRam000000011d81cc18;
            }
            else if (iVar10 == 0x12) {
              xVar16 = xRam000000011d81cc20;
            }
            else if (iVar10 == 0x13) {
              xVar16 = xRam000000011d81cc28;
            }
            else if (iVar10 == 0x14) {
              xVar16 = xRam000000011d81cc30;
            }
            else if (iVar10 == 0x15) {
              xVar16 = xRam000000011d81cc38;
            }
            else if (iVar10 == 0x16) {
              xVar16 = xRam000000011d81cc40;
            }
            else if (iVar10 == 0x17) {
              xVar16 = xRam000000011d81cc48;
            }
            else if (iVar10 == 0x18) {
              xVar16 = xRam000000011d81cc50;
            }
            else if (iVar10 == 0x19) {
              xVar16 = xRam000000011d81cc58;
            }
            else if (iVar10 == 0x1a) {
              xVar16 = xRam000000011d81cc60;
            }
            else if (iVar10 == 0x1b) {
              xVar16 = xRam000000011d81cc68;
            }
            else if (iVar10 == 0x1c) {
              xVar16 = xRam000000011d81cc70;
            }
            else if (iVar10 == 0x1d) {
              xVar16 = xRam000000011d81cc78;
            }
            else if (iVar10 == 0x1e) {
              xVar16 = xRam000000011d81cc80;
            }
            else if (iVar10 == 0x1f) {
              xVar16 = xRam000000011d81cc88;
            }
            else if (iVar10 == 0x20) {
              xVar16 = xRam000000011d81cc90;
            }
            else if (iVar10 == 0x21) {
              xVar16 = xRam000000011d81cc98;
            }
            else if (iVar10 == 0x22) {
              xVar16 = xRam000000011d81cca0;
            }
            else if (iVar10 == 0x23) {
              xVar16 = xRam000000011d81cca8;
            }
            else if (iVar10 == 0x24) {
              xVar16 = xRam000000011d81ccb0;
            }
            else if (iVar10 == 0x25) {
              xVar16 = xRam000000011d81ccb8;
            }
            else if (iVar10 == 0x26) {
              xVar16 = xRam000000011d81ccc0;
            }
            else if (iVar10 == 0x27) {
              xVar16 = xRam000000011d81ccc8;
            }
            else if (iVar10 == 0x28) {
              xVar16 = xRam000000011d81ccd0;
            }
            else if (iVar10 == 0x29) {
              xVar16 = xRam000000011d81ccd8;
            }
            else if (iVar10 == 0x2a) {
              xVar16 = xRam000000011d81cce0;
            }
            else if (iVar10 == 0x2b) {
              xVar16 = xRam000000011d81cce8;
            }
            else if (iVar10 == 0x2c) {
              xVar16 = xRam000000011d81ccf0;
            }
            else if (iVar10 == 0x2d) {
              xVar16 = xRam000000011d81ccf8;
            }
            else if (iVar10 == 0x2e) {
              xVar16 = xRam000000011d81cd00;
            }
            else if (iVar10 == 0x2f) {
              xVar16 = xRam000000011d81cd08;
            }
            else if (iVar10 == 0x30) {
              xVar16 = xRam000000011d81cd10;
            }
            else if (iVar10 == 0x31) {
              xVar16 = xRam000000011d81cd18;
            }
            else if (iVar10 == 0x32) {
              xVar16 = xRam000000011d81cd20;
            }
            else if (iVar10 == 0x33) {
              xVar16 = xRam000000011d81cd28;
            }
            else {
              xVar16 = xRam000000011d81cd30;
              if (iVar10 != 0x34) {
                xVar16 = xRam000000011d81caf8;
              }
            }
            (*pcVar19)(xRam000000011d81cd80,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x6ed,xVar16);
          }
          *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        }
        if (iVar10 == 1) {
          xVar16 = xRam000000011d81cba0;
        }
        else if (iVar10 == 2) {
          xVar16 = xRam000000011d81cb98;
        }
        else if (iVar10 == 3) {
          xVar16 = xRam000000011d81cba8;
        }
        else if (iVar10 == 4) {
          xVar16 = xRam000000011d81cbb0;
        }
        else if (iVar10 == 5) {
          xVar16 = xRam000000011d81cbb8;
        }
        else if (iVar10 == 6) {
          xVar16 = xRam000000011d81cbc0;
        }
        else if (iVar10 == 7) {
          xVar16 = xRam000000011d81cbc8;
        }
        else if (iVar10 == 8) {
          xVar16 = xRam000000011d81cbd0;
        }
        else if (iVar10 == 9) {
          xVar16 = xRam000000011d81cbd8;
        }
        else if (iVar10 == 10) {
          xVar16 = xRam000000011d81cbe0;
        }
        else if (iVar10 == 0xb) {
          xVar16 = xRam000000011d81cbe8;
        }
        else if (iVar10 == 0xc) {
          xVar16 = xRam000000011d81cbf0;
        }
        else if (iVar10 == 0xd) {
          xVar16 = xRam000000011d81cbf8;
        }
        else if (iVar10 == 0xe) {
          xVar16 = xRam000000011d81cc00;
        }
        else if (iVar10 == 0xf) {
          xVar16 = xRam000000011d81cc08;
        }
        else if (iVar10 == 0x10) {
          xVar16 = xRam000000011d81cc10;
        }
        else if (iVar10 == 0x11) {
          xVar16 = xRam000000011d81cc18;
        }
        else if (iVar10 == 0x12) {
          xVar16 = xRam000000011d81cc20;
        }
        else if (iVar10 == 0x13) {
          xVar16 = xRam000000011d81cc28;
        }
        else if (iVar10 == 0x14) {
          xVar16 = xRam000000011d81cc30;
        }
        else if (iVar10 == 0x15) {
          xVar16 = xRam000000011d81cc38;
        }
        else if (iVar10 == 0x16) {
          xVar16 = xRam000000011d81cc40;
        }
        else if (iVar10 == 0x17) {
          xVar16 = xRam000000011d81cc48;
        }
        else if (iVar10 == 0x18) {
          xVar16 = xRam000000011d81cc50;
        }
        else if (iVar10 == 0x19) {
          xVar16 = xRam000000011d81cc58;
        }
        else if (iVar10 == 0x1a) {
          xVar16 = xRam000000011d81cc60;
        }
        else if (iVar10 == 0x1b) {
          xVar16 = xRam000000011d81cc68;
        }
        else if (iVar10 == 0x1c) {
          xVar16 = xRam000000011d81cc70;
        }
        else if (iVar10 == 0x1d) {
          xVar16 = xRam000000011d81cc78;
        }
        else if (iVar10 == 0x1e) {
          xVar16 = xRam000000011d81cc80;
        }
        else if (iVar10 == 0x1f) {
          xVar16 = xRam000000011d81cc88;
        }
        else if (iVar10 == 0x20) {
          xVar16 = xRam000000011d81cc90;
        }
        else if (iVar10 == 0x21) {
          xVar16 = xRam000000011d81cc98;
        }
        else if (iVar10 == 0x22) {
          xVar16 = xRam000000011d81cca0;
        }
        else if (iVar10 == 0x23) {
          xVar16 = xRam000000011d81cca8;
        }
        else if (iVar10 == 0x24) {
          xVar16 = xRam000000011d81ccb0;
        }
        else if (iVar10 == 0x25) {
          xVar16 = xRam000000011d81ccb8;
        }
        else if (iVar10 == 0x26) {
          xVar16 = xRam000000011d81ccc0;
        }
        else if (iVar10 == 0x27) {
          xVar16 = xRam000000011d81ccc8;
        }
        else if (iVar10 == 0x28) {
          xVar16 = xRam000000011d81ccd0;
        }
        else if (iVar10 == 0x29) {
          xVar16 = xRam000000011d81ccd8;
        }
        else if (iVar10 == 0x2a) {
          xVar16 = xRam000000011d81cce0;
        }
        else if (iVar10 == 0x2b) {
          xVar16 = xRam000000011d81cce8;
        }
        else if (iVar10 == 0x2c) {
          xVar16 = xRam000000011d81ccf0;
        }
        else if (iVar10 == 0x2d) {
          xVar16 = xRam000000011d81ccf8;
        }
        else if (iVar10 == 0x2e) {
          xVar16 = xRam000000011d81cd00;
        }
        else if (iVar10 == 0x2f) {
          xVar16 = xRam000000011d81cd08;
        }
        else if (iVar10 == 0x30) {
          xVar16 = xRam000000011d81cd10;
        }
        else if (iVar10 == 0x31) {
          xVar16 = xRam000000011d81cd18;
        }
        else if (iVar10 == 0x32) {
          xVar16 = xRam000000011d81cd20;
        }
        else if (iVar10 == 0x33) {
          xVar16 = xRam000000011d81cd28;
        }
        else {
          xVar16 = xRam000000011d81cd30;
          if (iVar10 != 0x34) {
            xVar16 = xRam000000011d81caf8;
          }
        }
        func_0x00011ca37134(0,xRam000000011d81cd98,0x6ed,xRam000000011d81cd90,xVar16);
      }
      cVar7 = func_0x00011d7429d0(pxVar27[1]);
      if (cVar7 != '\0') {
        func_0x00011da35800(3);
      }
      func_0x00011da35800(1);
      *(xunknown4 *)(param_2 + 0x10) = 8;
      func_0x00011d829ba0(iStack_dc,0);
      cVar7 = *(char *)(param_2 + 0x1c);
      goto joined_r0x00011d800620;
    }
  }
  *(xunknown4 *)(param_2 + 0x10) = 8;
  func_0x00011d829ba0(iStack_dc,0);
  cVar7 = *(char *)(param_2 + 0x1c);
joined_r0x00011d800620:
  if (cVar7 != '\0') {
    func_0x00011da46840();
    iVar10 = func_0x00011da323f0(xVar31,0x80000000);
    pxVar5 = pxRam000000011d81cd50;
    if (iVar10 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar13 = func_0x00011da31800(&xStack_58), iVar13 == 0)) &&
           (((*(uint2 *)*pxVar5 >> 1 & 1) != 0 && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0))))
        {
          if (iVar10 == 1) {
            xVar16 = xRam000000011d81cba0;
          }
          else if (iVar10 == 2) {
            xVar16 = xRam000000011d81cb98;
          }
          else if (iVar10 == 3) {
            xVar16 = xRam000000011d81cba8;
          }
          else if (iVar10 == 4) {
            xVar16 = xRam000000011d81cbb0;
          }
          else if (iVar10 == 5) {
            xVar16 = xRam000000011d81cbb8;
          }
          else if (iVar10 == 6) {
            xVar16 = xRam000000011d81cbc0;
          }
          else if (iVar10 == 7) {
            xVar16 = xRam000000011d81cbc8;
          }
          else if (iVar10 == 8) {
            xVar16 = xRam000000011d81cbd0;
          }
          else if (iVar10 == 9) {
            xVar16 = xRam000000011d81cbd8;
          }
          else if (iVar10 == 10) {
            xVar16 = xRam000000011d81cbe0;
          }
          else if (iVar10 == 0xb) {
            xVar16 = xRam000000011d81cbe8;
          }
          else if (iVar10 == 0xc) {
            xVar16 = xRam000000011d81cbf0;
          }
          else if (iVar10 == 0xd) {
            xVar16 = xRam000000011d81cbf8;
          }
          else if (iVar10 == 0xe) {
            xVar16 = xRam000000011d81cc00;
          }
          else if (iVar10 == 0xf) {
            xVar16 = xRam000000011d81cc08;
          }
          else if (iVar10 == 0x10) {
            xVar16 = xRam000000011d81cc10;
          }
          else if (iVar10 == 0x11) {
            xVar16 = xRam000000011d81cc18;
          }
          else if (iVar10 == 0x12) {
            xVar16 = xRam000000011d81cc20;
          }
          else if (iVar10 == 0x13) {
            xVar16 = xRam000000011d81cc28;
          }
          else if (iVar10 == 0x14) {
            xVar16 = xRam000000011d81cc30;
          }
          else if (iVar10 == 0x15) {
            xVar16 = xRam000000011d81cc38;
          }
          else if (iVar10 == 0x16) {
            xVar16 = xRam000000011d81cc40;
          }
          else if (iVar10 == 0x17) {
            xVar16 = xRam000000011d81cc48;
          }
          else if (iVar10 == 0x18) {
            xVar16 = xRam000000011d81cc50;
          }
          else if (iVar10 == 0x19) {
            xVar16 = xRam000000011d81cc58;
          }
          else if (iVar10 == 0x1a) {
            xVar16 = xRam000000011d81cc60;
          }
          else if (iVar10 == 0x1b) {
            xVar16 = xRam000000011d81cc68;
          }
          else if (iVar10 == 0x1c) {
            xVar16 = xRam000000011d81cc70;
          }
          else if (iVar10 == 0x1d) {
            xVar16 = xRam000000011d81cc78;
          }
          else if (iVar10 == 0x1e) {
            xVar16 = xRam000000011d81cc80;
          }
          else if (iVar10 == 0x1f) {
            xVar16 = xRam000000011d81cc88;
          }
          else if (iVar10 == 0x20) {
            xVar16 = xRam000000011d81cc90;
          }
          else if (iVar10 == 0x21) {
            xVar16 = xRam000000011d81cc98;
          }
          else if (iVar10 == 0x22) {
            xVar16 = xRam000000011d81cca0;
          }
          else if (iVar10 == 0x23) {
            xVar16 = xRam000000011d81cca8;
          }
          else if (iVar10 == 0x24) {
            xVar16 = xRam000000011d81ccb0;
          }
          else if (iVar10 == 0x25) {
            xVar16 = xRam000000011d81ccb8;
          }
          else if (iVar10 == 0x26) {
            xVar16 = xRam000000011d81ccc0;
          }
          else if (iVar10 == 0x27) {
            xVar16 = xRam000000011d81ccc8;
          }
          else if (iVar10 == 0x28) {
            xVar16 = xRam000000011d81ccd0;
          }
          else if (iVar10 == 0x29) {
            xVar16 = xRam000000011d81ccd8;
          }
          else if (iVar10 == 0x2a) {
            xVar16 = xRam000000011d81cce0;
          }
          else if (iVar10 == 0x2b) {
            xVar16 = xRam000000011d81cce8;
          }
          else if (iVar10 == 0x2c) {
            xVar16 = xRam000000011d81ccf0;
          }
          else if (iVar10 == 0x2d) {
            xVar16 = xRam000000011d81ccf8;
          }
          else if (iVar10 == 0x2e) {
            xVar16 = xRam000000011d81cd00;
          }
          else if (iVar10 == 0x2f) {
            xVar16 = xRam000000011d81cd08;
          }
          else if (iVar10 == 0x30) {
            xVar16 = xRam000000011d81cd10;
          }
          else if (iVar10 == 0x31) {
            xVar16 = xRam000000011d81cd18;
          }
          else if (iVar10 == 0x32) {
            xVar16 = xRam000000011d81cd20;
          }
          else if (iVar10 == 0x33) {
            xVar16 = xRam000000011d81cd28;
          }
          else {
            xVar16 = xRam000000011d81cd30;
            if (iVar10 != 0x34) {
              xVar16 = xRam000000011d81caf8;
            }
          }
          (*pcVar19)(xRam000000011d81d090,CONCAT44(uStack_54,xStack_58),xRam000000011d81cd70,0x708,xVar16);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar10 == 1) {
        xVar16 = xRam000000011d81cba0;
      }
      else if (iVar10 == 2) {
        xVar16 = xRam000000011d81cb98;
      }
      else if (iVar10 == 3) {
        xVar16 = xRam000000011d81cba8;
      }
      else if (iVar10 == 4) {
        xVar16 = xRam000000011d81cbb0;
      }
      else if (iVar10 == 5) {
        xVar16 = xRam000000011d81cbb8;
      }
      else if (iVar10 == 6) {
        xVar16 = xRam000000011d81cbc0;
      }
      else if (iVar10 == 7) {
        xVar16 = xRam000000011d81cbc8;
      }
      else if (iVar10 == 8) {
        xVar16 = xRam000000011d81cbd0;
      }
      else if (iVar10 == 9) {
        xVar16 = xRam000000011d81cbd8;
      }
      else if (iVar10 == 10) {
        xVar16 = xRam000000011d81cbe0;
      }
      else if (iVar10 == 0xb) {
        xVar16 = xRam000000011d81cbe8;
      }
      else if (iVar10 == 0xc) {
        xVar16 = xRam000000011d81cbf0;
      }
      else if (iVar10 == 0xd) {
        xVar16 = xRam000000011d81cbf8;
      }
      else if (iVar10 == 0xe) {
        xVar16 = xRam000000011d81cc00;
      }
      else if (iVar10 == 0xf) {
        xVar16 = xRam000000011d81cc08;
      }
      else if (iVar10 == 0x10) {
        xVar16 = xRam000000011d81cc10;
      }
      else if (iVar10 == 0x11) {
        xVar16 = xRam000000011d81cc18;
      }
      else if (iVar10 == 0x12) {
        xVar16 = xRam000000011d81cc20;
      }
      else if (iVar10 == 0x13) {
        xVar16 = xRam000000011d81cc28;
      }
      else if (iVar10 == 0x14) {
        xVar16 = xRam000000011d81cc30;
      }
      else if (iVar10 == 0x15) {
        xVar16 = xRam000000011d81cc38;
      }
      else if (iVar10 == 0x16) {
        xVar16 = xRam000000011d81cc40;
      }
      else if (iVar10 == 0x17) {
        xVar16 = xRam000000011d81cc48;
      }
      else if (iVar10 == 0x18) {
        xVar16 = xRam000000011d81cc50;
      }
      else if (iVar10 == 0x19) {
        xVar16 = xRam000000011d81cc58;
      }
      else if (iVar10 == 0x1a) {
        xVar16 = xRam000000011d81cc60;
      }
      else if (iVar10 == 0x1b) {
        xVar16 = xRam000000011d81cc68;
      }
      else if (iVar10 == 0x1c) {
        xVar16 = xRam000000011d81cc70;
      }
      else if (iVar10 == 0x1d) {
        xVar16 = xRam000000011d81cc78;
      }
      else if (iVar10 == 0x1e) {
        xVar16 = xRam000000011d81cc80;
      }
      else if (iVar10 == 0x1f) {
        xVar16 = xRam000000011d81cc88;
      }
      else if (iVar10 == 0x20) {
        xVar16 = xRam000000011d81cc90;
      }
      else if (iVar10 == 0x21) {
        xVar16 = xRam000000011d81cc98;
      }
      else if (iVar10 == 0x22) {
        xVar16 = xRam000000011d81cca0;
      }
      else if (iVar10 == 0x23) {
        xVar16 = xRam000000011d81cca8;
      }
      else if (iVar10 == 0x24) {
        xVar16 = xRam000000011d81ccb0;
      }
      else if (iVar10 == 0x25) {
        xVar16 = xRam000000011d81ccb8;
      }
      else if (iVar10 == 0x26) {
        xVar16 = xRam000000011d81ccc0;
      }
      else if (iVar10 == 0x27) {
        xVar16 = xRam000000011d81ccc8;
      }
      else if (iVar10 == 0x28) {
        xVar16 = xRam000000011d81ccd0;
      }
      else if (iVar10 == 0x29) {
        xVar16 = xRam000000011d81ccd8;
      }
      else if (iVar10 == 0x2a) {
        xVar16 = xRam000000011d81cce0;
      }
      else if (iVar10 == 0x2b) {
        xVar16 = xRam000000011d81cce8;
      }
      else if (iVar10 == 0x2c) {
        xVar16 = xRam000000011d81ccf0;
      }
      else if (iVar10 == 0x2d) {
        xVar16 = xRam000000011d81ccf8;
      }
      else if (iVar10 == 0x2e) {
        xVar16 = xRam000000011d81cd00;
      }
      else if (iVar10 == 0x2f) {
        xVar16 = xRam000000011d81cd08;
      }
      else if (iVar10 == 0x30) {
        xVar16 = xRam000000011d81cd10;
      }
      else if (iVar10 == 0x31) {
        xVar16 = xRam000000011d81cd18;
      }
      else if (iVar10 == 0x32) {
        xVar16 = xRam000000011d81cd20;
      }
      else if (iVar10 == 0x33) {
        xVar16 = xRam000000011d81cd28;
      }
      else {
        xVar16 = xRam000000011d81cd30;
        if (iVar10 != 0x34) {
          xVar16 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x708,xRam000000011d81d098,xVar16);
    }
  }
  *(uint4 *)(iRam000000011d81cda0 + (uint8)param_1 * 0xa18) =
       *(uint4 *)(iRam000000011d81cda0 + (uint8)param_1 * 0xa18) | 0x10;
  pxVar5 = pxRam000000011d81cd50;
  if ((((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
     ((*(int2 *)*pxRam000000011d81cd68 != 0 && (iVar10 = func_0x00011da31800(&xStack_58), iVar10 == 0)))) {
    if (((*(uint2 *)*pxVar5 >> 1 & 1) != 0) && (pcVar19 = (code *)func_0x00011ca368dc(), pcVar19 != (code *)0x0)) {
      (*pcVar19)(xRam000000011d81d0a0,xStack_58,xRam000000011d81cd70,0x710);
    }
    iVar4 = *(int2 *)*pxRam000000011d81cd68;
    if (iVar4 != -1) {
      *(int2 *)*pxRam000000011d81cd68 = iVar4 + -1;
    }
  }
  func_0x00011da31390(xVar29,iVar14);
  return iVar11;
}
