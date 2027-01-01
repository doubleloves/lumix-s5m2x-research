
void F_E39490(uint8 param_1,int8 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  
  if ((*(uint2 *)*pxRam000000011d86f560 >> 1 & 1) != 0) {
    param_1 = param_1 & 0xffffffff;
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d86f578,xRam000000011d86f570,param_1,xRam000000011d86f568);
    }
    if (((param_2 != 0) && ((*(uint2 *)*pxRam000000011d86f560 >> 1 & 1) != 0)) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d86f554. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d86f598,xRam000000011d86f590,param_1,xRam000000011d86f588,
                 iRam000000011d86f580 + param_1 * 0x1000 + 0xa58,*(xunknown4 *)(param_2 + 0xa58),
                 *(xunknown4 *)(param_2 + 0xa58));
      return;
    }
  }
  return;
}
