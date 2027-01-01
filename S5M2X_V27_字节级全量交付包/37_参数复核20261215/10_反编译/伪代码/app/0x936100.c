
void F_936100(void)

{
  char *pcVar1;
  char cVar2;
  xunknown8 xStack_8;
  
  if (*(char *)(iRam000000011d36c1b0 + 0x2f47) != '\0') {
    pcVar1 = (char *)(iRam000000011d36c1b0 + 0xcd3);
    if (*pcVar1 != *pcRam000000011d36c1b8) {
      if (*pcRam000000011d36c1b8 != '\0') {
        *(uint1 *)(iRam000000011d36c1b0 + 0x2f4c) = *(uint1 *)(iRam000000011d36c1b0 + 0x2f4c) | 4;
      }
      *pcRam000000011d36c1b8 = *pcVar1;
    }
    if (*(int4 *)(iRam000000011d36c1b0 + 0xca0) == 0) {
      func_0x00011cd16320();
      cVar2 = func_0x00011cd161f0(&xStack_8);
    }
    else {
      cVar2 = func_0x00011cd161f0(&xStack_8);
    }
    if ((cVar2 != '\0') && (func_0x00011d26a2e0(9,1,xStack_8), (*(uint1 *)(iRam000000011d36c1b0 + 0x2f4c) & 1) == 0))
    {
      *(xunknown1 *)(iRam000000011d36c1b0 + 0x2f47) = 0;
      return;
    }
  }
  return;
}
