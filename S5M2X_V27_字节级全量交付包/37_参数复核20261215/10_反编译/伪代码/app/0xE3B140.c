
void F_E3B140(uint8 param_1,int8 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  
  if ((*(uint2 *)*pxRam000000011d871210 >> 1 & 1) != 0) {
    param_1 = param_1 & 0xffffffff;
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d871228,xRam000000011d871220,param_1,xRam000000011d871218);
    }
    if (((param_2 != 0) && ((*(uint2 *)*pxRam000000011d871210 >> 1 & 1) != 0)) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d871204. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d871248,xRam000000011d871240,param_1,xRam000000011d871238,
                 iRam000000011d871230 + param_1 * 0x1000 + 0xc00,*(xunknown4 *)(param_2 + 0xc00),
                 *(xunknown4 *)(param_2 + 0xc00));
      return;
    }
  }
  return;
}
