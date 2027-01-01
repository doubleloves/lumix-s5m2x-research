
xunknown8 F_10A6F90(uint4 param_1,xunknown4 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (xunknown4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dadd100 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dadd108);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dadd118 + (uint8)(param_1 & 0xff) * 0x80000;
      *(xunknown4 *)(iVar1 + 0x2400) = *param_2;
      *(xunknown4 *)(iVar1 + 0x2404) = param_2[1];
      *(xunknown4 *)(iVar1 + 0x2408) = param_2[2];
      *(xunknown4 *)(iVar1 + 0x240c) = param_2[3];
      *(xunknown4 *)(iVar1 + 0x2410) = param_2[4];
      *(xunknown4 *)(iVar1 + 0x2414) = param_2[5];
      *(xunknown4 *)(iVar1 + 0x2418) = param_2[6];
      *(xunknown4 *)(iVar1 + 0x241c) = param_2[7];
      *(xunknown4 *)(iVar1 + 0x2420) = param_2[8];
      *(xunknown4 *)(iVar1 + 0x2424) = param_2[9];
      *(xunknown4 *)(iVar1 + 0x2428) = param_2[10];
      *(xunknown4 *)(iVar1 + 0x242c) = param_2[0xb];
      *(xunknown4 *)(iVar1 + 0x2430) = param_2[0xc];
      *(xunknown4 *)(iVar1 + 0x2434) = param_2[0xd];
      *(xunknown4 *)(iVar1 + 0x2438) = param_2[0xe];
      *(xunknown4 *)(iVar1 + 0x243c) = param_2[0xf];
      *(xunknown4 *)(iVar1 + 0x2440) = param_2[0x10];
      *(xunknown4 *)(iVar1 + 0x2444) = param_2[0x11];
      *(xunknown4 *)(iVar1 + 0x2448) = param_2[0x12];
      *(xunknown4 *)(iVar1 + 0x244c) = param_2[0x13];
      *(xunknown4 *)(iVar1 + 0x2450) = param_2[0x14];
      *(xunknown4 *)(iVar1 + 0x2454) = param_2[0x15];
      *(xunknown4 *)(iVar1 + 0x2458) = param_2[0x16];
      *(xunknown4 *)(iVar1 + 0x245c) = param_2[0x17];
      *(uint4 *)(iVar1 + 0x2460) = (uint4)*(uint2 *)(param_2 + 0x18);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dadd100 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dadd110);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
