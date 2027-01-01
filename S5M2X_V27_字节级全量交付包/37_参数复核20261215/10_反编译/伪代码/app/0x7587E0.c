
void F_7587E0(xunknown2 *param_1,uint4 param_2,int4 param_3)

{
  xunknown1 xVar1;
  
  xVar1 = (xunknown1)((param_2 & 0xffff) >> 8);
  if (((uint8)param_1 & 1) == 0) {
    if (param_3 == 0x4d4d) {
      *(char *)((int8)param_1 + 1) = (char)(param_2 & 0xffff);
      *(xunknown1 *)param_1 = xVar1;
      return;
    }
    *param_1 = (int2)param_2;
    return;
  }
  if (param_3 == 0x4d4d) {
    *(char *)((int8)param_1 + 1) = (char)param_2;
    *(xunknown1 *)param_1 = xVar1;
    return;
  }
  *(char *)param_1 = (char)param_2;
  *(xunknown1 *)((int8)param_1 + 1) = xVar1;
  return;
}
