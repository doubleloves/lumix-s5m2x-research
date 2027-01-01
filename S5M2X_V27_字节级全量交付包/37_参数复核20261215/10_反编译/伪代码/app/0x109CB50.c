
void F_109CB50(uint8 param_1,uint4 param_2)

{
  int8 iVar1;
  
  iVar1 = iRam000000011dad2b78 + (param_1 & 0xff) * 0x80000;
  *(uint4 *)(iVar1 + 0x9058) = *(uint4 *)(iVar1 + 0x9058) & 0xfffffffe | param_2 & 1;
  return;
}
