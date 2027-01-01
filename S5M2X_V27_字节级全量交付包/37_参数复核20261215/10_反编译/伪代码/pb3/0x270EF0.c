
void F_270EF0(int8 param_1,uint8 param_2,xunknown8 param_3,xunknown8 param_4,xunknown8 param_5,xunknown8 param_6,
             xunknown8 param_7,xunknown8 param_8)

{
  xunknown1 *pxStack_f0;
  xunknown1 *pxStack_e8;
  xunknown8 *pxStack_e0;
  xunknown8 xStack_d8;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  if ((uint8)*(uint4 *)(param_1 + 0x20) + *(uint8 *)(param_1 + 0x18) < param_2 || param_2 < *(uint8 *)(param_1 + 0x18)
     ) {
    pxStack_e0 = &xStack_30;
    xStack_d8 = 0xffffff80ffffffd0;
    xStack_30 = 0x11f98f510;
    xStack_28 = 0x5b;
    pxStack_f0 = (xunknown1 *)register0x00000008;
    pxStack_e8 = (xunknown1 *)register0x00000008;
    xStack_20 = param_5;
    xStack_18 = param_6;
    xStack_10 = param_7;
    xStack_8 = param_8;
    func_0x00011f681fe0(0xffffffff,0x11f9c3c98,&pxStack_f0);
    return;
  }
  *(uint8 *)(param_1 + 0x10) = param_2;
  return;
}
