
void F_7A7FF0(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1de088;
  iVar3 = *(int8 *)(iRam000000011d1de088 + 0x10);
  cVar2 = F_7A32F0(0x100,(*(uint1 *)(iVar3 + 0x86) & 0x18) != 0,*(xunknown4 *)(iVar3 + 0xa0),
                   *(xunknown4 *)(iVar3 + 0xa4),xRam000000011d1de090,param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0x10);
    if (((*(uint1 *)(iVar3 + 0x86) & 0x18) != 0) && (*(int4 *)(iRam000000011d1de098 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1de0a8,xRam000000011d1de0a0,0x865);
      iVar3 = *(int8 *)(iVar1 + 0x10);
    }
    *(uint1 *)(iVar3 + 0x86) = *(uint1 *)(iVar3 + 0x86) & 0xe7;
  }
  return;
}
