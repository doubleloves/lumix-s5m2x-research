
void F_5CC650(uint4 param_1)

{
  int8 iVar1;
  
  iVar1 = iRam000000011d0026b0;
  if (*(char *)(iRam000000011d0026b0 + 0x6998) != '\x01' && param_1 == 1) {
    *(xunknown1 *)(iRam000000011d0026b8 + 0x10b65) = 0;
    *(xunknown1 *)(iVar1 + 0x6999) = 0;
  }
  *(char *)(iRam000000011d0026b8 + 0x10b64) = (char)param_1;
  *(char *)(iRam000000011d0026b0 + 0x6998) = (char)param_1;
  if ((param_1 & 0xff) == 0) {
    return;
  }
  return;
}
