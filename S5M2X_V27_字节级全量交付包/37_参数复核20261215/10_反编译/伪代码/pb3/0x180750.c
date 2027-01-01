
int8 F_180750(int8 param_1)

{
  int8 iVar1;
  uint8 uVar2;
  uint8 uVar3;
  
  uVar2 = *(uint8 *)(param_1 + 0x18);
  uVar3 = *(uint8 *)(param_1 + 0x20);
  iVar1 = (*(int8 *)(param_1 + 0x10) + uVar3) - uVar2;
  if (uVar2 < uVar3) {
    iVar1 = uVar3 - uVar2;
  }
  return *(int8 *)(param_1 + 0x10) - iVar1;
}
