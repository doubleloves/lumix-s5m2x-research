
void F_E3A040(uint8 param_1,int8 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  
  if ((*(uint2 *)*pxRam000000011d870110 >> 1 & 1) != 0) {
    param_1 = param_1 & 0xffffffff;
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d870128,xRam000000011d870120,param_1,xRam000000011d870118);
    }
    if (((param_2 != 0) && ((*(uint2 *)*pxRam000000011d870110 >> 1 & 1) != 0)) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d870104. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d870148,xRam000000011d870140,param_1,xRam000000011d870138,
                 iRam000000011d870130 + param_1 * 0x1000 + 0xab0,*(xunknown4 *)(param_2 + 0xab0),
                 *(xunknown4 *)(param_2 + 0xab0));
      return;
    }
  }
  return;
}
