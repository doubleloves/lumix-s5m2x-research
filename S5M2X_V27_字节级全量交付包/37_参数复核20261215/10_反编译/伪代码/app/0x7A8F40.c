
void F_7A8F40(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1defd8;
  iVar3 = *(int8 *)(iRam000000011d1defd8 + 0xc0);
  cVar2 = func_0x00011d1d92f0(0x111,*(uint1 *)(iVar3 + 0x12) >> 1 & 1,*(xunknown4 *)(iVar3 + 0x98),
                              *(xunknown4 *)(iVar3 + 0x9c),xRam000000011d1defe0,param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0xc0);
    if (((*(uint1 *)(iVar3 + 0x12) >> 1 & 1) != 0) && (*(int4 *)(iRam000000011d1defe8 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1deff8,xRam000000011d1deff0,0xe9d);
      iVar3 = *(int8 *)(iVar1 + 0xc0);
    }
    *(uint1 *)(iVar3 + 0x12) = *(uint1 *)(iVar3 + 0x12) & 0xfd;
  }
  return;
}
