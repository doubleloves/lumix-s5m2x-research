
char F_AF0780(uint8 param_1)

{
  uint4 uVar1;
  uint4 uVar2;
  char cVar3;
  
  param_1 = param_1 & 0xff;
  uVar1 = *(uint4 *)(iRam000000011d526808 + param_1 * 4) & 0xff;
  uVar2 = *(uint4 *)(*(int8 *)(iRam000000011d526818 + param_1 * 8) + 4);
  if (uVar1 == 1) {
    uVar1 = *(uint4 *)(iRam000000011d526810 + param_1 * 0x18) & 0xff;
    cVar3 = '\0';
    if (uVar1 != 0) {
      cVar3 = '\x01';
      if (uVar1 != 1) {
        cVar3 = '\x04';
      }
      return cVar3;
    }
  }
  else {
    cVar3 = '\x04';
    if (uVar1 == 0) {
      if ((uVar2 & 0x108) == 0x108) {
        return '\x02';
      }
      cVar3 = ((uVar2 & 0x20) == 0) + '\x03';
    }
  }
  return cVar3;
}
