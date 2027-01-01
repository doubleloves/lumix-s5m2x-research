
void F_109CC40(uint8 param_1,uint4 param_2)

{
  int8 iVar1;
  uint4 uVar2;
  
  iVar1 = iRam000000011dad2c60 + (param_1 & 0xff) * 0x80000;
  uVar2 = *(uint4 *)(iVar1 + 0x2000);
  *(uint4 *)(iVar1 + 0x2000) = uVar2 & 0xfffc0000 | uVar2 & 0x1ffff | (param_2 & 1) << 0x11;
  return;
}
