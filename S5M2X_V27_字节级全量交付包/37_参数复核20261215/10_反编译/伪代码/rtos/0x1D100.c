
uint4 F_1D100(void)

{
  uint4 uVar1;
  uint4 uVar2;
  
  uVar1 = (*(uint4 *)(iRam000000010f943128 + 0x3fe100) & 0xff) + 1;
  uVar2 = 0;
  if (uVar1 != 0) {
    uVar2 = 100000000 / uVar1;
  }
  return uVar2;
}
