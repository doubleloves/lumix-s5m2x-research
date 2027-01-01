
void F_2899C0(int8 param_1)

{
  int4 iVar1;
  int2 iVar2;
  int2 iVar3;
  int2 iVar4;
  int2 *piVar5;
  int4 iVar6;
  
  iVar6 = *(int4 *)(param_1 + 0x798);
  if (*(int4 *)(param_1 + 0x68) != 0) {
    iVar1 = *(int4 *)(param_1 + 0x68) * *piRam000000011f03fb20 >> 8;
    iVar6 = iVar6 + iVar1;
    *(int4 *)(param_1 + 0x798) = iVar6;
    *(int4 *)(param_1 + 0x7a0) = *(int4 *)(param_1 + 0x7a0) + iVar1;
    *(int4 *)(param_1 + 0x7a8) = *(int4 *)(param_1 + 0x7a8) + iVar1;
  }
  if (*(int4 *)(param_1 + 0x6c) != 0) {
    iVar1 = *(int4 *)(param_1 + 0x6c) * *piRam000000011f03fb20 >> 8;
    *(int4 *)(param_1 + 0x794) = *(int4 *)(param_1 + 0x794) + iVar1;
    *(int4 *)(param_1 + 0x79c) = *(int4 *)(param_1 + 0x79c) + iVar1;
    *(int4 *)(param_1 + 0x7a4) = *(int4 *)(param_1 + 0x7a4) + iVar1;
  }
  iVar2 = *(int2 *)(param_1 + 0x44);
  iVar4 = (int2)iVar6 - iVar2;
  iVar3 = *(int2 *)(param_1 + 0x48);
  piVar5 = *(int2 **)(param_1 + ((int8)*(int4 *)(param_1 + 0x7b0) + 0xce) * 8);
  if (((*(int4 *)(param_1 + 0x7ac) == 0) ||
      ((*(int4 *)(param_1 + 0x79c) == *(int4 *)(param_1 + 0x794) && (*(int4 *)(param_1 + 0x7a0) == iVar6)))) ||
     ((*(int4 *)(param_1 + 0x79c) == *(int4 *)(param_1 + 0x7a4) &&
      (*(int4 *)(param_1 + 0x7a0) == *(int4 *)(param_1 + 0x7a8))))) {
    *piVar5 = iVar4;
    piVar5[1] = (int2)*(xunknown4 *)(param_1 + 0x794) - iVar3;
    piVar5[2] = -1;
    piVar5[3] = -1;
  }
  else {
    *piVar5 = iVar4;
    piVar5[1] = (int2)*(xunknown4 *)(param_1 + 0x794) - iVar3;
    piVar5[2] = (int2)*(xunknown4 *)(param_1 + 0x7a0) - iVar2;
    piVar5[3] = (int2)*(xunknown4 *)(param_1 + 0x79c) - iVar3;
  }
  piVar5[4] = (int2)*(xunknown4 *)(param_1 + 0x7a8) - iVar2;
  piVar5[5] = (int2)*(xunknown4 *)(param_1 + 0x7a4) - iVar3;
  *(int2 **)(param_1 + ((int8)*(int4 *)(param_1 + 0x7b0) + 0xce) * 8) = piVar5 + 6;
  return;
}
