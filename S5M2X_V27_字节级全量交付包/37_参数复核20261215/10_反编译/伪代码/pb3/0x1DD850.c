
void F_1DD850(xunknown8 *param_1,int8 param_2,int8 param_3)

{
  uint4 uVar1;
  int4 iVar2;
  xunknown4 xVar3;
  int8 iVar4;
  int8 *piVar5;
  int8 iVar6;
  int8 iVar7;
  xunknown1 axStack_18 [24];
  
  func_0x00011f686a90(param_1,0x11f9db538,0x11f96a8f0);
  if (param_2 == 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96a8f0,0x9e);
    return;
  }
  if (param_3 == 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96a8f0,0x9f);
    return;
  }
  iVar4 = func_0x00011f638870(param_2);
  if (iVar4 == 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96a8f0,0xa2);
    return;
  }
  if (param_1[0x19] == 0) {
    uVar1 = *(uint4 *)(iVar4 + 0x10);
    if (uVar1 < 7) {
      if (uVar1 < 5) {
        if (uVar1 == 2) {
          func_0x00011f60edc0(param_1,axStack_18,0);
          if (*(code **)*param_1 == (code *)0x11f7e7610) {
            xVar3 = *(xunknown4 *)(param_1 + 1);
          }
          else {
            xVar3 = (**(code **)*param_1)(param_1);
          }
          iVar6 = func_0x00011f686a10(0x88,0x11ecabee8);
          if (iVar6 != 0) {
            func_0x00011f5f6ac0(iVar6,axStack_18,xVar3);
          }
code_r0x00011f5f3c84:
          param_1[0x19] = iVar6;
        }
        else {
          if (uVar1 < 3) {
            if (uVar1 == 0) {
              func_0x00011f60edc0(param_1,axStack_18,0);
              iVar6 = func_0x00011f686a10(0x80,0x11ecabee8);
              if (iVar6 != 0) {
                func_0x00011f5f8090(iVar6,axStack_18);
              }
              goto code_r0x00011f5f3af8;
            }
          }
          else {
            if (uVar1 == 3) {
              func_0x00011f60edc0(param_1,axStack_18,0);
              iVar6 = func_0x00011f686a10(0x88,0x11ecabee8);
              if (iVar6 != 0) {
                func_0x00011f5f6610(iVar6,axStack_18);
              }
code_r0x00011f5f3af8:
              param_1[0x19] = iVar6;
              goto code_r0x00011f5f38a8;
            }
            if (uVar1 == 4) {
              func_0x00011f60edc0(param_1,axStack_18,0);
              iVar6 = func_0x00011f686a10(0x90,0x11ecabee8);
              if (iVar6 != 0) {
                func_0x00011f5f6880(iVar6,axStack_18);
              }
              goto code_r0x00011f5f3a50;
            }
          }
code_r0x00011f5f3ccc:
          func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96a8f0,0xdb);
        }
      }
      else {
        func_0x00011f60edc0(param_1,axStack_18,0);
        iVar7 = func_0x00011f686a10(0x88,0x11ecabee8);
        iVar6 = 0;
        if (iVar7 == 0) {
code_r0x00011f5f3a50:
          param_1[0x19] = iVar6;
        }
        else {
          func_0x00011f5f63b0(iVar7,axStack_18,0);
          param_1[0x19] = iVar7;
        }
      }
    }
    else if (uVar1 == 8) {
      func_0x00011f60edc0(param_1,axStack_18,0);
      iVar6 = func_0x00011f686a10(0xa0,0x11ecabee8);
      if (iVar6 != 0) {
        func_0x00011f5f6e20(iVar6,axStack_18,*(xunknown4 *)(iVar4 + 100));
      }
      param_1[0x19] = iVar6;
      *(xunknown1 *)((int8)param_1 + 0xde) = 1;
    }
    else {
      if (7 < uVar1) {
        if (uVar1 != 10) {
          if (uVar1 == 0xb) {
            func_0x00011f60edc0(param_1,axStack_18,0);
            iVar6 = func_0x00011f686a10(0x90,0x11ecabee8);
            if (iVar6 != 0) {
              func_0x00011f5f61c0(iVar6,axStack_18);
            }
            goto code_r0x00011f5f3af8;
          }
          goto code_r0x00011f5f3ccc;
        }
        func_0x00011f60edc0(param_1,axStack_18,0);
        if (*(code **)*param_1 == (code *)0x11f7e7610) {
          xVar3 = *(xunknown4 *)(param_1 + 1);
        }
        else {
          xVar3 = (**(code **)*param_1)(param_1);
        }
        iVar6 = func_0x00011f686a10(0x98,0x11ecabee8);
        if (iVar6 != 0) {
          func_0x00011f5f7e10(iVar6,axStack_18,xVar3);
        }
        goto code_r0x00011f5f3c84;
      }
      func_0x00011f60edc0(param_1,axStack_18,0);
      iVar7 = func_0x00011f686a10(0x88,0x11ecabee8);
      iVar6 = 0;
      if (iVar7 == 0) goto code_r0x00011f5f3a50;
      func_0x00011f5f63b0(iVar7,axStack_18,1);
      param_1[0x19] = iVar7;
    }
  }
code_r0x00011f5f38a8:
  *(xunknown1 *)((int8)param_1 + 0xdf) = 1;
  if ((*(int4 *)(iVar4 + 0x10) - 6U < 2) || (piVar5 = (int8 *)param_1[0x19], piVar5 == (int8 *)0x0)) {
code_r0x00011f5f39a0:
    func_0x00011f5f8ca0(param_1);
    func_0x00011f60ef20(param_1);
  }
  else {
    if (*(char *)((int8)param_1 + 0xdd) != '\0') {
      if (*(char *)(iVar4 + 0x1c) != '\0') goto code_r0x00011f5f39a0;
      if (param_1[0x1c] != 0) {
        func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96a8f0,0xf8);
        if ((int8 *)param_1[0x1c] != (int8 *)0x0) {
          (**(code **)(*(int8 *)param_1[0x1c] + 0x10))();
        }
      }
      iVar6 = func_0x00011f686a10(0x20,0x11ecabee8);
      if (iVar6 != 0) {
        func_0x00011f66c340();
      }
      param_1[0x1c] = iVar6;
      iVar2 = (**(code **)(*(int8 *)param_1[0x19] + 0x28))((int8 *)param_1[0x19]);
      if (iVar2 != 0) {
        func_0x00011f6204c0(param_1[0x17],param_1[0x19] + 0x28);
        if ((int8 *)param_1[0x1c] != (int8 *)0x0) {
          (**(code **)(*(int8 *)param_1[0x1c] + 0x10))();
        }
        param_1[0x1c] = 0;
        return;
      }
      func_0x00011f66c110(param_1[0x1c],0xffffffff);
      if ((int8 *)param_1[0x1c] != (int8 *)0x0) {
        (**(code **)(*(int8 *)param_1[0x1c] + 0x10))();
      }
      piVar5 = (int8 *)param_1[0x19];
      *(xunknown1 *)((int8)param_1 + 0xdd) = 0;
      param_1[0x1c] = 0;
    }
    iVar2 = (**(code **)(*piVar5 + 0x20))(piVar5,iVar4 + 0x10,param_3);
    if (iVar2 != 0) {
      func_0x00011f6204c0(param_1[0x17],param_1[0x19] + 0x28);
    }
  }
  return;
}
