
xunknown8 F_1089240(int8 param_1,int8 param_2)

{
  uint4 *puVar1;
  int8 iVar2;
  
  iVar2 = 0;
  puVar1 = (uint4 *)(param_2 + 0x58);
  do {
    *(uint4 *)(param_1 + ((int8)(int4)iVar2 + 8) * 4) = *puVar1 & 1;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 1;
  } while (iVar2 != 8);
  return 0;
}
