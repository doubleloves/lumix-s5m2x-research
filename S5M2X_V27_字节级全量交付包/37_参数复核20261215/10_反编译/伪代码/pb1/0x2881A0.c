
uint2 F_2881A0(int8 param_1,int4 param_2)

{
  int8 iVar1;
  uint1 uVar2;
  uint2 uVar3;
  int8 iVar4;
  
  iVar4 = *(int8 *)(param_1 + 8);
  if (*(int4 *)(param_1 + 0x78) == 0) {
    iVar1 = (int8)param_2 + -1 + (int8)*(int4 *)(param_1 + 0x68);
    uVar2 = *(uint1 *)(iVar4 + iVar1);
    uVar3 = (uint2)uVar2;
    if (param_2 == 2) {
      uVar3 = CONCAT11(uVar2,*(xunknown1 *)(iVar4 + iVar1 + -1));
    }
    *(int4 *)(param_1 + 100) = *(int4 *)(param_1 + 100) - param_2;
    *(int4 *)(param_1 + 0x68) = *(int4 *)(param_1 + 0x68) + param_2;
    return uVar3;
  }
  iVar1 = (int8)param_2 + -1 + (int8)*(int4 *)(param_1 + 0x80);
  uVar2 = *(uint1 *)(iVar4 + iVar1);
  uVar3 = (uint2)uVar2;
  if (param_2 == 2) {
    uVar3 = CONCAT11(uVar2,*(xunknown1 *)(iVar4 + iVar1 + -1));
  }
  *(int4 *)(param_1 + 0x7c) = *(int4 *)(param_1 + 0x7c) - param_2;
  *(int4 *)(param_1 + 0x80) = param_2 + *(int4 *)(param_1 + 0x80);
  return uVar3;
}
