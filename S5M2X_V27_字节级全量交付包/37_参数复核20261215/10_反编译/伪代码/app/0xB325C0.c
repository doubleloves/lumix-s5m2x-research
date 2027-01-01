
xunknown8 F_B325C0(int8 param_1,uint8 param_2,uint4 param_3,xunknown4 *param_4)

{
  int8 iVar1;
  
  if (param_4 == (xunknown4 *)0x0) {
    return 0xffffffff;
  }
  iVar1 = *(int8 *)(*(int8 *)(param_1 + 8) + (param_2 & 0xffffffff) * 8 + 0x110);
  if (iVar1 == 0) {
    return 0xfffffff8;
  }
  *param_4 = *(xunknown4 *)(iVar1 + (uint8)param_3);
  return 0;
}
