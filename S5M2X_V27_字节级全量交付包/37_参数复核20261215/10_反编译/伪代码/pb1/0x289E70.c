
xunknown8 F_289E70(int8 param_1)

{
  xunknown4 xVar1;
  xunknown4 xVar2;
  xunknown4 xVar3;
  int8 iVar4;
  int8 extraout_x8;
  xunknown4 xVar5;
  
  *(uint4 *)(param_1 + 0x7b0) = (uint4)(*(char *)(param_1 + 0x680) == -0x6e);
  iVar4 = ((int8)*(int4 *)(param_1 + 0x770) + 0x1a1) * 4;
  func_0x00011f03f7f0(param_1,param_1,param_1 + iVar4,param_1 + iVar4 + 0x40);
  iVar4 = extraout_x8 + (int8)*(int4 *)(extraout_x8 + 0x770) * 4;
  xVar5 = *(xunknown4 *)(iVar4 + 0x684);
  xVar1 = *(xunknown4 *)(iVar4 + 0x6c4);
  xVar2 = *(xunknown4 *)(extraout_x8 + (int8)*(int4 *)(extraout_x8 + 0x76c) * 4 + 0x684);
  xVar3 = *(xunknown4 *)(extraout_x8 + (int8)*(int4 *)(extraout_x8 + 0x774) * 4 + 0x6c4);
  *(uint8 *)(extraout_x8 + 0x794) = CONCAT44(xVar3,xVar2);
  *(uint8 *)(extraout_x8 + 0x79c) = CONCAT44(xVar3,xVar2);
  *(uint8 *)(extraout_x8 + 0x7a4) = CONCAT44(xVar1,xVar5);
  *(xunknown4 *)(extraout_x8 + 0x7ac) = 0;
  func_0x00011f03f9c0(extraout_x8);
  return 0;
}
