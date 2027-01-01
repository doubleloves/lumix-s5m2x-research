
void F_30EF0(void)

{
  int8 iVar1;
  
  iVar1 = iRam000000010f956f48;
  *(uint4 *)(iRam000000010f956f48 + 0x20a4) = *(uint4 *)(iRam000000010f956f48 + 0x20a4) | 0xc000;
  *(uint4 *)(iVar1 + 0x20a4) = *(uint4 *)(iVar1 + 0x20a4) | 0x3000;
  *(uint4 *)(iVar1 + 0x20ac) = *(uint4 *)(iVar1 + 0x20ac) | 3;
  *(uint4 *)(iVar1 + 0x20ac) = *(uint4 *)(iVar1 + 0x20ac) | 0x30;
  *(uint4 *)(iVar1 + 0x20ac) = *(uint4 *)(iVar1 + 0x20ac) | 0x300;
  *(uint4 *)(iVar1 + 0x20ac) = *(uint4 *)(iVar1 + 0x20ac) | 0x3000000;
  return;
}
