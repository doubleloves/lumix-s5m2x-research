
xunknown8 * F_17950(xunknown8 *param_1)

{
  int4 iVar1;
  xunknown4 xVar2;
  uint4 uVar3;
  uint4 uVar4;
  xunknown8 *pxVar5;
  int4 *piVar6;
  xunknown8 *pxVar7;
  uint4 *puVar8;
  uint4 auStack_e8 [52];
  
  param_1[9] = 0x11ec9fb28;
  *param_1 = 0x11ec9fab8;
  if ((int8 *)param_1[3] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[3] + 8))();
    param_1[3] = 0;
  }
  if ((int8 *)param_1[10] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[10] + 8))();
    param_1[10] = 0;
  }
  func_0x00011ca58b10(param_1 + 9);
  *param_1 = 0x11eca09e8;
  if ((int8 *)param_1[3] != (int8 *)0x0) {
    (**(code **)(*(int8 *)param_1[3] + 8))();
    param_1[3] = 0;
  }
  xVar2 = xRam000000011e7f1cc0;
  pxVar7 = (xunknown8 *)param_1[4];
  if (pxVar7 == param_1 + 6) {
    return pxVar7;
  }
  if (pxVar7 == (xunknown8 *)0x0) {
    return (xunknown8 *)0x0;
  }
  pxVar5 = (xunknown8 *)func_0x00011cf2f790(xRam000000011e7f1cc0,0xffffffff);
  if ((int4)pxVar5 != 0) {
    return pxVar5;
  }
  if (iRam0000000114698030 == 1) {
    piVar6 = (int4 *)0x10f9e68c0;
    iVar1 = iRam000000010f9e68c0;
    while (iVar1 != 0) {
      if ((*(xunknown8 **)(piVar6 + 6) <= pxVar7) && (pxVar7 <= *(xunknown8 **)(piVar6 + 8))) {
        uVar3 = func_0x00011ca3ab80(*(xunknown8 *)(piVar6 + 4),pxVar7);
        if ((uVar3 != 0) && (((uVar3 & 0xfff7ffff) != 0xffe70000 && uVar3 != 0xffee0000) && uVar3 != 0xffd60000)) {
          func_0x00011cf45980(0x11ec9edf8,pxVar7);
        }
        break;
      }
      piVar6 = piVar6 + 10;
      iVar1 = *piVar6;
    }
  }
  uVar4 = func_0x00011ca369ac(xVar2);
  func_0x00011ca370a4(auStack_e8,xRam000000011cf2f2f8,0xe8);
  puVar8 = auStack_e8;
  uVar3 = 0;
  do {
    if (*puVar8 == uVar4) {
      return (xunknown8 *)(uint8)auStack_e8[(uint8)uVar3 * 2 + 1];
    }
    uVar3 = uVar3 + 1;
    puVar8 = puVar8 + 2;
  } while (uVar3 != 0x1d);
  return (xunknown8 *)0xfffb0000;
}
