
xunknown8 F_1089350(int8 param_1,uint4 *param_2)

{
  bool bVar1;
  uint4 uVar2;
  uint4 uVar3;
  
  uVar2 = *(uint4 *)(param_1 + 0xa4);
  bVar1 = (*param_2 & 1) != 0;
  if (bVar1) {
    uVar2 = uVar2 | 1;
  }
  uVar3 = (uint4)bVar1;
  if ((param_2[1] & 1) != 0) {
    uVar3 = 1;
    uVar2 = uVar2 & 0xfffffffe;
  }
  *(uint4 *)(param_1 + 0xa8) = uVar3;
  *(uint4 *)(param_1 + 0xa4) = uVar2;
  return 0;
}
