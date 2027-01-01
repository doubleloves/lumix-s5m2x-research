
/* WARNING: Possible PIC construction at 0x00011ce72d3c: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011ce72d40) */

void F_43CC20(xunknown1 param_1 [16],xunknown1 param_2 [16],xunknown1 param_3 [16],xunknown1 param_4 [16],
             xunknown1 param_5 [16],xunknown1 param_6 [16],xunknown1 param_7 [16],xunknown1 param_8 [16],int8 param_9,
             xunknown8 param_10,uint2 *param_11,int8 param_12,xunknown8 param_13,xunknown8 param_14,xunknown8 param_15
             ,xunknown8 param_16)

{
  uint2 uVar1;
  uint2 uVar2;
  char *pcVar3;
  xunknown1 *pxVar4;
  char cVar5;
  xunknown4 xVar6;
  xunknown8 xVar7;
  xunknown8 xVar8;
  uint2 *unaff_x19;
  int8 unaff_x20;
  xunknown8 unaff_x30;
  xunknown1 axVar9 [16];
  xunknown8 xVar10;
  xunknown8 xVar11;
  xunknown8 xVar12;
  xunknown8 xVar13;
  xunknown8 xVar14;
  xunknown8 xVar15;
  xunknown8 xVar16;
  xunknown8 xVar17;
  xunknown8 xVar18;
  xunknown8 xVar19;
  xunknown8 xVar20;
  xunknown8 xVar21;
  xunknown8 xVar22;
  xunknown8 xVar23;
  xunknown1 axStack_b0 [128];
  
  xVar23 = param_8._8_8_;
  xVar22 = param_8._0_8_;
  xVar21 = param_7._8_8_;
  xVar20 = param_7._0_8_;
  xVar19 = param_6._8_8_;
  xVar18 = param_6._0_8_;
  xVar17 = param_5._8_8_;
  xVar16 = param_5._0_8_;
  xVar15 = param_4._8_8_;
  xVar14 = param_4._0_8_;
  xVar13 = param_3._8_8_;
  xVar12 = param_3._0_8_;
  xVar11 = param_2._8_8_;
  xVar10 = param_2._0_8_;
  pxVar4 = axStack_b0 + 0x80;
  *param_11 = 0;
  param_11[1] = 0;
  param_11[2] = 0;
  if (*(int4 *)(param_9 + 0x488) - 9U < 0x11) {
    axVar9 = func_0x00011ce7b010(param_9 + 0x488,param_11);
    *(xunknown1 *)(param_11 + 2) = 1;
    *(xunknown4 *)(param_12 + 0x162c) = *(xunknown4 *)(param_9 + 0x460);
    *(xunknown4 *)(param_12 + 0x1630) = *(xunknown4 *)(param_9 + 0x464);
  }
  else {
    axVar9 = func_0x00011ce70d00(param_9 + 0x448);
    if ((*pcRam000000011ce72d48 != '\0') && ((*(uint2 *)(iRam000000011ce72d50 + 2) >> 3 & 1) != 0)) {
      uVar1 = param_11[1];
      uVar2 = *param_11;
      xVar8 = 0x90e;
      unaff_x30 = 0x11ce72d40;
      xVar7 = xRam000000011ce72d58;
      goto code_r0x00011d130240;
    }
    axVar9 = func_0x00011ce77460(param_9 + 0x468,param_10,param_11,param_12);
  }
  if ((*pcRam000000011ce72d48 == '\0') || ((*(uint2 *)(iRam000000011ce72d50 + 2) >> 3 & 1) == 0)) {
    return;
  }
  uVar1 = param_11[1];
  uVar2 = *param_11;
  xVar8 = 0x933;
  pxVar4 = (xunknown1 *)register0x00000008;
  xVar7 = xRam000000011ce72d68;
  param_11 = unaff_x19;
  param_9 = unaff_x20;
code_r0x00011d130240:
  pcVar3 = pcRam000000011d130360;
  *(uint2 **)(pxVar4 + -0x1e0) = param_11;
  *(int8 *)(pxVar4 + -0x1d8) = param_9;
  *(xunknown1 (*) [16])(pxVar4 + -0xc0) = axVar9;
  *(xunknown8 *)(pxVar4 + -0xa8) = xVar11;
  *(xunknown8 *)(pxVar4 + -0xb0) = xVar10;
  *(xunknown8 *)(pxVar4 + -0x98) = xVar13;
  *(xunknown8 *)(pxVar4 + -0xa0) = xVar12;
  *(xunknown8 *)(pxVar4 + -0x88) = xVar15;
  *(xunknown8 *)(pxVar4 + -0x90) = xVar14;
  *(xunknown8 *)(pxVar4 + -0x78) = xVar17;
  *(xunknown8 *)(pxVar4 + -0x80) = xVar16;
  *(xunknown8 *)(pxVar4 + -0x68) = xVar19;
  *(xunknown8 *)(pxVar4 + -0x70) = xVar18;
  *(xunknown8 *)(pxVar4 + -0x58) = xVar21;
  *(xunknown8 *)(pxVar4 + -0x60) = xVar20;
  *(xunknown8 *)(pxVar4 + -0x48) = xVar23;
  *(xunknown8 *)(pxVar4 + -0x50) = xVar22;
  *(xunknown8 *)(pxVar4 + -0x1a0) = 0;
  *(xunknown8 *)(pxVar4 + -0x198) = 0;
  *(xunknown8 *)(pxVar4 + -400) = 0;
  *(xunknown8 *)(pxVar4 + -0x188) = 0;
  *(xunknown8 *)(pxVar4 + -0x1d0) = unaff_x30;
  *(xunknown8 *)(pxVar4 + -0x38) = xVar7;
  *(xunknown8 *)(pxVar4 + -0x30) = xVar8;
  *(uint8 *)(pxVar4 + -0x28) = (uint8)uVar2;
  *(uint8 *)(pxVar4 + -0x20) = (uint8)uVar1;
  *(xunknown8 *)(pxVar4 + -0x18) = param_14;
  *(xunknown8 *)(pxVar4 + -0x10) = param_15;
  *(xunknown8 *)(pxVar4 + -8) = param_16;
  if (*pcRam000000011d130360 != '\0') {
    *(xunknown1 **)(pxVar4 + -0x1a0) = pxVar4;
    *(xunknown1 **)(pxVar4 + -0x198) = pxVar4;
    *(xunknown1 **)(pxVar4 + -400) = pxVar4 + -0x40;
    *(xunknown4 *)(pxVar4 + -0x188) = 0xffffffc8;
    *(xunknown4 *)(pxVar4 + -0x184) = 0xffffff80;
    *(xunknown8 *)(pxVar4 + -0x1c0) = *(xunknown8 *)(pxVar4 + -0x1a0);
    *(xunknown8 *)(pxVar4 + -0x1b8) = *(xunknown8 *)(pxVar4 + -0x198);
    *(xunknown8 *)(pxVar4 + -0x1b0) = *(xunknown8 *)(pxVar4 + -400);
    *(xunknown8 *)(pxVar4 + -0x1a8) = *(xunknown8 *)(pxVar4 + -0x188);
    xVar6 = func_0x00011ca378f4(pxVar4 + -0x180,0xc0,xRam000000011ce72d60,pxVar4 + -0x1c0);
    cVar5 = func_0x00011ca3770c();
    if (cVar5 == '\0') {
      func_0x00011d12e4c0();
      if (*pcVar3 == '\0') {
        func_0x00011d12e570();
      }
      else {
        func_0x00011d12f1c0(pxVar4 + -0x180);
        func_0x00011d12e570();
      }
      return;
    }
    if ((*pcVar3 != '\0') && (*pcRam000000011d130368 != '\0')) {
      func_0x00011d12fa20(xRam000000011d130370,pxVar4 + -0x180,xVar6);
      func_0x00011ca37994(*pxRam000000011d130378);
    }
  }
  return;
}
