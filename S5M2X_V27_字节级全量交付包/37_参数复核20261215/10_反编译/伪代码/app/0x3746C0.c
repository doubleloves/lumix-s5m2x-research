
char F_3746C0(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = true;
  if (4 < *(int4 *)(iRam000000011cdaa750 + 0x175c) - 1U) {
    if (*(int2 *)(iRam000000011cdaa758 + 0x10a) != 0x201) {
      cVar1 = false;
      if ((*(uint1 *)(iRam000000011cdaa760 + 0x706) >> 2 & 1) != 0) {
        cVar1 = *(char *)(iRam000000011cdaa758 + 2) == '\x02';
      }
    }
  }
  cVar2 = func_0x00011d1d1370();
  if (cVar2 != '\0') {
    cVar1 = cVar2;
  }
  if ((uint1)(*(char *)(iRam000000011cdaa750 + 0xaa0) - 1U) < 3) {
    cVar1 = '\x01';
  }
  return cVar1;
}
