
void F_7A9A10(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1dfaa8;
  cVar2 = func_0x00011d1d92f0(0x407,*(uint1 *)(*(int8 *)(iRam000000011d1dfaa8 + 0xf8) + 0x6f) >> 2 & 1,
                              *(xunknown4 *)(*(int8 *)(iRam000000011d1dfaa8 + 0x100) + 0x20),
                              *(xunknown4 *)(*(int8 *)(iRam000000011d1dfaa8 + 0x100) + 0x24),xRam000000011d1dfab0,
                              param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0xf8);
    if (((*(uint1 *)(iVar3 + 0x6f) >> 2 & 1) != 0) && (*(int4 *)(iRam000000011d1dfab8 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1dfac8,xRam000000011d1dfac0,0x151e);
      iVar3 = *(int8 *)(iVar1 + 0xf8);
    }
    *(uint1 *)(iVar3 + 0x6f) = *(uint1 *)(iVar3 + 0x6f) & 0xfb;
  }
  return;
}
