
void F_E25620(uint8 param_1)

{
  code *UNRECOVERED_JUMPTABLE;
  int8 unaff_x20;
  xunknown8 *pxVar1;
  int8 unaff_x21;
  
  param_1 = param_1 & 0xffffffff;
  UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
  if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d85b730,xRam000000011d85b728,param_1,xRam000000011d85b720);
  }
  pxVar1 = *(xunknown8 **)(unaff_x20 + 0x718);
  if ((*(uint2 *)*pxVar1 >> 1 & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85b750,xRam000000011d85b748,param_1,xRam000000011d85b740,
                 iRam000000011d85b738 + param_1 * 0x8000 + 0x200300,*(xunknown4 *)(unaff_x21 + 0x300),
                 *(xunknown4 *)(unaff_x21 + 0x300));
    }
    if (((*(uint2 *)*pxVar1 & 2) != 0) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d85b70c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*UNRECOVERED_JUMPTABLE)
                (xRam000000011d85b750,xRam000000011d85b748,param_1,xRam000000011d85b758,
                 iRam000000011d85b738 + param_1 * 0x8000 + 0x200304,*(xunknown4 *)(unaff_x21 + 0x304),
                 *(xunknown4 *)(unaff_x21 + 0x304));
      return;
    }
  }
  return;
}
