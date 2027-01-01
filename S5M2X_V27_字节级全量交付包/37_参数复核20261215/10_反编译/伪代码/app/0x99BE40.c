
int4 F_99BE40(int4 param_1,int4 param_2,int4 param_3,int4 param_4,int4 param_5)

{
  int4 iVar1;
  int8 iVar2;
  int4 iVar3;
  int8 iVar4;
  int4 iVar5;
  
  iVar5 = param_5;
  iVar3 = param_2;
  if (param_2 <= param_3) {
    iVar5 = param_4;
    iVar3 = param_3;
    param_3 = param_2;
    param_4 = param_5;
  }
  if (param_3 < param_1) {
    if (iVar3 <= param_1) {
      return param_4;
    }
    if (param_3 != iVar3) {
      iVar4 = (int8)(param_4 - iVar5) * ((int8)param_1 - (int8)param_3);
      iVar3 = iVar3 - param_3;
      iVar2 = (int8)iVar3;
      if (iVar4 < 0) {
        iVar1 = 0;
        if (iVar2 != 0) {
          iVar1 = (int4)((iVar4 - ((iVar3 + 1) / 2 + -1)) / iVar2);
        }
        iVar5 = iVar5 + iVar1;
      }
      else {
        iVar1 = 0;
        if (iVar2 != 0) {
          iVar1 = (int4)((iVar4 + iVar3 / 2) / iVar2);
        }
        iVar5 = iVar5 + iVar1;
      }
    }
  }
  return iVar5;
}
