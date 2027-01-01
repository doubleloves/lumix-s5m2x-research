
/* WARNING: Possible PIC construction at 0x00011f5825e0: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011f582650: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011f5825e4) */
/* WARNING: Removing unreachable block (ram,0x00011f582654) */

int8 * F_16C4A0(int8 *param_1)

{
  int4 iVar1;
  int8 *piVar2;
  int8 *piVar3;
  uint4 uVar4;
  int8 *piVar5;
  uint4 uVar6;
  
  *param_1 = 0x11f9bc208;
  if ((int8 *)param_1[0x31] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x31] + 8))();
    param_1[0x31] = 0;
  }
  if ((int8 *)param_1[0x33] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x33] + 0x80))();
    param_1[0x33] = 0;
  }
  if ((int8 *)param_1[0x32] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x32] + 8))();
    param_1[0x32] = 0;
  }
  if ((int8 *)param_1[0x39] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x39] + 8))();
    param_1[0x39] = 0;
  }
  uVar4 = *(uint4 *)((int8)param_1 + 0x184);
  if (uVar4 != 0) {
    piVar5 = param_1 + 0x34;
    uVar6 = 0;
    do {
      piVar3 = (int8 *)*piVar5;
      uVar6 = uVar6 + 1;
      if (piVar3 != (int8 *)0x0) {
        (**(code **)(*piVar3 + 8))(piVar3);
        *piVar5 = 0;
        uVar4 = *(uint4 *)((int8)param_1 + 0x184);
      }
      piVar5 = piVar5 + 1;
    } while (uVar6 < uVar4);
  }
  if ((int8 *)param_1[0x37] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x37] + 8))();
    param_1[0x37] = 0;
  }
  if ((int8 *)param_1[0x38] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[0x38] + 8))();
    param_1[0x38] = 0;
  }
  piVar5 = param_1 + 0x67;
  iVar1 = func_0x00011f570020(piVar5);
  if (iVar1 != 0) {
    while (iVar1 = func_0x00011f570020(piVar5), iVar1 != 0) {
      piVar3 = (int8 *)func_0x00011f56fe90(piVar5);
      if (piVar3 != (int8 *)0x0) {
        if (*(code **)(*piVar3 + 8) == (code *)0x11f7e5c70) {
          *piVar3 = 0x11f9bc158;
          return piVar3;
        }
        (**(code **)(*piVar3 + 8))();
      }
    }
  }
  piVar3 = param_1 + 0x6d;
  iVar1 = func_0x00011f570020(piVar3);
  if (iVar1 != 0) {
    while (iVar1 = func_0x00011f570020(piVar3), iVar1 != 0) {
      piVar2 = (int8 *)func_0x00011f56fe90(piVar3);
      if (piVar2 != (int8 *)0x0) {
        if (*(code **)(*piVar2 + 8) == (code *)0x11f7e5cb0) {
          *piVar2 = 0x11f9bc1b0;
          return piVar2;
        }
        (**(code **)(*piVar2 + 8))();
      }
    }
  }
  param_1[0x6d] = 0x11f9bc1d0;
  func_0x00011f56fee0(piVar3);
  param_1[0x67] = 0x11f9bc178;
  func_0x00011f56fee0(piVar5);
  func_0x00011f596330(param_1 + 0x2c);
  *param_1 = 0x11f9bac30;
  if (param_1[1] != 0) {
    func_0x00011f5718d0(param_1,1);
  }
  func_0x00011f562cc0(param_1 + 2);
  return param_1;
}
