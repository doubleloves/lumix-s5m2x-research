
void F_109CCA0(uint8 param_1,uint4 param_2)

{
  int8 iVar1;
  uint4 uVar2;
  
  iVar1 = iRam000000011dad2cc0 + (param_1 & 0xff) * 0x80000;
  uVar2 = *(uint4 *)(iVar1 + 0x2000);
  *(uint4 *)(iVar1 + 0x2000) = uVar2 & 0xfff00000 | uVar2 & 0x7ffff | (param_2 & 1) << 0x13;
  return;
}
