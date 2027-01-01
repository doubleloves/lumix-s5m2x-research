
void F_3E77A0(xunknown4 param_1,xunknown4 param_2,int4 param_3,xunknown1 param_4)

{
  int8 iVar1;
  xunknown1 xVar2;
  uint8 uVar3;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown1 xStack_8;
  unkuint7 Stack_7;
  
  xStack_20 = 0;
  xStack_18 = 0;
  xStack_10 = 0;
  _xStack_8 = 0;
  func_0x00011ce3f3c0(1,xRam000000011ce1d890,param_1,param_2,param_3,param_4);
  func_0x00011ce1cf40(param_1,param_2);
  xStack_20 = CONCAT44(param_2,param_1);
  xStack_18._4_4_ = param_3;
  xVar2 = func_0x00011ce06b00();
  xStack_10 = CONCAT71(xStack_10._1_7_,xVar2);
  xStack_18._0_4_ = func_0x00011ce06160();
  uVar3 = func_0x00011ce06270();
  xStack_10 = CONCAT44((uint4)uVar3,(xunknown4)xStack_10);
  if ((((xStack_18._4_4_ == 0) && ((uint4)uVar3 < 0x14)) && ((0xbae8bUL >> (uVar3 & 0x3f) & 1) != 0)) &&
     ((*(uint2 *)(iRam000000011ce1d898 + 0x1ae66) & 0xf) != 1)) {
    _xStack_8 = CONCAT71(Stack_7,1);
    xVar2 = 1;
  }
  else {
    _xStack_8 = (uint8)Stack_7 << 8;
    xVar2 = 0;
  }
  iVar1 = _xStack_8;
  Stack_7._4_3_ = SUB83(iVar1,5);
  _xStack_8 = (unkuint5)CONCAT11(xVar2,xStack_8);
  func_0x00011ce1e920(&xStack_20);
  func_0x00011ce22660(1);
  func_0x00011ce1eed0(&xStack_20);
  return;
}
