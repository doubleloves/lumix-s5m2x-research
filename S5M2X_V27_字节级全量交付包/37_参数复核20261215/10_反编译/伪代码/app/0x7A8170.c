
void F_7A8170(code *param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1de248;
  if (*piRam000000011d1de238 != 0) {
    iVar3 = *(int8 *)(iRam000000011d1de248 + 0x10);
    cVar2 = func_0x00011d1d92f0(0x102,*(uint1 *)(iVar3 + 0x86) & 1,*(xunknown4 *)(iVar3 + 0x88),
                                *(xunknown4 *)(iVar3 + 0x8c),xRam000000011d1de250,param_1);
    if (cVar2 == '\0') {
      iVar3 = *(int8 *)(iVar1 + 0x10);
      if (((*(uint1 *)(iVar3 + 0x86) & 1) != 0) && (*(int4 *)(iRam000000011d1de258 + 0x78) == 0x101)) {
        func_0x00011d3c1450(0,xRam000000011d1de268,xRam000000011d1de260,0x901);
        iVar3 = *(int8 *)(iVar1 + 0x10);
      }
      *(uint1 *)(iVar3 + 0x86) = *(uint1 *)(iVar3 + 0x86) & 0xfe;
    }
    return;
  }
  func_0x00011d1f3da0(xRam000000011d1de240);
  if (param_1 == (code *)0x0) {
    *pxRam000000011d1d5408 = 1;
    return;
  }
  (*param_1)();
  *pxRam000000011d1d5408 = 1;
  return;
}
