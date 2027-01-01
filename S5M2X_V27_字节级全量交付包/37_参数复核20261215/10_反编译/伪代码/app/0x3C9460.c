
void F_3C9460(int8 param_1)

{
  uint4 uVar1;
  xunknown8 *pxVar2;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  uVar1 = *(uint4 *)(param_1 + 8);
  if (uVar1 == 4) {
    pxVar2 = *(xunknown8 **)(param_1 + 0x10);
    xStack_18 = *pxVar2;
    xStack_10 = pxVar2[1];
    xStack_8 = pxVar2[2];
    func_0x00011cdfd000(&xStack_18);
    return;
  }
  if (uVar1 < 5) {
    if (uVar1 == 1) {
      pxVar2 = *(xunknown8 **)(param_1 + 0x10);
      xStack_18 = *pxVar2;
      xStack_10 = pxVar2[1];
      xStack_8 = pxVar2[2];
      F_3C6B00(&xStack_18);
      return;
    }
    if (uVar1 == 0) {
      pxVar2 = *(xunknown8 **)(param_1 + 0x10);
      xStack_18 = *pxVar2;
      xStack_10 = pxVar2[1];
      xStack_8 = pxVar2[2];
      F_3C6550(&xStack_18);
      return;
    }
    if (uVar1 == 2) {
      pxVar2 = *(xunknown8 **)(param_1 + 0x10);
      xStack_18 = *pxVar2;
      xStack_10 = pxVar2[1];
      xStack_8 = pxVar2[2];
      func_0x00011cdfcee0(&xStack_18);
      return;
    }
    if (uVar1 == 3) {
      pxVar2 = *(xunknown8 **)(param_1 + 0x10);
      xStack_18 = *pxVar2;
      xStack_10 = pxVar2[1];
      xStack_8 = pxVar2[2];
      func_0x00011cdfcf80(&xStack_18);
      return;
    }
  }
  else {
    if (uVar1 == 6) {
      pxVar2 = *(xunknown8 **)(param_1 + 0x10);
      xStack_18 = *pxVar2;
      xStack_10 = pxVar2[1];
      xStack_8 = pxVar2[2];
      func_0x00011cdfd0f0(&xStack_18);
      return;
    }
    if (uVar1 < 6) {
      xStack_18 = **(xunknown8 **)(param_1 + 0x10);
      func_0x00011cdfcea0();
      return;
    }
    if (uVar1 == 7) {
      xStack_18 = **(xunknown8 **)(param_1 + 0x10);
      func_0x00011cdfd1e0();
      return;
    }
    if (uVar1 == 8) {
      xStack_18 = **(xunknown8 **)(param_1 + 0x10);
      xStack_10 = (*(xunknown8 **)(param_1 + 0x10))[1];
      func_0x00011cdfd200(&xStack_18);
    }
  }
  return;
}
