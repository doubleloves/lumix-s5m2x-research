
void F_7AA790(code *param_1)

{
  int8 iVar1;
  char cVar2;
  uint1 *puVar3;
  
  iVar1 = iRam000000011d1e0848;
  puVar3 = *(uint1 **)(iRam000000011d1e0848 + 0x180);
  if (-1 < **(char **)(iRam000000011d1e0848 + 0x18)) {
    cVar2 = func_0x00011d1d92f0(0x602,*puVar3 >> 1 & 1,*(xunknown4 *)(puVar3 + 0xc),*(xunknown4 *)(puVar3 + 0x10),
                                xRam000000011d1e0850,param_1);
    if (cVar2 == '\0') {
      puVar3 = *(uint1 **)(iVar1 + 0x180);
      if (((*puVar3 & 1) != 0) && (*(int4 *)(iRam000000011d1e0858 + 0x78) == 0x101)) {
        func_0x00011d3c1450(0,xRam000000011d1e0868,xRam000000011d1e0860,0x1f82);
        puVar3 = *(uint1 **)(iVar1 + 0x180);
      }
      *puVar3 = *puVar3 & 0xfd;
    }
    return;
  }
  *puVar3 = *puVar3 & 0xfd;
  if (param_1 == (code *)0x0) {
    *pxRam000000011d1d5408 = 1;
    return;
  }
  (*param_1)();
  *pxRam000000011d1d5408 = 1;
  return;
}
