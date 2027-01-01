
int8 F_37B650(void)

{
  uint4 uVar1;
  int8 iVar2;
  
  iVar2 = iRam000000011cdb1698;
  uVar1 = (*puRam000000011cdb1690 + 1) % 7;
  *(int2 *)(iRam000000011cdb1698 + (int8)(int4)uVar1 * 0xdc) = (int2)uVar1;
  return iVar2 + (int8)(int4)uVar1 * 0xdc;
}
