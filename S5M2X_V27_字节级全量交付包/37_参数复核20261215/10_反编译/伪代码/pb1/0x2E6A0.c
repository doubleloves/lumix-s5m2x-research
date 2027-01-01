
xunknown8 F_2E6A0(int8 param_1,xunknown2 param_2,xunknown8 param_3,xunknown8 param_4,xunknown4 param_5)

{
  xunknown8 xVar1;
  
  if (*(int4 *)(param_1 + 0x2af0) == 1) {
                    /* WARNING: Could not recover jumptable at 0x00011ede46c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    xVar1 = (**(code **)(param_1 + 0x2ba0))(*(xunknown8 *)(param_1 + 0x118),param_2,param_3,param_5,param_4);
    return xVar1;
  }
  return 0xfffffff8;
}
