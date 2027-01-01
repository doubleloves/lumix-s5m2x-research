
xunknown8 F_108A260(int8 param_1,uint4 *param_2)

{
  *(uint4 *)(param_1 + 4) = *param_2 & 0x1ffff;
  return 0;
}
