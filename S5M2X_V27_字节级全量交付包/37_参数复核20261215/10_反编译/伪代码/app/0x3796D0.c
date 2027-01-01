
void F_3796D0(xunknown8 param_1,int4 *param_2)

{
  xunknown4 xVar1;
  
  if ((*(int8 *)(param_2 + 2) == 0) || (*param_2 != 0)) {
    return;
  }
  func_0x00011cdb3c50(*(int8 *)(param_2 + 2),param_1);
  xVar1 = func_0x00011ca37a4c(0xb);
  *(xunknown8 *)(iRam000000011cdaf720 + 8) = param_1;
  func_0x00011ca36c9c(0xb,xVar1);
  return;
}
