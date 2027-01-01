
xunknown8 F_149FC0(int4 param_1)

{
  xunknown8 xVar1;
  
  if (param_1 - 1U < 0x3094) {
                    /* WARNING: Could not recover jumptable at 0x00011cb7fff0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    xVar1 = (*(code *)((int8)*(int2 *)(iRam000000011cb86a18 + (uint8)(param_1 - 1U) * 2) * 4 + 0x11cb7fff4))();
    return xVar1;
  }
  return xRam000000011cb86a10;
}
