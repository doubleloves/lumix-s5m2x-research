
void F_7F3D50(xunknown8 param_1,xunknown8 param_2,xunknown8 param_3,xunknown4 param_4)

{
  uint8 uVar1;
  int4 iVar2;
  xunknown8 xStack_28;
  xunknown4 xStack_20;
  xunknown4 xStack_1c;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  xStack_28 = *pxRam000000011d229dd0;
  _xStack_20 = CONCAT44((int4)((uint8)*(xunknown8 *)(iRam000000011d229dc8 + 8) >> 0x20),
                        *(xunknown4 *)(pxRam000000011d229dd0 + 1));
  if (3 < (uint4)param_1) {
    uVar1 = (uint8)xStack_28 >> 0x20;
    xStack_28 = CONCAT44((int4)uVar1,1);
  }
  _xStack_8 = CONCAT44((int4)((uint8)*(xunknown8 *)(iRam000000011d229dc8 + 0x20) >> 0x20),param_4);
  xStack_18 = param_2;
  xStack_10 = param_3;
  iVar2 = func_0x00011da3b370(param_1,&xStack_28);
  if (iVar2 != 0) {
    func_0x00011d3c1440(0,xRam000000011d229dd8,0xfb);
  }
  return;
}
