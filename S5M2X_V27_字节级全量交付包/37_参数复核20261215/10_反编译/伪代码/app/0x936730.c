
char F_936730(void)

{
  char cVar1;
  
  cVar1 = *(char *)(iRam000000011d36c760 + 0x2f47);
  if (((cVar1 != '\0') && (*(char *)(iRam000000011d36c760 + 0x2f39) != '\x16')) &&
     (*(char *)(iRam000000011d36c760 + 0x2f39) != -0x5a)) {
    cVar1 = '\0';
  }
  return cVar1;
}
