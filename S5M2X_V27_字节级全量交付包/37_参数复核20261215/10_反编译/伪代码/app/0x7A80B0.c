
void F_7A80B0(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1de148;
  iVar3 = *(int8 *)(iRam000000011d1de148 + 0x10);
  cVar2 = func_0x00011d1d92f0(0x101,*(uint1 *)(iVar3 + 0x86) >> 2 & 1,*(xunknown4 *)(iVar3 + 0x98),
                              *(xunknown4 *)(iVar3 + 0x9c),xRam000000011d1de150,param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0x10);
    if (((*(uint1 *)(iVar3 + 0x86) >> 2 & 1) != 0) && (*(int4 *)(iRam000000011d1de158 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1de168,xRam000000011d1de160,0x8c3);
      iVar3 = *(int8 *)(iVar1 + 0x10);
    }
    *(uint1 *)(iVar3 + 0x86) = *(uint1 *)(iVar3 + 0x86) & 0xfb;
  }
  return;
}
