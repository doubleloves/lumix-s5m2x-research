
void F_802920(int8 param_1,xunknown8 param_2,xunknown8 param_3)

{
  uint8 uVar1;
  xunknown2 xVar2;
  xunknown2 xVar3;
  int4 iVar4;
  uint8 uVar5;
  xunknown2 *pxVar6;
  uint2 *puVar7;
  int8 iVar8;
  uint2 *puVar9;
  int8 unaff_x19;
  int8 unaff_x20;
  int8 unaff_x22;
  uint8 in_stack_00000040;
  uint2 *in_stack_00000048;
  uint2 *in_stack_00000050;
  uint8 in_stack_00000060;
  uint2 *in_stack_00000068;
  uint2 *in_stack_00000070;
  xunknown1 xStack0000000000000080;
  
  *(uint4 *)(unaff_x19 + 0x180) = (uint4)*(uint2 *)(param_1 + 0xc1e);
  func_0x00011d2629b0(xRam000000011d238c70,7,param_3,&xStack0000000000000080);
  func_0x00011d235800(xRam000000011d238c78,&xStack0000000000000080);
  if (*(char *)(unaff_x22 + 9) == '\0') {
    if ((*(int4 *)(unaff_x22 + 0xa74) - 1U < 5) && (*(char *)(unaff_x22 + 10) == '\0')) {
      *(xunknown2 *)(unaff_x19 + 0x228) = *(xunknown2 *)(*(int8 *)(unaff_x20 + 0xba0) + 0x13de6);
    }
    else {
      *(xunknown2 *)(unaff_x19 + 0x228) = *(xunknown2 *)(*(int8 *)(unaff_x20 + 0xba0) + 0x13d80);
    }
  }
  else {
    *(xunknown2 *)(unaff_x19 + 0x228) = *(xunknown2 *)(*(int8 *)(unaff_x20 + 0xba0) + 0x13de4);
  }
  iVar8 = *(int8 *)(unaff_x20 + 0xba0);
  *(xunknown2 *)(unaff_x19 + 0x22a) = *(xunknown2 *)(iVar8 + 0x13d82);
  *(xunknown2 *)(unaff_x19 + 0x22c) = *(xunknown2 *)(iVar8 + 0x13d84);
  *(xunknown2 *)(unaff_x19 + 0x22e) = *(xunknown2 *)(iVar8 + 0x13d86);
  *(xunknown2 *)(unaff_x19 + 0x230) = *(xunknown2 *)(iVar8 + 0x13d88);
  *(xunknown2 *)(unaff_x19 + 0x232) = *(xunknown2 *)(iVar8 + 0x13d8a);
  *(xunknown2 *)(unaff_x19 + 0x234) = *(xunknown2 *)(iVar8 + 0x13d8c);
  *(xunknown2 *)(unaff_x19 + 0x236) = *(xunknown2 *)(iVar8 + 0x13d8e);
  *(char *)(unaff_x19 + 0x238) = (char)*(xunknown2 *)(iVar8 + 0x13d90);
  *(char *)(unaff_x19 + 0x239) = (char)*(xunknown2 *)(iVar8 + 0x13d92);
  *(char *)(unaff_x19 + 0x23a) = (char)*(xunknown2 *)(iVar8 + 0x13d94);
  *(char *)(unaff_x19 + 0x23b) = (char)*(xunknown2 *)(iVar8 + 0x13d96);
  *(char *)(unaff_x19 + 0x23c) = (char)*(xunknown2 *)(iVar8 + 0x13d98);
  *(char *)(unaff_x19 + 0x23d) = (char)*(xunknown2 *)(iVar8 + 0x13d9a);
  *(char *)(unaff_x19 + 0x23e) = (char)*(xunknown2 *)(iVar8 + 0x13d9c);
  *(char *)(unaff_x19 + 0x23f) = (char)*(xunknown2 *)(iVar8 + 0x13d9e);
  xVar2 = *(xunknown2 *)(iVar8 + 0x13da0);
  *(xunknown2 *)(unaff_x19 + 0x246) = *(xunknown2 *)(iVar8 + 0x13da2);
  *(xunknown2 *)(unaff_x19 + 0x248) = *(xunknown2 *)(iVar8 + 0x13da4);
  *(xunknown2 *)(unaff_x19 + 0x24a) = *(xunknown2 *)(iVar8 + 0x13da6);
  *(xunknown2 *)(unaff_x19 + 0x24c) = *(xunknown2 *)(iVar8 + 0x13da8);
  *(xunknown2 *)(unaff_x19 + 0x24e) = *(xunknown2 *)(iVar8 + 0x13daa);
  *(xunknown2 *)(unaff_x19 + 0x250) = *(xunknown2 *)(iVar8 + 0x13dac);
  *(xunknown2 *)(unaff_x19 + 0x252) = *(xunknown2 *)(iVar8 + 0x13dae);
  *(xunknown2 *)(unaff_x19 + 0x254) = *(xunknown2 *)(iVar8 + 0x13db0);
  *(xunknown2 *)(unaff_x19 + 0x256) = *(xunknown2 *)(iVar8 + 0x13db2);
  *(xunknown2 *)(unaff_x19 + 600) = *(xunknown2 *)(iVar8 + 0x13db4);
  *(char *)(unaff_x19 + 0x25a) = (char)*(xunknown2 *)(iVar8 + 0x13db6);
  *(char *)(unaff_x19 + 0x25b) = (char)*(xunknown2 *)(iVar8 + 0x13db8);
  *(char *)(unaff_x19 + 0x25c) = (char)*(xunknown2 *)(iVar8 + 0x13dba);
  *(char *)(unaff_x19 + 0x25d) = (char)*(xunknown2 *)(iVar8 + 0x13dbc);
  *(char *)(unaff_x19 + 0x25e) = (char)*(xunknown2 *)(iVar8 + 0x13dbe);
  *(char *)(unaff_x19 + 0x25f) = (char)*(xunknown2 *)(iVar8 + 0x13dc0);
  *(xunknown2 *)(unaff_x19 + 0x260) = *(xunknown2 *)(iVar8 + 0x13dc2);
  *(xunknown2 *)(unaff_x19 + 0x262) = *(xunknown2 *)(iVar8 + 0x13dc4);
  *(xunknown2 *)(unaff_x19 + 0x264) = *(xunknown2 *)(iVar8 + 0x13dc6);
  *(xunknown2 *)(unaff_x19 + 0x266) = *(xunknown2 *)(iVar8 + 0x13dc8);
  *(xunknown2 *)(unaff_x19 + 0x268) = *(xunknown2 *)(iVar8 + 0x13dca);
  *(xunknown2 *)(unaff_x19 + 0x26a) = *(xunknown2 *)(iVar8 + 0x13dcc);
  xVar3 = *(xunknown2 *)(iVar8 + 0x13dce);
  *(xunknown2 *)(unaff_x19 + 0x272) = *(xunknown2 *)(iVar8 + 0x13dd0);
  *(xunknown2 *)(unaff_x19 + 0x274) = *(xunknown2 *)(iVar8 + 0x13dd2);
  *(xunknown2 *)(unaff_x19 + 0x276) = *(xunknown2 *)(iVar8 + 0x13dd4);
  *(xunknown2 *)(unaff_x19 + 0x278) = *(xunknown2 *)(iVar8 + 0x13dd6);
  *(xunknown2 *)(unaff_x19 + 0x27a) = *(xunknown2 *)(iVar8 + 0x13dd8);
  *(xunknown2 *)(unaff_x19 + 0x27c) = *(xunknown2 *)(iVar8 + 0x13dda);
  *(xunknown2 *)(unaff_x19 + 0x27e) = *(xunknown2 *)(iVar8 + 0x13ddc);
  *(xunknown2 *)(unaff_x19 + 0x280) = *(xunknown2 *)(iVar8 + 0x13dde);
  *(xunknown2 *)(unaff_x19 + 0x282) = *(xunknown2 *)(iVar8 + 0x13de0);
  *(xunknown2 *)(unaff_x19 + 0x284) = *(xunknown2 *)(iVar8 + 0x13de2);
  func_0x00011d235c00(unaff_x19 + 0x228,xVar2,xVar3);
  if (in_stack_00000048 == (uint2 *)0x0) {
    pxVar6 = (xunknown2 *)(unaff_x19 + 0xf8);
    uVar5 = in_stack_00000060 & 0xffffffff;
    uVar1 = (uint8)in_stack_00000060._4_4_;
    puVar7 = in_stack_00000068;
    puVar9 = in_stack_00000070;
    do {
      xVar2 = (xunknown2)(*puVar9 * uVar1 + uVar5 * *puVar7 + 0x40000000 >> 0x1f);
      *pxVar6 = xVar2;
      pxVar6[4] = xVar2;
      xVar2 = (xunknown2)(puVar9[4] * uVar1 + uVar5 * puVar7[4] + 0x40000000 >> 0x1f);
      pxVar6[8] = xVar2;
      pxVar6[0xc] = xVar2;
      xVar2 = (xunknown2)(puVar9[0x1f] * uVar1 + uVar5 * puVar7[0x1f] + 0x40000000 >> 0x1f);
      pxVar6[0x1c] = xVar2;
      pxVar6[0x20] = xVar2;
      xVar2 = (xunknown2)(puVar9[0x23] * uVar1 + uVar5 * puVar7[0x23] + 0x40000000 >> 0x1f);
      pxVar6[0x24] = xVar2;
      pxVar6[0x28] = xVar2;
      puVar7 = puVar7 + 1;
      puVar9 = puVar9 + 1;
      pxVar6 = pxVar6 + 1;
    } while (in_stack_00000068 + 4 != puVar7);
    *(int2 *)(unaff_x19 + 0x118) =
         (int2)(in_stack_00000070[8] * uVar1 + uVar5 * in_stack_00000068[8] + 0x40000000 >> 0x1f);
    *(int2 *)(unaff_x19 + 0x11a) =
         (int2)(in_stack_00000070[9] * uVar1 + uVar5 * in_stack_00000068[9] + 0x40000000 >> 0x1f);
    *(int2 *)(unaff_x19 + 0x150) =
         (int2)(in_stack_00000070[0x27] * uVar1 + uVar5 * in_stack_00000068[0x27] + 0x40000000 >> 0x1f);
    *(int2 *)(unaff_x19 + 0x152) =
         (int2)(in_stack_00000070[0x28] * uVar1 + uVar5 * in_stack_00000068[0x28] + 0x40000000 >> 0x1f);
  }
  else {
    pxVar6 = (xunknown2 *)(unaff_x19 + 0xf8);
    puVar7 = in_stack_00000048;
    puVar9 = in_stack_00000050;
    do {
      xVar2 = (xunknown2)
              ((uint8)*puVar9 * (uint8)in_stack_00000040._4_4_ + (in_stack_00000040 & 0xffffffff) * (uint8)*puVar7 +
               0x40000000 >> 0x1f);
      *pxVar6 = xVar2;
      pxVar6[4] = xVar2;
      xVar2 = (xunknown2)
              ((uint8)puVar9[4] * (uint8)in_stack_00000040._4_4_ + (in_stack_00000040 & 0xffffffff) * (uint8)puVar7[4]
               + 0x40000000 >> 0x1f);
      pxVar6[8] = xVar2;
      pxVar6[0xc] = xVar2;
      xVar2 = (xunknown2)
              ((uint8)puVar9[10] * (uint8)in_stack_00000040._4_4_ +
               (in_stack_00000040 & 0xffffffff) * (uint8)puVar7[10] + 0x40000000 >> 0x1f);
      pxVar6[0x1c] = xVar2;
      pxVar6[0x20] = xVar2;
      xVar2 = (xunknown2)
              ((uint8)puVar9[0xe] * (uint8)in_stack_00000040._4_4_ +
               (in_stack_00000040 & 0xffffffff) * (uint8)puVar7[0xe] + 0x40000000 >> 0x1f);
      pxVar6[0x24] = xVar2;
      pxVar6[0x28] = xVar2;
      puVar7 = puVar7 + 1;
      puVar9 = puVar9 + 1;
      pxVar6 = pxVar6 + 1;
    } while (puVar7 != in_stack_00000048 + 4);
    *(int2 *)(unaff_x19 + 0x118) =
         (int2)((uint8)in_stack_00000050[8] * (uint8)in_stack_00000040._4_4_ +
                (in_stack_00000040 & 0xffffffff) * (uint8)in_stack_00000048[8] + 0x40000000 >> 0x1f);
    *(int2 *)(unaff_x19 + 0x11a) =
         (int2)((uint8)in_stack_00000050[9] * (uint8)in_stack_00000040._4_4_ +
                (in_stack_00000040 & 0xffffffff) * (uint8)in_stack_00000048[9] + 0x40000000 >> 0x1f);
    *(int2 *)(unaff_x19 + 0x150) =
         (int2)((uint8)in_stack_00000050[0x12] * (uint8)in_stack_00000040._4_4_ +
                (in_stack_00000040 & 0xffffffff) * (uint8)in_stack_00000048[0x12] + 0x40000000 >> 0x1f);
    *(int2 *)(unaff_x19 + 0x152) =
         (int2)((uint8)in_stack_00000050[0x13] * (uint8)in_stack_00000040._4_4_ +
                (in_stack_00000040 & 0xffffffff) * (uint8)in_stack_00000048[0x13] + 0x40000000 >> 0x1f);
  }
  if (((*(uint4 *)(unaff_x22 + 0xa74) & 0xfffffff7) == 0) || (*(char *)(unaff_x22 + 9) == '\0')) {
    if (*(char *)(unaff_x22 + 0x28) != '\0') {
      func_0x00011d2629b0(xRam000000011d238c80,3,*(xunknown2 *)(unaff_x22 + 0x1fa));
      pxVar6 = (xunknown2 *)(unaff_x19 + 0x108);
      iVar8 = 0;
      do {
        xVar2 = (xunknown2)
                ((uint8)*(uint2 *)((int8)in_stack_00000070 + iVar8) * (uint8)in_stack_00000060._4_4_ +
                 (in_stack_00000060 & 0xffffffff) * (uint8)*(uint2 *)((int8)in_stack_00000068 + iVar8) + 0x40000000 >>
                0x1f);
        *pxVar6 = xVar2;
        pxVar6[4] = xVar2;
        pxVar6 = pxVar6 + 1;
        iVar8 = iVar8 + 2;
      } while (iVar8 != 8);
    }
  }
  else {
    iVar4 = (uint4)*(uint2 *)(*(int8 *)(unaff_x20 + 0xba0) + 0xe71e) << 6;
    pxVar6 = (xunknown2 *)(unaff_x19 + 0x108);
    do {
      uVar5 = (int8)iVar4 * (int8)(int4)(uint4)(uint2)pxVar6[4] + 0x8000U >> 0x10;
      if (0x3fe < uVar5) {
        uVar5 = 0x3ff;
      }
      *pxVar6 = (int2)uVar5;
      uVar5 = (int8)iVar4 * (int8)(int4)(uint4)(uint2)pxVar6[0x20] + 0x8000U >> 0x10;
      if (0x3fe < uVar5) {
        uVar5 = 0x3ff;
      }
      pxVar6[0x1c] = (int2)uVar5;
      pxVar6 = pxVar6 + 1;
    } while (pxVar6 != (xunknown2 *)(unaff_x19 + 0x110));
  }
  *(xunknown1 *)(unaff_x19 + 8) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1a6) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1a8) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1aa) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1ac) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1ae) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1b0) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1b2) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1b4) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1b6) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1b8) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1ba) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1bc) = 0;
  *(xunknown2 *)(unaff_x19 + 0x19c) = 0xfe00;
  *(xunknown2 *)(unaff_x19 + 0x19e) = 0xfe00;
  *(xunknown2 *)(unaff_x19 + 0x1a0) = 0xfe00;
  *(xunknown2 *)(unaff_x19 + 0x1a2) = 0xfe00;
  *(xunknown2 *)(unaff_x19 + 0x1a4) = 0xfe00;
  *(xunknown2 *)(unaff_x19 + 0x1c8) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1ca) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1cc) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1ce) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1d0) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1d2) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1d4) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1d6) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1d8) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1da) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1dc) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1de) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1be) = 0xfe00;
  *(xunknown4 *)(unaff_x19 + 0x198) = 0;
  *(xunknown2 *)(unaff_x19 + 0x1c0) = 0xfe00;
  *(xunknown2 *)(unaff_x19 + 0x1c2) = 0xfe00;
  *(xunknown2 *)(unaff_x19 + 0x1c4) = 0xfe00;
  *(xunknown2 *)(unaff_x19 + 0x1c6) = 0xfe00;
  func_0x00011ca370a4(unaff_x19 + 0x1e0,unaff_x19 + 0x198,0x48);
  func_0x00011ca3625c(unaff_x19 + 0x286,0,0x400);
  return;
}
