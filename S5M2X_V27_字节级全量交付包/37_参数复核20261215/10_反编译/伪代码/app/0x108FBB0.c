
xunknown8 F_108FBB0(uint4 *param_1,uint4 param_2)

{
  if (param_1 == (uint4 *)0x0) {
    return 1;
  }
  *param_1 = param_2 & 3;
  return 0;
}
