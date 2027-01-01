
xunknown8 F_54F950(uint4 param_1,xunknown1 param_2,xunknown1 param_3,xunknown1 param_4,xunknown1 param_5)

{
  xunknown8 xVar1;
  
  if ((param_1 & 0x7fff) < 0x1fa) {
                    /* WARNING: Could not recover jumptable at 0x00011cf85994. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    xVar1 = (*(code *)((int8)*(int2 *)(iRam000000011cf868b8 + (uint8)(param_1 & 0x7fff) * 2) * 4 + 0x11cf85998))
                      (param_1 & 0xffff,param_2,param_3,param_4,param_5);
    return xVar1;
  }
  return 4;
}
