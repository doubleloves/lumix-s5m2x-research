
void F_84E1A0(void)

{
  int8 iVar1;
  int8 iVar2;
  int8 iVar3;
  int8 iVar4;
  int8 iVar5;
  uint2 uVar6;
  int8 iVar7;
  xunknown8 xVar8;
  xunknown8 xVar9;
  xunknown8 xVar10;
  int8 iVar11;
  xunknown1 axStack_d0 [4];
  xunknown4 xStack_cc;
  xunknown4 xStack_c8;
  xunknown8 xStack_c0;
  xunknown8 xStack_b8;
  xunknown8 xStack_b0;
  xunknown4 xStack_a8;
  xunknown4 xStack_a4;
  xunknown1 xStack_a0;
  xunknown1 xStack_9f;
  xunknown1 xStack_9e;
  xunknown4 xStack_9c;
  xunknown1 xStack_98;
  xunknown1 xStack_97;
  xunknown1 xStack_96;
  xunknown1 xStack_95;
  xunknown1 xStack_94;
  xunknown1 xStack_93;
  xunknown8 xStack_90;
  xunknown4 xStack_88;
  xunknown2 xStack_84;
  xunknown2 xStack_82;
  xunknown2 xStack_80;
  xunknown2 xStack_7e;
  xunknown2 xStack_7c;
  xunknown2 xStack_7a;
  xunknown4 xStack_78;
  xunknown2 xStack_74;
  xunknown1 xStack_72;
  xunknown1 xStack_71;
  xunknown1 xStack_70;
  xunknown1 xStack_6f;
  xunknown1 xStack_6e;
  xunknown1 xStack_6c;
  xunknown1 xStack_6b;
  int8 iStack_68;
  int8 iStack_60;
  int8 iStack_58;
  int8 iStack_50;
  int8 iStack_48;
  int8 iStack_40;
  xunknown8 xStack_38;
  xunknown1 axStack_30 [12];
  xunknown4 xStack_24;
  xunknown1 xStack_20;
  xunknown1 xStack_18;
  xunknown1 xStack_c;
  xunknown4 xStack_8;
  
  xVar9 = xRam000000011d284448;
  xVar8 = xRam000000011d284440;
  iVar7 = iRam000000011d284438;
  iVar1 = iRam000000011d284438 + 0x10;
  iVar2 = iRam000000011d284438 + 0x20;
  iVar3 = iRam000000011d284438 + 0x50;
  iVar4 = iRam000000011d284438 + 0x60;
  iVar5 = iRam000000011d284438 + 0x70;
  func_0x00011cf186c0(0);
  func_0x00011d34d600();
  func_0x00011d34d5e0();
  xVar10 = xRam000000011d284450;
  func_0x00011d34d4a0(xRam000000011d284450,0);
  iVar11 = iRam000000011d284458;
  xStack_a0 = 0;
  xStack_9f = 0;
  xStack_b8 = xVar9;
  xStack_c0 = xVar8;
  iStack_68 = iVar7;
  xStack_c8 = 0x68;
  xStack_b0 = xVar10;
  xStack_a8 = 0;
  xStack_a4 = 0;
  xStack_9e = *(xunknown1 *)(iRam000000011d284458 + 0xc1aa);
  xStack_cc = *(xunknown4 *)(iRam000000011d284458 + 0xc0fc);
  xStack_38 = xRam000000011d284460;
  iStack_60 = iVar1;
  iStack_58 = iVar2;
  iStack_50 = iVar3;
  iStack_48 = iVar4;
  iStack_40 = iVar5;
  xStack_72 = func_0x00011d27ca20();
  iVar1 = iRam000000011d284468;
  xStack_70 = 0;
  xStack_71 = (*(uint4 *)(iRam000000011d284468 + 0x128) & 0xffff00) != 0;
  func_0x00011d3763a0(axStack_30);
  xStack_84 = *(xunknown2 *)(iVar11 + 0xc1a0);
  xStack_82 = *(xunknown2 *)(iVar11 + 0xc1a2);
  xStack_80 = *(xunknown2 *)(iVar11 + 0xc1b6);
  xStack_7e = *(xunknown2 *)(iVar11 + 0xc1b8);
  xStack_7c = *(xunknown2 *)(iVar11 + 0xc1ba);
  xStack_7a = *(xunknown2 *)(iVar11 + 0xc1bc);
  xStack_98 = 0;
  axStack_d0[0] = 0;
  xStack_97 = *(xunknown1 *)(iVar11 + 0xc1b2);
  xStack_96 = 0;
  xStack_95 = *(xunknown1 *)(iVar11 + 0xc1b3);
  xStack_94 = 0;
  xStack_93 = 0;
  xStack_90 = xRam000000011d284470;
  xStack_88 = 0;
  xStack_78 = func_0x00011cf186a0();
  xStack_6f = 0;
  xStack_6e = 0;
  xStack_6c = 0;
  xStack_6b = 0;
  xStack_9c = *(xunknown4 *)(iVar11 + 0xc198);
  xStack_74 = *(xunknown2 *)(iVar11 + 0xc1be);
  uVar6 = *(uint2 *)(iVar1 + 2) & 0xf00;
  if (uVar6 == 0x400) {
    xStack_24 = 4;
    goto code_r0x00011d28437c;
  }
  if (uVar6 < 0x401) {
    if (uVar6 == 0x200) {
      xStack_24 = 2;
      goto code_r0x00011d28437c;
    }
    if (uVar6 == 0x300) {
      xStack_24 = 3;
      goto code_r0x00011d28437c;
    }
    if (uVar6 == 0x100) {
      xStack_24 = 1;
      goto code_r0x00011d28437c;
    }
  }
  else {
    if (uVar6 == 0x800) {
      xStack_24 = 8;
      goto code_r0x00011d28437c;
    }
    if (uVar6 < 0x801) {
      if (uVar6 == 0x700) {
        xStack_24 = 7;
        goto code_r0x00011d28437c;
      }
    }
    else {
      if (uVar6 == 0x900) {
        xStack_24 = 6;
        goto code_r0x00011d28437c;
      }
      if (uVar6 == 0xa00) {
        xStack_24 = 5;
        goto code_r0x00011d28437c;
      }
    }
  }
  xStack_24 = 0;
code_r0x00011d28437c:
  xStack_20 = 0;
  xStack_c = 0;
  xStack_18 = *(int4 *)(iRam000000011d284468 + 0x100) != 0;
  xStack_8 = 0;
  F_8402F0(axStack_d0,xRam000000011d284478);
  return;
}
