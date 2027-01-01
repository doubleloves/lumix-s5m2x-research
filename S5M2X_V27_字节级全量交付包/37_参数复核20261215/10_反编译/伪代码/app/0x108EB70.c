
xunknown8 F_108EB70(int8 param_1,uint4 *param_2)

{
  uint4 uVar1;
  
  uVar1 = *param_2 & 3;
  if (*param_2 == 0) {
    uVar1 = 3;
  }
  *(uint4 *)(param_1 + 4) = uVar1 | ((uint1)param_2[1] & 0xf) << 4;
  *(uint4 *)(param_1 + 8) = param_2[2];
  return 0;
}
