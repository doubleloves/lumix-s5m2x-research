
xunknown8 F_180660(int8 param_1,uint8 param_2)

{
  int8 iVar1;
  int8 iVar2;
  uint8 uVar3;
  uint8 uVar4;
  
  iVar2 = *(int8 *)(param_1 + 0x10);
  uVar3 = *(uint8 *)(param_1 + 0x18);
  uVar4 = *(uint8 *)(param_1 + 0x20);
  iVar1 = (iVar2 + uVar4) - uVar3;
  if (uVar3 < uVar4) {
    iVar1 = uVar4 - uVar3;
  }
  if ((uint8)(iVar2 - iVar1) < param_2) {
    return 2;
  }
  param_2 = param_2 + uVar4;
  *(uint8 *)(param_1 + 0x20) = param_2;
  if ((uint8)(iVar2 + *(int8 *)(param_1 + 8)) <= param_2) {
    *(uint8 *)(param_1 + 0x20) = param_2 - iVar2;
  }
  return 0;
}
