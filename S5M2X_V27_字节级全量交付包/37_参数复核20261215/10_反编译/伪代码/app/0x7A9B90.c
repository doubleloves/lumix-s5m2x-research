
void F_7A9B90(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1dfc28;
  cVar2 = func_0x00011d1d92f0(0x408,*(uint1 *)(*(int8 *)(iRam000000011d1dfc28 + 0xf8) + 0x6f) >> 3 & 1,
                              *(xunknown4 *)(*(int8 *)(iRam000000011d1dfc28 + 0x100) + 0x28),
                              *(xunknown4 *)(*(int8 *)(iRam000000011d1dfc28 + 0x100) + 0x2c),xRam000000011d1dfc30,
                              param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0xf8);
    if (((*(uint1 *)(iVar3 + 0x6f) >> 3 & 1) != 0) && (*(int4 *)(iRam000000011d1dfc38 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1dfc48,xRam000000011d1dfc40,0x157d);
      iVar3 = *(int8 *)(iVar1 + 0xf8);
    }
    *(uint1 *)(iVar3 + 0x6f) = *(uint1 *)(iVar3 + 0x6f) & 0xf7;
  }
  return;
}
