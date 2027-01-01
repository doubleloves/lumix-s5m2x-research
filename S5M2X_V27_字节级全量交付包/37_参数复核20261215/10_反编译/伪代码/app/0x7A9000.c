
void F_7A9000(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1df098;
  iVar3 = *(int8 *)(iRam000000011d1df098 + 0xc0);
  cVar2 = func_0x00011d1d92f0(0x112,*(uint1 *)(iVar3 + 0x12) >> 2 & 1,*(xunknown4 *)(iVar3 + 0xa0),
                              *(xunknown4 *)(iVar3 + 0xa4),xRam000000011d1df0a0,param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0xc0);
    if (((*(uint1 *)(iVar3 + 0x12) >> 2 & 1) != 0) && (*(int4 *)(iRam000000011d1df0a8 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1df0b8,xRam000000011d1df0b0,0xec8);
      iVar3 = *(int8 *)(iVar1 + 0xc0);
    }
    *(uint1 *)(iVar3 + 0x12) = *(uint1 *)(iVar3 + 0x12) & 0xfb;
  }
  return;
}
