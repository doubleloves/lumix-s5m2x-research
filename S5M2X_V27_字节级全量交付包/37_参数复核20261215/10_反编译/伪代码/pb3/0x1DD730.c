
/* WARNING: Possible PIC construction at 0x00011f66c230: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011f66c234) */
/* WARNING: Removing unreachable block (ram,0x00011f5f8d70) */

xunknown8 F_1DD730(xunknown1 param_1 [16],xunknown1 param_2 [16],xunknown1 param_3 [16],xunknown1 param_4 [16],
                  xunknown1 param_5 [16],xunknown1 param_6 [16],xunknown1 param_7 [16],xunknown1 param_8 [16],
                  int8 *param_9,int8 param_10,int8 param_11,xunknown8 param_12,uint8 param_13,xunknown8 param_14,
                  xunknown8 param_15,xunknown8 param_16)

{
  xunknown4 xVar1;
  char cVar2;
  xunknown4 xVar3;
  int4 iVar4;
  int8 iVar5;
  int8 *piVar6;
  xunknown8 xVar7;
  int8 iVar8;
  xunknown8 *pxVar9;
  xunknown8 xVar10;
  xunknown8 xVar11;
  xunknown8 unaff_x30;
  xunknown8 extraout_d0;
  xunknown8 extraout_d0_00;
  xunknown8 extraout_d0_01;
  xunknown8 extraout_d0_02;
  xunknown8 extraout_d0_03;
  xunknown8 extraout_q0;
  xunknown8 extraout_q0_00;
  xunknown8 extraout_q0_01;
  xunknown8 extraout_q0_02;
  xunknown8 extraout_q0_03;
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
  xunknown8 xVar24;
  xunknown1 axStack_a0 [128];
  
  xVar24 = param_8._8_8_;
  xVar23 = param_8._0_8_;
  xVar22 = param_7._8_8_;
  xVar21 = param_7._0_8_;
  xVar20 = param_6._8_8_;
  xVar19 = param_6._0_8_;
  xVar18 = param_5._8_8_;
  xVar17 = param_5._0_8_;
  xVar16 = param_4._8_8_;
  xVar15 = param_4._0_8_;
  xVar14 = param_3._8_8_;
  xVar13 = param_3._0_8_;
  xVar12 = param_2._8_8_;
  xVar7 = param_2._0_8_;
  if (param_10 == 0) {
    xVar11 = 0x120;
    xVar10 = 0x11f96a898;
    goto code_r0x00011f682100;
  }
  if (param_11 == 0) {
    xVar11 = 0x121;
    xVar10 = 0x11f96a898;
    goto code_r0x00011f682100;
  }
  iVar5 = func_0x00011f638870(param_10);
  param_1._8_8_ = extraout_q0;
  param_1._0_8_ = extraout_d0;
  if (iVar5 == 0) {
    xVar11 = 0x124;
    xVar10 = 0x11f96a898;
    goto code_r0x00011f682100;
  }
  piVar6 = (int8 *)param_9[0x19];
  if ((piVar6 == (int8 *)0x0) || (*(char *)((int8)param_9 + 0xdd) != '\0')) {
code_r0x00011f5f3768:
    *(int4 *)((int8)param_9 + 0xd4) = *(int4 *)((int8)param_9 + 0xd4) + *(int4 *)(param_11 + 4);
    iVar4 = *(int4 *)(iVar5 + 0x14);
    *(xunknown1 *)(param_9 + 0x1a) = 0;
    *(int4 *)(param_9 + 0x1b) = (int4)param_9[0x1b] + iVar4;
    param_1 = func_0x00011f5f8cb0(param_9);
    iVar5 = param_9[0x17];
    if (iVar5 == 0) {
      xVar11 = 0xb9;
      xVar10 = 0x11f9707c0;
      goto code_r0x00011f682100;
    }
    xVar3 = 3;
    if (*(code **)(*param_9 + 0x40) == (code *)0x11f7e9a30) {
      xVar1 = (xunknown4)param_9[0xc];
    }
    else {
      xVar3 = (**(code **)(*param_9 + 0x40))();
      xVar1 = (xunknown4)param_9[0xc];
    }
    pxVar9 = (xunknown8 *)func_0x00011f686a10(0x250,0x11ecabee8);
    param_1._8_8_ = extraout_q0_01;
    param_1._0_8_ = extraout_d0_01;
    if (pxVar9 == (xunknown8 *)0x0) {
      xVar11 = 0x5e;
      xVar10 = 0x11f974ea0;
      goto code_r0x00011f682100;
    }
    *pxVar9 = 0x11f9d34f0;
    *(xunknown4 *)(pxVar9 + 1) = 0xffffffff;
    *(xunknown4 *)((int8)pxVar9 + 0xc) = 4;
    *(xunknown4 *)(pxVar9 + 2) = xVar3;
    *(xunknown4 *)((int8)pxVar9 + 0x14) = xVar1;
    func_0x00011f638940(iVar5 + 0xc0,pxVar9);
  }
  else {
    iVar4 = (**(code **)(*piVar6 + 0x20))(piVar6,iVar5 + 0x10,param_11);
    if (iVar4 == 0) {
      *(xunknown1 *)((int8)param_9 + 0xdd) = 1;
      goto code_r0x00011f5f3768;
    }
    iVar5 = param_9[0x17];
    iVar8 = param_9[0x19];
    pxVar9 = (xunknown8 *)func_0x00011f686a10(0x250,0x11ecabee8);
    xVar10 = xRam000000011f9d34d8;
    param_1._8_8_ = extraout_q0_02;
    param_1._0_8_ = extraout_d0_02;
    if (pxVar9 == (xunknown8 *)0x0) {
      xVar11 = 0x211;
      xVar10 = 0x11f975620;
      goto code_r0x00011f682100;
    }
    *pxVar9 = 0x11f9d34f0;
    pxVar9[1] = xVar10;
    xVar10 = *(xunknown8 *)(iVar8 + 0x30);
    pxVar9[2] = *(xunknown8 *)(iVar8 + 0x28);
    pxVar9[3] = xVar10;
    param_13 = *(uint8 *)(iVar8 + 0x38);
    param_14 = *(xunknown8 *)(iVar8 + 0x40);
    pxVar9[4] = param_13;
    pxVar9[5] = param_14;
    func_0x00011f638940(iVar5 + 0xc0,pxVar9);
  }
  func_0x00011f5f8a20();
  iVar8 = *(int8 *)(iVar5 + 0xb0);
  iVar5 = func_0x00011f62b440();
  if (iVar8 != iVar5) {
    iVar5 = func_0x00011f637660();
    piVar6 = (int8 *)func_0x00011f67a800(xRam000000011e7f1dbc);
    param_1._8_8_ = extraout_q0_00;
    param_1._0_8_ = extraout_d0_00;
    if (iVar5 != 0) {
      *(xunknown4 *)(iVar5 + 0x20) = xRam000000011e7f1db8;
                    /* WARNING: Could not recover jumptable at 0x00011f5f8db4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      xVar7 = (**(code **)(*piVar6 + 0x18))(piVar6,iVar5);
      return xVar7;
    }
    xVar11 = 0x1b8;
    xVar10 = 0x11f96bb70;
code_r0x00011f682100:
    *(BADSPACEBASE **)((int8)register0x00000008 + -0xd0) = register0x00000008;
    *(BADSPACEBASE **)((int8)register0x00000008 + -200) = register0x00000008;
    *(xunknown1 **)((int8)register0x00000008 + -0xc0) = (xunknown1 *)((int8)register0x00000008 + -0x30);
    *(xunknown4 *)((int8)register0x00000008 + -0xb8) = 0xffffffd0;
    *(xunknown4 *)((int8)register0x00000008 + -0xb4) = 0xffffff80;
    *(xunknown8 *)((int8)register0x00000008 + -0x100) = unaff_x30;
    *(xunknown8 *)((int8)register0x00000008 + -0xf0) = *(xunknown8 *)((int8)register0x00000008 + -0xd0);
    *(xunknown8 *)((int8)register0x00000008 + -0xe8) = *(xunknown8 *)((int8)register0x00000008 + -200);
    *(xunknown8 *)((int8)register0x00000008 + -0xe0) = *(xunknown8 *)((int8)register0x00000008 + -0xc0);
    *(xunknown8 *)((int8)register0x00000008 + -0xd8) = *(xunknown8 *)((int8)register0x00000008 + -0xb8);
    *(xunknown1 (*) [16])((int8)register0x00000008 + -0xb0) = param_1;
    *(xunknown8 *)((int8)register0x00000008 + -0x98) = xVar12;
    *(xunknown8 *)((int8)register0x00000008 + -0xa0) = xVar7;
    *(xunknown8 *)((int8)register0x00000008 + -0x88) = xVar14;
    *(xunknown8 *)((int8)register0x00000008 + -0x90) = xVar13;
    *(xunknown8 *)((int8)register0x00000008 + -0x78) = xVar16;
    *(xunknown8 *)((int8)register0x00000008 + -0x80) = xVar15;
    *(xunknown8 *)((int8)register0x00000008 + -0x68) = xVar18;
    *(xunknown8 *)((int8)register0x00000008 + -0x70) = xVar17;
    *(xunknown8 *)((int8)register0x00000008 + -0x58) = xVar20;
    *(xunknown8 *)((int8)register0x00000008 + -0x60) = xVar19;
    *(xunknown8 *)((int8)register0x00000008 + -0x48) = xVar22;
    *(xunknown8 *)((int8)register0x00000008 + -0x50) = xVar21;
    *(xunknown8 *)((int8)register0x00000008 + -0x38) = xVar24;
    *(xunknown8 *)((int8)register0x00000008 + -0x40) = xVar23;
    *(xunknown8 *)((int8)register0x00000008 + -0x30) = xVar10;
    *(xunknown8 *)((int8)register0x00000008 + -0x28) = xVar11;
    *(uint8 *)((int8)register0x00000008 + -0x20) = param_13;
    *(xunknown8 *)((int8)register0x00000008 + -0x18) = param_14;
    *(xunknown8 *)((int8)register0x00000008 + -0x10) = param_15;
    *(xunknown8 *)((int8)register0x00000008 + -8) = param_16;
    xVar7 = func_0x00011f681fe0(0xffffffff,0x11f9c3c98,(xunknown1 *)((int8)register0x00000008 + -0xf0));
    return xVar7;
  }
  iVar8 = func_0x00011f62b520();
  iVar5 = iVar8 + 0x10;
  param_13 = (uint8)*(uint4 *)(iVar8 + 0x28);
  if (*(uint4 *)(iVar8 + 0x28) == 0) {
    return 1;
  }
  register0x00000008 = (BADSPACEBASE *)(axStack_a0 + 0x90);
  cVar2 = func_0x00011f66c0f0(iVar8 + 0x20);
  xVar10 = 1;
  if (cVar2 != '\0') {
    iVar4 = func_0x00011cf2f540(**(xunknown4 **)(iVar5 + 0x10),param_13 & 0xffffffff);
    param_1._8_8_ = extraout_q0_03;
    param_1._0_8_ = extraout_d0_03;
    xVar10 = 0;
    if (iVar4 != 0) {
      xVar10 = 0x11f98b140;
      xVar11 = 0x7f;
      unaff_x30 = 0x11f66c234;
      goto code_r0x00011f682100;
    }
  }
  return xVar10;
}
