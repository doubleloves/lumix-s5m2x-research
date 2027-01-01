
xunknown8 F_9782C0(int8 param_1,xunknown1 *param_2)

{
  if (param_1 == 0 || param_2 == (xunknown1 *)0x0) {
    func_0x00011d3c1440(0,xRam000000011d3b9690,0x6f7);
    return 1;
  }
  *param_2 = *(xunknown1 *)(param_1 + 0x8a);
  param_2[1] = *(xunknown1 *)(param_1 + 0x8b);
  param_2[2] = *(xunknown1 *)(param_1 + 0x8c);
  param_2[3] = *(xunknown1 *)(param_1 + 0x8d);
  param_2[4] = *(xunknown1 *)(param_1 + 0x8e);
  return 0;
}
