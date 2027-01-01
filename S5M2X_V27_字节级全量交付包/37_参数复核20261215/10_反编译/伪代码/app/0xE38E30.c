
void F_E38E30(uint8 param_1,int8 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  
  if ((*(uint2 *)*pxRam000000011d86ef00 >> 1 & 1) != 0) {
    param_1 = param_1 & 0xffffffff;
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d86ef18,xRam000000011d86ef10,param_1,xRam000000011d86ef08);
    }
    if (((param_2 != 0) && ((*(uint2 *)*pxRam000000011d86ef00 >> 1 & 1) != 0)) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d86eef4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d86ef38,xRam000000011d86ef30,param_1,xRam000000011d86ef28,
                 iRam000000011d86ef20 + param_1 * 0x1000 + 0xa40,*(xunknown4 *)(param_2 + 0xa40),
                 *(xunknown4 *)(param_2 + 0xa40));
      return;
    }
  }
  return;
}
