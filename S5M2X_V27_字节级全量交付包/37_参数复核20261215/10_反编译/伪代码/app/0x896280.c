
int8 F_896280(void)

{
  xunknown4 xVar1;
  uint4 uVar2;
  int8 iVar3;
  int8 iVar4;
  
  xVar1 = *pxRam000000011d2cc300;
  func_0x00011ca3656c(xVar1);
  uVar2 = *puRam000000011d2cc308;
  *puRam000000011d2cc308 = (uVar2 + 1) % 0x24;
  func_0x00011ca369ac(xVar1);
  iVar3 = iRam000000011d2cc310;
  iVar4 = iRam000000011d2cc310 + (uint8)uVar2 * 0x18;
  *(xunknown1 *)(iVar4 + 0x15) = 0;
  *(xunknown1 *)(iVar4 + 0x16) = 0;
  return iVar3 + (uint8)uVar2 * 0x18;
}
