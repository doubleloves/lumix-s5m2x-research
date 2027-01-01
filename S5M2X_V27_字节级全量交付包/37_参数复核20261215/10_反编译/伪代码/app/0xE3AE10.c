
void F_E3AE10(uint8 param_1,int8 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  
  if ((*(uint2 *)*pxRam000000011d870ee0 >> 1 & 1) != 0) {
    param_1 = param_1 & 0xffffffff;
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d870ef8,xRam000000011d870ef0,param_1,xRam000000011d870ee8);
    }
    if (((param_2 != 0) && ((*(uint2 *)*pxRam000000011d870ee0 >> 1 & 1) != 0)) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d870ed4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d870f18,xRam000000011d870f10,param_1,xRam000000011d870f08,
                 iRam000000011d870f00 + param_1 * 0x1000 + 0xb20,*(xunknown4 *)(param_2 + 0xb20),
                 *(xunknown4 *)(param_2 + 0xb20));
      return;
    }
  }
  return;
}
