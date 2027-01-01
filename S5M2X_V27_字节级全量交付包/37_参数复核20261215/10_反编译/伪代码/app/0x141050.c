
xunknown8 F_141050(uint4 param_1,xunknown8 param_2)

{
  xunknown8 xVar1;
  
  if (param_1 < 0x1000) {
    if (param_1 - 1 < 0x242) {
                    /* WARNING: Could not recover jumptable at 0x00011cb77080. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      xVar1 = (*(code *)((int8)*(int2 *)(iRam000000011cb7a6f0 + (uint8)(param_1 - 1) * 2) * 4 + 0x11cb77084))();
      return xVar1;
    }
  }
  else if (param_1 < 0x2000) {
    if (param_1 - 0x1001 < 0x240) {
                    /* WARNING: Could not recover jumptable at 0x00011cb770b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      xVar1 = (*(code *)((int8)*(int2 *)(iRam000000011cb7b420 + (uint8)(param_1 - 0x1001) * 2) * 4 + 0x11cb770b8))();
      return xVar1;
    }
  }
  else if (param_1 < 0x3000) {
    if (param_1 - 0x2001 < 0xba) {
                    /* WARNING: Could not recover jumptable at 0x00011cb770e8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      xVar1 = (*(code *)((int8)*(int2 *)(iRam000000011cb7c070 + (uint8)(param_1 - 0x2001) * 2) * 4 + 0x11cb770ec))();
      return xVar1;
    }
  }
  else if (param_1 - 0x3001 < 0x94) {
                    /* WARNING: Could not recover jumptable at 0x00011cb77118. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    xVar1 = (*(code *)((int8)*(int2 *)(iRam000000011cb7c648 + (uint8)(param_1 - 0x3001) * 2) * 4 + 0x11cb7711c))
                      (param_2);
    return xVar1;
  }
  return 0;
}
