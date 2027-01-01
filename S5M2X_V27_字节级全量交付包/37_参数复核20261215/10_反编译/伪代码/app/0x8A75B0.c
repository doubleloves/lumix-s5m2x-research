
xunknown8 F_8A75B0(int8 *param_1)

{
  int4 iVar1;
  
  if (*param_1 == 0) {
    return 0;
  }
  iVar1 = func_0x00011d308170(*param_1);
  if (iVar1 == 0) {
    *(xunknown1 *)((int8)param_1 + 0x14) = 0;
    *param_1 = 0;
    param_1[1] = 0;
    *(xunknown4 *)(param_1 + 2) = 0;
    *(xunknown4 *)(param_1 + 3) = 0;
  }
  return 1;
}
