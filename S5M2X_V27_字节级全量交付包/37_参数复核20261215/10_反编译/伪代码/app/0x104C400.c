
void F_104C400(uint8 param_1,uint4 param_2)

{
  int8 iVar1;
  uint4 uVar2;
  
  iVar1 = iRam000000011da82420 + (param_1 & 0xff) * 0x1000;
  uVar2 = *(uint4 *)(iVar1 + 0xa5c);
  *(uint4 *)(iVar1 + 0xa5c) = uVar2 & 0xfffffffc | uVar2 & 1 | (param_2 & 1) << 1;
  return;
}
