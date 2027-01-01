
void F_30F50(void)

{
  uint4 uVar1;
  int8 iVar2;
  xunknown8 xVar3;
  xunknown8 xVar4;
  
  xVar3 = xRam000000010f957008;
  iVar2 = iRam000000010f957000;
  uVar1 = *(uint4 *)(iRam000000010f957000 + 0x3fe144);
  xVar4 = func_0x00010f94cab0(xRam000000010f957008);
  *(uint4 *)(iVar2 + 0x3fe144) = *(uint4 *)(iVar2 + 0x3fe144) & 0xffffff00 | uVar1 >> 0x18 & 0xfe;
  func_0x00010f94cb00(xVar3);
  func_0x00010f94ca18(xVar4);
  uVar1 = *(uint4 *)(iVar2 + 0x3fe154);
  xVar4 = func_0x00010f94cab0(xVar3);
  *(uint4 *)(iVar2 + 0x3fe154) = *(uint4 *)(iVar2 + 0x3fe154) & 0xffffff00 | uVar1 >> 0x18 & 0xfe;
  func_0x00010f94cb00(xVar3);
  func_0x00010f94ca18(xVar4);
  *(uint4 *)(iRam000000010f957010 + 0x20ac) = *(uint4 *)(iRam000000010f957010 + 0x20ac) | 0xc000000;
  return;
}
