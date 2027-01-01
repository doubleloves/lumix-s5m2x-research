
uint1 F_374BD0(void)

{
  int8 iVar1;
  char cVar2;
  uint1 uVar3;
  
  iVar1 = iRam000000011cdaac38;
  if ((((*(char *)(iRam000000011cdaac38 + 0xaa0) == '\b') && (*(int4 *)(iRam000000011cdaac40 + 0x6f0) == 1)) &&
      (cVar2 = func_0x00011cd5d600(), cVar2 == '\x02')) && (*(int4 *)(iVar1 + 0x9ec) == 0)) {
    uVar3 = func_0x00011d272180(xRam000000011cdaac48);
    uVar3 = uVar3 ^ 1;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}
