
int4 F_435240(uint4 param_1)

{
  uint4 uVar1;
  uint8 uVar2;
  uint4 uVar3;
  int8 iVar4;
  int4 iVar5;
  int4 iVar6;
  int8 iVar7;
  
  param_1 = param_1 & 0xffff;
  uVar1 = (uint4)*(uint2 *)(iRam000000011ce6b2e8 + 0x302);
  if (*(uint2 *)(iRam000000011ce6b2e8 + 0x302) < param_1) {
    uVar3 = (uint4)*(uint2 *)(iRam000000011ce6b2e8 + 0x36a);
    if (param_1 < *(uint2 *)(iRam000000011ce6b2e8 + 0x36a)) {
      uVar2 = F_434F20(param_1);
      iVar4 = iRam000000011ce6b2f0 + (uVar2 & 0xffff) * 0x18;
      iVar7 = iRam000000011ce6b2f0 + (int8)((int4)(uVar2 & 0xffff) + 1) * 0x18;
      uVar1 = (uint4)**(uint2 **)(iVar4 + 0x10);
      iVar5 = *(int4 *)(iVar4 + 4);
      uVar3 = (uint4)**(uint2 **)(iVar7 + 0x10);
      iVar6 = *(int4 *)(iVar7 + 4);
    }
    else {
      uVar1 = (uint4)*(uint2 *)(iRam000000011ce6b2e8 + 0x366);
      iVar6 = 0x56f4df;
      iVar5 = 0x5ae8ba;
    }
  }
  else {
    uVar3 = (uint4)*(uint2 *)(iRam000000011ce6b2e8 + 0x306);
    iVar6 = 0x1f40000;
    iVar5 = 0x22b8e39;
  }
  if (uVar1 != uVar3 && iVar5 != iVar6) {
    if (uVar1 < uVar3) {
      if (uVar1 < param_1) {
        if (uVar3 <= param_1) {
          return iVar6;
        }
        iVar7 = ((int8)iVar6 - (int8)iVar5) * ((int8)(int4)param_1 - (int8)(int4)uVar1);
        iVar4 = (int8)(int4)uVar3 - (int8)(int4)uVar1;
        if (iVar7 < 0) {
          iVar6 = 0;
          if (iVar4 != 0) {
            iVar6 = (int4)((iVar7 - ((iVar4 + 1) / 2 + -1)) / iVar4);
          }
          iVar5 = iVar5 + iVar6;
        }
        else {
          iVar6 = 0;
          if (iVar4 != 0) {
            iVar6 = (int4)((iVar7 + iVar4 / 2) / iVar4);
          }
          iVar5 = iVar5 + iVar6;
        }
      }
    }
    else {
      if (param_1 <= uVar3) {
        return iVar6;
      }
      if (param_1 < uVar1) {
        iVar7 = ((int8)iVar5 - (int8)iVar6) * ((int8)(int4)param_1 - (int8)(int4)uVar3);
        iVar4 = (int8)(int4)uVar1 - (int8)(int4)uVar3;
        if (iVar7 < 0) {
          iVar5 = 0;
          if (iVar4 != 0) {
            iVar5 = (int4)((iVar7 - ((iVar4 + 1) / 2 + -1)) / iVar4);
          }
          iVar5 = iVar6 + iVar5;
        }
        else {
          iVar5 = 0;
          if (iVar4 != 0) {
            iVar5 = (int4)((iVar7 + iVar4 / 2) / iVar4);
          }
          iVar5 = iVar6 + iVar5;
        }
      }
    }
  }
  return iVar5;
}
