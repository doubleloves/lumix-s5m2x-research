
void F_896330(int4 *param_1,int8 param_2)

{
  xunknown4 xStack_4;
  
  if (param_1[1] == 0) {
    if (1 < *param_1 - 1U) {
      if (*(uint4 *)(param_2 + 0xc) < 0x19) {
                    /* WARNING: Could not recover jumptable at 0x00011d2cc3a8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((int8)*(int2 *)(iRam000000011d2ccbe8 + (uint8)*(uint4 *)(param_2 + 0xc) * 2) * 4 + 0x11d2cc3ac))();
        return;
      }
      return;
    }
    xStack_4 = 0;
    func_0x00011ca376ec(*pxRam000000011d2ccbd8,1,0,&xStack_4,3);
  }
  if (*(uint4 *)(param_2 + 0xc) < 0x19) {
                    /* WARNING: Could not recover jumptable at 0x00011d2cc374. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int8)*(int2 *)(iRam000000011d2ccbe0 + (uint8)*(uint4 *)(param_2 + 0xc) * 2) * 4 + 0x11d2cc378))();
    return;
  }
  return;
}
