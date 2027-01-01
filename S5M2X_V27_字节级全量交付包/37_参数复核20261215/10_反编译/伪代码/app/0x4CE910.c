
int4 F_4CE910(int4 param_1,int4 param_2,int4 param_3,int4 param_4,int4 param_5)

{
  int4 iVar1;
  int8 iVar2;
  int8 iVar3;
  
  if (param_1 != param_2 && param_3 != param_4) {
    if (param_1 < param_2) {
      if (param_1 < param_5) {
        if (param_2 <= param_5) {
          return param_4;
        }
        iVar3 = ((int8)param_4 - (int8)param_3) * ((int8)param_5 - (int8)param_1);
        iVar2 = (int8)param_2 - (int8)param_1;
        if (iVar3 < 0) {
          iVar1 = 0;
          if (iVar2 != 0) {
            iVar1 = (int4)((iVar3 - ((iVar2 + 1) / 2 + -1)) / iVar2);
          }
          param_3 = param_3 + iVar1;
        }
        else {
          iVar1 = 0;
          if (iVar2 != 0) {
            iVar1 = (int4)((iVar3 + iVar2 / 2) / iVar2);
          }
          param_3 = param_3 + iVar1;
        }
      }
    }
    else {
      if (param_5 <= param_2) {
        return param_4;
      }
      if (param_5 < param_1) {
        iVar3 = ((int8)param_3 - (int8)param_4) * ((int8)param_5 - (int8)param_2);
        iVar2 = (int8)param_1 - (int8)param_2;
        if (iVar3 < 0) {
          param_3 = 0;
          if (iVar2 != 0) {
            param_3 = (int4)((iVar3 - ((iVar2 + 1) / 2 + -1)) / iVar2);
          }
          param_3 = param_4 + param_3;
        }
        else {
          param_3 = 0;
          if (iVar2 != 0) {
            param_3 = (int4)((iVar3 + iVar2 / 2) / iVar2);
          }
          param_3 = param_4 + param_3;
        }
      }
    }
  }
  return param_3;
}
