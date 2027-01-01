
void F_7A85D0(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  *(xunknown1 *)(iRam000000011d1de688 + 0xb93) = 0;
  func_0x00011d1ca070();
  func_0x00011d1d41c0(5);
  iVar1 = iRam000000011d1de690;
  cVar2 = func_0x00011d1d92f0(0x404,*(uint1 *)(*(int8 *)(iRam000000011d1de690 + 0xf8) + 0x6e) >> 7,
                              *(xunknown4 *)(*(int8 *)(iRam000000011d1de690 + 0x100) + 8),
                              *(xunknown4 *)(*(int8 *)(iRam000000011d1de690 + 0x100) + 0xc),xRam000000011d1de698,
                              param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0xf8);
    if ((*(char *)(iVar3 + 0x6e) < '\0') && (*(int4 *)(iRam000000011d1de6a0 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1de6b0,xRam000000011d1de6a8,0xb15);
      iVar3 = *(int8 *)(iVar1 + 0xf8);
    }
    *(uint1 *)(iVar3 + 0x6e) = *(uint1 *)(iVar3 + 0x6e) & 0x7f;
  }
  return;
}
