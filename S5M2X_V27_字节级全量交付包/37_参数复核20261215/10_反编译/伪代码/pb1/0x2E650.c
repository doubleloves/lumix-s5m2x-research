
xunknown8 F_2E650(int8 param_1,xunknown2 param_2,xunknown8 param_3,xunknown8 param_4,xunknown4 param_5)

{
  xunknown8 xVar1;
  
  if (param_1 == 0) {
    return 0xffffffff;
  }
  if (*(int8 *)(param_1 + 0x118) == 0) {
    return 0xfffffffa;
  }
  if (*(int4 *)(param_1 + 0x2af0) == 1) {
                    /* WARNING: Could not recover jumptable at 0x00011ede4680. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    xVar1 = (**(code **)(param_1 + 0x2b98))(*(int8 *)(param_1 + 0x118),param_2,param_3,param_5,param_4);
    return xVar1;
  }
  return 0xfffffff8;
}
