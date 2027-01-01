
void F_97A470(uint4 param_1,xunknown4 *param_2)

{
  if (param_1 < 0x18) {
                    /* WARNING: Could not recover jumptable at 0x00011d3b0498. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int8)*(char *)(iRam000000011d3b0540 + (uint8)param_1) * 4 + 0x11d3b049c))();
    return;
  }
  *param_2 = 0xffff;
  return;
}
