
void F_EC7580(uint8 param_1,xunknown8 param_2)

{
  code *UNRECOVERED_JUMPTABLE_00;
  
  UNRECOVERED_JUMPTABLE_00 = *(code **)(iRam000000011d8fd5d8 + (param_1 & 0xffffffff) * 8);
  if (UNRECOVERED_JUMPTABLE_00 != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00011d8fd594. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*UNRECOVERED_JUMPTABLE_00)(param_2);
    return;
  }
  if ((*(uint2 *)*pxRam000000011d8fd5e0 >> 1 & 1) == 0) {
    return;
  }
  UNRECOVERED_JUMPTABLE_00 = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE_00 == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00011d8fd5cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE_00)(xRam000000011d8fd5e8);
  return;
}
