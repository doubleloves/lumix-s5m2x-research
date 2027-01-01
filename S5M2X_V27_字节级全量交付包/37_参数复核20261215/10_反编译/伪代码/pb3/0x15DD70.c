
xunknown1  [16] F_15DD70(int8 param_1,xunknown8 param_2,int8 param_3)

{
  xunknown1 axVar1 [16];
  xunknown1 axVar2 [16];
  
  if (*(int4 *)(param_3 + 8) == 1) {
    axVar1._8_4_ = *(xunknown4 *)(param_1 + 0x1d0);
    axVar1._0_8_ = param_3;
    axVar1._12_4_ = 0;
    return axVar1;
  }
  axVar2._8_4_ = *(int4 *)(param_3 + 8);
  axVar2._0_8_ = param_1;
  axVar2._12_4_ = 0;
  return axVar2;
}
