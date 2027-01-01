
void F_E3BE00(uint8 param_1,int8 param_2)

{
  code *UNRECOVERED_JUMPTABLE;
  
  if ((*(uint2 *)*pxRam000000011d871ed0 >> 1 & 1) != 0) {
    param_1 = param_1 & 0xffffffff;
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d871ee8,xRam000000011d871ee0,param_1,xRam000000011d871ed8);
    }
    if (((param_2 != 0) && ((*(uint2 *)*pxRam000000011d871ed0 >> 1 & 1) != 0)) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d871ec4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d871f08,xRam000000011d871f00,param_1,xRam000000011d871ef8,
                 iRam000000011d871ef0 + param_1 * 0x1000 + 0xd0c,*(xunknown4 *)(param_2 + 0xd0c),
                 *(xunknown4 *)(param_2 + 0xd0c));
      return;
    }
  }
  return;
}
