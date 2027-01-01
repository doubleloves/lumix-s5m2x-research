
void F_8CB2E0(int4 param_1,xunknown4 *param_2,int8 param_3,int8 param_4,xunknown8 param_5,xunknown4 param_6,
             int8 param_7,xunknown1 param_8,xunknown1 param_9,xunknown1 param_10,xunknown1 param_11,
             xunknown8 *param_12,int8 *param_13)

{
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown4 xStack_20;
  xunknown4 xStack_1c;
  xunknown4 xStack_18;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  xunknown1 axStack_8 [8];
  
  if (param_7 == 0 || param_3 == 0) {
    return;
  }
  func_0x00011d2cccd0(*(xunknown4 *)(param_7 + 0xc));
  xStack_20 = param_6;
  func_0x00011d303c90(param_2[2],*(xunknown1 *)(*(int8 *)(param_4 + 8) + 0xba),0);
  xStack_1c = func_0x00011d303cc0();
  xStack_18 = *param_2;
  xStack_14 = param_2[1];
  xStack_10 = param_2[2];
  xStack_c = param_2[3];
  func_0x00011d2cd080(param_3,axStack_8);
  if (param_1 == 0 && param_13 != (int8 *)0x0) {
    func_0x00011d301250(&xStack_20,param_13);
    if (param_12 != (xunknown8 *)0x0) goto code_r0x00011d3013cc;
  }
  else {
    func_0x00011d77dfc0(&xStack_20,param_12);
    if (param_12 != (xunknown8 *)0x0) goto code_r0x00011d3013cc;
    if (param_13 == (int8 *)0x0) {
      param_12 = &xStack_30;
      goto code_r0x00011d3013cc;
    }
  }
  param_12 = (xunknown8 *)*param_13;
code_r0x00011d3013cc:
  xStack_28 = 0;
  xStack_30 = 0;
  func_0x00011d2ccd00(*(xunknown4 *)(param_7 + 0xc),*(xunknown4 *)(param_7 + 8),param_1,param_2,param_3,param_12,
                      param_4,param_5,0,param_8,param_9,param_10,0,0,param_11);
  return;
}
