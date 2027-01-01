
void F_97B350(int8 param_1)

{
  uint4 uVar1;
  xunknown8 *pxVar2;
  xunknown8 xVar3;
  int4 iVar4;
  uint2 uVar5;
  xunknown2 xVar6;
  int4 iStack_34;
  int8 aiStack_30 [3];
  xunknown4 xStack_18;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  F_97A470(*(xunknown4 *)(param_1 + 0x14),&iStack_34);
  if (iStack_34 == 0xffff) {
    func_0x00011d3c1440(0,xRam000000011d3b1600,0x36a);
  }
  iVar4 = func_0x00011d3ae230(*(xunknown4 *)(param_1 + 0x14),aiStack_30);
  if (iVar4 != 0) {
    func_0x00011d3c1440(0,xRam000000011d3b1600,0x36b);
  }
  xVar3 = xRam000000011d3b1620;
  pxVar2 = pxRam000000011d3b1610;
  uVar1 = *(uint4 *)(param_1 + 0x14);
  if (uVar1 == 0x10) {
    xVar6 = 0x159;
    uVar5 = *(uint2 *)(aiStack_30[0] + 0x40) >> 1;
  }
  else if (uVar1 < 0x11) {
    if (uVar1 == 0xd) {
      xVar6 = 0x397;
      uVar5 = *(uint2 *)(aiStack_30[0] + 0x40) >> 1;
    }
    else {
      if (uVar1 < 0xe) {
        if (uVar1 == 0xb) {
          xVar6 = 899;
          uVar5 = *(uint2 *)(aiStack_30[0] + 0x40) >> 1;
          goto code_r0x00011d3b1408;
        }
        if (uVar1 != 0xc) {
code_r0x00011d3b15c8:
          *pxRam000000011d3b1610 = 0;
          *(int4 *)(pxVar2 + 1) = iStack_34;
          *(xunknown8 *)((int8)pxVar2 + 0xc) = 0;
          return;
        }
      }
      else if (uVar1 != 0xe) {
        if (uVar1 != 0xf) goto code_r0x00011d3b15c8;
        xVar6 = 0x28b;
        uVar5 = *(uint2 *)(aiStack_30[0] + 0x40) >> 1;
        goto code_r0x00011d3b1408;
      }
      xVar6 = 0x2b5;
      uVar5 = *(uint2 *)(aiStack_30[0] + 0x40) >> 1;
    }
  }
  else if (uVar1 == 0x13) {
    xVar6 = 0x461;
    uVar5 = *(uint2 *)(aiStack_30[0] + 0x40) >> 1;
  }
  else if (uVar1 < 0x14) {
    if (uVar1 == 0x11) {
      xVar6 = 0x171;
      uVar5 = *(uint2 *)(aiStack_30[0] + 0x40) >> 1;
    }
    else {
      if (uVar1 != 0x12) goto code_r0x00011d3b15c8;
      xVar6 = 0x16d;
      uVar5 = *(uint2 *)(aiStack_30[0] + 0x40) >> 1;
    }
  }
  else if (uVar1 == 0x15) {
    xVar6 = 0x3c1;
    uVar5 = *(uint2 *)(aiStack_30[0] + 0x40) >> 1;
  }
  else if (uVar1 < 0x15) {
    xVar6 = 0x399;
    uVar5 = *(uint2 *)(aiStack_30[0] + 0x40) >> 1;
  }
  else {
    if (uVar1 != 0x16) goto code_r0x00011d3b15c8;
    xVar6 = 0x381;
    uVar5 = *(uint2 *)(aiStack_30[0] + 0x40) >> 1;
  }
code_r0x00011d3b1408:
  *(xunknown2 *)(pxRam000000011d3b1610 + 2) = xVar6;
  *(uint2 *)((int8)pxVar2 + 0x12) = uVar5;
  xStack_18 = CONCAT22(uVar5,xVar6);
  *pxVar2 = xVar3;
  *(int4 *)(pxVar2 + 1) = iStack_34;
  *(xunknown4 *)((int8)pxVar2 + 0xc) = 0;
  if ((xStack_18 != *(int4 *)(pxRam000000011d3b1618 + 2)) || (*pcRam000000011d3b1608 != '\0')) {
    xStack_14 = *(xunknown4 *)pxRam000000011d3b1610;
    xStack_10 = *(xunknown4 *)((int8)pxRam000000011d3b1610 + 4);
    xStack_c = *(xunknown4 *)(pxRam000000011d3b1610 + 1);
    xStack_8 = *(xunknown4 *)((int8)pxRam000000011d3b1610 + 0xc);
    xStack_4 = *(xunknown4 *)(pxRam000000011d3b1610 + 2);
    func_0x00011d171ca0(&xStack_14);
    xVar3 = xRam000000011d3b1620;
    pxVar2 = pxRam000000011d3b1618;
    *(xunknown2 *)(pxRam000000011d3b1618 + 2) = xVar6;
    *(uint2 *)((int8)pxVar2 + 0x12) = uVar5;
    *pxVar2 = xVar3;
    *(int4 *)(pxVar2 + 1) = iStack_34;
    *(xunknown4 *)((int8)pxVar2 + 0xc) = 0;
  }
  return;
}
