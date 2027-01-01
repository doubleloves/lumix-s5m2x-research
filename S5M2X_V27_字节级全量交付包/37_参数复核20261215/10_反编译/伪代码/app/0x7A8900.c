
void F_7A8900(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  uint1 *puVar3;
  
  iVar1 = iRam000000011d1de998;
  puVar3 = *(uint1 **)(iRam000000011d1de998 + 0x18);
  cVar2 = func_0x00011d1d92f0(0x107,*puVar3 >> 5 & 1,*(xunknown4 *)(puVar3 + 0x2c),*(xunknown4 *)(puVar3 + 0x30),
                              xRam000000011d1de9a0,param_1);
  if (cVar2 == '\0') {
    puVar3 = *(uint1 **)(iVar1 + 0x18);
    if (((*puVar3 >> 5 & 1) != 0) && (*(int4 *)(iRam000000011d1de9a8 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1de9b8,xRam000000011d1de9b0,0xca3);
      puVar3 = *(uint1 **)(iVar1 + 0x18);
    }
    *puVar3 = *puVar3 & 0xdf;
  }
  return;
}
