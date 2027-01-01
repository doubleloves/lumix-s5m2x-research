
xunknown8 F_107F850(uint4 param_1,char param_2,char param_3)

{
  int8 iVar1;
  char cVar2;
  
  if (2 < param_1) {
    return 0xe000001;
  }
  if (param_2 != '\0') {
    cVar2 = '\0';
    iVar1 = iRam000000011dab58e0 + (uint8)param_1 * 0x8000;
    do {
      cVar2 = cVar2 + '\x01';
      *(xunknown4 *)(iVar1 + 0x200060) = 1;
    } while (param_2 != cVar2);
  }
  if (param_3 != '\0') {
    cVar2 = '\0';
    iVar1 = iRam000000011dab58e0 + (uint8)param_1 * 0x8000;
    do {
      cVar2 = cVar2 + '\x01';
      *(xunknown4 *)(iVar1 + 0x200064) = 1;
    } while (param_3 != cVar2);
  }
  return 0;
}
