
void F_3915B0(uint2 param_1,uint2 param_2,int2 param_3,int2 param_4,uint2 param_5,uint2 param_6,int2 *param_7,
             int2 *param_8,int2 *param_9,int2 *param_10)

{
  int2 iVar1;
  int2 iVar2;
  
  param_3 = param_5 * ((param_1 & 0xff) - 6) + param_3;
  iVar1 = param_3 - (int2)(param_5 + 1 >> 1);
  param_3 = param_3 + (int2)(param_5 + 1 >> 1);
  param_4 = param_6 * ((param_2 & 0xff) - 2) + param_4;
  iVar2 = param_4 - (int2)(param_6 + 1 >> 1);
  param_4 = param_4 + (int2)(param_6 + 1 >> 1);
  if (iVar1 < 1) {
    iVar1 = 0;
  }
  *param_7 = iVar1;
  if (param_3 < 1) {
    param_3 = 0;
  }
  *param_8 = param_3;
  if (iVar2 < 1) {
    iVar2 = 0;
  }
  if (param_4 < 1) {
    param_4 = 0;
  }
  *param_9 = iVar2;
  *param_10 = param_4;
  return;
}
