
xunknown8 F_714670(int4 *param_1,int8 param_2,xunknown8 *param_3)

{
  xunknown8 *pxVar1;
  xunknown4 *pxVar2;
  int4 iVar3;
  xunknown8 xVar4;
  
  if ((param_2 == 0 || param_3 == (xunknown8 *)0x0) || param_1 == (int4 *)0x0) {
    func_0x00011d3c1440(0,xRam000000011d14a7c0,0x2e);
    return 2;
  }
  xVar4 = func_0x00011ca370a4(xRam000000011d14a7c8,param_1,0x260);
  pxVar1 = pxRam000000011d14a7d0;
  *pxRam000000011d14a7d0 = *param_3;
  pxVar1[1] = param_3[1];
  pxVar2 = pxRam000000011d14a7d8;
  *pxRam000000011d14a7d8 = 0;
  *(xunknown8 *)(pxVar2 + 2) = xVar4;
  *(int8 *)(pxVar2 + 4) = param_2;
  *(xunknown8 **)(pxVar2 + 6) = pxVar1;
  pxVar1 = pxRam000000011d14a7e0;
  *pxRam000000011d14a7e0 = 0;
  *(xunknown4 *)(pxVar1 + 1) = 0;
  pxVar1[2] = pxVar2;
  *(xunknown4 *)(pxVar1 + 3) = 0;
  iVar3 = *param_1;
  if (iVar3 == 1) {
    iVar3 = func_0x00011ca37404(*pxRam000000011d14a7f0);
    xVar4 = 0x4b;
  }
  else {
    if (iVar3 == 0) {
      iVar3 = func_0x00011ca37404(*pxRam000000011d14a7e8);
      if (iVar3 == 0) {
        return 0;
      }
      xVar4 = 0x44;
      goto code_r0x00011d14a764;
    }
    if (iVar3 != 2) {
      xVar4 = 0x59;
      goto code_r0x00011d14a764;
    }
    iVar3 = func_0x00011ca37404(*pxRam000000011d14a7f8);
    xVar4 = 0x52;
  }
  if (iVar3 == 0) {
    return 0;
  }
code_r0x00011d14a764:
  func_0x00011d3c1440(0,xRam000000011d14a7c0,xVar4);
  return 4;
}
