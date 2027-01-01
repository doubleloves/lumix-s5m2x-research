
xunknown8 F_10A7120(uint4 param_1,xunknown4 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (xunknown4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dadd290 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dadd298);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dadd2a8 + (uint8)(param_1 & 0xff) * 0x80000;
      *(xunknown4 *)(iVar1 + 0x2480) = *param_2;
      *(xunknown4 *)(iVar1 + 0x2484) = param_2[1];
      *(xunknown4 *)(iVar1 + 0x2488) = param_2[2];
      *(xunknown4 *)(iVar1 + 0x248c) = param_2[3];
      *(xunknown4 *)(iVar1 + 0x2490) = param_2[4];
      *(xunknown4 *)(iVar1 + 0x2494) = param_2[5];
      *(xunknown4 *)(iVar1 + 0x2498) = param_2[6];
      *(xunknown4 *)(iVar1 + 0x249c) = param_2[7];
      *(xunknown4 *)(iVar1 + 0x24a0) = param_2[8];
      *(xunknown4 *)(iVar1 + 0x24a4) = param_2[9];
      *(xunknown4 *)(iVar1 + 0x24a8) = param_2[10];
      *(xunknown4 *)(iVar1 + 0x24ac) = param_2[0xb];
      *(xunknown4 *)(iVar1 + 0x24b0) = param_2[0xc];
      *(xunknown4 *)(iVar1 + 0x24b4) = param_2[0xd];
      *(xunknown4 *)(iVar1 + 0x24b8) = param_2[0xe];
      *(xunknown4 *)(iVar1 + 0x24bc) = param_2[0xf];
      *(xunknown4 *)(iVar1 + 0x24c0) = param_2[0x10];
      *(xunknown4 *)(iVar1 + 0x24c4) = param_2[0x11];
      *(xunknown4 *)(iVar1 + 0x24c8) = param_2[0x12];
      *(xunknown4 *)(iVar1 + 0x24cc) = param_2[0x13];
      *(xunknown4 *)(iVar1 + 0x24d0) = param_2[0x14];
      *(xunknown4 *)(iVar1 + 0x24d4) = param_2[0x15];
      *(xunknown4 *)(iVar1 + 0x24d8) = param_2[0x16];
      *(xunknown4 *)(iVar1 + 0x24dc) = param_2[0x17];
      *(uint4 *)(iVar1 + 0x24e0) = (uint4)*(uint2 *)(param_2 + 0x18);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dadd290 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dadd2a0);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
