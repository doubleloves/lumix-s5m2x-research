
void F_270FA0(int8 param_1,uint8 param_2)

{
  int8 iVar1;
  
  iVar1 = *(uint8 *)(param_1 + 0x10) - (param_2 & 0xffffffff);
  if (*(uint8 *)(param_1 + 0x10) < (param_2 & 0xffffffff) + *(int8 *)(param_1 + 0x18)) {
    iVar1 = iVar1 + (uint8)*(uint4 *)(param_1 + 0x20);
  }
  *(int8 *)(param_1 + 0x10) = iVar1;
  return;
}
