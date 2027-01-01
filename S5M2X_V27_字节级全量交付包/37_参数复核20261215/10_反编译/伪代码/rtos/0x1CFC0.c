
uint4 F_1CFC0(void)

{
  uint4 uVar1;
  uint4 uVar2;
  int4 iVar3;
  uint4 uVar4;
  
  uVar4 = *(uint4 *)(iRam000000010f943058 + 0x3000) & 0xff;
  uVar1 = *(uint4 *)(iRam000000010f943058 + 0x3004) & 0xffff;
  uVar2 = *(uint4 *)(iRam000000010f943058 + 0x3004) >> 0x10;
  if (uVar2 == 0 || uVar2 <= uVar1) {
    uVar4 = uVar4 * 24000000;
  }
  else {
    iVar3 = 0;
    if ((uint8)uVar2 != 0) {
      iVar3 = (int4)(((uint8)uVar1 * 24000000) / (uint8)uVar2);
    }
    uVar4 = iVar3 + uVar4 * 24000000;
  }
  uVar1 = *(uint4 *)(iRam000000010f943058 + 0x3040) & 0xff;
  if ((0xf < uVar1) || ((1L << ((uint8)uVar1 & 0x3f) & 0x808aU) == 0)) {
    return 0;
  }
  uVar2 = 0;
  if (uVar1 + 1 != 0) {
    uVar2 = uVar4 / (uVar1 + 1);
  }
  return uVar2;
}
