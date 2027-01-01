
xunknown8 F_38DD80(void)

{
  char cVar1;
  uint1 *puVar2;
  xunknown8 xVar3;
  int8 iVar4;
  
  func_0x00011cdbf390(0);
  if (*piRam000000011cdc3e30 != 0) {
    func_0x00011cdc2d10();
  }
  cVar1 = func_0x00011cdc02f0();
  xVar3 = 10;
  if (cVar1 != '\0') {
    iVar4 = 0x11cdc3000;
    if ((**(uint1 **)(iRam000000011cdc3e38 + 0x7a0) >> 4 & 1) == 0) {
      func_0x00011cdc3d40();
    }
    iVar4 = *(int8 *)(iVar4 + 0xe38);
    *(uint1 *)(iVar4 + 0x6f9) = *(uint1 *)(iVar4 + 0x6f9) | 8;
    puVar2 = *(uint1 **)(iVar4 + 0x7c8);
    if ((*(uint1 *)(iRam000000011cdc3e40 + 0xddc) & 1) == 0) {
      *puVar2 = *puVar2 | 8;
      return 4;
    }
    *puVar2 = *puVar2 | 4;
    xVar3 = 4;
  }
  return xVar3;
}
