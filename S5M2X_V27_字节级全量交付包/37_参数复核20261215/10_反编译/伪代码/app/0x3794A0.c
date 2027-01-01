
uint1 F_3794A0(void)

{
  int4 iVar1;
  int4 iVar2;
  uint1 uVar3;
  
  if (*(int4 *)(iRam000000011cdaf500 + 0x6f0) == 1) {
    if ((*(uint1 *)(iRam000000011cdaf500 + 0x706) & 0x22) == 0x22) {
      iVar2 = (int4)*(int2 *)(iRam000000011cdaf500 + 0x720) -
              (int4)*(int2 *)(*(int8 *)(iRam000000011cdaf508 + 0x3070) + 0x28);
      iVar1 = -iVar2;
      if (-1 < iVar2) {
        iVar1 = iVar2;
      }
      uVar3 = *(uint1 *)(iRam000000011cdaf500 + 0x706) >> 2 & 1;
      if (iVar1 < 0x2a) {
        uVar3 = 1;
      }
      return uVar3;
    }
  }
  return 0;
}
