
void F_E39160(uint8 param_1,int8 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  
  if ((*(uint2 *)*pxRam000000011d86f230 >> 1 & 1) != 0) {
    param_1 = param_1 & 0xffffffff;
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d86f248,xRam000000011d86f240,param_1,xRam000000011d86f238);
    }
    if (((param_2 != 0) && ((*(uint2 *)*pxRam000000011d86f230 >> 1 & 1) != 0)) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d86f224. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d86f268,xRam000000011d86f260,param_1,xRam000000011d86f258,
                 iRam000000011d86f250 + param_1 * 0x1000 + 0xa4c,*(xunknown4 *)(param_2 + 0xa4c),
                 *(xunknown4 *)(param_2 + 0xa4c));
      return;
    }
  }
  return;
}
