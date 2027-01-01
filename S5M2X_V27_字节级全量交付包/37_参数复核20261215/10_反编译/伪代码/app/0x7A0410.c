
int4 F_7A0410(uint4 param_1)

{
  uint4 uVar1;
  uint2 uVar2;
  bool bVar3;
  int4 iVar4;
  uint4 uVar5;
  
  uVar1 = (uint4)*(uint2 *)(iRam000000011d1d64b0 + 0xac96);
  if (*(uint2 *)(iRam000000011d1d64b0 + 0xac96) == 0) {
    uVar1 = param_1 & 0xffff;
  }
  uVar2 = *(uint2 *)(iRam000000011d1d64b0 + 0xac9a);
  uVar5 = (uint4)uVar2;
  *(xunknown4 *)(iRam000000011d1d64b8 + 0x80) = 0;
  iVar4 = *(int4 *)(iRam000000011d1d64c0 + (uint8)(uVar1 >> 0xc) * 4);
  if (uVar2 == 0) {
    uVar5 = *(uint4 *)(iRam000000011d1d64c8 + (uint8)(uVar1 >> 0xc) * 4);
  }
  *(uint4 *)(iRam000000011d1d64b8 + 0x78) = uVar5;
  if (iVar4 == 3) {
    if (0x7ff < (uVar1 & 0xfff)) {
      return 2;
    }
    iVar4 = 1;
    bVar3 = true;
  }
  else {
    bVar3 = iVar4 == 1;
  }
  if (bVar3 && uVar1 != 0x1003) {
    *(xunknown4 *)(iRam000000011d1d64b8 + 0x80) = 1;
  }
  return iVar4;
}
