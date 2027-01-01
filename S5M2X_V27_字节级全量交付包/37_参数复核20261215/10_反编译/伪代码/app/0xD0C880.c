
uint4 F_D0C880(char param_1)

{
  int8 iVar1;
  
  iVar1 = 0;
  do {
    if (*(char *)(iRam000000011d7428c0 + iVar1 + 8) == param_1) {
      return (uint4)iVar1 & 0xff;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 4);
  return 0xff;
}
