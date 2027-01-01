
uint8 F_9AF7C0(uint8 param_1,int4 param_2)

{
  uint8 uVar1;
  code *UNRECOVERED_JUMPTABLE;
  uint4 uVar2;
  
  if (param_2 == 0) {
    uVar1 = (uint8)*(uint2 *)*pxRam000000011d3e5878;
    if (((*(uint2 *)*pxRam000000011d3e5878 >> 2 & 1) != 0) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), uVar1 = 0, UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d3e5870. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar1 = (*UNRECOVERED_JUMPTABLE)(xRam000000011d3e5888,0x10e0,xRam000000011d3e5880,param_1);
      return uVar1;
    }
  }
  else {
    if (param_1 != 0) {
      param_2 = ((uint4)param_1 & 0x3f) + param_2;
      param_1 = param_1 & 0xffffffffffffffc0;
      if (param_2 != 0) {
        uVar2 = param_2 + 0x3fU >> 6;
        do {
          DC_CIVAC(param_1);
          param_1 = param_1 + 0x40;
          uVar2 = uVar2 - 1;
        } while (uVar2 != 0);
        DataSynchronizationBarrier(3,3,0);
        return param_1;
      }
      if ((*(uint2 *)*pxRam000000011d51cfb8 >> 3 & 1) == 0) {
        return (uint8)*(uint2 *)*pxRam000000011d51cfb8;
      }
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      if (UNRECOVERED_JUMPTABLE == (code *)0x0) {
        return 0;
      }
                    /* WARNING: Could not recover jumptable at 0x00011d51cfa8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar1 = (*UNRECOVERED_JUMPTABLE)(xRam000000011d51cfc0);
      return uVar1;
    }
    uVar1 = (uint8)*(uint2 *)*pxRam000000011d3e5878;
    if ((*(uint2 *)*pxRam000000011d3e5878 >> 2 & 1) != 0) {
      UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc();
      uVar1 = 0;
      if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00011d3e5844. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        uVar1 = (*UNRECOVERED_JUMPTABLE)(xRam000000011d3e5890,0x10e4,xRam000000011d3e5880,param_2);
        return uVar1;
      }
    }
  }
  return uVar1;
}
