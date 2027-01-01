
void F_7AA6B0(code *param_1)

{
  int8 iVar1;
  char cVar2;
  uint1 *puVar3;
  
  iVar1 = iRam000000011d1e0768;
  puVar3 = *(uint1 **)(iRam000000011d1e0768 + 0x180);
  if ((*(uint1 *)(*(int8 *)(iRam000000011d1e0768 + 0x18) + 1) & 1) == 0) {
    cVar2 = func_0x00011d1d92f0(0x601,*puVar3 & 1,*(xunknown4 *)(puVar3 + 4),*(xunknown4 *)(puVar3 + 8),
                                xRam000000011d1e0770,param_1);
    if (cVar2 == '\0') {
      puVar3 = *(uint1 **)(iVar1 + 0x180);
      if (((*puVar3 & 1) != 0) && (*(int4 *)(iRam000000011d1e0778 + 0x78) == 0x101)) {
        func_0x00011d3c1450(0,xRam000000011d1e0788,xRam000000011d1e0780,0x1f1e);
        puVar3 = *(uint1 **)(iVar1 + 0x180);
      }
      *puVar3 = *puVar3 & 0xfe;
    }
    return;
  }
  *puVar3 = *puVar3 & 0xfe;
  if (param_1 == (code *)0x0) {
    *pxRam000000011d1d5408 = 1;
    return;
  }
  (*param_1)();
  *pxRam000000011d1d5408 = 1;
  return;
}
