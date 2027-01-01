
void F_104C3D0(uint8 param_1,uint4 param_2)

{
  int8 iVar1;
  
  iVar1 = iRam000000011da823f0 + (param_1 & 0xff) * 0x1000;
  *(uint4 *)(iVar1 + 0xa5c) = *(uint4 *)(iVar1 + 0xa5c) & 0xfffffffe | param_2 & 1;
  return;
}
