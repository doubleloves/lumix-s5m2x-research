
xunknown8 F_28A970(int8 param_1)

{
  xunknown4 xVar1;
  xunknown4 xVar2;
  xunknown4 xVar3;
  xunknown4 xVar4;
  
  *(uint4 *)(param_1 + 0x7b0) = (uint4)(*(char *)(param_1 + 0x680) == '\x03');
  xVar1 = *(xunknown4 *)(param_1 + (int8)*(int4 *)(param_1 + 0x770) * 4 + 0x684);
  xVar2 = *(xunknown4 *)(param_1 + (int8)*(int4 *)(param_1 + 0x778) * 4 + 0x6c4);
  xVar3 = *(xunknown4 *)(param_1 + (int8)*(int4 *)(param_1 + 0x76c) * 4 + 0x684);
  xVar4 = *(xunknown4 *)(param_1 + (int8)*(int4 *)(param_1 + 0x774) * 4 + 0x6c4);
  *(uint8 *)(param_1 + 0x794) = CONCAT44(xVar4,xVar3);
  *(uint8 *)(param_1 + 0x79c) = CONCAT44(xVar4,xVar3);
  *(uint8 *)(param_1 + 0x7a4) = CONCAT44(xVar2,xVar1);
  *(xunknown4 *)(param_1 + 0x7ac) = 0;
  func_0x00011f03f9c0();
  return 0;
}
