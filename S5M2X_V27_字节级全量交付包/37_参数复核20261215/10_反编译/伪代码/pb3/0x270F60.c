
void F_270F60(int8 param_1,uint8 param_2)

{
  uint8 uVar1;
  uint8 uVar2;
  uint8 uVar3;
  
  uVar1 = *(int8 *)(param_1 + 0x10) + (param_2 & 0xffffffff);
  uVar2 = (uint8)*(uint4 *)(param_1 + 0x20) + *(int8 *)(param_1 + 0x18);
  uVar3 = ((param_2 & 0xffffffff) - uVar2) + *(int8 *)(param_1 + 0x18) + *(int8 *)(param_1 + 0x10);
  if (uVar1 < uVar2) {
    uVar3 = uVar1;
  }
  *(uint8 *)(param_1 + 0x10) = uVar3;
  return;
}
