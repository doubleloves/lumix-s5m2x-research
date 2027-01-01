
xunknown8 F_1A7CB0(uint4 param_1)

{
  xunknown8 xVar1;
  
  if (*piRam000000011ef5e778 != 1) {
    return 0;
  }
  if (param_1 < 0x79) {
                    /* WARNING: Could not recover jumptable at 0x00011ef5dd0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    xVar1 = (*(code *)((int8)*(int2 *)(iRam000000011ef5e780 + (uint8)param_1 * 2) * 4 + 0x11ef5dd10))();
    return xVar1;
  }
  func_0x00011d3c1440(0,xRam000000011ef5e790,0xa41);
  return 0;
}
