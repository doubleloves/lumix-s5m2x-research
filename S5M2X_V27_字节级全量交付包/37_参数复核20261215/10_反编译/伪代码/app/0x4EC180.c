
void F_4EC180(int8 param_1,xunknown4 param_2)

{
  xunknown1 xVar1;
  xunknown4 xVar2;
  xunknown8 xVar3;
  xunknown1 axStack_d0 [72];
  xunknown4 xStack_88;
  
  xVar1 = func_0x00011d211d80();
  *(xunknown1 *)(param_1 + 0x301) = xVar1;
  func_0x00011d27b220(param_1);
  func_0x00011d279520(param_1);
  func_0x00011cf14d60(param_1 + 0x78,*(xunknown1 *)(param_1 + 0x72));
  xVar2 = *(xunknown4 *)(param_1 + 0x108);
  xVar3 = func_0x00011d27ad30(param_1);
  func_0x00011d216100(xVar3,xVar2,param_1 + 0x2f0);
  xVar2 = func_0x00011cf22470(param_2);
  F_4EBA20(0,xVar2,param_1,0x67,axStack_d0);
  axStack_d0[0] = 0;
  xStack_88 = 0;
  xVar3 = func_0x00011d2762f0(axStack_d0,param_1 + 0x161);
  func_0x00011ca370a4(param_1 + 0x168,xVar3,0xf8);
  func_0x00011d277ba0(param_1,4,0);
  func_0x00011d279410(param_1);
  return;
}
