
void F_82CE50(int2 param_1,int4 *param_2,int2 param_3,int2 param_4)

{
  uint4 uVar1;
  int4 iVar2;
  int4 iVar3;
  int4 iVar4;
  
  iVar2 = (int4)param_1;
  iVar3 = (int4)param_3;
  if (iVar2 <= iVar3) {
    *param_2 = -0x80000000;
    param_2[1] = 0;
    return;
  }
  if (param_4 <= iVar2) {
    *param_2 = 0;
    param_2[1] = -0x80000000;
    return;
  }
  uVar1 = param_4 - iVar3;
  if (uVar1 == 0) {
    *param_2 = -0x7fffffff;
    param_2[1] = -1;
  }
  else {
    iVar4 = 0;
    if ((uint8)uVar1 != 0) {
      iVar4 = (int4)(((uint8)(uVar1 >> 1) + (uint8)(uint4)(iVar2 - iVar3) * 0x80000000) / (uint8)uVar1);
    }
    *param_2 = -0x80000000 - iVar4;
    param_2[1] = iVar4;
  }
  return;
}
