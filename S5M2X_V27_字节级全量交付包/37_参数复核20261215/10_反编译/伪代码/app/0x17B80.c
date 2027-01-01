
/* WARNING: Possible PIC construction at 0x00011ca4dda4: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011ca4dda8) */

xunknown8 F_17B80(int8 param_1,uint8 param_2,int4 *param_3,int4 *param_4,int4 *param_5)

{
  int8 *piVar1;
  char cVar2;
  int4 iVar3;
  int8 iVar4;
  xunknown8 *pxVar5;
  int8 iVar6;
  int8 *piVar7;
  uint4 uVar8;
  int8 iVar9;
  uint8 uVar10;
  int4 *piVar11;
  int4 *piVar12;
  int4 *piVar13;
  uint8 uVar14;
  int8 unaff_x19;
  uint8 unaff_x20;
  uint8 uVar15;
  int4 *unaff_x21;
  int4 *unaff_x22;
  int8 unaff_x23;
  xunknown8 unaff_x30;
  xunknown1 axVar16 [16];
  int8 iStack_a0;
  uint8 uStack_98;
  int4 *piStack_90;
  int4 *piStack_88;
  xunknown8 xStack_80;
  uint4 uStack_64;
  int8 iStack_60;
  uint8 uStack_58;
  int4 *piStack_50;
  int4 *piStack_48;
  int8 iStack_40;
  xunknown8 xStack_38;
  
  param_2 = param_2 & 0xffffffff;
  piVar1 = (int8 *)register0x00000008;
  iVar6 = param_1;
  uVar15 = param_2;
  piVar11 = param_3;
  piVar13 = param_4;
  if (*(int8 *)(param_1 + 0x28) != 0) {
    goto code_r0x00011ca53a70;
  }
  iVar9 = param_1 + 0x20;
  uVar14 = 0x13;
  piVar12 = param_4;
  func_0x00011db6fdc8(iVar9,0x11ec9fbe8);
  if (*(int8 *)(param_1 + 0x28) != 0x7fffffffffffffff) {
    func_0x00011db6fdc8(iVar9,0x11ec9ab10,1);
    *(xunknown4 *)(param_1 + 0x40) = 0;
    *(int4 *)(param_1 + 0x44) = (int4)*(xunknown8 *)(param_1 + 0x28);
    goto code_r0x00011ca53a70;
  }
  iVar4 = func_0x00011db45e80(0x11ec9f290);
  uVar14 = uVar14 & 0xffffffff;
  xStack_38 = 0x11ca4dc3c;
  iVar6 = iVar4;
  uVar15 = uVar14;
  iStack_60 = param_1;
  uStack_58 = param_2;
  piStack_50 = param_3;
  piStack_48 = param_4;
  if (*(int8 *)(iVar4 + 0x28) != 0) {
    unaff_x30 = 0x11ca4dc3c;
    piVar1 = (int8 *)((int8)register0x00000008 + -0x30);
    piVar11 = piVar12;
    piVar13 = param_5;
    unaff_x19 = param_1;
    unaff_x20 = param_2;
    unaff_x21 = param_3;
    unaff_x22 = param_4;
    unaff_x23 = iVar9;
    goto code_r0x00011ca53a70;
  }
  unaff_x23 = iVar4 + 0x20;
  piVar13 = (int4 *)0x20;
  uVar10 = 0;
  piVar11 = (int4 *)((uint8)*(uint1 *)(iVar4 + 8) << 1);
  iStack_40 = iVar9;
  func_0x00011db6f990(unaff_x23,0);
  if (0x11 < 0x7fffffffffffffffU - *(int8 *)(iVar4 + 0x28)) {
    func_0x00011db6fdc8(unaff_x23,0x11ec9fc00,0x12);
    *(xunknown4 *)(iVar4 + 0x40) = 0;
    *(int4 *)(iVar4 + 0x44) = (int4)*(xunknown8 *)(iVar4 + 0x28);
    piVar1 = (int8 *)((int8)register0x00000008 + -0x30);
    piVar11 = piVar12;
    piVar13 = param_5;
    unaff_x19 = iStack_60;
    unaff_x20 = uStack_58;
    unaff_x21 = piStack_50;
    unaff_x22 = piStack_48;
    unaff_x23 = iStack_40;
    unaff_x30 = xStack_38;
    goto code_r0x00011ca53a70;
  }
  axVar16 = func_0x00011db45e80(0x11ec9f290);
  iVar6 = axVar16._0_8_;
  piVar1 = &iStack_a0;
  uVar15 = uVar10 & 0xffffffff;
  xStack_80 = 0x11ca4dd08;
  iStack_a0 = iVar4;
  uStack_98 = uVar14;
  piStack_90 = piVar12;
  piStack_88 = param_5;
  if (*(int8 *)(iVar6 + 0x28) == 0) {
    if (axVar16._8_8_ == 0) {
      return 1;
    }
    iVar3 = func_0x00011ca46020(axVar16._8_8_,&uStack_64);
    if (iVar3 == 0) {
      iVar9 = *(int8 *)(iVar6 + 0x28);
      if (uStack_64 == 2) {
        if (0x7fffffffffffffffU - iVar9 < 0x12) goto code_r0x00011ca4de9c;
        func_0x00011db6fdc8(iVar6 + 0x20,0x11ec9fba0,0x12);
        *(xunknown4 *)(iVar6 + 0x40) = 0;
        *(int4 *)(iVar6 + 0x44) = (int4)*(xunknown8 *)(iVar6 + 0x28);
      }
      else if (uStack_64 < 3) {
        if (uStack_64 == 0) {
          if (0x7fffffffffffffffU - iVar9 < 6) {
code_r0x00011ca4de9c:
            pxVar5 = (xunknown8 *)func_0x00011db45e80(0x11ec9f290);
            func_0x00011ca539c0();
            func_0x00011ca58af0(pxVar5 + 9);
            *pxVar5 = 0x11ec9fab8;
            pxVar5[9] = 0x11ec9fb28;
            return 0x11ec9fb28;
          }
          func_0x00011db6fdc8(iVar6 + 0x20,0x11ec9fb88,6);
          *(xunknown4 *)(iVar6 + 0x40) = 0;
          *(int4 *)(iVar6 + 0x44) = (int4)*(xunknown8 *)(iVar6 + 0x28);
        }
        else {
          if (uStack_64 == 1) {
            if (0x7fffffffffffffffU - iVar9 < 9) goto code_r0x00011ca4de9c;
            func_0x00011db6fdc8(iVar6 + 0x20,0x11ec9fb90,9);
            iVar9 = *(int8 *)(iVar6 + 0x28);
          }
code_r0x00011ca4dd90:
          *(xunknown4 *)(iVar6 + 0x40) = 0;
          *(int4 *)(iVar6 + 0x44) = (int4)iVar9;
        }
      }
      else {
        if (uStack_64 != 3) {
          if (uStack_64 == 4) {
            if (0x7fffffffffffffffU - iVar9 < 0x15) goto code_r0x00011ca4de9c;
            func_0x00011db6fdc8(iVar6 + 0x20,0x11ec9fbd0,0x15);
            goto code_r0x00011ca4de00;
          }
          goto code_r0x00011ca4dd90;
        }
        if (0x7fffffffffffffffU - iVar9 < 0x12) goto code_r0x00011ca4de9c;
        func_0x00011db6fdc8(iVar6 + 0x20,0x11ec9fbb8,0x12);
        *(xunknown4 *)(iVar6 + 0x40) = 0;
        *(int4 *)(iVar6 + 0x44) = (int4)*(xunknown8 *)(iVar6 + 0x28);
      }
    }
    else {
code_r0x00011ca4de00:
      *(xunknown4 *)(iVar6 + 0x40) = 0;
      *(int4 *)(iVar6 + 0x44) = (int4)*(xunknown8 *)(iVar6 + 0x28);
    }
  }
  unaff_x30 = 0x11ca4dda8;
  unaff_x19 = iVar6;
  unaff_x20 = uVar15;
  unaff_x21 = piVar11;
  unaff_x22 = piVar13;
code_r0x00011ca53a70:
  if (piVar11 == (int4 *)0x0 || piVar13 == (int4 *)0x0) {
    return 2;
  }
  uVar14 = *(uint8 *)(iVar6 + 0x28);
  if (uVar14 == 0) {
    return 3;
  }
  *(int8 *)((int8)piVar1 + -0x50) = unaff_x19;
  *(uint8 *)((int8)piVar1 + -0x48) = unaff_x20;
  *(int4 **)((int8)piVar1 + -0x40) = unaff_x21;
  *(int4 **)((int8)piVar1 + -0x38) = unaff_x22;
  *(xunknown8 *)((int8)piVar1 + -0x28) = unaff_x30;
  uVar10 = (uint8)*(uint4 *)(iVar6 + 0x40);
  uVar8 = (uint4)uVar15;
  if (uVar8 < *(uint4 *)(iVar6 + 0x44)) {
    *(int8 *)((int8)piVar1 + -0x30) = unaff_x23;
    if (uVar10 <= uVar14) {
      iVar9 = *(int8 *)(iVar6 + 0x20);
      *(xunknown1 **)((int8)piVar1 + -0x20) = (xunknown1 *)((int8)piVar1 + -0x10);
      func_0x00011ca53830((xunknown1 *)((int8)piVar1 + -0x20),iVar9 + uVar10,iVar9 + uVar14);
      func_0x00011ca37acc(piVar11,*(xunknown8 *)((int8)piVar1 + -0x20),uVar15);
      if (*(xunknown1 **)((int8)piVar1 + -0x20) != (xunknown1 *)((int8)piVar1 + -0x10)) {
        func_0x00011ca3a6a0();
      }
      *piVar13 = *piVar13 + uVar8;
      *(uint4 *)(iVar6 + 0x40) = *(int4 *)(iVar6 + 0x40) + uVar8;
      *(uint4 *)(iVar6 + 0x44) = *(int4 *)(iVar6 + 0x44) - uVar8;
      return 4;
    }
    func_0x00011db45ed0(0x11ec9f4c8,0x11ec9f4b0,uVar10,uVar14);
  }
  else if (uVar10 <= uVar14) {
    iVar9 = *(int8 *)(iVar6 + 0x20);
    *(xunknown1 **)((int8)piVar1 + -0x20) = (xunknown1 *)((int8)piVar1 + -0x10);
    func_0x00011ca53830((xunknown1 *)((int8)piVar1 + -0x20),iVar9 + uVar10,iVar9 + uVar14);
    func_0x00011ca37acc(piVar11,*(xunknown8 *)((int8)piVar1 + -0x20),*(xunknown4 *)(iVar6 + 0x44));
    if (*(xunknown1 **)((int8)piVar1 + -0x20) != (xunknown1 *)((int8)piVar1 + -0x10)) {
      func_0x00011ca3a6a0();
    }
    *piVar13 = *piVar13 + *(int4 *)(iVar6 + 0x44);
    *(xunknown8 *)(iVar6 + 0x28) = 0;
    *(xunknown4 *)(iVar6 + 0x44) = 0;
    **(xunknown1 **)(iVar6 + 0x20) = 0;
    return 3;
  }
  *(int8 *)((int8)piVar1 + -0x30) = unaff_x23;
  piVar7 = (int8 *)func_0x00011db45ed0(0x11ec9f4c8,0x11ec9f4b0,uVar10,uVar14);
  *(int8 *)((int8)piVar1 + -0x60) = iVar6;
  *(xunknown8 *)((int8)piVar1 + -0x58) = 0x11ca53bec;
  cVar2 = (**(code **)(*piVar7 + 0x10))();
  if (cVar2 == '\0') {
    return 3;
  }
  *(xunknown4 *)((int8)piVar7 + 0xc) = 1;
  return 5;
}
