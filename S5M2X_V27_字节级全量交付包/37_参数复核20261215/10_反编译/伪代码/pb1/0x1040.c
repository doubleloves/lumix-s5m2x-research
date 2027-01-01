
xunknown8 F_1040(char *param_1,int4 param_2,char *param_3)

{
  uint1 *puVar1;
  char *pcVar2;
  int8 iVar3;
  
  if (param_2 < 1) {
    return 0;
  }
  if (*param_1 == *param_3) {
    iVar3 = 1;
    do {
      if (iVar3 == (uint8)(param_2 - 1) + 1) {
        return 0;
      }
      pcVar2 = param_1 + iVar3;
      puVar1 = (uint1 *)(param_3 + iVar3);
      iVar3 = iVar3 + 1;
    } while ((uint4)*puVar1 == (int4)*pcVar2);
  }
  return 0xffffffff;
}
