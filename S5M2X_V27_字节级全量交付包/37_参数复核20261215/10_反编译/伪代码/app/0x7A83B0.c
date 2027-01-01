
void F_7A83B0(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  func_0x00011d1d41c0(5);
  iVar1 = iRam000000011d1de458;
  iVar3 = *(int8 *)(iRam000000011d1de458 + 0x10);
  cVar2 = func_0x00011d1d92f0(0x103,*(uint1 *)(iVar3 + 0x86) >> 1 & 1,*(xunknown4 *)(iVar3 + 0x90),
                              *(xunknown4 *)(iVar3 + 0x94),xRam000000011d1de460,param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0x10);
    if (((*(uint1 *)(iVar3 + 0x86) >> 1 & 1) != 0) && (*(int4 *)(iRam000000011d1de468 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1de478,xRam000000011d1de470,0xa01);
      iVar3 = *(int8 *)(iVar1 + 0x10);
    }
    *(uint1 *)(iVar3 + 0x86) = *(uint1 *)(iVar3 + 0x86) & 0xfd;
  }
  return;
}
