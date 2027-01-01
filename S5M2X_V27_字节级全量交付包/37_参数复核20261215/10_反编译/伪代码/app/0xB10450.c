
xunknown8 F_B10450(int8 param_1,uint4 param_2)

{
  xunknown8 *pxVar1;
  xunknown8 xVar2;
  xunknown8 xVar3;
  
  pxVar1 = *(xunknown8 **)(*(int8 *)(param_1 + 0x58) + 0xd8);
  xVar3 = *pxVar1;
  func_0x00011d568a50(xVar3,pxVar1[2],0xffffffff);
  if ((param_2 == 0) || (*(uint4 *)(pxVar1 + 3) < param_2)) {
    func_0x00011d568a80(xVar3,pxVar1[2]);
    xVar2 = 0;
  }
  else {
    xVar2 = *(xunknown8 *)(pxVar1[1] + (uint8)(param_2 - 1) * 8);
    func_0x00011d568a80(xVar3,pxVar1[2]);
  }
  return xVar2;
}
