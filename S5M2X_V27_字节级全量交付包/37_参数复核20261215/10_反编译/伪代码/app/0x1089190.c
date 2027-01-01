
xunknown8 F_1089190(int8 param_1,xunknown4 *param_2)

{
  *(xunknown4 *)(param_1 + 4) = *param_2;
  *(uint4 *)(param_1 + 0x38) = (uint4)*(uint2 *)(param_2 + 1);
  *(xunknown4 *)(param_1 + 0x3c) = param_2[2];
  *(xunknown4 *)(param_1 + 0x40) = param_2[3];
  *(xunknown4 *)(param_1 + 0x44) = param_2[4];
  *(uint4 *)(param_1 + 0x48) = (uint4)*(uint2 *)(param_2 + 5);
  *(xunknown8 *)(param_1 + 0x50) = *(xunknown8 *)(param_2 + 6);
  return 0;
}
