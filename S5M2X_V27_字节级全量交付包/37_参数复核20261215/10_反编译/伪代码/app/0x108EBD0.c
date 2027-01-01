
xunknown8 F_108EBD0(int8 param_1,uint4 *param_2)

{
  uint4 *puVar1;
  int8 iVar2;
  uint4 *puVar3;
  int8 iVar4;
  
  puVar3 = param_2 + 4;
  *(uint4 *)(param_1 + 0x1c) = *param_2 & 1 | (param_2[1] & 3) << 4 | (param_2[2] & 7) << 8;
  iVar4 = 0;
  do {
    iVar2 = param_1 + iVar4 * 8;
    iVar4 = iVar4 + 1;
    *(xunknown8 *)(iVar2 + 0x40) = *(xunknown8 *)puVar3;
    puVar1 = puVar3 + 8;
    puVar3 = puVar3 + 2;
    *(xunknown8 *)(iVar2 + 0x60) = *(xunknown8 *)puVar1;
  } while (iVar4 != 4);
  return 0;
}
