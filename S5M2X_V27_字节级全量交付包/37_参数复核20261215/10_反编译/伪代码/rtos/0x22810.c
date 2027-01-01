
int4 F_22810(int4 param_1,int8 param_2)

{
  int4 iVar1;
  int4 iVar2;
  xunknown1 xVar3;
  int4 iVar4;
  xunknown4 xVar5;
  int8 iVar6;
  int8 iVar7;
  int4 iVar8;
  int8 iStack_20;
  xunknown1 axStack_14 [8];
  uint4 auStack_c [3];
  
  iStack_20 = 0;
  if (0x11e < param_1 - 1U) {
    return -0x120000;
  }
  if (param_2 == 0) {
    return -0x110000;
  }
  iVar7 = (int8)(int4)(param_1 - 1U);
  iVar6 = iVar7 * 0x30;
  iVar1 = *(int4 *)(iVar6 + 0x10fac18f4);
  if (iVar1 < 1) {
    if (*(int4 *)(iVar6 + 0x10fac18f0) != param_1) {
      return -0x120000;
    }
    func_0x00010f98f780(axStack_14,*(xunknown8 *)(iVar6 + 0x10fac1900),8);
    iVar4 = func_0x00010f9598e0(xRam0000000117d294f4,axStack_14);
    if (iVar4 < 0) goto code_r0x00010f9488c8;
    iVar8 = *(int4 *)(iVar7 * 0x30 + 0x10fac18fc);
    iVar1 = iVar4;
  }
  else {
    iVar8 = *(int4 *)(iVar7 * 0x30 + 0x10fac18fc);
  }
  if (iVar8 < 1) {
    if (*(int4 *)(iVar7 * 0x30 + 0x10fac18f0) != param_1) {
      return -0x120000;
    }
    func_0x00010f98f780(axStack_14,*(xunknown8 *)(iVar7 * 0x30 + 0x10fac1900),8);
    iVar4 = func_0x00010f959960(xRam0000000117d294f4,axStack_14);
    iVar8 = iVar4;
    if (iVar4 < 0) {
      func_0x00010f937264(0);
      goto code_r0x00010f9488c8;
    }
  }
  if (*(int4 *)(iVar7 * 0x30 + 0x10fac1910) < 1) {
    iVar4 = func_0x00010f959c00(auStack_c);
    if (iVar4 == 0) {
      if ((auStack_c[0] >> 2 & 1) != 0) {
        return -0x190000;
      }
    }
    else {
      func_0x00010f937264(0);
    }
    xVar5 = func_0x00010f93cb10(0x1e);
    iVar4 = func_0x00010f959cc0(iVar8,1);
    if (iVar4 != 0 && iVar4 != -0x2b0000) {
      func_0x00010f93cbf0(0x1e,xVar5);
      goto code_r0x00010f9488c8;
    }
    func_0x00010f93cbf0(0x1e,xVar5);
    iVar4 = func_0x00010f959ac0(iVar1,&iStack_20,0xffffffff);
    if (iVar4 != 0) {
      if (iVar4 == -0x110000 || iVar4 == -0x320000) {
        func_0x00010f937264(0);
      }
      goto code_r0x00010f9488c8;
    }
    xVar3 = func_0x00010f93cb10(0x1e);
  }
  else {
    iVar4 = func_0x00010f959ac0(iVar1,&iStack_20,0xffffffff);
    if (iVar4 != 0) {
      if (iVar4 == -0x110000 || iVar4 == -0x320000) {
        func_0x00010f937264(0);
      }
      goto code_r0x00010f9488c8;
    }
    xVar3 = func_0x00010f93cb10(0x1e);
    iVar4 = func_0x00010f959cc0(iVar8,1);
    if (iVar4 == 0 || iVar4 == -0x2b0000) {
      iVar4 = 0;
    }
    else {
      func_0x00010f937264(0);
    }
  }
  func_0x00010f98f780(param_2,iStack_20 + 8);
  iVar6 = iVar7 * 0x30;
  iVar1 = *(int4 *)(iVar6 + 0x10fac1910);
  if (iVar1 != 0) {
    iVar8 = *(int4 *)(iVar6 + 0x10fac1908) + 1;
    iVar2 = 0;
    if (iVar1 != 0) {
      iVar2 = iVar8 / iVar1;
    }
    *(int4 *)(iVar6 + 0x10fac1908) = iVar8 - iVar2 * iVar1;
  }
  *(int4 *)(iVar7 * 0x30 + 0x10fac190c) = *(int4 *)(iVar7 * 0x30 + 0x10fac190c) + -1;
  func_0x00010f93cbf0(0x1e,xVar3);
code_r0x00010f9488c8:
  if (iVar4 == -0x460000) {
    return -0x120000;
  }
  if (iVar4 == -0x340000) {
    iVar4 = -0x310000;
  }
  return iVar4;
}
