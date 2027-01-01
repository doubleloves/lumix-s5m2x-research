
uint8 F_71E00(xunknown4 param_1,xunknown4 param_2)

{
  xunknown1 axStack_40 [8];
  uint8 uStack_38;
  xunknown4 xStack_2c;
  xunknown4 xStack_28;
  xunknown4 xStack_24;
  xunknown4 xStack_20;
  xunknown4 xStack_1c;
  xunknown4 xStack_18;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  xStack_24 = 0;
  xStack_1c = 0;
  xStack_18 = 0;
  xStack_14 = 0;
  xStack_10 = 0;
  xStack_c = 0;
  xStack_8 = 0;
  xStack_4 = 0;
  xStack_20 = 1;
  xStack_2c = param_1;
  xStack_28 = param_2;
  func_0x00011da3f430(&xStack_2c,axStack_40);
  return uStack_38 >> 1 & 0xffffffff;
}
