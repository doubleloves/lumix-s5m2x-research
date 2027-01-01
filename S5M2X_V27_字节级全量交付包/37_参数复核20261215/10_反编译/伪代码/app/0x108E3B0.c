
xunknown8 F_108E3B0(int8 param_1,uint4 *param_2)

{
  bool bVar1;
  uint4 uVar2;
  uint4 uVar3;
  
  uVar2 = *(uint4 *)(param_1 + 0xc0);
  bVar1 = (*param_2 & 1) != 0;
  if (bVar1) {
    uVar2 = uVar2 | 1;
  }
  uVar3 = (uint4)bVar1;
  if ((param_2[1] & 1) != 0) {
    uVar3 = 1;
    uVar2 = uVar2 & 0xfffffffe;
  }
  *(uint4 *)(param_1 + 0xc4) = uVar3;
  *(uint4 *)(param_1 + 0xc0) = uVar2;
  return 0;
}
