
/* WARNING: Possible PIC construction at 0x00011ca4dda4: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011ca4dda8) */

xunknown8 F_17C30(xunknown8 param_1,xunknown8 param_2,uint8 param_3,int8 param_4,int4 *param_5)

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
  int4 *piVar10;
  uint8 uVar11;
  uint8 uVar12;
  int8 unaff_x19;
  uint8 unaff_x20;
  uint8 uVar13;
  int8 unaff_x21;
  int4 *unaff_x22;
  int8 unaff_x23;
  int8 iVar14;
  xunknown1 axVar15 [16];
  int8 iStack_70;
  uint8 uStack_68;
  int8 iStack_60;
  int4 *piStack_58;
  xunknown8 xStack_50;
  uint4 uStack_34;
  xunknown8 xStack_8;
  
  iVar4 = func_0x00011db45e80(0x11ec9f290);
  param_3 = param_3 & 0xffffffff;
  xStack_8 = 0x11ca4dc3c;
  piVar1 = (int8 *)register0x00000008;
  iVar6 = iVar4;
  uVar13 = param_3;
  if (*(int8 *)(iVar4 + 0x28) != 0) {
    xStack_8 = 0x11ca4dc3c;
    iVar9 = param_4;
    piVar10 = param_5;
    iVar14 = unaff_x23;
    goto code_r0x00011ca53a70;
  }
  iVar14 = iVar4 + 0x20;
  piVar10 = (int4 *)0x20;
  uVar11 = 0;
  iVar9 = (uint8)*(uint1 *)(iVar4 + 8) << 1;
  func_0x00011db6f990(iVar14,0);
  if (0x11 < 0x7fffffffffffffffU - *(int8 *)(iVar4 + 0x28)) {
    func_0x00011db6fdc8(iVar14,0x11ec9fc00,0x12);
    *(xunknown4 *)(iVar4 + 0x40) = 0;
    *(int4 *)(iVar4 + 0x44) = (int4)*(xunknown8 *)(iVar4 + 0x28);
    iVar9 = param_4;
    piVar10 = param_5;
    iVar14 = unaff_x23;
    goto code_r0x00011ca53a70;
  }
  axVar15 = func_0x00011db45e80(0x11ec9f290);
  iVar6 = axVar15._0_8_;
  piVar1 = &iStack_70;
  uVar13 = uVar11 & 0xffffffff;
  xStack_50 = 0x11ca4dd08;
  iStack_70 = iVar4;
  uStack_68 = param_3;
  iStack_60 = param_4;
  piStack_58 = param_5;
  if (*(int8 *)(iVar6 + 0x28) == 0) {
    if (axVar15._8_8_ == 0) {
      return 1;
    }
    iVar3 = func_0x00011ca46020(axVar15._8_8_,&uStack_34);
    if (iVar3 == 0) {
      iVar4 = *(int8 *)(iVar6 + 0x28);
      if (uStack_34 == 2) {
        if (0x7fffffffffffffffU - iVar4 < 0x12) goto code_r0x00011ca4de9c;
        func_0x00011db6fdc8(iVar6 + 0x20,0x11ec9fba0,0x12);
        *(xunknown4 *)(iVar6 + 0x40) = 0;
        *(int4 *)(iVar6 + 0x44) = (int4)*(xunknown8 *)(iVar6 + 0x28);
      }
      else if (uStack_34 < 3) {
        if (uStack_34 == 0) {
          if (0x7fffffffffffffffU - iVar4 < 6) {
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
          if (uStack_34 == 1) {
            if (0x7fffffffffffffffU - iVar4 < 9) goto code_r0x00011ca4de9c;
            func_0x00011db6fdc8(iVar6 + 0x20,0x11ec9fb90,9);
            iVar4 = *(int8 *)(iVar6 + 0x28);
          }
code_r0x00011ca4dd90:
          *(xunknown4 *)(iVar6 + 0x40) = 0;
          *(int4 *)(iVar6 + 0x44) = (int4)iVar4;
        }
      }
      else {
        if (uStack_34 != 3) {
          if (uStack_34 == 4) {
            if (0x7fffffffffffffffU - iVar4 < 0x15) goto code_r0x00011ca4de9c;
            func_0x00011db6fdc8(iVar6 + 0x20,0x11ec9fbd0,0x15);
            goto code_r0x00011ca4de00;
          }
          goto code_r0x00011ca4dd90;
        }
        if (0x7fffffffffffffffU - iVar4 < 0x12) goto code_r0x00011ca4de9c;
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
  xStack_8 = 0x11ca4dda8;
  unaff_x19 = iVar6;
  unaff_x20 = uVar13;
  unaff_x21 = iVar9;
  unaff_x22 = piVar10;
code_r0x00011ca53a70:
  if (iVar9 == 0 || piVar10 == (int4 *)0x0) {
    return 2;
  }
  uVar11 = *(uint8 *)(iVar6 + 0x28);
  if (uVar11 == 0) {
    return 3;
  }
  *(int8 *)((int8)piVar1 + -0x50) = unaff_x19;
  *(uint8 *)((int8)piVar1 + -0x48) = unaff_x20;
  *(int8 *)((int8)piVar1 + -0x40) = unaff_x21;
  *(int4 **)((int8)piVar1 + -0x38) = unaff_x22;
  *(xunknown8 *)((int8)piVar1 + -0x28) = xStack_8;
  uVar12 = (uint8)*(uint4 *)(iVar6 + 0x40);
  uVar8 = (uint4)uVar13;
  if (uVar8 < *(uint4 *)(iVar6 + 0x44)) {
    *(int8 *)((int8)piVar1 + -0x30) = iVar14;
    if (uVar12 <= uVar11) {
      iVar4 = *(int8 *)(iVar6 + 0x20);
      *(xunknown1 **)((int8)piVar1 + -0x20) = (xunknown1 *)((int8)piVar1 + -0x10);
      func_0x00011ca53830((xunknown1 *)((int8)piVar1 + -0x20),iVar4 + uVar12,iVar4 + uVar11);
      func_0x00011ca37acc(iVar9,*(xunknown8 *)((int8)piVar1 + -0x20),uVar13);
      if (*(xunknown1 **)((int8)piVar1 + -0x20) != (xunknown1 *)((int8)piVar1 + -0x10)) {
        func_0x00011ca3a6a0();
      }
      *piVar10 = *piVar10 + uVar8;
      *(uint4 *)(iVar6 + 0x40) = *(int4 *)(iVar6 + 0x40) + uVar8;
      *(uint4 *)(iVar6 + 0x44) = *(int4 *)(iVar6 + 0x44) - uVar8;
      return 4;
    }
    func_0x00011db45ed0(0x11ec9f4c8,0x11ec9f4b0,uVar12,uVar11);
  }
  else if (uVar12 <= uVar11) {
    iVar4 = *(int8 *)(iVar6 + 0x20);
    *(xunknown1 **)((int8)piVar1 + -0x20) = (xunknown1 *)((int8)piVar1 + -0x10);
    func_0x00011ca53830((xunknown1 *)((int8)piVar1 + -0x20),iVar4 + uVar12,iVar4 + uVar11);
    func_0x00011ca37acc(iVar9,*(xunknown8 *)((int8)piVar1 + -0x20),*(xunknown4 *)(iVar6 + 0x44));
    if (*(xunknown1 **)((int8)piVar1 + -0x20) != (xunknown1 *)((int8)piVar1 + -0x10)) {
      func_0x00011ca3a6a0();
    }
    *piVar10 = *piVar10 + *(int4 *)(iVar6 + 0x44);
    *(xunknown8 *)(iVar6 + 0x28) = 0;
    *(xunknown4 *)(iVar6 + 0x44) = 0;
    **(xunknown1 **)(iVar6 + 0x20) = 0;
    return 3;
  }
  *(int8 *)((int8)piVar1 + -0x30) = iVar14;
  piVar7 = (int8 *)func_0x00011db45ed0(0x11ec9f4c8,0x11ec9f4b0,uVar12,uVar11);
  *(int8 *)((int8)piVar1 + -0x60) = iVar6;
  *(xunknown8 *)((int8)piVar1 + -0x58) = 0x11ca53bec;
  cVar2 = (**(code **)(*piVar7 + 0x10))();
  if (cVar2 == '\0') {
    return 3;
  }
  *(xunknown4 *)((int8)piVar7 + 0xc) = 1;
  return 5;
}
