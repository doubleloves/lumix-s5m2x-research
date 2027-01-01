
int4 F_4CEA10(int4 param_1,int4 param_2,int4 param_3,int4 param_4,int4 param_5)

{
  int4 iVar1;
  int8 iVar2;
  int8 iVar3;
  int8 iVar4;
  
  if (param_1 == param_2 || param_3 == param_4) {
    return param_3;
  }
  iVar3 = (int8)param_2;
  iVar4 = (int8)param_1;
  if (param_1 < param_2) {
    iVar2 = ((int8)param_4 - (int8)param_3) * (param_5 - iVar4);
    iVar3 = iVar3 - iVar4;
    if (iVar2 < 0) {
      iVar1 = 0;
      if (iVar3 != 0) {
        iVar1 = (int4)((iVar2 - ((iVar3 + 1) / 2 + -1)) / iVar3);
      }
    }
    else {
      iVar1 = 0;
      if (iVar3 != 0) {
        iVar1 = (int4)((iVar2 + iVar3 / 2) / iVar3);
      }
    }
    return param_3 + iVar1;
  }
  iVar2 = ((int8)param_3 - (int8)param_4) * (param_5 - iVar3);
  iVar4 = iVar4 - iVar3;
  if (iVar2 < 0) {
    iVar1 = 0;
    if (iVar4 != 0) {
      iVar1 = (int4)((iVar2 - ((iVar4 + 1) / 2 + -1)) / iVar4);
    }
  }
  else {
    iVar1 = 0;
    if (iVar4 != 0) {
      iVar1 = (int4)((iVar2 + iVar4 / 2) / iVar4);
    }
  }
  return param_4 + iVar1;
}
