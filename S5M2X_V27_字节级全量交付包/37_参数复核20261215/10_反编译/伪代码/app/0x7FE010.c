
void F_7FE010(xunknown8 param_1,int8 param_2)

{
  uint1 uVar1;
  uint2 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  uint2 uVar6;
  uint2 uVar7;
  uint2 uVar8;
  int2 iVar9;
  int2 iVar10;
  xunknown8 xVar11;
  uint4 uVar12;
  bool bVar13;
  xunknown2 xVar14;
  uint4 uVar15;
  uint4 uVar16;
  uint4 uVar17;
  uint4 uVar18;
  uint8 uVar19;
  uint4 uVar20;
  uint4 uVar21;
  int8 unaff_x20;
  int4 iVar22;
  int4 iVar23;
  int8 iVar24;
  uint8 uVar25;
  int8 unaff_x26;
  uint4 uStack0000000000000064;
  xunknown2 xStack000000000000006c;
  int8 in_stack_00000070;
  uint4 uStack0000000000000078;
  xunknown2 xStack000000000000007c;
  uint4 uStack0000000000000080;
  xunknown2 xStack0000000000000084;
  uint4 uStack0000000000000088;
  uint4 uStack0000000000000090;
  uint4 uStack0000000000000094;
  uint4 uStack0000000000000098;
  uint4 uStack000000000000009c;
  uint4 uStack00000000000000a0;
  uint4 uStack00000000000000a4;
  uint4 uStack00000000000000a8;
  uint4 uStack00000000000000ac;
  uint4 uStack00000000000000b0;
  uint4 uStack00000000000000b4;
  xunknown8 xStack00000000000000c0;
  uint2 *in_stack_000000c8;
  uint2 *in_stack_000000d0;
  
  iVar24 = iRam000000011d235390;
  *(char *)(param_2 + 0x82) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x176b4);
  *(char *)(param_2 + 0x83) = (char)*(xunknown2 *)(iVar24 + 0x176b6);
  *(char *)(param_2 + 0x84) = (char)*(xunknown2 *)(iVar24 + 0x176b8);
  *(char *)(param_2 + 0x85) = (char)*(xunknown2 *)(iVar24 + 0x176ba);
  *(xunknown2 *)(param_2 + 0x86) = *(xunknown2 *)(iVar24 + 0x176bc);
  *(char *)(param_2 + 0x88) = (char)*(xunknown2 *)(iVar24 + 0x176be);
  *(xunknown2 *)(param_2 + 0x8a) = *(xunknown2 *)(iVar24 + 0x176c0);
  *(char *)(param_2 + 0x8c) = (char)*(xunknown2 *)(iVar24 + 0x176c2);
  *(xunknown2 *)(param_2 + 0x8e) = *(xunknown2 *)(iVar24 + 0x176c4);
  *(xunknown2 *)(param_2 + 0x90) = *(xunknown2 *)(iVar24 + 0x176c6);
  *(xunknown1 *)(in_stack_00000070 + 0xc) = 0;
  iVar24 = iRam000000011d235390;
  iVar9 = *(int2 *)(unaff_x26 + 0x1fa);
  if (*(char *)(unaff_x26 + 9) == '\0') {
    if (*(char *)(unaff_x26 + 10) == '\0') {
      iVar10 = iVar9 + -0x100;
      if (1 < (uint1)(*(char *)(unaff_x26 + 8) - 0xfU)) {
        iVar10 = iVar9;
      }
      goto code_r0x00011d2336b4;
    }
    iVar23 = (int4)(int2)(iVar9 + -0x1d6);
    uVar15 = *(uint4 *)(unaff_x26 + 0xa74);
    if ((uVar15 & 0xfffffff7) == 0) goto code_r0x00011d23409c;
code_r0x00011d2336c0:
    if (uVar15 - 1 < 5) {
      *(char *)(unaff_x20 + 0x92) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x13d74);
      *(char *)(unaff_x20 + 0x93) = (char)*(xunknown2 *)(iVar24 + 0x13d76);
      *(char *)(unaff_x20 + 0x94) = (char)*(xunknown2 *)(iVar24 + 0x13d78);
    }
    else {
      *(char *)(unaff_x20 + 0x92) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x13d00);
      *(char *)(unaff_x20 + 0x93) = (char)*(xunknown2 *)(iVar24 + 0x13d02);
      *(char *)(unaff_x20 + 0x94) = (char)*(xunknown2 *)(iVar24 + 0x13d04);
    }
    func_0x00011ca370a4(unaff_x20 + 0x96,xRam000000011d2353a0,0x14);
    iVar24 = iRam000000011d235390;
    *(xunknown2 *)(unaff_x20 + 0xaa) = *(xunknown2 *)(iRam000000011d235390 + 0x13d1a);
    *(xunknown2 *)(unaff_x20 + 0xac) = *(xunknown2 *)(iVar24 + 0x13d1c);
    *(xunknown2 *)(unaff_x20 + 0xb4) = *(xunknown2 *)(iVar24 + 0x13d1e);
    *(xunknown2 *)(unaff_x20 + 0xb6) = *(xunknown2 *)(iVar24 + 0x13d20);
    *(char *)(unaff_x20 + 0xde) = (char)*(xunknown2 *)(iVar24 + 0x13d22);
    *(char *)(unaff_x20 + 0xdf) = (char)*(xunknown2 *)(iVar24 + 0x13d24);
    *(xunknown2 *)(unaff_x20 + 0xe0) = *(xunknown2 *)(iVar24 + 0x13d26);
    *(xunknown2 *)(unaff_x20 + 0xe2) = *(xunknown2 *)(iVar24 + 0x13d28);
    *(char *)(unaff_x20 + 0xec) = (char)*(xunknown2 *)(iVar24 + 0x13d2a);
    *(char *)(unaff_x20 + 0xed) = (char)*(xunknown2 *)(iVar24 + 0x13d2c);
    *(char *)(unaff_x20 + 0xee) = (char)*(xunknown2 *)(iVar24 + 0x13d2e);
    *(xunknown2 *)(unaff_x20 + 0xf0) = *(xunknown2 *)(iVar24 + 0x13d30);
    *(xunknown2 *)(unaff_x20 + 0xf2) = *(xunknown2 *)(iVar24 + 0x13d32);
    *(xunknown2 *)(unaff_x20 + 0xf4) = *(xunknown2 *)(iVar24 + 0x13d34);
    *(xunknown2 *)(unaff_x20 + 0xf6) = *(xunknown2 *)(iVar24 + 0x13d36);
    *(xunknown2 *)(unaff_x20 + 0xf8) = *(xunknown2 *)(iVar24 + 0x13d38);
    uVar2 = *(uint2 *)(iVar24 + 0x13d3a);
    _xStack000000000000006c = (uint4)*(uint2 *)(iVar24 + 0x13d3c);
    uStack000000000000009c = (uint4)*(uint2 *)(iVar24 + 0x13d3e);
    *(xunknown2 *)(unaff_x20 + 0x100) = *(xunknown2 *)(iVar24 + 0x13d40);
    *(xunknown2 *)(unaff_x20 + 0x102) = *(xunknown2 *)(iVar24 + 0x13d42);
    *(xunknown2 *)(unaff_x20 + 0x104) = *(xunknown2 *)(iVar24 + 0x13d44);
    *(xunknown2 *)(unaff_x20 + 0x106) = *(xunknown2 *)(iVar24 + 0x13d46);
    *(xunknown2 *)(unaff_x20 + 0x108) = *(xunknown2 *)(iVar24 + 0x13d48);
    uVar3 = *(uint2 *)(iVar24 + 0x13d4a);
    uVar4 = *(uint2 *)(iVar24 + 0x13d4c);
    _xStack0000000000000084 = (uint4)*(uint2 *)(iVar24 + 0x13d4e);
    uStack00000000000000a4 = (uint4)*(uint2 *)(iVar24 + 0x13d50);
    *(xunknown2 *)(unaff_x20 + 0x112) = *(xunknown2 *)(iVar24 + 0x13d52);
    *(xunknown2 *)(unaff_x20 + 0x114) = *(xunknown2 *)(iVar24 + 0x13d54);
    *(xunknown2 *)(unaff_x20 + 0x116) = *(xunknown2 *)(iVar24 + 0x13d56);
    *(xunknown2 *)(unaff_x20 + 0x118) = *(xunknown2 *)(iVar24 + 0x13d58);
    *(xunknown2 *)(unaff_x20 + 0x11a) = *(xunknown2 *)(iVar24 + 0x13d5a);
    uVar5 = *(uint2 *)(iVar24 + 0x13d5c);
    uVar6 = *(uint2 *)(iVar24 + 0x13d5e);
    uStack00000000000000ac = (uint4)*(uint2 *)(iVar24 + 0x13d60);
    *(xunknown2 *)(unaff_x20 + 0x122) = *(xunknown2 *)(iVar24 + 0x13d62);
    *(xunknown2 *)(unaff_x20 + 0x124) = *(xunknown2 *)(iVar24 + 0x13d64);
    *(xunknown2 *)(unaff_x20 + 0x126) = *(xunknown2 *)(iVar24 + 0x13d66);
    *(xunknown2 *)(unaff_x20 + 0x128) = *(xunknown2 *)(iVar24 + 0x13d68);
    *(xunknown2 *)(unaff_x20 + 0x12a) = *(xunknown2 *)(iVar24 + 0x13d6a);
    uVar7 = *(uint2 *)(iVar24 + 0x13d6c);
    uVar8 = *(uint2 *)(iVar24 + 0x13d6e);
    _xStack000000000000007c = (uint4)*(uint2 *)(iVar24 + 0x13d70);
    uStack0000000000000094 = (uint4)*(uint2 *)(iVar24 + 0x13d72);
    func_0x00011d2629b0(xRam000000011d2353a8,7,iVar23,&xStack00000000000000c0);
    uVar1 = *(uint1 *)(unaff_x20 + 0xde);
  }
  else {
    iVar10 = iVar9 + -0x2ab;
code_r0x00011d2336b4:
    iVar23 = (int4)iVar10;
    uVar15 = *(uint4 *)(unaff_x26 + 0xa74);
    if ((uVar15 & 0xfffffff7) != 0) goto code_r0x00011d2336c0;
code_r0x00011d23409c:
    func_0x00011d2629b0(xRam000000011d235398,9,iVar23,&xStack00000000000000c0);
    iVar24 = iRam000000011d235390;
    if (*(char *)(unaff_x26 + 0xa71) == '\0') {
      *(char *)(unaff_x20 + 0x92) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x17800);
      *(char *)(unaff_x20 + 0x93) = (char)*(xunknown2 *)(iVar24 + 0x17802);
      *(char *)(unaff_x20 + 0x94) = (char)*(xunknown2 *)(iVar24 + 0x17804);
      *(char *)(unaff_x20 + 0xec) = (char)*(xunknown2 *)(iVar24 + 0x1782a);
      *(char *)(unaff_x20 + 0xed) = (char)*(xunknown2 *)(iVar24 + 0x1782c);
    }
    else {
      *(char *)(unaff_x20 + 0x92) = (char)*(xunknown2 *)(iRam000000011d235390 + 0x17874);
      *(char *)(unaff_x20 + 0x93) = (char)*(xunknown2 *)(iVar24 + 0x17876);
      *(char *)(unaff_x20 + 0x94) = (char)*(xunknown2 *)(iVar24 + 0x17878);
      *(char *)(unaff_x20 + 0xec) = (char)*(xunknown2 *)(iVar24 + 0x1787a);
      *(char *)(unaff_x20 + 0xed) = (char)*(xunknown2 *)(iVar24 + 0x1787c);
    }
    func_0x00011ca370a4(unaff_x20 + 0x96,xRam000000011d2353b0,0x14);
    iVar24 = iRam000000011d235390;
    *(xunknown2 *)(unaff_x20 + 0xaa) = *(xunknown2 *)(iRam000000011d235390 + 0x1781a);
    *(xunknown2 *)(unaff_x20 + 0xac) = *(xunknown2 *)(iVar24 + 0x1781c);
    *(xunknown2 *)(unaff_x20 + 0xb4) = *(xunknown2 *)(iVar24 + 0x1781e);
    *(xunknown2 *)(unaff_x20 + 0xb6) = *(xunknown2 *)(iVar24 + 0x17820);
    uVar1 = *(uint1 *)(iVar24 + 0x17822);
    *(uint1 *)(unaff_x20 + 0xde) = uVar1;
    *(char *)(unaff_x20 + 0xdf) = (char)*(xunknown2 *)(iVar24 + 0x17824);
    *(xunknown2 *)(unaff_x20 + 0xe0) = *(xunknown2 *)(iVar24 + 0x17826);
    *(xunknown2 *)(unaff_x20 + 0xe2) = *(xunknown2 *)(iVar24 + 0x17828);
    *(char *)(unaff_x20 + 0xee) = (char)*(xunknown2 *)(iVar24 + 0x1782e);
    *(xunknown2 *)(unaff_x20 + 0xf0) = *(xunknown2 *)(iVar24 + 0x17830);
    *(xunknown2 *)(unaff_x20 + 0xf2) = *(xunknown2 *)(iVar24 + 0x17832);
    *(xunknown2 *)(unaff_x20 + 0xf4) = *(xunknown2 *)(iVar24 + 0x17834);
    *(xunknown2 *)(unaff_x20 + 0xf6) = *(xunknown2 *)(iVar24 + 0x17836);
    *(xunknown2 *)(unaff_x20 + 0xf8) = *(xunknown2 *)(iVar24 + 0x17838);
    uVar2 = *(uint2 *)(iVar24 + 0x1783a);
    _xStack000000000000006c = (uint4)*(uint2 *)(iVar24 + 0x1783c);
    uStack000000000000009c = (uint4)*(uint2 *)(iVar24 + 0x1783e);
    *(xunknown2 *)(unaff_x20 + 0x100) = *(xunknown2 *)(iVar24 + 0x17840);
    *(xunknown2 *)(unaff_x20 + 0x102) = *(xunknown2 *)(iVar24 + 0x17842);
    *(xunknown2 *)(unaff_x20 + 0x104) = *(xunknown2 *)(iVar24 + 0x17844);
    *(xunknown2 *)(unaff_x20 + 0x106) = *(xunknown2 *)(iVar24 + 0x17846);
    *(xunknown2 *)(unaff_x20 + 0x108) = *(xunknown2 *)(iVar24 + 0x17848);
    uVar3 = *(uint2 *)(iVar24 + 0x1784a);
    uVar4 = *(uint2 *)(iVar24 + 0x1784c);
    _xStack0000000000000084 = (uint4)*(uint2 *)(iVar24 + 0x1784e);
    uStack00000000000000a4 = (uint4)*(uint2 *)(iVar24 + 0x17850);
    *(xunknown2 *)(unaff_x20 + 0x112) = *(xunknown2 *)(iVar24 + 0x17852);
    *(xunknown2 *)(unaff_x20 + 0x114) = *(xunknown2 *)(iVar24 + 0x17854);
    *(xunknown2 *)(unaff_x20 + 0x116) = *(xunknown2 *)(iVar24 + 0x17856);
    *(xunknown2 *)(unaff_x20 + 0x118) = *(xunknown2 *)(iVar24 + 0x17858);
    *(xunknown2 *)(unaff_x20 + 0x11a) = *(xunknown2 *)(iVar24 + 0x1785a);
    uVar5 = *(uint2 *)(iVar24 + 0x1785c);
    uVar6 = *(uint2 *)(iVar24 + 0x1785e);
    uStack00000000000000ac = (uint4)*(uint2 *)(iVar24 + 0x17860);
    *(xunknown2 *)(unaff_x20 + 0x122) = *(xunknown2 *)(iVar24 + 0x17862);
    *(xunknown2 *)(unaff_x20 + 0x124) = *(xunknown2 *)(iVar24 + 0x17864);
    *(xunknown2 *)(unaff_x20 + 0x126) = *(xunknown2 *)(iVar24 + 0x17866);
    *(xunknown2 *)(unaff_x20 + 0x128) = *(xunknown2 *)(iVar24 + 0x17868);
    *(xunknown2 *)(unaff_x20 + 0x12a) = *(xunknown2 *)(iVar24 + 0x1786a);
    uVar7 = *(uint2 *)(iVar24 + 0x1786c);
    uVar8 = *(uint2 *)(iVar24 + 0x1786e);
    _xStack000000000000007c = (uint4)*(uint2 *)(iVar24 + 0x17870);
    uStack0000000000000094 = (uint4)*(uint2 *)(iVar24 + 0x17872);
  }
  uVar12 = (uint4)xStack00000000000000c0;
  uStack00000000000000b0 = (uint4)uVar8;
  uStack00000000000000a8 = (uint4)uVar5;
  uStack00000000000000a0 = (uint4)uVar4;
  uStack0000000000000098 = (uint4)uVar2;
  uStack0000000000000090 = (uint4)uVar7;
  uStack0000000000000080 = (uint4)uVar3;
  uStack0000000000000078 = (uint4)uVar6;
  *(xunknown2 *)(unaff_x20 + 0xfe) = xStack000000000000006c;
  *(uint2 *)(unaff_x20 + 0x10e) = uVar3;
  *(xunknown2 *)(unaff_x20 + 0x110) = xStack0000000000000084;
  *(uint2 *)(unaff_x20 + 0x120) = uVar6;
  *(uint2 *)(unaff_x20 + 0x130) = uVar7;
  *(xunknown2 *)(unaff_x20 + 0x132) = xStack000000000000007c;
  uVar17 = 0;
  *(char *)(unaff_x20 + 0xae) =
       (char)((uint8)*in_stack_000000d0 * (uint8)xStack00000000000000c0._4_4_ +
              (uint8)(uint4)xStack00000000000000c0 * (uint8)*in_stack_000000c8 + 0x40000000 >> 0x1f);
  *(int2 *)(unaff_x20 + 0xb0) =
       (int2)((uint8)in_stack_000000d0[1] * (uint8)xStack00000000000000c0._4_4_ +
              (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[1] + 0x40000000 >> 0x1f);
  *(int2 *)(unaff_x20 + 0xb2) =
       (int2)((uint8)in_stack_000000d0[2] * (uint8)xStack00000000000000c0._4_4_ +
              (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[2] + 0x40000000 >> 0x1f);
  uVar19 = (uint8)in_stack_000000d0[3] * (uint8)xStack00000000000000c0._4_4_ +
           (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[3] + 0x40000000 >> 0x1f;
  uVar20 = (uint4)uVar19 & 0xffff;
  *(int2 *)(unaff_x20 + 0xca) = (int2)uVar19;
  uVar19 = (uint8)in_stack_000000d0[4] * (uint8)xStack00000000000000c0._4_4_ +
           (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[4] + 0x40000000 >> 0x1f;
  uVar18 = (uint4)uVar19 & 0xffff;
  *(int2 *)(unaff_x20 + 0xcc) = (int2)uVar19;
  *(int2 *)(unaff_x20 + 0xce) =
       (int2)((uint8)in_stack_000000d0[5] * (uint8)xStack00000000000000c0._4_4_ +
              (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[5] + 0x40000000 >> 0x1f);
  *(int2 *)(unaff_x20 + 0xd0) =
       (int2)((uint8)in_stack_000000d0[6] * (uint8)xStack00000000000000c0._4_4_ +
              (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[6] + 0x40000000 >> 0x1f);
  uStack0000000000000088 =
       (uint4)((uint8)in_stack_000000d0[7] * (uint8)xStack00000000000000c0._4_4_ +
               (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[7] + 0x40000000 >> 0x1f) & 0xffff;
  uVar19 = (uint8)in_stack_000000d0[8] * (uint8)xStack00000000000000c0._4_4_ +
           (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[8] + 0x40000000 >> 0x1f;
  uVar21 = (uint4)uVar19 & 0xffff;
  *(int2 *)(unaff_x20 + 0xd6) = (int2)uVar19;
  uVar19 = (uint8)in_stack_000000d0[9] * (uint8)xStack00000000000000c0._4_4_ +
           (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[9] + 0x40000000 >> 0x1f;
  uVar16 = (uint4)uVar19 & 0xffff;
  *(int2 *)(unaff_x20 + 0xd8) = (int2)uVar19;
  *(int2 *)(unaff_x20 + 0xda) =
       (int2)((uint8)in_stack_000000d0[10] * (uint8)xStack00000000000000c0._4_4_ +
              (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[10] + 0x40000000 >> 0x1f);
  *(int2 *)(unaff_x20 + 0xdc) =
       (int2)((uint8)in_stack_000000d0[0xb] * (uint8)xStack00000000000000c0._4_4_ +
              (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[0xb] + 0x40000000 >> 0x1f);
  uStack00000000000000b4 = (uint4)in_stack_000000c8[0xc];
  uVar2 = in_stack_000000d0[0xc];
  *(char *)(unaff_x20 + 0xe4) =
       (char)((uint8)in_stack_000000d0[0xd] * (uint8)xStack00000000000000c0._4_4_ +
              (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[0xd] + 0x40000000 >> 0x1f);
  *(char *)(unaff_x20 + 0xe5) =
       (char)((uint8)in_stack_000000d0[0xe] * (uint8)xStack00000000000000c0._4_4_ +
              (uint8)(uint4)xStack00000000000000c0 * (uint8)in_stack_000000c8[0xe] + 0x40000000 >> 0x1f);
  uVar15 = 1 << (uint8)(uVar1 & 0x1f) & 0xffff;
  if (7 < uVar15) {
    uVar15 = 7;
  }
  if (uVar20 != uVar18) {
    if (uVar21 == uVar16) {
      uVar17 = 0x7fffffff;
    }
    else {
      uVar18 = uVar18 - uVar20;
      iVar23 = uVar16 - uVar21;
      if (iVar23 < 1) {
        uVar19 = -(uint8)(-uVar18 >> 0x1f);
        uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uVar18 << 0x10;
        iVar24 = (int8)-iVar23;
        if ((int8)uVar19 < 0) {
          uVar17 = 0;
          if (iVar24 != 0) {
            uVar17 = (uint4)((int8)(uVar25 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar24);
          }
        }
        else {
          uVar17 = 0;
          if (iVar24 != 0) {
            uVar17 = (uint4)((int8)(((uint4)-iVar23 >> 1) + uVar25) / iVar24);
          }
        }
      }
      else {
        uVar19 = -(uint8)(uVar18 >> 0x1f) & 0xffff000000000000 | (uint8)uVar18 << 0x10;
        uVar25 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar18 >> 0x1f) < 0) {
          uVar17 = 0;
          if (uVar25 != 0) {
            uVar17 = (uint4)((int8)(uVar19 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar25);
          }
        }
        else {
          uVar17 = 0;
          if (uVar25 != 0) {
            uVar17 = (uint4)((uVar19 + (int8)(iVar23 >> 1)) / uVar25);
          }
        }
      }
    }
  }
  uVar18 = (7 - uVar15 & 0xffff) + uVar15;
  uStack0000000000000064 = 1 << (uint8)(uVar18 & 0x1f);
  func_0x00011d3c1460(1);
  bVar13 = uVar18 != 0;
  func_0x00011d3c1460();
  uVar15 = 0x10 - uVar15;
  uVar18 = uStack0000000000000064 + -1 << (uint8)(uVar15 & 0x1f);
  uStack0000000000000064 = -uStack0000000000000064 << (uint8)(uVar15 & 0x1f);
  if (uVar17 == 0x7fffffff) {
    func_0x00011d3c1460(1);
code_r0x00011d234284:
    uVar16 = uVar17;
    if ((int4)uVar18 < (int4)uVar17) {
      uVar16 = uVar18;
    }
  }
  else {
    func_0x00011d3c1460((int4)uVar17 <= (int4)uVar18);
    uVar16 = uStack0000000000000064;
    if ((int4)uStack0000000000000064 < (int4)uVar17) goto code_r0x00011d234284;
  }
  iVar23 = 1 << (uint8)((uVar15 & 0xff) - 1 & 0x1f);
  *(char *)(unaff_x20 + 0xd2) = (char)((int4)(iVar23 + uVar16) >> (uVar15 & 0x1f));
  if ((uint4)*(uint2 *)(unaff_x20 + 0xcc) == (uint4)*(uint2 *)(unaff_x20 + 0xce)) {
    func_0x00011d3c1460();
    func_0x00011d3c1460(bVar13);
    func_0x00011d3c1460(~uVar18 >> 0x1f);
    uVar17 = 0;
code_r0x00011d234ef0:
    if ((int4)uVar18 < (int4)uVar17) {
      uVar17 = uVar18;
    }
code_r0x00011d234338:
    *(char *)(unaff_x20 + 0xd3) = (char)((int4)(iVar23 + uVar17) >> (uVar15 & 0x1f));
    uVar3 = *(uint2 *)(unaff_x20 + 0xce);
    uVar4 = *(uint2 *)(unaff_x20 + 0xd0);
    if (uVar3 == uVar4) goto code_r0x00011d233c70;
code_r0x00011d234354:
    if ((uint4)*(uint2 *)(unaff_x20 + 0xda) != (uint4)*(uint2 *)(unaff_x20 + 0xdc)) {
      uVar17 = (uint4)uVar4 - (uint4)uVar3;
      iVar22 = (uint4)*(uint2 *)(unaff_x20 + 0xdc) - (uint4)*(uint2 *)(unaff_x20 + 0xda);
      if (iVar22 < 1) {
        uVar19 = -(uint8)(-uVar17 >> 0x1f);
        uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uVar17 << 0x10;
        iVar24 = (int8)-iVar22;
        if ((int8)uVar19 < 0) {
          uVar17 = 0;
          if (iVar24 != 0) {
            uVar17 = (uint4)((int8)(uVar25 - (int8)(int4)((1U - iVar22 >> 1) - 1)) / iVar24);
          }
        }
        else {
          uVar17 = 0;
          if (iVar24 != 0) {
            uVar17 = (uint4)((int8)(((uint4)-iVar22 >> 1) + uVar25) / iVar24);
          }
        }
      }
      else {
        uVar19 = -(uint8)(uVar17 >> 0x1f) & 0xffff000000000000 | (uint8)uVar17 << 0x10;
        uVar25 = (uint8)iVar22;
        if ((int8)-(uint8)(uVar17 >> 0x1f) < 0) {
          uVar17 = 0;
          if (uVar25 != 0) {
            uVar17 = (uint4)((int8)(uVar19 - (int8)(int4)((iVar22 + 1U >> 1) - 1)) / (int8)uVar25);
          }
        }
        else {
          uVar17 = 0;
          if (uVar25 != 0) {
            uVar17 = (uint4)((uVar19 + (int8)(iVar22 >> 1)) / uVar25);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(bVar13);
      if (uVar17 == 0x7fffffff) goto code_r0x00011d234444;
      func_0x00011d3c1460((int4)uVar17 <= (int4)uVar18);
      uVar16 = uStack0000000000000064;
      if ((int4)uVar17 <= (int4)uStack0000000000000064) goto code_r0x00011d23445c;
      goto code_r0x00011d233cc8;
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(bVar13);
code_r0x00011d234444:
    func_0x00011d3c1460(1);
    uVar16 = uVar18;
code_r0x00011d23445c:
    *(char *)(unaff_x20 + 0xd4) = (char)((int4)(iVar23 + uVar16) >> (uVar15 & 0x1f));
    uVar3 = *(uint2 *)(unaff_x20 + 0xd0);
    if (uVar3 != uStack0000000000000088) goto code_r0x00011d234478;
code_r0x00011d233cec:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(bVar13);
    func_0x00011d3c1460(~uVar18 >> 0x1f);
    uVar17 = 0;
code_r0x00011d233d34:
    uStack0000000000000064 = uVar17;
    if ((int4)uVar18 < (int4)uVar17) {
      uStack0000000000000064 = uVar18;
    }
    uVar2 = *(uint2 *)(unaff_x20 + 0x100);
    *(char *)(unaff_x20 + 0xd5) = (char)((int4)(iVar23 + uStack0000000000000064) >> (uVar15 & 0x1f));
    uVar3 = *(uint2 *)(unaff_x20 + 0xf8);
    if (uVar2 == uVar3) goto code_r0x00011d233d60;
code_r0x00011d234598:
    if (uStack0000000000000098 == _xStack000000000000006c) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d234674:
      func_0x00011d3c1460(1);
      xVar14 = 0xfff;
    }
    else {
      uVar15 = (uint4)uVar3 - (uint4)uVar2;
      iVar23 = _xStack000000000000006c - uStack0000000000000098;
      if (iVar23 < 1) {
        uVar19 = -(uint8)(-uVar15 >> 0x1f);
        uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uVar15 << 0x10;
        iVar24 = (int8)-iVar23;
        if ((int8)uVar19 < 0) {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(uVar25 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar24);
          }
        }
        else {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar25) / iVar24);
          }
        }
      }
      else {
        uVar19 = -(uint8)(uVar15 >> 0x1f) & 0xffff000000000000 | (uint8)uVar15 << 0x10;
        uVar25 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar15 >> 0x1f) < 0) {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((int8)(uVar19 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar25);
          }
        }
        else {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((uVar19 + (int8)(iVar23 >> 1)) / uVar25);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar22 == 0x7fffffff) goto code_r0x00011d234674;
      func_0x00011d3c1460(iVar22 < 0x3ffc01);
      xVar14 = 0xf000;
      if (-0x400000 < iVar22) {
        if (0x3ffc00 < iVar22) {
          iVar22 = 0x3ffc00;
        }
        xVar14 = (xunknown2)(((uint8)(iVar22 + 0x200) << 0x26) >> 0x30);
      }
    }
    *(xunknown2 *)(unaff_x20 + 0xfa) = xVar14;
    uVar2 = *(uint2 *)(unaff_x20 + 0xf8);
    uVar3 = *(uint2 *)(unaff_x20 + 0x102);
    if (uVar2 != uVar3) goto code_r0x00011d2346a0;
code_r0x00011d233db8:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(unaff_x20 + 0xfc) = 0;
    uVar2 = *(uint2 *)(unaff_x20 + 0x104);
    uVar3 = *(uint2 *)(unaff_x20 + 0x106);
    if (uVar2 == uVar3) goto code_r0x00011d233e10;
code_r0x00011d2347a8:
    if (uStack0000000000000080 == uStack00000000000000a0) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d234884:
      func_0x00011d3c1460(1);
      xVar14 = 0xff;
    }
    else {
      uVar15 = (uint4)uVar3 - (uint4)uVar2;
      iVar23 = uStack00000000000000a0 - uStack0000000000000080;
      if (iVar23 < 1) {
        uVar19 = -(uint8)(-uVar15 >> 0x1f);
        uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uVar15 << 0x10;
        iVar24 = (int8)-iVar23;
        if ((int8)uVar19 < 0) {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(uVar25 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar24);
          }
        }
        else {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar25) / iVar24);
          }
        }
      }
      else {
        uVar19 = -(uint8)(uVar15 >> 0x1f) & 0xffff000000000000 | (uint8)uVar15 << 0x10;
        uVar25 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar15 >> 0x1f) < 0) {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((int8)(uVar19 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar25);
          }
        }
        else {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((uVar19 + (int8)(iVar23 >> 1)) / uVar25);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar22 == 0x7fffffff) goto code_r0x00011d234884;
      func_0x00011d3c1460(iVar22 < 0x1fe01);
      xVar14 = 0xff00;
      if (-0x20000 < iVar22) {
        if (0x1fe00 < iVar22) {
          iVar22 = 0x1fe00;
        }
        xVar14 = (xunknown2)(((uint8)(iVar22 + 0x100) << 0x27) >> 0x30);
      }
    }
    *(xunknown2 *)(unaff_x20 + 0x10a) = xVar14;
    uVar2 = *(uint2 *)(unaff_x20 + 0x106);
    uVar3 = *(uint2 *)(unaff_x20 + 0x108);
    if (uVar2 != uVar3) goto code_r0x00011d2348b0;
code_r0x00011d233e68:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(unaff_x20 + 0x10c) = 0;
    uVar2 = *(uint2 *)(unaff_x20 + 0x122);
    uVar3 = *(uint2 *)(unaff_x20 + 0x11a);
    if (uVar2 == uVar3) goto code_r0x00011d233ec0;
code_r0x00011d2349b8:
    if (uStack00000000000000a8 == uStack0000000000000078) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d234a94:
      func_0x00011d3c1460(1);
      xVar14 = 0xfff;
    }
    else {
      uVar15 = (uint4)uVar3 - (uint4)uVar2;
      iVar23 = uStack0000000000000078 - uStack00000000000000a8;
      if (iVar23 < 1) {
        uVar19 = -(uint8)(-uVar15 >> 0x1f);
        uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uVar15 << 0x10;
        iVar24 = (int8)-iVar23;
        if ((int8)uVar19 < 0) {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(uVar25 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar24);
          }
        }
        else {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar25) / iVar24);
          }
        }
      }
      else {
        uVar19 = -(uint8)(uVar15 >> 0x1f) & 0xffff000000000000 | (uint8)uVar15 << 0x10;
        uVar25 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar15 >> 0x1f) < 0) {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((int8)(uVar19 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar25);
          }
        }
        else {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((uVar19 + (int8)(iVar23 >> 1)) / uVar25);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar22 == 0x7fffffff) goto code_r0x00011d234a94;
      func_0x00011d3c1460(iVar22 < 0x3ffc01);
      xVar14 = 0xf000;
      if (-0x400000 < iVar22) {
        if (0x3ffc00 < iVar22) {
          iVar22 = 0x3ffc00;
        }
        xVar14 = (xunknown2)(((uint8)(iVar22 + 0x200) << 0x26) >> 0x30);
      }
    }
    *(xunknown2 *)(unaff_x20 + 0x11c) = xVar14;
    uVar2 = *(uint2 *)(unaff_x20 + 0x11a);
    uVar3 = *(uint2 *)(unaff_x20 + 0x124);
    if (uVar2 != uVar3) goto code_r0x00011d234ac0;
code_r0x00011d233f18:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(unaff_x20 + 0x11e) = 0;
    uVar2 = *(uint2 *)(unaff_x20 + 0x126);
    uVar3 = *(uint2 *)(unaff_x20 + 0x128);
    if (uVar2 == uVar3) goto code_r0x00011d233f70;
code_r0x00011d234bc8:
    if (uStack0000000000000090 == uStack00000000000000b0) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d234ca4:
      func_0x00011d3c1460(1);
      xVar14 = 0xff;
    }
    else {
      uVar15 = (uint4)uVar3 - (uint4)uVar2;
      iVar23 = uStack00000000000000b0 - uStack0000000000000090;
      if (iVar23 < 1) {
        uVar19 = -(uint8)(-uVar15 >> 0x1f);
        uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uVar15 << 0x10;
        iVar24 = (int8)-iVar23;
        if ((int8)uVar19 < 0) {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(uVar25 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar24);
          }
        }
        else {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar25) / iVar24);
          }
        }
      }
      else {
        uVar19 = -(uint8)(uVar15 >> 0x1f) & 0xffff000000000000 | (uint8)uVar15 << 0x10;
        uVar25 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar15 >> 0x1f) < 0) {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((int8)(uVar19 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar25);
          }
        }
        else {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((uVar19 + (int8)(iVar23 >> 1)) / uVar25);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar22 == 0x7fffffff) goto code_r0x00011d234ca4;
      func_0x00011d3c1460(iVar22 < 0x1fe01);
      xVar14 = 0xff00;
      if (-0x20000 < iVar22) {
        if (0x1fe00 < iVar22) {
          iVar22 = 0x1fe00;
        }
        xVar14 = (xunknown2)(((uint8)(iVar22 + 0x100) << 0x27) >> 0x30);
      }
    }
    *(xunknown2 *)(unaff_x20 + 300) = xVar14;
    uVar2 = *(uint2 *)(unaff_x20 + 0x128);
    uVar3 = *(uint2 *)(unaff_x20 + 0x12a);
    if (uVar2 != uVar3) goto code_r0x00011d234cd0;
  }
  else {
    if ((uint4)*(uint2 *)(unaff_x20 + 0xd8) == (uint4)*(uint2 *)(unaff_x20 + 0xda)) {
      func_0x00011d3c1460();
      func_0x00011d3c1460(bVar13);
code_r0x00011d234320:
      func_0x00011d3c1460(1);
      uVar17 = uVar18;
      goto code_r0x00011d234338;
    }
    uVar17 = (uint4)*(uint2 *)(unaff_x20 + 0xce) - (uint4)*(uint2 *)(unaff_x20 + 0xcc);
    iVar22 = (uint4)*(uint2 *)(unaff_x20 + 0xda) - (uint4)*(uint2 *)(unaff_x20 + 0xd8);
    if (iVar22 < 1) {
      uVar19 = -(uint8)(-uVar17 >> 0x1f);
      uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uVar17 << 0x10;
      iVar24 = (int8)-iVar22;
      if ((int8)uVar19 < 0) {
        uVar17 = 0;
        if (iVar24 != 0) {
          uVar17 = (uint4)((int8)(uVar25 - (int8)(int4)((1U - iVar22 >> 1) - 1)) / iVar24);
        }
      }
      else {
        uVar17 = 0;
        if (iVar24 != 0) {
          uVar17 = (uint4)((int8)(((uint4)-iVar22 >> 1) + uVar25) / iVar24);
        }
      }
    }
    else {
      uVar19 = -(uint8)(uVar17 >> 0x1f) & 0xffff000000000000 | (uint8)uVar17 << 0x10;
      uVar25 = (uint8)iVar22;
      if ((int8)-(uint8)(uVar17 >> 0x1f) < 0) {
        uVar17 = 0;
        if (uVar25 != 0) {
          uVar17 = (uint4)((int8)(uVar19 - (int8)(int4)((iVar22 + 1U >> 1) - 1)) / (int8)uVar25);
        }
      }
      else {
        uVar17 = 0;
        if (uVar25 != 0) {
          uVar17 = (uint4)((uVar19 + (int8)(iVar22 >> 1)) / uVar25);
        }
      }
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(bVar13);
    if (uVar17 == 0x7fffffff) goto code_r0x00011d234320;
    func_0x00011d3c1460((int4)uVar17 <= (int4)uVar18);
    if ((int4)uStack0000000000000064 < (int4)uVar17) goto code_r0x00011d234ef0;
    *(char *)(unaff_x20 + 0xd3) = (char)((int4)(iVar23 + uStack0000000000000064) >> (uVar15 & 0x1f));
    uVar3 = *(uint2 *)(unaff_x20 + 0xce);
    uVar4 = *(uint2 *)(unaff_x20 + 0xd0);
    if (uVar3 != uVar4) goto code_r0x00011d234354;
code_r0x00011d233c70:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(bVar13);
    func_0x00011d3c1460(~uVar18 >> 0x1f);
    uVar17 = 0;
code_r0x00011d233cc8:
    if ((int4)uVar18 < (int4)uVar17) {
      uVar17 = uVar18;
    }
    *(char *)(unaff_x20 + 0xd4) = (char)((int4)(iVar23 + uVar17) >> (uVar15 & 0x1f));
    uVar3 = *(uint2 *)(unaff_x20 + 0xd0);
    if (uVar3 == uStack0000000000000088) goto code_r0x00011d233cec;
code_r0x00011d234478:
    uVar17 = (uint4)((uint8)uVar2 * (uint8)xStack00000000000000c0._4_4_ +
                     (uint8)uVar12 * (uint8)uStack00000000000000b4 + 0x40000000 >> 0x1f) & 0xffff;
    if (*(uint2 *)(unaff_x20 + 0xdc) != uVar17) {
      uStack0000000000000088 = uStack0000000000000088 - uVar3;
      iVar22 = uVar17 - *(uint2 *)(unaff_x20 + 0xdc);
      if (iVar22 < 1) {
        uVar19 = -(uint8)(-uStack0000000000000088 >> 0x1f);
        uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uStack0000000000000088 << 0x10;
        iVar24 = (int8)-iVar22;
        if ((int8)uVar19 < 0) {
          uVar17 = 0;
          if (iVar24 != 0) {
            uVar17 = (uint4)((int8)(uVar25 - (int8)(int4)((1U - iVar22 >> 1) - 1)) / iVar24);
          }
        }
        else {
          uVar17 = 0;
          if (iVar24 != 0) {
            uVar17 = (uint4)((int8)(((uint4)-iVar22 >> 1) + uVar25) / iVar24);
          }
        }
      }
      else {
        uVar19 = -(uint8)(uStack0000000000000088 >> 0x1f) & 0xffff000000000000 | (uint8)uStack0000000000000088 << 0x10
        ;
        uVar25 = (uint8)iVar22;
        if ((int8)-(uint8)(uStack0000000000000088 >> 0x1f) < 0) {
          uVar17 = 0;
          if (uVar25 != 0) {
            uVar17 = (uint4)((int8)(uVar19 - (int8)(int4)((iVar22 + 1U >> 1) - 1)) / (int8)uVar25);
          }
        }
        else {
          uVar17 = 0;
          if (uVar25 != 0) {
            uVar17 = (uint4)((uVar19 + (int8)(iVar22 >> 1)) / uVar25);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(bVar13);
      if (uVar17 == 0x7fffffff) goto code_r0x00011d234560;
      func_0x00011d3c1460((int4)uVar17 <= (int4)uVar18);
      if ((int4)uVar17 <= (int4)uStack0000000000000064) goto code_r0x00011d234578;
      goto code_r0x00011d233d34;
    }
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(bVar13);
code_r0x00011d234560:
    func_0x00011d3c1460(1);
    uStack0000000000000064 = uVar18;
code_r0x00011d234578:
    uVar2 = *(uint2 *)(unaff_x20 + 0x100);
    *(char *)(unaff_x20 + 0xd5) = (char)((int4)(iVar23 + uStack0000000000000064) >> (uVar15 & 0x1f));
    uVar3 = *(uint2 *)(unaff_x20 + 0xf8);
    if (uVar2 != uVar3) goto code_r0x00011d234598;
code_r0x00011d233d60:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(unaff_x20 + 0xfa) = 0;
    uVar2 = *(uint2 *)(unaff_x20 + 0xf8);
    uVar3 = *(uint2 *)(unaff_x20 + 0x102);
    if (uVar2 == uVar3) goto code_r0x00011d233db8;
code_r0x00011d2346a0:
    if (_xStack000000000000006c == uStack000000000000009c) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d23477c:
      func_0x00011d3c1460(1);
      xVar14 = 0xfff;
    }
    else {
      uVar15 = (uint4)uVar3 - (uint4)uVar2;
      iVar23 = uStack000000000000009c - _xStack000000000000006c;
      if (iVar23 < 1) {
        uVar19 = -(uint8)(-uVar15 >> 0x1f);
        uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uVar15 << 0x10;
        iVar24 = (int8)-iVar23;
        if ((int8)uVar19 < 0) {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(uVar25 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar24);
          }
        }
        else {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar25) / iVar24);
          }
        }
      }
      else {
        uVar19 = -(uint8)(uVar15 >> 0x1f) & 0xffff000000000000 | (uint8)uVar15 << 0x10;
        uVar25 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar15 >> 0x1f) < 0) {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((int8)(uVar19 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar25);
          }
        }
        else {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((uVar19 + (int8)(iVar23 >> 1)) / uVar25);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar22 == 0x7fffffff) goto code_r0x00011d23477c;
      func_0x00011d3c1460(iVar22 < 0x3ffc01);
      xVar14 = 0xf000;
      if (-0x400000 < iVar22) {
        if (0x3ffc00 < iVar22) {
          iVar22 = 0x3ffc00;
        }
        xVar14 = (xunknown2)(((uint8)(iVar22 + 0x200) << 0x26) >> 0x30);
      }
    }
    *(xunknown2 *)(unaff_x20 + 0xfc) = xVar14;
    uVar2 = *(uint2 *)(unaff_x20 + 0x104);
    uVar3 = *(uint2 *)(unaff_x20 + 0x106);
    if (uVar2 != uVar3) goto code_r0x00011d2347a8;
code_r0x00011d233e10:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(unaff_x20 + 0x10a) = 0;
    uVar2 = *(uint2 *)(unaff_x20 + 0x106);
    uVar3 = *(uint2 *)(unaff_x20 + 0x108);
    if (uVar2 == uVar3) goto code_r0x00011d233e68;
code_r0x00011d2348b0:
    if (_xStack0000000000000084 == uStack00000000000000a4) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d23498c:
      func_0x00011d3c1460(1);
      xVar14 = 0xff;
    }
    else {
      uVar15 = (uint4)uVar3 - (uint4)uVar2;
      iVar23 = uStack00000000000000a4 - _xStack0000000000000084;
      if (iVar23 < 1) {
        uVar19 = -(uint8)(-uVar15 >> 0x1f);
        uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uVar15 << 0x10;
        iVar24 = (int8)-iVar23;
        if ((int8)uVar19 < 0) {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(uVar25 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar24);
          }
        }
        else {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar25) / iVar24);
          }
        }
      }
      else {
        uVar19 = -(uint8)(uVar15 >> 0x1f) & 0xffff000000000000 | (uint8)uVar15 << 0x10;
        uVar25 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar15 >> 0x1f) < 0) {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((int8)(uVar19 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar25);
          }
        }
        else {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((uVar19 + (int8)(iVar23 >> 1)) / uVar25);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar22 == 0x7fffffff) goto code_r0x00011d23498c;
      func_0x00011d3c1460(iVar22 < 0x1fe01);
      xVar14 = 0xff00;
      if (-0x20000 < iVar22) {
        if (0x1fe00 < iVar22) {
          iVar22 = 0x1fe00;
        }
        xVar14 = (xunknown2)(((uint8)(iVar22 + 0x100) << 0x27) >> 0x30);
      }
    }
    *(xunknown2 *)(unaff_x20 + 0x10c) = xVar14;
    uVar2 = *(uint2 *)(unaff_x20 + 0x122);
    uVar3 = *(uint2 *)(unaff_x20 + 0x11a);
    if (uVar2 != uVar3) goto code_r0x00011d2349b8;
code_r0x00011d233ec0:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(unaff_x20 + 0x11c) = 0;
    uVar2 = *(uint2 *)(unaff_x20 + 0x11a);
    uVar3 = *(uint2 *)(unaff_x20 + 0x124);
    if (uVar2 == uVar3) goto code_r0x00011d233f18;
code_r0x00011d234ac0:
    if (uStack0000000000000078 == uStack00000000000000ac) {
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
code_r0x00011d234b9c:
      func_0x00011d3c1460(1);
      xVar14 = 0xfff;
    }
    else {
      uVar15 = (uint4)uVar3 - (uint4)uVar2;
      iVar23 = uStack00000000000000ac - uStack0000000000000078;
      if (iVar23 < 1) {
        uVar19 = -(uint8)(-uVar15 >> 0x1f);
        uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uVar15 << 0x10;
        iVar24 = (int8)-iVar23;
        if ((int8)uVar19 < 0) {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(uVar25 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar24);
          }
        }
        else {
          iVar22 = 0;
          if (iVar24 != 0) {
            iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar25) / iVar24);
          }
        }
      }
      else {
        uVar19 = -(uint8)(uVar15 >> 0x1f) & 0xffff000000000000 | (uint8)uVar15 << 0x10;
        uVar25 = (uint8)iVar23;
        if ((int8)-(uint8)(uVar15 >> 0x1f) < 0) {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((int8)(uVar19 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar25);
          }
        }
        else {
          iVar22 = 0;
          if (uVar25 != 0) {
            iVar22 = (int4)((uVar19 + (int8)(iVar23 >> 1)) / uVar25);
          }
        }
      }
      func_0x00011d3c1460(1);
      func_0x00011d3c1460(1);
      if (iVar22 == 0x7fffffff) goto code_r0x00011d234b9c;
      func_0x00011d3c1460(iVar22 < 0x3ffc01);
      xVar14 = 0xf000;
      if (-0x400000 < iVar22) {
        if (0x3ffc00 < iVar22) {
          iVar22 = 0x3ffc00;
        }
        xVar14 = (xunknown2)(((uint8)(iVar22 + 0x200) << 0x26) >> 0x30);
      }
    }
    *(xunknown2 *)(unaff_x20 + 0x11e) = xVar14;
    uVar2 = *(uint2 *)(unaff_x20 + 0x126);
    uVar3 = *(uint2 *)(unaff_x20 + 0x128);
    if (uVar2 != uVar3) goto code_r0x00011d234bc8;
code_r0x00011d233f70:
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    func_0x00011d3c1460(1);
    *(xunknown2 *)(unaff_x20 + 300) = 0;
    uVar2 = *(uint2 *)(unaff_x20 + 0x128);
    uVar3 = *(uint2 *)(unaff_x20 + 0x12a);
    if (uVar2 != uVar3) {
code_r0x00011d234cd0:
      if (_xStack000000000000007c == uStack0000000000000094) {
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
      }
      else {
        uVar15 = (uint4)uVar3 - (uint4)uVar2;
        iVar23 = uStack0000000000000094 - _xStack000000000000007c;
        if (iVar23 < 1) {
          uVar19 = -(uint8)(-uVar15 >> 0x1f);
          uVar25 = uVar19 & 0xffff000000000000 | (uint8)-uVar15 << 0x10;
          iVar24 = (int8)-iVar23;
          if ((int8)uVar19 < 0) {
            iVar22 = 0;
            if (iVar24 != 0) {
              iVar22 = (int4)((int8)(uVar25 - (int8)(int4)((1U - iVar23 >> 1) - 1)) / iVar24);
            }
          }
          else {
            iVar22 = 0;
            if (iVar24 != 0) {
              iVar22 = (int4)((int8)(((uint4)-iVar23 >> 1) + uVar25) / iVar24);
            }
          }
        }
        else {
          uVar19 = -(uint8)(uVar15 >> 0x1f) & 0xffff000000000000 | (uint8)uVar15 << 0x10;
          uVar25 = (uint8)iVar23;
          if ((int8)-(uint8)(uVar15 >> 0x1f) < 0) {
            iVar22 = 0;
            if (uVar25 != 0) {
              iVar22 = (int4)((int8)(uVar19 - (int8)(int4)((iVar23 + 1U >> 1) - 1)) / (int8)uVar25);
            }
          }
          else {
            iVar22 = 0;
            if (uVar25 != 0) {
              iVar22 = (int4)((uVar19 + (int8)(iVar23 >> 1)) / uVar25);
            }
          }
        }
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        if (iVar22 != 0x7fffffff) {
          func_0x00011d3c1460(iVar22 < 0x1fe01);
          xVar14 = 0xff00;
          if (-0x20000 < iVar22) {
            if (0x1fe00 < iVar22) {
              iVar22 = 0x1fe00;
            }
            xVar14 = (xunknown2)(((uint8)(iVar22 + 0x100) << 0x27) >> 0x30);
          }
          goto code_r0x00011d234dc4;
        }
      }
      func_0x00011d3c1460(1);
      xVar14 = 0xff;
      goto code_r0x00011d234dc4;
    }
  }
  func_0x00011d3c1460(1);
  func_0x00011d3c1460(1);
  func_0x00011d3c1460(1);
  xVar14 = 0;
code_r0x00011d234dc4:
  *(xunknown2 *)(unaff_x20 + 0x12e) = xVar14;
  *(xunknown2 *)(unaff_x20 + 0xb8) = 0x4d;
  *(xunknown2 *)(unaff_x20 + 0xba) = 0x96;
  *(xunknown2 *)(unaff_x20 + 0xbc) = 0x1d;
  *(xunknown2 *)(unaff_x20 + 0xbe) = 0xffd5;
  *(xunknown2 *)(unaff_x20 + 0xc0) = 0xffab;
  *(xunknown2 *)(unaff_x20 + 0xc2) = 0x80;
  *(xunknown2 *)(unaff_x20 + 0xc4) = 0x80;
  *(xunknown2 *)(unaff_x20 + 0xc6) = 0xff95;
  *(xunknown2 *)(unaff_x20 + 200) = 0xffeb;
  *(xunknown2 *)(unaff_x20 + 0xe6) = 0x3fff;
  *(xunknown2 *)(unaff_x20 + 0xe8) = 0x3fff;
  *(xunknown2 *)(unaff_x20 + 0xea) = 0x3fff;
  *(xunknown4 *)(unaff_x20 + 0x60) = *(xunknown4 *)(unaff_x26 + 0xa74);
  *(xunknown8 *)(unaff_x20 + 0x48) = xRam000000011d2353c0;
  *(xunknown4 *)(in_stack_00000070 + 0x10) = 2;
  *(xunknown2 *)(unaff_x20 + 0x28) = 0xfe00;
  *(xunknown1 *)(unaff_x20 + 8) = 0xc;
  *(xunknown1 *)(unaff_x20 + 0x2a) = 0;
  *(xunknown1 *)(unaff_x20 + 0x2b) = 1;
  xVar11 = xRam000000011d2353c8;
  *(xunknown2 *)(unaff_x20 + 0x3c) = 0xffeb;
  *(xunknown2 *)(unaff_x20 + 0x3e) = 0;
  *(xunknown2 *)(unaff_x20 + 0x40) = 0;
  *(xunknown8 *)(unaff_x20 + 0x2c) = xVar11;
  *(xunknown8 *)(unaff_x20 + 0x70) = 0;
  *(xunknown8 *)(unaff_x20 + 0x34) = xRam000000011d2353d0;
  return;
}
