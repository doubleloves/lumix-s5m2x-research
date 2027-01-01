
void F_7A8840(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  uint1 *puVar3;
  
  iVar1 = iRam000000011d1de8d8;
  puVar3 = *(uint1 **)(iRam000000011d1de8d8 + 0x18);
  cVar2 = func_0x00011d1d92f0(0x106,*puVar3 >> 4 & 1,*(xunknown4 *)(puVar3 + 0x24),*(xunknown4 *)(puVar3 + 0x28),
                              xRam000000011d1de8e0,param_1);
  if (cVar2 == '\0') {
    puVar3 = *(uint1 **)(iVar1 + 0x18);
    if (((*puVar3 >> 4 & 1) != 0) && (*(int4 *)(iRam000000011d1de8e8 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1de8f8,xRam000000011d1de8f0,0xc64);
      puVar3 = *(uint1 **)(iVar1 + 0x18);
    }
    *puVar3 = *puVar3 & 0xef;
  }
  return;
}
