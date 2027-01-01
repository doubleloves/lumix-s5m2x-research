
xunknown8 F_B104C0(int8 param_1,uint4 param_2)

{
  int4 iVar1;
  xunknown8 *pxVar2;
  xunknown8 xVar3;
  
  pxVar2 = *(xunknown8 **)(*(int8 *)(param_1 + 0x58) + 0xd8);
  xVar3 = *pxVar2;
  func_0x00011d568a50(xVar3,pxVar2[2],0xffffffff);
  if ((param_2 != 0) && (param_2 <= *(uint4 *)(pxVar2 + 3))) {
    *(xunknown8 *)(pxVar2[1] + (uint8)(param_2 - 1) * 8) = 0;
    iVar1 = *(int4 *)(pxVar2 + 4);
    *(int4 *)(pxVar2 + 4) = iVar1 + 1;
    if (iVar1 == 0) {
      *(uint4 *)((int8)pxVar2 + 0x1c) = param_2 - 1;
    }
  }
  func_0x00011d568a80(xVar3,pxVar2[2]);
  return 0;
}
