
xunknown8 F_108DB70(int8 param_1,uint4 param_2)

{
  *(uint4 *)(param_1 + 4) = param_2 & 1;
  return 0;
}
