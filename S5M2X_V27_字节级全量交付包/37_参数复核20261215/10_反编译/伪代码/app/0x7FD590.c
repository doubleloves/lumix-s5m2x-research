
void F_7FD590(int8 param_1,int8 param_2,int8 param_3)

{
  uint1 uVar1;
  uint2 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  uint2 uVar6;
  uint2 uVar7;
  uint2 uVar8;
  uint2 uVar9;
  uint2 uVar10;
  uint2 uVar11;
  uint2 uVar12;
  uint2 uVar13;
  uint2 uVar14;
  uint2 uVar15;
  int2 iVar16;
  xunknown8 xVar17;
  bool bVar18;
  xunknown2 xVar19;
  uint4 uVar20;
  uint4 uVar21;
  uint4 uVar22;
  uint4 uVar23;
  uint8 uVar24;
  uint4 uVar25;
  uint4 uVar26;
  int2 iVar27;
  int4 iVar28;
  int4 iVar29;
  int8 iVar30;
  uint8 uVar31;
  uint4 uStack_7c;
  uint4 uStack_74;
  uint4 uStack_68;
  uint4 uStack_64;
  uint4 uStack_60;
  uint4 uStack_5c;
  uint4 uStack_58;
  uint4 uStack_50;
  uint4 uStack_4c;
  uint4 uStack_48;
  uint4 uStack_44;
  uint4 uStack_40;
  uint4 uStack_3c;
  uint4 uStack_38;
  uint4 uStack_34;
  uint4 uStack_30;
  uint4 uStack_20;
  uint4 uStack_1c;
  uint2 *puStack_18;
  uint2 *puStack_10;
  
  *(xunknown1 *)(param_2 + 9) = 0;
  *(xunknown2 *)(param_2 + 0x26) = 0xe;
  *(xunknown8 *)(param_2 + 0x68) = 0;
  xVar19 = *(xunknown2 *)(param_1 + 0x218);
  *(xunknown2 *)(param_2 + 0x78) = 0xfe00;
  *(xunknown2 *)(param_2 + 0x7a) = 0xfe00;
  *(xunknown2 *)(param_2 + 0x7c) = 0xfe00;
  *(xunknown2 *)(param_2 + 0x7e) = 0xfe00;
  *(xunknown2 *)(param_2 + 10) = 0;
  *(xunknown1 *)(param_2 + 0xc) = 0;
  *(xunknown2 *)(param_2 + 0xe) = xVar19;
  *(xunknown2 *)(param_2 + 0x10) = xVar19;
  *(xunknown2 *)(param_2 + 0x12) = xVar19;
  *(xunknown2 *)(param_2 + 0x14) = xVar19;
  *(xunknown2 *)(param_2 + 0x16) = 1;
  *(xunknown2 *)(param_2 + 0x18) = 1;
  *(xunknown2 *)(param_2 + 0x1a) = 1;
  *(xunknown2 *)(param_2 + 0x1c) = 1;
  *(xunknown2 *)(param_2 + 0x1e) = 0xffff;
  *(xunknown2 *)(param_2 + 0x20) = 0xffff;
  *(xunknown2 *)(param_2 + 0x22) = 0xffff;
  *(xunknown2 *)(param_2 + 0x24) = 0xffff;
  *(xunknown2 *)(param_2 + 0x80) = 0x200;
  iVar30 = iRam000000011d235390;
  if ((*(uint4 *)(param_1 + 0xa74) & 0xfffffff7) == 0) {
    if (*(char *)(param_1 + 0xa71) == '\0') {
      *(char *)(param_2 + 0x82) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x176a0);
      *(char *)(param_2 + 0x83) = (char)*(xunknown2 *)(iVar30 + 0x176a2);
      *(char *)(param_2 + 0x84) = (char)*(xunknown2 *)(iVar30 + 0x176a4);
      *(char *)(param_2 + 0x85) = (char)*(xunknown2 *)(iVar30 + 0x176a6);
      *(xunknown2 *)(param_2 + 0x86) = *(xunknown2 *)(iVar30 + 0x176a8);
      *(char *)(param_2 + 0x88) = (char)*(xunknown2 *)(iVar30 + 0x176aa);
      *(xunknown2 *)(param_2 + 0x8a) = *(xunknown2 *)(iVar30 + 0x176ac);
      *(char *)(param_2 + 0x8c) = (char)*(xunknown2 *)(iVar30 + 0x176ae);
      *(xunknown2 *)(param_2 + 0x8e) = *(xunknown2 *)(iVar30 + 0x176b0);
      *(xunknown2 *)(param_2 + 0x90) = *(xunknown2 *)(iVar30 + 0x176b2);
      goto code_r0x00011d233698;
    }
    *(char *)(param_2 + 0x82) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x176b4);
    *(char *)(param_2 + 0x83) = (char)*(xunknown2 *)(iVar30 + 0x176b6);
    *(char *)(param_2 + 0x84) = (char)*(xunknown2 *)(iVar30 + 0x176b8);
    *(char *)(param_2 + 0x85) = (char)*(xunknown2 *)(iVar30 + 0x176ba);
    *(xunknown2 *)(param_2 + 0x86) = *(xunknown2 *)(iVar30 + 0x176bc);
    *(char *)(param_2 + 0x88) = (char)*(xunknown2 *)(iVar30 + 0x176be);
    *(xunknown2 *)(param_2 + 0x8a) = *(xunknown2 *)(iVar30 + 0x176c0);
    *(char *)(param_2 + 0x8c) = (char)*(xunknown2 *)(iVar30 + 0x176c2);
    *(xunknown2 *)(param_2 + 0x8e) = *(xunknown2 *)(iVar30 + 0x176c4);
    *(xunknown2 *)(param_2 + 0x90) = *(xunknown2 *)(iVar30 + 0x176c6);
    *(xunknown1 *)(param_3 + 0xc) = 0;
    iVar27 = *(int2 *)(param_1 + 0x1fa);
    if (*(char *)(param_1 + 9) != '\0') goto code_r0x00011d2336ac;
code_r0x00011d234080:
    if (*(char *)(param_1 + 10) == '\0') {
      iVar16 = iVar27 + -0x100;
      if (1 < (uint1)(*(char *)(param_1 + 8) - 0xfU)) {
        iVar16 = iVar27;
      }
      goto code_r0x00011d2336b4;
    }
    iVar28 = (int4)(int2)(iVar27 + -0x1d6);
    uVar20 = *(uint4 *)(param_1 + 0xa74);
    if ((uVar20 & 0xfffffff7) != 0) goto code_r0x00011d2336c0;
code_r0x00011d23409c:
    func_0x00011d2629b0(xRam000000011d235398,9,iVar28,&uStack_20);
    iVar30 = iRam000000011d235390;
    if (*(char *)(param_1 + 0xa71) == '\0') {
      *(char *)(param_2 + 0x92) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x17800);
      *(char *)(param_2 + 0x93) = (char)*(xunknown2 *)(iVar30 + 0x17802);
      *(char *)(param_2 + 0x94) = (char)*(xunknown2 *)(iVar30 + 0x17804);
      *(char *)(param_2 + 0xec) = (char)*(xunknown2 *)(iVar30 + 0x1782a);
      *(char *)(param_2 + 0xed) = (char)*(xunknown2 *)(iVar30 + 0x1782c);
    }
    else {
      *(char *)(param_2 + 0x92) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x17874);
      *(char *)(param_2 + 0x93) = (char)*(xunknown2 *)(iVar30 + 0x17876);
      *(char *)(param_2 + 0x94) = (char)*(xunknown2 *)(iVar30 + 0x17878);
      *(char *)(param_2 + 0xec) = (char)*(xunknown2 *)(iVar30 + 0x1787a);
      *(char *)(param_2 + 0xed) = (char)*(xunknown2 *)(iVar30 + 0x1787c);
    }
    func_0x00011ca370a4(param_2 + 0x96,xRam000000011d2353b0,0x14);
    iVar30 = iRam000000011d235390;
    *(xunknown2 *)(param_2 + 0xaa) = *(xunknown2 *)(iRam000000011d235390 + 0x1781a);
    *(xunknown2 *)(param_2 + 0xac) = *(xunknown2 *)(iVar30 + 0x1781c);
    *(xunknown2 *)(param_2 + 0xb4) = *(xunknown2 *)(iVar30 + 0x1781e);
    *(xunknown2 *)(param_2 + 0xb6) = *(xunknown2 *)(iVar30 + 0x17820);
    uVar1 = *(uint1 *)(iVar30 + 0x17822);
    *(uint1 *)(param_2 + 0xde) = uVar1;
    *(char *)(param_2 + 0xdf) = (char)*(xunknown2 *)(iVar30 + 0x17824);
    *(xunknown2 *)(param_2 + 0xe0) = *(xunknown2 *)(iVar30 + 0x17826);
    *(xunknown2 *)(param_2 + 0xe2) = *(xunknown2 *)(iVar30 + 0x17828);
    *(char *)(param_2 + 0xee) = (char)*(xunknown2 *)(iVar30 + 0x1782e);
    *(xunknown2 *)(param_2 + 0xf0) = *(xunknown2 *)(iVar30 + 0x17830);
    *(xunknown2 *)(param_2 + 0xf2) = *(xunknown2 *)(iVar30 + 0x17832);
    *(xunknown2 *)(param_2 + 0xf4) = *(xunknown2 *)(iVar30 + 0x17834);
    *(xunknown2 *)(param_2 + 0xf6) = *(xunknown2 *)(iVar30 + 0x17836);
    *(xunknown2 *)(param_2 + 0xf8) = *(xunknown2 *)(iVar30 + 0x17838);
    uVar2 = *(uint2 *)(iVar30 + 0x1783a);
    uVar3 = *(uint2 *)(iVar30 + 0x1783c);
    uVar4 = *(uint2 *)(iVar30 + 0x1783e);
    *(xunknown2 *)(param_2 + 0x100) = *(xunknown2 *)(iVar30 + 0x17840);
    *(xunknown2 *)(param_2 + 0x102) = *(xunknown2 *)(iVar30 + 0x17842);
    *(xunknown2 *)(param_2 + 0x104) = *(xunknown2 *)(iVar30 + 0x17844);
    *(xunknown2 *)(param_2 + 0x106) = *(xunknown2 *)(iVar30 + 0x17846);
    *(xunknown2 *)(param_2 + 0x108) = *(xunknown2 *)(iVar30 + 0x17848);
    uVar5 = *(uint2 *)(iVar30 + 0x1784a);
    uVar6 = *(uint2 *)(iVar30 + 0x1784c);
    uVar7 = *(uint2 *)(iVar30 + 0x1784e);
    uVar8 = *(uint2 *)(iVar30 + 0x17850);
    *(xunknown2 *)(param_2 + 0x112) = *(xunknown2 *)(iVar30 + 0x17852);
    *(xunknown2 *)(param_2 + 0x114) = *(xunknown2 *)(iVar30 + 0x17854);
    *(xunknown2 *)(param_2 + 0x116) = *(xunknown2 *)(iVar30 + 0x17856);
    *(xunknown2 *)(param_2 + 0x118) = *(xunknown2 *)(iVar30 + 0x17858);
    *(xunknown2 *)(param_2 + 0x11a) = *(xunknown2 *)(iVar30 + 0x1785a);
    uVar9 = *(uint2 *)(iVar30 + 0x1785c);
    uVar10 = *(uint2 *)(iVar30 + 0x1785e);
    uVar11 = *(uint2 *)(iVar30 + 0x17860);
    *(xunknown2 *)(param_2 + 0x122) = *(xunknown2 *)(iVar30 + 0x17862);
    *(xunknown2 *)(param_2 + 0x124) = *(xunknown2 *)(iVar30 + 0x17864);
    *(xunknown2 *)(param_2 + 0x126) = *(xunknown2 *)(iVar30 + 0x17866);
    *(xunknown2 *)(param_2 + 0x128) = *(xunknown2 *)(iVar30 + 0x17868);
    *(xunknown2 *)(param_2 + 0x12a) = *(xunknown2 *)(iVar30 + 0x1786a);
    uVar12 = *(uint2 *)(iVar30 + 0x1786c);
    uVar13 = *(uint2 *)(iVar30 + 0x1786e);
    uVar14 = *(uint2 *)(iVar30 + 0x17870);
    uVar15 = *(uint2 *)(iVar30 + 0x17872);
  }
  else {
    *(char *)(param_2 + 0x82) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x13c00);
    *(char *)(param_2 + 0x83) = (char)*(xunknown2 *)(iVar30 + 0x13c02);
    *(char *)(param_2 + 0x84) = (char)*(xunknown2 *)(iVar30 + 0x13c04);
    *(char *)(param_2 + 0x85) = (char)*(xunknown2 *)(iVar30 + 0x13c06);
    *(xunknown2 *)(param_2 + 0x86) = *(xunknown2 *)(iVar30 + 0x13c08);
    *(char *)(param_2 + 0x88) = (char)*(xunknown2 *)(iVar30 + 0x13c0a);
    *(xunknown2 *)(param_2 + 0x8a) = *(xunknown2 *)(iVar30 + 0x13c0c);
    *(char *)(param_2 + 0x8c) = (char)*(xunknown2 *)(iVar30 + 0x13c0e);
    *(xunknown2 *)(param_2 + 0x8e) = *(xunknown2 *)(iVar30 + 0x13c10);
    *(xunknown2 *)(param_2 + 0x90) = *(xunknown2 *)(iVar30 + 0x13c12);
code_r0x00011d233698:
    *(xunknown1 *)(param_3 + 0xc) = 0;
    iVar27 = *(int2 *)(param_1 + 0x1fa);
    if (*(char *)(param_1 + 9) == '\0') goto code_r0x00011d234080;
code_r0x00011d2336ac:
    iVar16 = iVar27 + -0x2ab;
code_r0x00011d2336b4:
    iVar28 = (int4)iVar16;
    uVar20 = *(uint4 *)(param_1 + 0xa74);
    if ((uVar20 & 0xfffffff7) == 0) goto code_r0x00011d23409c;
code_r0x00011d2336c0:
    iVar30 = iRam000000011d235390;
    if (uVar20 - 1 < 5) {
      *(char *)(param_2 + 0x92) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x13d74);
      *(char *)(param_2 + 0x93) = (char)*(xunknown2 *)(iVar30 + 0x13d76);
      *(char *)(param_2 + 0x94) = (char)*(xunknown2 *)(iVar30 + 0x13d78);
    }
    else {
      *(char *)(param_2 + 0x92) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x13d00);
      *(char *)(param_2 + 0x93) = (char)*(xunknown2 *)(iVar30 + 0x13d02);
      *(char *)(param_2 + 0x94) = (char)*(xunknown2 *)(iVar30 + 0x13d04);
    }
    func_0x00011ca370a4(param_2 + 0x96,xRam000000011d2353a0,0x14);
    iVar30 = iRam000000011d235390;
    *(xunknown2 *)(param_2 + 0xaa) = *(xunknown2 *)(iRam000000011d235390 + 0x13d1a);
    *(xunknown2 *)(param_2 + 0xac) = *(xunknown2 *)(iVar30 + 0x13d1c);
    *(xunknown2 *)(param_2 + 0xb4) = *(xunknown2 *)(iVar30 + 0x13d1e);
    *(xunknown2 *)(param_2 + 0xb6) = *(xunknown2 *)(iVar30 + 0x13d20);
    *(char *)(param_2 + 0xde) = (char)*(xunknown2 *)(iVar30 + 0x13d22);
    *(char *)(param_2 + 0xdf) = (char)*(xunknown2 *)(iVar30 + 0x13d24);
    *(xunknown2 *)(param_2 + 0xe0) = *(xunknown2 *)(iVar30 + 0x13d26);
    *(xunknown2 *)(param_2 + 0xe2) = *(xunknown2 *)(iVar30 + 0x13d28);
    *(char *)(param_2 + 0xec) = (char)*(xunknown2 *)(iVar30 + 0x13d2a);
    *(char *)(param_2 + 0xed) = (char)*(xunknown2 *)(iVar30 + 0x13d2c);
    *(char *)(param_2 + 0xee) = (char)*(xunknown2 *)(iVar30 + 0x13d2e);
    *(xunknown2 *)(param_2 + 0xf0) = *(xunknown2 *)(iVar30 + 0x13d30);
    *(xunknown2 *)(param_2 + 0xf2) = *(xunknown2 *)(iVar30 + 0x13d32);
    *(xunknown2 *)(param_2 + 0xf4) = *(xunknown2 *)(iVar30 + 0x13d34);
    *(xunknown2 *)(param_2 + 0xf6) = *(xunknown2 *)(iVar30 + 0x13d36);
    *(xunknown2 *)(param_2 + 0xf8) = *(xunknown2 *)(iVar30 + 0x13d38);
    uVar2 = *(uint2 *)(iVar30 + 0x13d3a);
    uVar3 = *(uint2 *)(iVar30 + 0x13d3c);
    uVar4 = *(uint2 *)(iVar30 + 0x13d3e);
    *(xunknown2 *)(param_2 + 0x100) = *(xunknown2 *)(iVar30 + 0x13d40);
    *(xunknown2 *)(param_2 + 0x102) = *(xunknown2 *)(iVar30 + 0x13d42);
    *(xunknown2 *)(param_2 + 0x104) = *(xunknown2 *)(iVar30 + 0x13d44);
    *(xunknown2 *)(param_2 + 0x106) = *(xunknown2 *)(iVar30 + 0x13d46);
    *(xunknown2 *)(param_2 + 0x108) = *(xunknown2 *)(iVar30 + 0x13d48);
    uVar5 = *(uint2 *)(iVar30 + 0x13d4a);
    uVar6 = *(uint2 *)(iVar30 + 0x13d4c);
    uVar7 = *(uint2 *)(iVar30 + 0x13d4e);
    uVar8 = *(uint2 *)(iVar30 + 0x13d50);
    *(xunknown2 *)(param_2 + 0x112) = *(xunknown2 *)(iVar30 + 0x13d52);
    *(xunknown2 *)(param_2 + 0x114) = *(xunknown2 *)(iVar30 + 0x13d54);
    *(xunknown2 *)(param_2 + 0x116) = *(xunknown2 *)(iVar30 + 0x13d56);
    *(xunknown2 *)(param_2 + 0x118) = *(xunknown2 *)(iVar30 + 0x13d58);
    *(xunknown2 *)(param_2 + 0x11a) = *(xunknown2 *)(iVar30 + 0x13d5a);
    uVar9 = *(uint2 *)(iVar30 + 0x13d5c);
    uVar10 = *(uint2 *)(iVar30 + 0x13d5e);
    uVar11 = *(uint2 *)(iVar30 + 0x13d60);
    *(xunknown2 *)(param_2 + 0x122) = *(xunknown2 *)(iVar30 + 0x13d62);
    *(xunknown2 *)(param_2 + 0x124) = *(xunknown2 *)(iVar30 + 0x13d64);
    *(xunknown2 *)(param_2 + 0x126) = *(xunknown2 *)(iVar30 + 0x13d66);
    *(xunknown2 *)(param_2 + 0x128) = *(xunknown2 *)(iVar30 + 0x13d68);
    *(xunknown2 *)(param_2 + 0x12a) = *(xunknown2 *)(iVar30 + 0x13d6a);
    uVar12 = *(uint2 *)(iVar30 + 0x13d6c);
    uVar13 = *(uint2 *)(iVar30 + 0x13d6e);
    uVar14 = *(uint2 *)(iVar30 + 0x13d70);
    uVar15 = *(uint2 *)(iVar30 + 0x13d72);
    func_0x00011d2629b0(xRam000000011d2353a8,7,iVar28,&uStack_20);
    uVar1 = *(uint1 *)(param_2 + 0xde);
  }
  uStack_30 = (uint4)uVar13;
  uStack_34 = (uint4)uVar11;
  uStack_38 = (uint4)uVar9;
  uStack_3c = (uint4)uVar8;
  uStack_40 = (uint4)uVar6;
  uStack_44 = (uint4)uVar4;
  uStack_48 = (uint4)uVar2;
  uStack_4c = (uint4)uVar15;
  uStack_50 = (uint4)uVar12;
  uStack_5c = (uint4)uVar7;
  uStack_60 = (uint4)uVar5;
  uStack_64 = (uint4)uVar14;
  uStack_68 = (uint4)uVar10;
  uStack_74 = (uint4)uVar3;
  *(uint2 *)(param_2 + 0xfe) = uVar3;
  *(uint2 *)(param_2 + 0x10e) = uVar5;
  *(uint2 *)(param_2 + 0x110) = uVar7;
  *(uint2 *)(param_2 + 0x120) = uVar10;
  *(uint2 *)(param_2 + 0x130) = uVar12;
  *(uint2 *)(param_2 + 0x132) = uVar14;
  uVar22 = 0;
  *(char *)(param_2 + 0xae) =
       (char)((uint8)*puStack_10 * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)*puStack_18 + 0x40000000 >> 0x1f);
  *(int2 *)(param_2 + 0xb0) =
       (int2)((uint8)puStack_10[1] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[1] + 0x40000000 >> 0x1f);
  *(int2 *)(param_2 + 0xb2) =
       (int2)((uint8)puStack_10[2] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[2] + 0x40000000 >> 0x1f);
  uVar24 = (uint8)puStack_10[3] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[3] + 0x40000000 >> 0x1f;
  uVar25 = (uint4)uVar24 & 0xffff;
  *(int2 *)(param_2 + 0xca) = (int2)uVar24;
  uVar24 = (uint8)puStack_10[4] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[4] + 0x40000000 >> 0x1f;
  uVar23 = (uint4)uVar24 & 0xffff;
  *(int2 *)(param_2 + 0xcc) = (int2)uVar24;
  *(int2 *)(param_2 + 0xce) =
       (int2)((uint8)puStack_10[5] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[5] + 0x40000000 >> 0x1f);
  *(int2 *)(param_2 + 0xd0) =
       (int2)((uint8)puStack_10[6] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[6] + 0x40000000 >> 0x1f);
  uStack_58 = (uint4)((uint8)puStack_10[7] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[7] + 0x40000000
                     >> 0x1f) & 0xffff;
  uVar24 = (uint8)puStack_10[8] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[8] + 0x40000000 >> 0x1f;
  uVar26 = (uint4)uVar24 & 0xffff;
  *(int2 *)(param_2 + 0xd6) = (int2)uVar24;
  uVar24 = (uint8)puStack_10[9] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[9] + 0x40000000 >> 0x1f;
  uVar21 = (uint4)uVar24 & 0xffff;
  *(int2 *)(param_2 + 0xd8) = (int2)uVar24;
  *(int2 *)(param_2 + 0xda) =
       (int2)((uint8)puStack_10[10] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[10] + 0x40000000 >> 0x1f
             );
  *(int2 *)(param_2 + 0xdc) =
       (int2)((uint8)puStack_10[0xb] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[0xb] + 0x40000000 >>
             0x1f);
  uVar2 = puStack_18[0xc];
  uVar3 = puStack_10[0xc];
  *(char *)(param_2 + 0xe4) =
       (char)((uint8)puStack_10[0xd] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[0xd] + 0x40000000 >>
             0x1f);
  *(char *)(param_2 + 0xe5) =
       (char)((uint8)puStack_10[0xe] * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)puStack_18[0xe] + 0x40000000 >>
             0x1f);
  uVar20 = 1 << (uint8)(uVar1 & 0x1f) & 0xffff;
  if (7 < uVar20) {
    uVar20 = 7;
  }
  if (uVar25 != uVar23) {
    if (uVar26 == uVar21) {
      uVar22 = 0x7fffffff;
    }
    else {
      uVar23 = uVar23 - uVar25;
      iVar28 = uVar21 - uVar26;
      if (iVar28 < 1) {
        uVar24 = -(uint8)(-uVar23 >> 0x1f);
        uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uVar23 << 0x10;
        iVar30 = (int8)-iVar28;
        if ((int8)uVar24 < 0) {
          uVar22 = 0;
          if (iVar30 != 0) {
            uVar22 = (uint4)((int8)(uVar31 - (int8)(int4)((1U - iVar28 >> 1) - 1)) / iVar30);
          }
        }
        else {
          uVar22 = 0;
          if (iVar30 != 0) {
            uVar22 = (uint4)((int8)(((uint4)-iVar28 >> 1) + uVar31) / iVar30);
          }
        }
      }
      else {
        uVar24 = -(uint8)(uVar23 >> 0x1f) & 0xffff000000000000 | (uint8)uVar23 << 0x10;
        uVar31 = (uint8)iVar28;
        if ((int8)-(uint8)(uVar23 >> 0x1f) < 0) {
          uVar22 = 0;
          if (uVar31 != 0) {
            uVar22 = (uint4)((int8)(uVar24 - (int8)(int4)((iVar28 + 1U >> 1) - 1)) / (int8)uVar31);
          }
        }
        else {
          uVar22 = 0;
          if (uVar31 != 0) {
            uVar22 = (uint4)((uVar24 + (int8)(iVar28 >> 1)) / uVar31);
          }
        }
      }
    }
  }
  uVar23 = (7 - uVar20 & 0xffff) + uVar20;
  iVar28 = 1 << (uint8)(uVar23 & 0x1f);
  func_0x00011d3c1460(1);
  bVar18 = uVar23 != 0;
  func_0x00011d3c1460();
  uVar20 = 0x10 - uVar20;
  uVar23 = iVar28 + -1 << (uint8)(uVar20 & 0x1f);
  uStack_7c = -iVar28 << (uint8)(uVar20 & 0x1f);
  if (uVar22 == 0x7fffffff) {
    func_0x00011d3c1460(1);
code_r0x00011d234284:
    uVar21 = uVar22;
    if ((int4)uVar23 < (int4)uVar22) {
      uVar21 = uVar23;
    }
  }
  else {
    func_0x00011d3c1460((int4)uVar22 <= (int4)uVar23);
    uVar21 = uStack_7c;
    if ((int4)uStack_7c < (int4)uVar22) goto code_r0x00011d234284;
  }
  iVar28 = 1 << (uint8)((uVar20 & 0xff) - 1 & 0x1f);
  *(char *)(param_2 + 0xd2) = (char)((int4)(iVar28 + uVar21) >> (uVar20 & 0x1f));
  if ((uint4)*(uint2 *)(param_2 + 0xcc) == (uint4)*(uint2 *)(param_2 + 0xce)) {
    func_0x00011d3c1460();
    func_0x00011d3c1460(bVar18);
    func_0x00011d3c1460(~uVar23 >> 0x1f);
    uVar22 = 0;
code_r0x00011d234ef0:
    if ((int4)uVar23 < (int4)uVar22) {
      uVar22 = uVar23;
    }
code_r0x00011d234338:
    *(char *)(param_2 + 0xd3) = (char)((int4)(iVar28 + uVar22) >> (uVar20 & 0x1f));
    uVar5 = *(uint2 *)(param_2 + 0xce);
    uVar4 = *(uint2 *)(param_2 + 0xd0);
    if (uVar5 == uVar4) goto code_r0x00011d233c70;
code_r0x00011d234354:
    if ((uint4)*(uint2 *)(param_2 + 0xda) != (uint4)*(uint2 *)(param_2 + 0xdc)) {
      uVar22 = (uint4)uVar4 - (uint4)uVar5;
      iVar29 = (uint4)*(uint2 *)(param_2 + 0xdc) - (uint4)*(uint2 *)(param_2 + 0xda);
      if (iVar29 < 1) {
        uVar24 = -(uint8)(-uVar22 >> 0x1f);
        uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uVar22 << 0x10;
        iVar30 = (int8)-iVar29;
        if ((int8)uVar24 < 0) {
          uVar22 = 0;
          if (iVar30 != 0) {
            uVar22 = (uint4)((int8)(uVar31 - (int8)(int4)((1U - iVar29 >> 1) - 1)) / iVar30);
          }
        }
        else {
          uVar22 = 0;
          if (iVar30 != 0) {
            uVar22 = (uint4)((int8)(((uint4)-iVar29 >> 1) + uVar31) / iVar30);
          }
        }
      }
      else {
        uVar24 = -(uint8)(uVar22 >> 0x1f) & 0xffff000000000000 | (uint8)uVar22 << 0x10;
        uVar31 = (uint8)iVar29;
        if ((int8)-(uint8)(uVar22 >> 0x1f) < 0) {
          uVar22 = 0;
          if (uVar31 != 0) {
            uVar22 = (uint4)((int8)(uVar24 - (int8)(int4)((iVar29 + 1U >> 1) - 1)) / (int8)uVar31);
          }
        }
        else {
          uVar22 = 0;
          if (uVar31 != 0) {
            uVar22 = (uint4)((uVar24 + (int8)(iVar29 >> 1)) / uVar31);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(bVar18);
      if (uVar22 == 0x7fffffff) goto code_r0x00011d234444;
      func_0x00011d3c1460((int4)uVar22 <= (int4)uVar23);
      uVar21 = uStack_7c;
      if ((int4)uVar22 <= (int4)uStack_7c) goto code_r0x00011d23445c;
      goto code_r0x00011d233cc8;
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(bVar18);
code_r0x00011d234444:
    func_0x00011d3c1460(1);
    uVar21 = uVar23;
code_r0x00011d23445c:
    *(char *)(param_2 + 0xd4) = (char)((int4)(iVar28 + uVar21) >> (uVar20 & 0x1f));
    uVar4 = *(uint2 *)(param_2 + 0xd0);
    if (uVar4 != uStack_58) goto code_r0x00011d234478;
code_r0x00011d233cec:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(bVar18);
    func_0x00011d3c1460(~uVar23 >> 0x1f);
    uVar22 = 0;
code_r0x00011d233d34:
    if ((int4)uVar23 < (int4)uVar22) {
      uVar22 = uVar23;
    }
    uVar2 = *(uint2 *)(param_2 + 0x100);
    *(char *)(param_2 + 0xd5) = (char)((int4)(iVar28 + uVar22) >> (uVar20 & 0x1f));
    uVar3 = *(uint2 *)(param_2 + 0xf8);
    if (uVar2 == uVar3) goto code_r0x00011d233d60;
code_r0x00011d234598:
    if (uStack_48 == uStack_74) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d234674:
      func_0x00011d3c1460(1);
      xVar19 = 0xfff;
    }
    else {
      uVar20 = (uint4)uVar3 - (uint4)uVar2;
      iVar28 = uStack_74 - uStack_48;
      if (iVar28 < 1) {
        uVar24 = -(uint8)(-uVar20 >> 0x1f);
        uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar30 = (int8)-iVar28;
        if ((int8)uVar24 < 0) {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(uVar31 - (int8)(int4)((1U - iVar28 >> 1) - 1)) / iVar30);
          }
        }
        else {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(((uint4)-iVar28 >> 1) + uVar31) / iVar30);
          }
        }
      }
      else {
        uVar24 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar31 = (uint8)iVar28;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((int8)(uVar24 - (int8)(int4)((iVar28 + 1U >> 1) - 1)) / (int8)uVar31);
          }
        }
        else {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((uVar24 + (int8)(iVar28 >> 1)) / uVar31);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar29 == 0x7fffffff) goto code_r0x00011d234674;
      func_0x00011d3c1460(iVar29 < 0x3ffc01);
      xVar19 = 0xf000;
      if (-0x400000 < iVar29) {
        if (0x3ffc00 < iVar29) {
          iVar29 = 0x3ffc00;
        }
        xVar19 = (xunknown2)(((uint8)(iVar29 + 0x200) << 0x26) >> 0x30);
      }
    }
    *(xunknown2 *)(param_2 + 0xfa) = xVar19;
    uVar2 = *(uint2 *)(param_2 + 0xf8);
    uVar3 = *(uint2 *)(param_2 + 0x102);
    if (uVar2 != uVar3) goto code_r0x00011d2346a0;
code_r0x00011d233db8:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0xfc) = 0;
    uVar2 = *(uint2 *)(param_2 + 0x104);
    uVar3 = *(uint2 *)(param_2 + 0x106);
    if (uVar2 == uVar3) goto code_r0x00011d233e10;
code_r0x00011d2347a8:
    if (uStack_60 == uStack_40) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d234884:
      func_0x00011d3c1460(1);
      xVar19 = 0xff;
    }
    else {
      uVar20 = (uint4)uVar3 - (uint4)uVar2;
      iVar28 = uStack_40 - uStack_60;
      if (iVar28 < 1) {
        uVar24 = -(uint8)(-uVar20 >> 0x1f);
        uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar30 = (int8)-iVar28;
        if ((int8)uVar24 < 0) {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(uVar31 - (int8)(int4)((1U - iVar28 >> 1) - 1)) / iVar30);
          }
        }
        else {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(((uint4)-iVar28 >> 1) + uVar31) / iVar30);
          }
        }
      }
      else {
        uVar24 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar31 = (uint8)iVar28;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((int8)(uVar24 - (int8)(int4)((iVar28 + 1U >> 1) - 1)) / (int8)uVar31);
          }
        }
        else {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((uVar24 + (int8)(iVar28 >> 1)) / uVar31);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar29 == 0x7fffffff) goto code_r0x00011d234884;
      func_0x00011d3c1460(iVar29 < 0x1fe01);
      xVar19 = 0xff00;
      if (-0x20000 < iVar29) {
        if (0x1fe00 < iVar29) {
          iVar29 = 0x1fe00;
        }
        xVar19 = (xunknown2)(((uint8)(iVar29 + 0x100) << 0x27) >> 0x30);
      }
    }
    *(xunknown2 *)(param_2 + 0x10a) = xVar19;
    uVar2 = *(uint2 *)(param_2 + 0x106);
    uVar3 = *(uint2 *)(param_2 + 0x108);
    if (uVar2 != uVar3) goto code_r0x00011d2348b0;
code_r0x00011d233e68:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0x10c) = 0;
    uVar2 = *(uint2 *)(param_2 + 0x122);
    uVar3 = *(uint2 *)(param_2 + 0x11a);
    if (uVar2 == uVar3) goto code_r0x00011d233ec0;
code_r0x00011d2349b8:
    if (uStack_38 == uStack_68) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d234a94:
      func_0x00011d3c1460(1);
      xVar19 = 0xfff;
    }
    else {
      uVar20 = (uint4)uVar3 - (uint4)uVar2;
      iVar28 = uStack_68 - uStack_38;
      if (iVar28 < 1) {
        uVar24 = -(uint8)(-uVar20 >> 0x1f);
        uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar30 = (int8)-iVar28;
        if ((int8)uVar24 < 0) {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(uVar31 - (int8)(int4)((1U - iVar28 >> 1) - 1)) / iVar30);
          }
        }
        else {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(((uint4)-iVar28 >> 1) + uVar31) / iVar30);
          }
        }
      }
      else {
        uVar24 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar31 = (uint8)iVar28;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((int8)(uVar24 - (int8)(int4)((iVar28 + 1U >> 1) - 1)) / (int8)uVar31);
          }
        }
        else {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((uVar24 + (int8)(iVar28 >> 1)) / uVar31);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar29 == 0x7fffffff) goto code_r0x00011d234a94;
      func_0x00011d3c1460(iVar29 < 0x3ffc01);
      xVar19 = 0xf000;
      if (-0x400000 < iVar29) {
        if (0x3ffc00 < iVar29) {
          iVar29 = 0x3ffc00;
        }
        xVar19 = (xunknown2)(((uint8)(iVar29 + 0x200) << 0x26) >> 0x30);
      }
    }
    *(xunknown2 *)(param_2 + 0x11c) = xVar19;
    uVar2 = *(uint2 *)(param_2 + 0x11a);
    uVar3 = *(uint2 *)(param_2 + 0x124);
    if (uVar2 != uVar3) goto code_r0x00011d234ac0;
code_r0x00011d233f18:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0x11e) = 0;
    uVar2 = *(uint2 *)(param_2 + 0x126);
    uVar3 = *(uint2 *)(param_2 + 0x128);
    if (uVar2 == uVar3) goto code_r0x00011d233f70;
code_r0x00011d234bc8:
    if (uStack_50 == uStack_30) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d234ca4:
      func_0x00011d3c1460(1);
      xVar19 = 0xff;
    }
    else {
      uVar20 = (uint4)uVar3 - (uint4)uVar2;
      iVar28 = uStack_30 - uStack_50;
      if (iVar28 < 1) {
        uVar24 = -(uint8)(-uVar20 >> 0x1f);
        uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar30 = (int8)-iVar28;
        if ((int8)uVar24 < 0) {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(uVar31 - (int8)(int4)((1U - iVar28 >> 1) - 1)) / iVar30);
          }
        }
        else {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(((uint4)-iVar28 >> 1) + uVar31) / iVar30);
          }
        }
      }
      else {
        uVar24 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar31 = (uint8)iVar28;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((int8)(uVar24 - (int8)(int4)((iVar28 + 1U >> 1) - 1)) / (int8)uVar31);
          }
        }
        else {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((uVar24 + (int8)(iVar28 >> 1)) / uVar31);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar29 == 0x7fffffff) goto code_r0x00011d234ca4;
      func_0x00011d3c1460(iVar29 < 0x1fe01);
      xVar19 = 0xff00;
      if (-0x20000 < iVar29) {
        if (0x1fe00 < iVar29) {
          iVar29 = 0x1fe00;
        }
        xVar19 = (xunknown2)(((uint8)(iVar29 + 0x100) << 0x27) >> 0x30);
      }
    }
    *(xunknown2 *)(param_2 + 300) = xVar19;
    uVar2 = *(uint2 *)(param_2 + 0x128);
    uVar3 = *(uint2 *)(param_2 + 0x12a);
    if (uVar2 != uVar3) goto code_r0x00011d234cd0;
  }
  else {
    if ((uint4)*(uint2 *)(param_2 + 0xd8) == (uint4)*(uint2 *)(param_2 + 0xda)) {
      func_0x00011d3c1460();
      func_0x00011d3c1460(bVar18);
code_r0x00011d234320:
      func_0x00011d3c1460(1);
      uVar22 = uVar23;
      goto code_r0x00011d234338;
    }
    uVar22 = (uint4)*(uint2 *)(param_2 + 0xce) - (uint4)*(uint2 *)(param_2 + 0xcc);
    iVar29 = (uint4)*(uint2 *)(param_2 + 0xda) - (uint4)*(uint2 *)(param_2 + 0xd8);
    if (iVar29 < 1) {
      uVar24 = -(uint8)(-uVar22 >> 0x1f);
      uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uVar22 << 0x10;
      iVar30 = (int8)-iVar29;
      if ((int8)uVar24 < 0) {
        uVar22 = 0;
        if (iVar30 != 0) {
          uVar22 = (uint4)((int8)(uVar31 - (int8)(int4)((1U - iVar29 >> 1) - 1)) / iVar30);
        }
      }
      else {
        uVar22 = 0;
        if (iVar30 != 0) {
          uVar22 = (uint4)((int8)(((uint4)-iVar29 >> 1) + uVar31) / iVar30);
        }
      }
    }
    else {
      uVar24 = -(uint8)(uVar22 >> 0x1f) & 0xffff000000000000 | (uint8)uVar22 << 0x10;
      uVar31 = (uint8)iVar29;
      if ((int8)-(uint8)(uVar22 >> 0x1f) < 0) {
        uVar22 = 0;
        if (uVar31 != 0) {
          uVar22 = (uint4)((int8)(uVar24 - (int8)(int4)((iVar29 + 1U >> 1) - 1)) / (int8)uVar31);
        }
      }
      else {
        uVar22 = 0;
        if (uVar31 != 0) {
          uVar22 = (uint4)((uVar24 + (int8)(iVar29 >> 1)) / uVar31);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(bVar18);
    if (uVar22 == 0x7fffffff) goto code_r0x00011d234320;
    func_0x00011d3c1460((int4)uVar22 <= (int4)uVar23);
    if ((int4)uStack_7c < (int4)uVar22) goto code_r0x00011d234ef0;
    *(char *)(param_2 + 0xd3) = (char)((int4)(iVar28 + uStack_7c) >> (uVar20 & 0x1f));
    uVar5 = *(uint2 *)(param_2 + 0xce);
    uVar4 = *(uint2 *)(param_2 + 0xd0);
    if (uVar5 != uVar4) goto code_r0x00011d234354;
code_r0x00011d233c70:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(bVar18);
    func_0x00011d3c1460(~uVar23 >> 0x1f);
    uVar22 = 0;
code_r0x00011d233cc8:
    if ((int4)uVar23 < (int4)uVar22) {
      uVar22 = uVar23;
    }
    *(char *)(param_2 + 0xd4) = (char)((int4)(iVar28 + uVar22) >> (uVar20 & 0x1f));
    uVar4 = *(uint2 *)(param_2 + 0xd0);
    if (uVar4 == uStack_58) goto code_r0x00011d233cec;
code_r0x00011d234478:
    uVar22 = (uint4)((uint8)uVar3 * (uint8)uStack_1c + (uint8)uStack_20 * (uint8)uVar2 + 0x40000000 >> 0x1f) & 0xffff;
    if (*(uint2 *)(param_2 + 0xdc) != uVar22) {
      uStack_58 = uStack_58 - uVar4;
      iVar29 = uVar22 - *(uint2 *)(param_2 + 0xdc);
      if (iVar29 < 1) {
        uVar24 = -(uint8)(-uStack_58 >> 0x1f);
        uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uStack_58 << 0x10;
        iVar30 = (int8)-iVar29;
        if ((int8)uVar24 < 0) {
          uVar22 = 0;
          if (iVar30 != 0) {
            uVar22 = (uint4)((int8)(uVar31 - (int8)(int4)((1U - iVar29 >> 1) - 1)) / iVar30);
          }
        }
        else {
          uVar22 = 0;
          if (iVar30 != 0) {
            uVar22 = (uint4)((int8)(((uint4)-iVar29 >> 1) + uVar31) / iVar30);
          }
        }
      }
      else {
        uVar24 = -(uint8)(uStack_58 >> 0x1f) & 0xffff000000000000 | (uint8)uStack_58 << 0x10;
        uVar31 = (uint8)iVar29;
        if ((int8)-(uint8)(uStack_58 >> 0x1f) < 0) {
          uVar22 = 0;
          if (uVar31 != 0) {
            uVar22 = (uint4)((int8)(uVar24 - (int8)(int4)((iVar29 + 1U >> 1) - 1)) / (int8)uVar31);
          }
        }
        else {
          uVar22 = 0;
          if (uVar31 != 0) {
            uVar22 = (uint4)((uVar24 + (int8)(iVar29 >> 1)) / uVar31);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(bVar18);
      if (uVar22 == 0x7fffffff) goto code_r0x00011d234560;
      func_0x00011d3c1460((int4)uVar22 <= (int4)uVar23);
      if ((int4)uVar22 <= (int4)uStack_7c) goto code_r0x00011d234578;
      goto code_r0x00011d233d34;
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(bVar18);
code_r0x00011d234560:
    func_0x00011d3c1460(1);
    uStack_7c = uVar23;
code_r0x00011d234578:
    uVar2 = *(uint2 *)(param_2 + 0x100);
    *(char *)(param_2 + 0xd5) = (char)((int4)(iVar28 + uStack_7c) >> (uVar20 & 0x1f));
    uVar3 = *(uint2 *)(param_2 + 0xf8);
    if (uVar2 != uVar3) goto code_r0x00011d234598;
code_r0x00011d233d60:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0xfa) = 0;
    uVar2 = *(uint2 *)(param_2 + 0xf8);
    uVar3 = *(uint2 *)(param_2 + 0x102);
    if (uVar2 == uVar3) goto code_r0x00011d233db8;
code_r0x00011d2346a0:
    if (uStack_74 == uStack_44) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d23477c:
      func_0x00011d3c1460(1);
      xVar19 = 0xfff;
    }
    else {
      uVar20 = (uint4)uVar3 - (uint4)uVar2;
      iVar28 = uStack_44 - uStack_74;
      if (iVar28 < 1) {
        uVar24 = -(uint8)(-uVar20 >> 0x1f);
        uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar30 = (int8)-iVar28;
        if ((int8)uVar24 < 0) {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(uVar31 - (int8)(int4)((1U - iVar28 >> 1) - 1)) / iVar30);
          }
        }
        else {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(((uint4)-iVar28 >> 1) + uVar31) / iVar30);
          }
        }
      }
      else {
        uVar24 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar31 = (uint8)iVar28;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((int8)(uVar24 - (int8)(int4)((iVar28 + 1U >> 1) - 1)) / (int8)uVar31);
          }
        }
        else {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((uVar24 + (int8)(iVar28 >> 1)) / uVar31);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar29 == 0x7fffffff) goto code_r0x00011d23477c;
      func_0x00011d3c1460(iVar29 < 0x3ffc01);
      xVar19 = 0xf000;
      if (-0x400000 < iVar29) {
        if (0x3ffc00 < iVar29) {
          iVar29 = 0x3ffc00;
        }
        xVar19 = (xunknown2)(((uint8)(iVar29 + 0x200) << 0x26) >> 0x30);
      }
    }
    *(xunknown2 *)(param_2 + 0xfc) = xVar19;
    uVar2 = *(uint2 *)(param_2 + 0x104);
    uVar3 = *(uint2 *)(param_2 + 0x106);
    if (uVar2 != uVar3) goto code_r0x00011d2347a8;
code_r0x00011d233e10:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0x10a) = 0;
    uVar2 = *(uint2 *)(param_2 + 0x106);
    uVar3 = *(uint2 *)(param_2 + 0x108);
    if (uVar2 == uVar3) goto code_r0x00011d233e68;
code_r0x00011d2348b0:
    if (uStack_5c == uStack_3c) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d23498c:
      func_0x00011d3c1460(1);
      xVar19 = 0xff;
    }
    else {
      uVar20 = (uint4)uVar3 - (uint4)uVar2;
      iVar28 = uStack_3c - uStack_5c;
      if (iVar28 < 1) {
        uVar24 = -(uint8)(-uVar20 >> 0x1f);
        uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar30 = (int8)-iVar28;
        if ((int8)uVar24 < 0) {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(uVar31 - (int8)(int4)((1U - iVar28 >> 1) - 1)) / iVar30);
          }
        }
        else {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(((uint4)-iVar28 >> 1) + uVar31) / iVar30);
          }
        }
      }
      else {
        uVar24 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar31 = (uint8)iVar28;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((int8)(uVar24 - (int8)(int4)((iVar28 + 1U >> 1) - 1)) / (int8)uVar31);
          }
        }
        else {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((uVar24 + (int8)(iVar28 >> 1)) / uVar31);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar29 == 0x7fffffff) goto code_r0x00011d23498c;
      func_0x00011d3c1460(iVar29 < 0x1fe01);
      xVar19 = 0xff00;
      if (-0x20000 < iVar29) {
        if (0x1fe00 < iVar29) {
          iVar29 = 0x1fe00;
        }
        xVar19 = (xunknown2)(((uint8)(iVar29 + 0x100) << 0x27) >> 0x30);
      }
    }
    *(xunknown2 *)(param_2 + 0x10c) = xVar19;
    uVar2 = *(uint2 *)(param_2 + 0x122);
    uVar3 = *(uint2 *)(param_2 + 0x11a);
    if (uVar2 != uVar3) goto code_r0x00011d2349b8;
code_r0x00011d233ec0:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 0x11c) = 0;
    uVar2 = *(uint2 *)(param_2 + 0x11a);
    uVar3 = *(uint2 *)(param_2 + 0x124);
    if (uVar2 == uVar3) goto code_r0x00011d233f18;
code_r0x00011d234ac0:
    if (uStack_68 == uStack_34) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d234b9c:
      func_0x00011d3c1460(1);
      xVar19 = 0xfff;
    }
    else {
      uVar20 = (uint4)uVar3 - (uint4)uVar2;
      iVar28 = uStack_34 - uStack_68;
      if (iVar28 < 1) {
        uVar24 = -(uint8)(-uVar20 >> 0x1f);
        uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
        iVar30 = (int8)-iVar28;
        if ((int8)uVar24 < 0) {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(uVar31 - (int8)(int4)((1U - iVar28 >> 1) - 1)) / iVar30);
          }
        }
        else {
          iVar29 = 0;
          if (iVar30 != 0) {
            iVar29 = (int4)((int8)(((uint4)-iVar28 >> 1) + uVar31) / iVar30);
          }
        }
      }
      else {
        uVar24 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
        uVar31 = (uint8)iVar28;
        if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((int8)(uVar24 - (int8)(int4)((iVar28 + 1U >> 1) - 1)) / (int8)uVar31);
          }
        }
        else {
          iVar29 = 0;
          if (uVar31 != 0) {
            iVar29 = (int4)((uVar24 + (int8)(iVar28 >> 1)) / uVar31);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar29 == 0x7fffffff) goto code_r0x00011d234b9c;
      func_0x00011d3c1460(iVar29 < 0x3ffc01);
      xVar19 = 0xf000;
      if (-0x400000 < iVar29) {
        if (0x3ffc00 < iVar29) {
          iVar29 = 0x3ffc00;
        }
        xVar19 = (xunknown2)(((uint8)(iVar29 + 0x200) << 0x26) >> 0x30);
      }
    }
    *(xunknown2 *)(param_2 + 0x11e) = xVar19;
    uVar2 = *(uint2 *)(param_2 + 0x126);
    uVar3 = *(uint2 *)(param_2 + 0x128);
    if (uVar2 != uVar3) goto code_r0x00011d234bc8;
code_r0x00011d233f70:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(param_2 + 300) = 0;
    uVar2 = *(uint2 *)(param_2 + 0x128);
    uVar3 = *(uint2 *)(param_2 + 0x12a);
    if (uVar2 != uVar3) {
code_r0x00011d234cd0:
      if (uStack_64 == uStack_4c) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
      }
      else {
        uVar20 = (uint4)uVar3 - (uint4)uVar2;
        iVar28 = uStack_4c - uStack_64;
        if (iVar28 < 1) {
          uVar24 = -(uint8)(-uVar20 >> 0x1f);
          uVar31 = uVar24 & 0xffff000000000000 | (uint8)-uVar20 << 0x10;
          iVar30 = (int8)-iVar28;
          if ((int8)uVar24 < 0) {
            iVar29 = 0;
            if (iVar30 != 0) {
              iVar29 = (int4)((int8)(uVar31 - (int8)(int4)((1U - iVar28 >> 1) - 1)) / iVar30);
            }
          }
          else {
            iVar29 = 0;
            if (iVar30 != 0) {
              iVar29 = (int4)((int8)(((uint4)-iVar28 >> 1) + uVar31) / iVar30);
            }
          }
        }
        else {
          uVar24 = -(uint8)(uVar20 >> 0x1f) & 0xffff000000000000 | (uint8)uVar20 << 0x10;
          uVar31 = (uint8)iVar28;
          if ((int8)-(uint8)(uVar20 >> 0x1f) < 0) {
            iVar29 = 0;
            if (uVar31 != 0) {
              iVar29 = (int4)((int8)(uVar24 - (int8)(int4)((iVar28 + 1U >> 1) - 1)) / (int8)uVar31);
            }
          }
          else {
            iVar29 = 0;
            if (uVar31 != 0) {
              iVar29 = (int4)((uVar24 + (int8)(iVar28 >> 1)) / uVar31);
            }
          }
        }
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        if (iVar29 != 0x7fffffff) {
          func_0x00011d3c1460(iVar29 < 0x1fe01);
          xVar19 = 0xff00;
          if (-0x20000 < iVar29) {
            if (0x1fe00 < iVar29) {
              iVar29 = 0x1fe00;
            }
            xVar19 = (xunknown2)(((uint8)(iVar29 + 0x100) << 0x27) >> 0x30);
          }
          goto code_r0x00011d234dc4;
        }
      }
      func_0x00011d3c1460(1);
      xVar19 = 0xff;
      goto code_r0x00011d234dc4;
    }
  }
  func_0x00011d3c1460(1);
  func_0x00011d3c1460(1);
  func_0x00011d3c1460(1);
  xVar19 = 0;
code_r0x00011d234dc4:
  *(xunknown2 *)(param_2 + 0x12e) = xVar19;
  *(xunknown2 *)(param_2 + 0xb8) = 0x4d;
  *(xunknown2 *)(param_2 + 0xba) = 0x96;
  *(xunknown2 *)(param_2 + 0xbc) = 0x1d;
  *(xunknown2 *)(param_2 + 0xbe) = 0xffd5;
  *(xunknown2 *)(param_2 + 0xc0) = 0xffab;
  *(xunknown2 *)(param_2 + 0xc2) = 0x80;
  *(xunknown2 *)(param_2 + 0xc4) = 0x80;
  *(xunknown2 *)(param_2 + 0xc6) = 0xff95;
  *(xunknown2 *)(param_2 + 200) = 0xffeb;
  *(xunknown2 *)(param_2 + 0xe6) = 0x3fff;
  *(xunknown2 *)(param_2 + 0xe8) = 0x3fff;
  *(xunknown2 *)(param_2 + 0xea) = 0x3fff;
  *(xunknown4 *)(param_2 + 0x60) = *(xunknown4 *)(param_1 + 0xa74);
  *(xunknown8 *)(param_2 + 0x48) = xRam000000011d2353c0;
  *(xunknown4 *)(param_3 + 0x10) = 2;
  *(xunknown2 *)(param_2 + 0x28) = 0xfe00;
  *(xunknown1 *)(param_2 + 8) = 0xc;
  *(xunknown1 *)(param_2 + 0x2a) = 0;
  *(xunknown1 *)(param_2 + 0x2b) = 1;
  xVar17 = xRam000000011d2353c8;
  *(xunknown2 *)(param_2 + 0x3c) = 0xffeb;
  *(xunknown2 *)(param_2 + 0x3e) = 0;
  *(xunknown2 *)(param_2 + 0x40) = 0;
  *(xunknown8 *)(param_2 + 0x2c) = xVar17;
  *(xunknown8 *)(param_2 + 0x70) = 0;
  *(xunknown8 *)(param_2 + 0x34) = xRam000000011d2353d0;
  return;
}
