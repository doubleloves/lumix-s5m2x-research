
uint4 F_31E30(void)

{
  uint4 uVar1;
  int8 iVar2;
  xunknown8 xVar3;
  
  iVar2 = iRam000000010f957e60;
  *(uint4 *)(iRam000000010f957e60 + 0x20a4) = *(uint4 *)(iRam000000010f957e60 + 0x20a4) | 0x3000000;
  *(uint4 *)(iVar2 + 0x20a4) = *(uint4 *)(iVar2 + 0x20a4) | 0xc000000;
  xVar3 = func_0x00010f959cc0(*pxRam000000010f957e68,1);
  uVar1 = (uint4)((uint8)xVar3 >> 0x10) & 0xffff | 0xffff0000;
  if (-1 < (int4)(uint4)xVar3) {
    uVar1 = (uint4)xVar3;
  }
  return uVar1;
}
