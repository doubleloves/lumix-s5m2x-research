
int4 F_1C660(int8 *param_1,int8 *param_2)

{
  int4 iVar1;
  int4 iVar2;
  int4 *piVar3;
  int8 iVar4;
  int4 *piVar5;
  
  if (param_1 == (int8 *)0x0) {
    return -1;
  }
  iVar1 = F_1C590(param_2);
  if (iVar1 == 4) {
    iVar2 = -3;
  }
  else {
    iVar2 = (int4)param_1[1];
    if (0 < iVar2) {
      piVar3 = (int4 *)*param_1;
      piVar5 = piVar3 + (uint8)(iVar2 - 1) * 0x16 + 0x16;
      do {
        if (((*(int8 *)(piVar3 + 0x10) == *param_2) && (piVar3[0x12] == (int4)param_2[1])) && (piVar3[1] == iVar1)) {
          return *piVar3;
        }
        piVar3 = piVar3 + 0x16;
      } while (piVar3 != piVar5);
    }
    if (iVar2 < *piRam000000011edd27b8) {
      iVar4 = (int8)iVar2 * 0x58;
      *(int4 *)(*param_1 + iVar4) = iVar2;
      *(int4 *)(*param_1 + iVar4 + 4) = iVar1;
      *(xunknown4 *)(*param_1 + iVar4 + 8) = 0;
      *(xunknown4 *)(*param_1 + iVar4 + 0xc) = 0;
      *(xunknown1 *)(*param_1 + iVar4 + 0x10) = 0;
      *(xunknown4 *)(*param_1 + iVar4 + 0x38) = 0;
      *(int8 *)(*param_1 + iVar4 + 0x40) = *param_2;
      *(int4 *)(*param_1 + iVar4 + 0x48) = (int4)param_2[1];
      *(xunknown4 *)(*param_1 + iVar4 + 0x4c) = 0;
      *(int8 **)(*param_1 + iVar4 + 0x50) = param_1;
      *(int4 *)(param_1 + 1) = (int4)param_1[1] + 1;
    }
    else {
      iVar2 = -2;
    }
  }
  return iVar2;
}
