
void F_7AA570(xunknown8 param_1)

{
  int8 iVar1;
  int8 iVar2;
  char cVar3;
  xunknown8 xVar4;
  uint1 *puVar5;
  
  iVar1 = iRam000000011d1e0670;
  puVar5 = *(uint1 **)(iRam000000011d1e0670 + 0x18);
  cVar3 = func_0x00011d1d92f0(0x119,*puVar5 >> 7,*(xunknown4 *)(puVar5 + 0x3c),*(xunknown4 *)(puVar5 + 0x40),
                              xRam000000011d1e0678,param_1);
  iVar2 = iRam000000011d1e0680;
  if (cVar3 != '\0') {
    return;
  }
  xVar4 = func_0x00011d1be990(*(xunknown2 *)(iRam000000011d1e0680 + 0x7c),0);
  cVar3 = func_0x00011d1be920(*(xunknown2 *)(iVar2 + 0x7c),0);
  if (cVar3 != '\0') {
    func_0x00011d1d7c80(xVar4);
    **(uint1 **)(iVar1 + 0x18) = **(uint1 **)(iVar1 + 0x18) | 0x80;
    return;
  }
  *(xunknown1 *)(iVar2 + 0x398) = 0;
  puVar5 = *(uint1 **)(iVar1 + 0x18);
  if (((char)*puVar5 < '\0') && (*(int4 *)(iVar2 + 0x78) == 0x101)) {
    func_0x00011d3c1450(0,xRam000000011d1e0690,xRam000000011d1e0688,0x1ecd);
    puVar5 = *(uint1 **)(iVar1 + 0x18);
  }
  *puVar5 = *puVar5 & 0x7f;
  return;
}
