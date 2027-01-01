
void F_8A7F90(xunknown8 *param_1,xunknown4 *param_2,int4 param_3)

{
  uint4 *puVar1;
  int8 iVar2;
  char cVar3;
  int8 iVar4;
  
  iVar2 = iRam000000011d2ddfc0;
  puVar1 = puRam000000011d2ddfb8;
  iVar4 = iRam000000011d2ddfc0 + (uint8)*puRam000000011d2ddfb8 * 0x20;
  if (*(char *)(iVar4 + 0x14) != '\0' || *(int4 *)(iVar4 + 0x18) != param_3 * 0x100000) {
    cVar3 = F_8A75B0(iVar4);
    if (cVar3 != '\0') {
      func_0x00011d2dd420(1,param_3 * 0x100000,iVar4);
    }
    iVar4 = iVar2 + (uint8)*puVar1 * 0x20;
  }
  *param_1 = *(xunknown8 *)(iVar4 + 8);
  *param_2 = *(xunknown4 *)(iVar2 + (uint8)*puVar1 * 0x20 + 0x10);
  *puVar1 = (*puVar1 + 1) % 8;
  return;
}
