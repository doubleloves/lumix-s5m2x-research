
xunknown2 F_758220(xunknown2 *param_1,int4 param_2)

{
  func_0x00011d3c1440(param_1 != (xunknown2 *)0x0,xRam000000011d18e2d0,0x249);
  if (((uint8)param_1 & 1) == 0) {
    if (param_2 == 0x4d4d) {
      return CONCAT11(*(xunknown1 *)param_1,*(xunknown1 *)((int8)param_1 + 1));
    }
    return *param_1;
  }
  if (param_2 == 0x4d4d) {
    return CONCAT11(*(xunknown1 *)param_1,*(xunknown1 *)((int8)param_1 + 1));
  }
  return *param_1;
}
