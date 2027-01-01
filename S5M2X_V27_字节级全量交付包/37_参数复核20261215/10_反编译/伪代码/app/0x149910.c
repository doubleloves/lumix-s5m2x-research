
xunknown8 F_149910(int4 param_1,xunknown8 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  xunknown8 xVar1;
  
  if ((param_1 - 0x1000U < 0x1000) && (param_1 - 0x1001U < 0x240)) {
    UNRECOVERED_JUMPTABLE =
         (code *)((int8)*(int2 *)(iRam000000011cb7fd90 + (uint8)(param_1 - 0x1001U) * 2) * 4 + 0x11cb7f950);
                    /* WARNING: Could not recover jumptable at 0x00011cb7f94c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    xVar1 = (*UNRECOVERED_JUMPTABLE)(UNRECOVERED_JUMPTABLE,0x11cb7f950,param_2);
    return xVar1;
  }
  return 0;
}
