
void F_7A9C50(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1dfce8;
  cVar2 = func_0x00011d1d92f0(0x409,*(uint1 *)(*(int8 *)(iRam000000011d1dfce8 + 0xf8) + 0x6e) >> 6 & 1,
                              **(xunknown4 **)(iRam000000011d1dfce8 + 0x100),
                              (*(xunknown4 **)(iRam000000011d1dfce8 + 0x100))[1],xRam000000011d1dfcf0,param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0xf8);
    if (((*(uint1 *)(iVar3 + 0x6e) >> 6 & 1) != 0) && (*(int4 *)(iRam000000011d1dfcf8 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1dfd08,xRam000000011d1dfd00,0x15c4);
      iVar3 = *(int8 *)(iVar1 + 0xf8);
    }
    *(uint1 *)(iVar3 + 0x6e) = *(uint1 *)(iVar3 + 0x6e) & 0xbf;
  }
  return;
}
