
xunknown8 F_B354A0(xunknown4 *param_1,xunknown8 param_2,xunknown4 *param_3,xunknown4 param_4)

{
  int4 iVar1;
  xunknown8 xVar2;
  xunknown4 xStack_4;
  
  if (param_1 == (xunknown4 *)0x0) {
    return 0xffffffff;
  }
  xVar2 = func_0x00011ca3669c(*param_1,param_2,param_1[1],&xStack_4,param_4);
  iVar1 = (int4)xVar2;
  if (iVar1 == 0) {
    if (param_3 != (xunknown4 *)0x0) {
      *param_3 = xStack_4;
      return xVar2;
    }
  }
  else if (iVar1 == -0x320000) {
    xVar2 = 0xfffffff1;
  }
  else {
    if (iVar1 == -0x110000) {
      return 0xffffffff;
    }
    xVar2 = 0xfffffffe;
  }
  return xVar2;
}
