
void F_7A9890(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1df928;
  cVar2 = func_0x00011d1d92f0(0x406,*(uint1 *)(*(int8 *)(iRam000000011d1df928 + 0xf8) + 0x6f) >> 1 & 1,
                              *(xunknown4 *)(*(int8 *)(iRam000000011d1df928 + 0x100) + 0x18),
                              *(xunknown4 *)(*(int8 *)(iRam000000011d1df928 + 0x100) + 0x1c),xRam000000011d1df930,
                              param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0xf8);
    if (((*(uint1 *)(iVar3 + 0x6f) >> 1 & 1) != 0) && (*(int4 *)(iRam000000011d1df938 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1df948,xRam000000011d1df940,0x1498);
      iVar3 = *(int8 *)(iVar1 + 0xf8);
    }
    *(uint1 *)(iVar3 + 0x6f) = *(uint1 *)(iVar3 + 0x6f) & 0xfd;
  }
  return;
}
