
xunknown8 F_1C590(xunknown8 *param_1)

{
  int4 iVar1;
  
  if (*(int4 *)(param_1 + 1) < 9) {
    return 4;
  }
  iVar1 = func_0x00011edd3510(*param_1,xRam000000011edd2638,8);
  if (iVar1 == 0) {
    return 0;
  }
  if (8 < *(int4 *)(param_1 + 1)) {
    iVar1 = func_0x00011edd3510(*param_1,xRam000000011edd2640,8);
    if (iVar1 == 0) {
      return 3;
    }
    if ((9 < *(int4 *)(param_1 + 1)) && (iVar1 = func_0x00011edd3510(*param_1,xRam000000011edd2648,9), iVar1 == 0)) {
      return 1;
    }
  }
  return 4;
}
