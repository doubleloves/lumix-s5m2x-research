
void F_E395A0(uint8 param_1,int8 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  
  if ((*(uint2 *)*pxRam000000011d86f670 >> 1 & 1) != 0) {
    param_1 = param_1 & 0xffffffff;
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d86f688,xRam000000011d86f680,param_1,xRam000000011d86f678);
    }
    if (((param_2 != 0) && ((*(uint2 *)*pxRam000000011d86f670 >> 1 & 1) != 0)) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d86f664. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d86f6a8,xRam000000011d86f6a0,param_1,xRam000000011d86f698,
                 iRam000000011d86f690 + param_1 * 0x1000 + 0xa5c,*(xunknown4 *)(param_2 + 0xa5c),
                 *(xunknown4 *)(param_2 + 0xa5c));
      return;
    }
  }
  return;
}
