
void F_7A8780(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1de818;
  iVar3 = *(int8 *)(iRam000000011d1de818 + 0x10);
  cVar2 = func_0x00011d1d92f0(0x105,*(uint1 *)(iVar3 + 0x86) >> 6 & 1,*(xunknown4 *)(iVar3 + 0xb0),
                              *(xunknown4 *)(iVar3 + 0xb4),xRam000000011d1de820,param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0x10);
    if (((*(uint1 *)(iVar3 + 0x86) >> 6 & 1) != 0) && (*(int4 *)(iRam000000011d1de828 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1de838,xRam000000011d1de830,0xc17);
      iVar3 = *(int8 *)(iVar1 + 0x10);
    }
    *(uint1 *)(iVar3 + 0x86) = *(uint1 *)(iVar3 + 0x86) & 0xbf;
  }
  return;
}
