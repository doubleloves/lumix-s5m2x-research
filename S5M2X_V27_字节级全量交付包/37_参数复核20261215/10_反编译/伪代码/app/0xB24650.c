
xunknown8 F_B24650(int8 param_1,int8 param_2,int4 param_3,uint4 *param_4)

{
  xunknown8 xVar1;
  uint4 uVar2;
  xunknown8 xStack_8;
  
  if (param_2 == 0 || param_4 == (uint4 *)0x0) {
    return 0xffffffff;
  }
  if (param_3 == 0) {
    xVar1 = func_0x00011d568690(*(xunknown8 *)(param_1 + 0x10),param_2,&xStack_8);
    if ((int4)xVar1 < 0) {
      return xVar1;
    }
  }
  else {
    xVar1 = func_0x00011d568760(*(xunknown8 *)(param_1 + 0x10),param_2,&xStack_8);
    if ((int4)xVar1 < 0) {
      return xVar1;
    }
  }
  func_0x00011d56a8a0(*(xunknown8 *)(param_1 + 0x10),xStack_8,&xStack_8);
  uVar2 = (uint4)xStack_8;
  if (*(int4 *)(param_1 + 0xd0) == 0) {
    uVar2 = uVar2 - *(int4 *)(param_1 + 0x9c) & 0x7fffffff;
  }
  *param_4 = uVar2;
  return 0;
}
