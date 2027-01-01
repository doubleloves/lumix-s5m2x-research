
/* WARNING: Possible PIC construction at 0x00011d274840: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d274844) */

void F_83E7D0(xunknown8 param_1)

{
  xunknown8 *pxVar1;
  xunknown1 *pxVar2;
  xunknown1 xVar3;
  char cVar4;
  xunknown4 xVar5;
  uint4 uVar6;
  xunknown8 xVar7;
  uint8 unaff_x19;
  uint8 uVar8;
  xunknown8 unaff_x20;
  xunknown8 unaff_x30;
  xunknown1 axStack_a0 [128];
  
  pxVar2 = axStack_a0 + 0x80;
  uVar6 = func_0x00011d271280();
  cVar4 = func_0x00011ca3770c();
  if (uVar6 == 0x60) {
    uVar6 = 0;
  }
  uVar8 = (uint8)uVar6;
  if (cVar4 == '\0') {
    func_0x00011ca379fc();
    *puRam000000011d274858 = uVar6;
    unaff_x30 = 0x11d274844;
    unaff_x20 = param_1;
  }
  else {
    *puRam000000011d274858 = uVar6;
    pxVar2 = (xunknown1 *)register0x00000008;
    uVar8 = unaff_x19;
  }
  pxVar1 = pxRam000000011d274860;
  *(uint8 *)(pxVar2 + -0x20) = uVar8;
  *(xunknown8 *)(pxVar2 + -0x18) = unaff_x20;
  *pxRam000000011d274860 = 0;
  pxVar1[1] = 0;
  pxVar1[2] = 0;
  *(xunknown8 *)(pxVar2 + -0x10) = unaff_x30;
  xVar5 = func_0x00011d2712d0();
  *(xunknown4 *)pxVar1 = xVar5;
  xVar5 = func_0x00011d271220(param_1);
  *(xunknown4 *)((int8)pxVar1 + 4) = xVar5;
  xVar3 = func_0x00011d271380(param_1);
  *(xunknown1 *)(pxVar1 + 1) = xVar3;
  xVar7 = func_0x00011d271320(param_1);
  pxVar1[2] = xVar7;
  return;
}
