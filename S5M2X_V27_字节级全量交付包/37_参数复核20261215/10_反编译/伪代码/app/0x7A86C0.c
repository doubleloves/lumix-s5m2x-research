
void F_7A86C0(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1de758;
  iVar3 = *(int8 *)(iRam000000011d1de758 + 0x10);
  cVar2 = func_0x00011d1d92f0(0x104,*(uint1 *)(iVar3 + 0x86) >> 5 & 1,*(xunknown4 *)(iVar3 + 0xa8),
                              *(xunknown4 *)(iVar3 + 0xac),xRam000000011d1de760,param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0x10);
    if (((*(uint1 *)(iVar3 + 0x86) >> 5 & 1) != 0) && (*(int4 *)(iRam000000011d1de768 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1de778,xRam000000011d1de770,0xbdf);
      iVar3 = *(int8 *)(iVar1 + 0x10);
    }
    *(uint1 *)(iVar3 + 0x86) = *(uint1 *)(iVar3 + 0x86) & 0xdf;
  }
  return;
}
