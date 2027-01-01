
xunknown8 F_8BC390(xunknown8 param_1)

{
  int2 *piVar1;
  xunknown8 xVar2;
  xunknown4 axStack_20 [2];
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  
  piVar1 = (int2 *)*pxRam000000011d2f23b8;
  if ((char)piVar1[0xe] == '\0') {
    return 0xfffffffa;
  }
  axStack_20[0] = 0;
  xStack_18 = xRam000000011d2f23b0;
  xStack_10 = param_1;
  if ((*piVar1 == 0x69a) && (*(uint4 *)(piVar1 + 8) <= (uint4)(uint2)piVar1[0x10])) {
    func_0x00011d3c1460(0,0x69a,xRam000000011d3371b8,0x5ae);
    xVar2 = 0xfffffffc;
  }
  else {
    xVar2 = func_0x00011d3368f0(*(xunknown8 *)(piVar1 + 4),axStack_20,0,1);
    if ((int4)xVar2 == 0) {
      piVar1[0x10] = piVar1[0x10] + 1;
    }
  }
  return xVar2;
}
