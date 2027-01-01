
void F_3D7840(int8 param_1)

{
  int4 iVar1;
  xunknown4 *pxVar2;
  
  iVar1 = iRam000000000e200100;
  if (iRam000000000e200100 == 1) {
    iRam000000000e200100 = 0;
    func_0x00011ca3636c(2);
  }
  pxVar2 = (xunknown4 *)0xe200400;
  do {
    *(xunknown4 *)((int8)pxVar2 + param_1 + -0xe200400) = *pxVar2;
    pxVar2 = pxVar2 + 1;
  } while (pxVar2 != (xunknown4 *)0xe200800);
  if (iVar1 == 1) {
    iRam000000000e200100 = iVar1;
    func_0x00011ca3636c(2);
  }
  *(int4 *)(param_1 + 0x400) = iRam000000000e200100;
  *(xunknown4 *)(param_1 + 0x404) = xRam000000000e200104;
  *(xunknown4 *)(param_1 + 0x408) = xRam000000000e200108;
  *(xunknown4 *)(param_1 + 0x40c) = xRam000000000e20010c;
  *(xunknown4 *)(param_1 + 0x410) = xRam000000000e200110;
  *(xunknown4 *)(param_1 + 0x414) = xRam000000000e200114;
  *(xunknown4 *)(param_1 + 0x418) = xRam000000000e200118;
  *(xunknown4 *)(param_1 + 0x41c) = xRam000000000e20011c;
  *(xunknown4 *)(param_1 + 0x420) = xRam000000000e200120;
  *(xunknown4 *)(param_1 + 0x424) = xRam000000000e200124;
  *(xunknown4 *)(param_1 + 0x428) = xRam000000000e200128;
  *(xunknown4 *)(param_1 + 0x42c) = xRam000000000e20012c;
  *(xunknown4 *)(param_1 + 0x430) = xRam000000000e200130;
  *(xunknown4 *)(param_1 + 0x434) = xRam000000000e200134;
  *(xunknown4 *)(param_1 + 0x438) = xRam000000000e200138;
  *(xunknown4 *)(param_1 + 0x43c) = xRam000000000e20013c;
  *(xunknown4 *)(param_1 + 0x440) = xRam000000000e200140;
  *(xunknown4 *)(param_1 + 0x444) = xRam000000000e200144;
  *(xunknown4 *)(param_1 + 0x448) = xRam000000000e200148;
  *(xunknown4 *)(param_1 + 0x44c) = xRam000000000e20014c;
  *(xunknown4 *)(param_1 + 0x450) = xRam000000000e200150;
  *(xunknown4 *)(param_1 + 0x454) = xRam000000000e200154;
  *(xunknown4 *)(param_1 + 0x458) = xRam000000000e200158;
  *(xunknown4 *)(param_1 + 0x45c) = xRam000000000e20015c;
  *(xunknown4 *)(param_1 + 0x460) = xRam000000000e200160;
  *(xunknown4 *)(param_1 + 0x464) = xRam000000000e200164;
  *(xunknown4 *)(param_1 + 0x468) = xRam000000000e200168;
  *(xunknown4 *)(param_1 + 0x46c) = xRam000000000e20016c;
  *(xunknown4 *)(param_1 + 0x470) = xRam000000000e200170;
  *(xunknown4 *)(param_1 + 0x474) = xRam000000000e200174;
  *(xunknown4 *)(param_1 + 0x478) = xRam000000000e200178;
  *(xunknown4 *)(param_1 + 0x47c) = xRam000000000e20017c;
  *(xunknown4 *)(param_1 + 0x480) = xRam000000000e200180;
  *(xunknown4 *)(param_1 + 0x484) = xRam000000000e200184;
  *(xunknown4 *)(param_1 + 0x488) = xRam000000000e200188;
  *(xunknown4 *)(param_1 + 0x48c) = xRam000000000e20018c;
  *(xunknown4 *)(param_1 + 0x490) = xRam000000000e200190;
  *(xunknown4 *)(param_1 + 0x494) = xRam000000000e200194;
  *(xunknown4 *)(param_1 + 0x498) = xRam000000000e200198;
  *(xunknown4 *)(param_1 + 0x49c) = xRam000000000e20019c;
  *(xunknown4 *)(param_1 + 0x4a0) = xRam000000000e2001a0;
  *(xunknown4 *)(param_1 + 0x4a4) = xRam000000000e2001a4;
  *(xunknown4 *)(param_1 + 0x4a8) = xRam000000000e2001a8;
  *(xunknown4 *)(param_1 + 0x4ac) = xRam000000000e2001ac;
  *(xunknown4 *)(param_1 + 0x4b0) = xRam000000000e2001b0;
  *(xunknown4 *)(param_1 + 0x4b4) = xRam000000000e2001b4;
  *(xunknown4 *)(param_1 + 0x4b8) = xRam000000000e2001b8;
  *(xunknown4 *)(param_1 + 0x4bc) = xRam000000000e2001bc;
  *(xunknown4 *)(param_1 + 0x4c0) = xRam000000000e2001c0;
  *(xunknown4 *)(param_1 + 0x4c4) = xRam000000000e2001c4;
  *(xunknown4 *)(param_1 + 0x4c8) = xRam000000000e2001c8;
  *(xunknown4 *)(param_1 + 0x4cc) = xRam000000000e2001cc;
  *(xunknown4 *)(param_1 + 0x4d0) = xRam000000000e2001d0;
  *(xunknown4 *)(param_1 + 0x4d4) = xRam000000000e2001d4;
  *(xunknown4 *)(param_1 + 0x4d8) = xRam000000000e2001d8;
  *(xunknown4 *)(param_1 + 0x4dc) = xRam000000000e2001dc;
  *(xunknown4 *)(param_1 + 0x4e0) = xRam000000000e2001e0;
  *(xunknown4 *)(param_1 + 0x4e4) = xRam000000000e2001e4;
  *(xunknown4 *)(param_1 + 0x4e8) = xRam000000000e2001e8;
  *(xunknown4 *)(param_1 + 0x4ec) = xRam000000000e2001ec;
  *(xunknown4 *)(param_1 + 0x4f0) = xRam000000000e2001f0;
  *(xunknown4 *)(param_1 + 0x4f4) = xRam000000000e2001f4;
  *(xunknown4 *)(param_1 + 0x4f8) = xRam000000000e2001f8;
  *(xunknown4 *)(param_1 + 0x4fc) = xRam000000000e2001fc;
  *(xunknown4 *)(param_1 + 0x500) = xRam000000000e200200;
  *(xunknown4 *)(param_1 + 0x504) = xRam000000000e200204;
  *(xunknown4 *)(param_1 + 0x508) = xRam000000000e200208;
  *(xunknown4 *)(param_1 + 0x50c) = xRam000000000e20020c;
  *(xunknown4 *)(param_1 + 0x510) = xRam000000000e200210;
  *(xunknown4 *)(param_1 + 0x514) = xRam000000000e200214;
  *(xunknown4 *)(param_1 + 0x518) = xRam000000000e200218;
  *(xunknown4 *)(param_1 + 0x51c) = xRam000000000e20021c;
  *(xunknown4 *)(param_1 + 0x520) = xRam000000000e200220;
  *(xunknown4 *)(param_1 + 0x524) = xRam000000000e200224;
  *(xunknown4 *)(param_1 + 0x528) = xRam000000000e200228;
  *(xunknown4 *)(param_1 + 0x52c) = xRam000000000e20022c;
  *(xunknown4 *)(param_1 + 0x530) = xRam000000000e200230;
  *(xunknown4 *)(param_1 + 0x534) = xRam000000000e200234;
  *(xunknown4 *)(param_1 + 0x538) = xRam000000000e200238;
  *(xunknown4 *)(param_1 + 0x53c) = xRam000000000e20023c;
  *(xunknown4 *)(param_1 + 0x540) = xRam000000000e200240;
  *(xunknown4 *)(param_1 + 0x544) = xRam000000000e200244;
  *(xunknown4 *)(param_1 + 0x548) = xRam000000000e200248;
  *(xunknown4 *)(param_1 + 0x54c) = xRam000000000e20024c;
  *(xunknown4 *)(param_1 + 0x550) = xRam000000000e200250;
  return;
}
