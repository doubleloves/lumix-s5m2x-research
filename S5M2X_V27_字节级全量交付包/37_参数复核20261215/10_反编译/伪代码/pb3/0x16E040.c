
/* WARNING: Possible PIC construction at 0x00011f570448: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011f57044c) */
/* WARNING: Removing unreachable block (ram,0x00011f58b1fc) */
/* WARNING: Removing unreachable block (ram,0x00011f58b214) */
/* WARNING: Removing unreachable block (ram,0x00011f570420) */

xunknown8 F_16E040(xunknown8 *param_1)

{
  xunknown8 xVar1;
  xunknown1 *pxStack_f0;
  xunknown1 *pxStack_e8;
  xunknown1 *pxStack_e0;
  xunknown8 xStack_d8;
  xunknown1 axStack_30 [8];
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  
  *param_1 = 0x11f9bc4e0;
  func_0x00011f596330(param_1 + 0x2c);
  func_0x00011f571900(param_1);
  xVar1 = func_0x00011f58b3a0(xRam000000011e7f1ef8,param_1);
  if ((int4)xVar1 == 0) {
    return xVar1;
  }
  xStack_28 = 0x11f9bcf70;
  xStack_20 = 0x11f950138;
  xStack_18 = 0xcd;
  func_0x00011f58b480();
  pxStack_e0 = axStack_30;
  xStack_d8 = 0xffffff80ffffffd8;
  pxStack_f0 = (xunknown1 *)register0x00000008;
  pxStack_e8 = (xunknown1 *)register0x00000008;
  func_0x00011f41619c(0x121fed5c0,0x11f9bcd40,&pxStack_f0);
  return 1;
}
