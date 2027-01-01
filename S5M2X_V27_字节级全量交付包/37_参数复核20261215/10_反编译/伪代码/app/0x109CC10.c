
void F_109CC10(uint8 param_1,uint4 param_2)

{
  int8 iVar1;
  uint4 uVar2;
  
  iVar1 = iRam000000011dad2c30 + (param_1 & 0xff) * 0x80000;
  uVar2 = *(uint4 *)(iVar1 + 0x2000);
  *(uint4 *)(iVar1 + 0x2000) = uVar2 & 0xfffe0000 | uVar2 & 0xffff | (param_2 & 1) << 0x10;
  return;
}
