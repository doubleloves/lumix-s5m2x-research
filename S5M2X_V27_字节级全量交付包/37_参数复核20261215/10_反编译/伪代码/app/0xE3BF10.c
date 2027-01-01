
void F_E3BF10(uint8 param_1,int8 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  
  if ((*(uint2 *)*pxRam000000011d871fe0 >> 1 & 1) != 0) {
    param_1 = param_1 & 0xffffffff;
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d871ff8,xRam000000011d871ff0,param_1,xRam000000011d871fe8);
    }
    if (((param_2 != 0) && ((*(uint2 *)*pxRam000000011d871fe0 >> 1 & 1) != 0)) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d871fd4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d872018,xRam000000011d872010,param_1,xRam000000011d872008,
                 iRam000000011d872000 + param_1 * 0x1000 + 0xe00,*(xunknown4 *)(param_2 + 0xe00),
                 *(xunknown4 *)(param_2 + 0xe00));
      return;
    }
  }
  return;
}
