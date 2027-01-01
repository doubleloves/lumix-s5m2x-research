
uint1 F_5DCFA0(void)

{
  char cVar1;
  
  cVar1 = func_0x00011cfe78e0();
  if (((cVar1 == '\0') || (*pcRam000000011d012fe0 != '\0')) || (cVar1 = func_0x00011d033ea0(), cVar1 != '\0')) {
    return 0;
  }
  cVar1 = func_0x00011cfe78c0();
  if (((cVar1 == '\0') || (cVar1 = func_0x00011d033ea0(), cVar1 != '\0')) ||
     ((uint1)(*(char *)(iRam000000011d012f90 + 0x16b7) - 2U) < 2)) {
    return 0;
  }
  return *(uint1 *)(iRam000000011d012f98 + 10) >> 2 & 1;
}
