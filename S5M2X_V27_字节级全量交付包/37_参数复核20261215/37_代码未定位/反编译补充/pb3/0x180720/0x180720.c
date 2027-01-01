
int8 F_180720(int8 param_1)

{
  uint8 uVar1;
  uint8 uVar2;
  
  uVar1 = *(uint8 *)(param_1 + 0x18);
  uVar2 = *(uint8 *)(param_1 + 0x20);
  if (uVar1 < uVar2) {
    return uVar2 - uVar1;
  }
  return (uVar2 + *(int8 *)(param_1 + 0x10)) - uVar1;
}
