
char F_8A7F50(void)

{
  int8 iVar1;
  char *pcVar2;
  char cVar3;
  int8 iVar4;
  char cVar5;
  
  pcVar2 = pcRam000000011d2ddf80;
  if (*pcRam000000011d2ddf80 != '\0') {
    return *pcRam000000011d2ddf80;
  }
  iVar1 = iRam000000011d2ddf88 + 0x100;
  cVar5 = '\x01';
  iVar4 = iRam000000011d2ddf88;
  do {
    cVar3 = func_0x00011d2dd420(1,0x400000,iVar4);
    if (cVar3 == '\0') {
      cVar5 = '\0';
    }
    iVar4 = iVar4 + 0x20;
  } while (iVar4 != iVar1);
  *pcVar2 = cVar5;
  return cVar5;
}
