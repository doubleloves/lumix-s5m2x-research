
void F_8A0F10(xunknown4 *param_1,int4 *param_2)

{
  xunknown4 xVar1;
  xunknown4 xVar2;
  xunknown8 xVar3;
  xunknown4 axStack_10 [2];
  int4 *piStack_8;
  
  if (param_2[1] != 0) {
    return;
  }
  func_0x00011d309d60(0);
  if (*param_2 == 0) {
    xVar1 = *pxRam000000011d2d6fb0;
    xVar3 = *(xunknown8 *)(param_2 + 2);
    func_0x00011ca3656c(xVar1);
    xVar2 = *param_1;
    *pxRam000000011d2d6fb8 = xVar3;
    *pxRam000000011d2d6fc0 = xVar2;
    func_0x00011ca369ac(xVar1);
  }
  axStack_10[0] = 0;
  piStack_8 = param_2;
  func_0x00011d300c00(param_1 + 0x10,axStack_10);
  func_0x00011d300c60(*(xunknown8 *)(param_1 + 2),1,1);
  return;
}
