
xunknown8 F_1087950(int8 param_1,uint4 param_2,uint4 param_3)

{
  *(uint4 *)(param_1 + 0x54) = param_2 & 0x3fff;
  *(uint4 *)(param_1 + 0x58) = param_3 & 0x3fff;
  return 0;
}
