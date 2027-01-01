
xunknown8 F_B2DF40(int8 param_1,xunknown4 *param_2)

{
  int8 iVar1;
  
  if (param_2 == (xunknown4 *)0x0) {
    return 0xffffffff;
  }
  if (param_2 == (xunknown4 *)0x0) {
    return 0xffffffff;
  }
  iVar1 = *(int8 *)(*(int8 *)(*(int8 *)(param_1 + 0x10) + 8) + 0x158);
  if (iVar1 == 0) {
    return 0xfffffff8;
  }
  *param_2 = *(xunknown4 *)(iVar1 + 0x10);
  return 0;
}
