
xunknown4 F_32ED0(int8 *param_1,int8 param_2,xunknown4 param_3,xunknown8 param_4,int8 param_5)

{
  int4 iVar1;
  xunknown4 xVar2;
  int8 iVar3;
  int4 aiStack_c [3];
  
  *param_1 = param_5;
  param_1[1] = 0;
  param_1[2] = param_2;
  *(xunknown4 *)(param_1 + 3) = *(xunknown4 *)(param_5 + 0x2bd8);
  iVar1 = func_0x00011f03f0c0(param_2,aiStack_c);
  if (iVar1 == 0) {
    xVar2 = 0xfffffffd;
  }
  else if (aiStack_c[0] == 4) {
    iVar3 = func_0x00011f03ed40(param_1[2],param_3,param_4);
    param_1[1] = iVar3;
    xVar2 = 0;
    if (iVar3 == 0) {
      xVar2 = 0xfffffffa;
    }
  }
  else {
    xVar2 = 0xfffffffc;
  }
  return xVar2;
}
