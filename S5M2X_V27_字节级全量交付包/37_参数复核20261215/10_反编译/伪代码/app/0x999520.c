
void F_999520(int8 *param_1,uint4 param_2,uint4 param_3,xunknown1 param_4,xunknown4 param_5)

{
  xunknown1 *pxVar1;
  
  pxVar1 = (xunknown1 *)*param_1;
  *pxVar1 = (char)(param_2 & 0xffff);
  pxVar1[1] = (char)((param_2 & 0xffff) >> 8);
  pxVar1[2] = (char)(param_3 & 0xffff);
  pxVar1[3] = (char)((param_3 & 0xffff) >> 8);
  pxVar1[4] = param_4;
  pxVar1[5] = 0;
  pxVar1[6] = 0;
  pxVar1[7] = 0;
  pxVar1[8] = (char)param_5;
  pxVar1[9] = (char)((uint4)param_5 >> 8);
  pxVar1[10] = (char)((uint4)param_5 >> 0x10);
  pxVar1[0xb] = (char)((uint4)param_5 >> 0x18);
  *param_1 = (int8)(pxVar1 + 0xc);
  return;
}
