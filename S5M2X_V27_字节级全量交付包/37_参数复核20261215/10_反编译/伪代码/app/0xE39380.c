
void F_E39380(uint8 param_1,int8 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  
  if ((*(uint2 *)*pxRam000000011d86f450 >> 1 & 1) != 0) {
    param_1 = param_1 & 0xffffffff;
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d86f468,xRam000000011d86f460,param_1,xRam000000011d86f458);
    }
    if (((param_2 != 0) && ((*(uint2 *)*pxRam000000011d86f450 >> 1 & 1) != 0)) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d86f444. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d86f488,xRam000000011d86f480,param_1,xRam000000011d86f478,
                 iRam000000011d86f470 + param_1 * 0x1000 + 0xa54,*(xunknown4 *)(param_2 + 0xa54),
                 *(xunknown4 *)(param_2 + 0xa54));
      return;
    }
  }
  return;
}
