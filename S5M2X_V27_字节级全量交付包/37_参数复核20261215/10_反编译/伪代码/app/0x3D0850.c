
void F_3D0850(uint4 param_1,uint4 param_2,uint4 param_3)

{
  xunknown4 xVar1;
  int4 iVar2;
  xunknown8 xVar3;
  xunknown2 xVar4;
  xunknown4 xVar5;
  xunknown8 *unaff_x30;
  xunknown1 axStack_a8 [128];
  
  func_0x00011ce3f3c0(1,xRam000000011ce068a8,param_1,param_2,param_3);
  *puRam000000011ce068b0 = param_1;
  if (*piRam000000011d121860 == 0) {
    if ((param_2 < 2 && param_3 < 3) && param_1 < 4) {
code_r0x00011d121740:
      xVar3 = func_0x00011ce40550(6,axStack_a8 + 0xa0);
      if ((int4)xVar3 != 0) {
        func_0x00011d3c1460(0,(int8)(int4)xVar3,xRam000000011d121870,0x2b6);
        return;
      }
      xVar5 = 0;
      *unaff_x30 = 0;
      unaff_x30[1] = 0;
      unaff_x30[2] = 0;
      if ((param_1 != 2) && (xVar5 = 1, param_1 != 3)) {
        func_0x00011d3c1460(xVar3,param_1,xRam000000011d121870,0x2c4);
        xVar5 = 0;
      }
      xVar4 = 4;
      if ((param_3 != 2) && (xVar4 = 2, param_3 != 1)) {
        func_0x00011d3c1460(0,0,xRam000000011d121870,0x2d4);
      }
      *(xunknown4 *)unaff_x30 = 0x11010;
      xVar1 = *pxRam000000011d121878;
      *(xunknown2 *)((int8)unaff_x30 + 0xc) = xVar4;
      *(xunknown4 *)(unaff_x30 + 1) = xVar5;
      *(uint4 *)(unaff_x30 + 2) = (param_2 != 0) + 1;
      iVar2 = func_0x00011ca37404(xVar1);
      if (iVar2 == 0) {
        return;
      }
      func_0x00011d3c1460(0,(int8)iVar2,xRam000000011d121870,0x2e0);
      func_0x00011ce40730(6,unaff_x30);
      return;
    }
  }
  else {
    func_0x00011d3a9a10(axStack_a8 + 0xa0);
    func_0x00011d130240(xRam000000011d121868,unaff_x30,param_1,param_2,param_3);
    if ((param_2 < 2 && param_3 < 3) && param_1 < 4) goto code_r0x00011d121740;
  }
  func_0x00011d3c1440(0,xRam000000011d121870,0x2ab);
  return;
}
