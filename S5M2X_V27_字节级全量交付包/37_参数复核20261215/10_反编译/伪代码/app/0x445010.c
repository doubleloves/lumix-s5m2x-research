
void F_445010(int4 *param_1,xunknown2 *param_2)

{
  int8 iVar1;
  
  if (*param_1 - 9U < 0x11) {
                    /* WARNING: Could not recover jumptable at 0x00011ce7b0a0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int8)*(char *)(iRam000000011ce7b2d0 + (uint8)(*param_1 - 9U)) * 4 + 0x11ce7b0a4))();
    return;
  }
  func_0x00011d3c1440(0,xRam000000011ce7b2e0,0x178);
  iVar1 = iRam000000011ce7b2d8;
  *param_2 = *(xunknown2 *)(iRam000000011ce7b2d8 + 0x32c);
  param_2[1] = *(xunknown2 *)(iVar1 + 0x32e);
  if ((*pcRam000000011ce7b2e8 == '\0') || ((*(uint2 *)(iRam000000011ce7b2f0 + 2) >> 9 & 1) == 0)) {
    return;
  }
  func_0x00011d130240(xRam000000011ce7b300,xRam000000011ce7b2f8,0x17f,*param_1,*param_2,param_2[1]);
  return;
}
