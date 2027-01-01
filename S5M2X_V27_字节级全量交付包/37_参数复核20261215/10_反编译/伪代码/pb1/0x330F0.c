
xunknown8 F_330F0(int8 *param_1,uint4 param_2,xunknown4 param_3,int4 param_4,xunknown8 param_5,xunknown4 *param_6)

{
  xunknown8 xVar1;
  uint4 uStack_20;
  xunknown4 xStack_1c;
  xunknown4 xStack_18;
  xunknown8 xStack_10;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  uStack_20 = param_2 & 0xffff;
  xStack_1c = (xunknown4)param_1[3];
  xStack_18 = *(xunknown4 *)(*param_1 + 0x2be0);
  xStack_8 = (xunknown4)((uint8)(int8)param_4 >> 1);
  xStack_10 = param_5;
  xVar1 = func_0x00011ede8ce0(param_1,param_3,0,&uStack_20);
  if ((int4)xVar1 == 0) {
    *param_6 = xStack_4;
    return xVar1;
  }
  if ((int4)xVar1 == -10000) {
    *param_6 = 0;
    return 0;
  }
  return xVar1;
}
