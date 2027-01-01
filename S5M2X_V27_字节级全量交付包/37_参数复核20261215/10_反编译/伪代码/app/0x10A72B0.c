
xunknown8 F_10A72B0(uint4 param_1,int2 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (int2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dadd4e0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dadd4e8);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dadd4f8 + (uint8)(param_1 & 0xff) * 0x80000;
      *(int4 *)(iVar1 + 0x2500) = (int4)*param_2 | (int4)param_2[1] << 0x10;
      *(int4 *)(iVar1 + 0x2504) = (int4)param_2[2] | (int4)param_2[3] << 0x10;
      *(int4 *)(iVar1 + 0x2508) = (int4)param_2[4] | (int4)param_2[5] << 0x10;
      *(int4 *)(iVar1 + 0x250c) = (int4)param_2[6] | (int4)param_2[7] << 0x10;
      *(int4 *)(iVar1 + 0x2510) = (int4)param_2[8] | (int4)param_2[9] << 0x10;
      *(int4 *)(iVar1 + 0x2514) = (int4)param_2[10] | (int4)param_2[0xb] << 0x10;
      *(int4 *)(iVar1 + 0x2518) = (int4)param_2[0xc] | (int4)param_2[0xd] << 0x10;
      *(int4 *)(iVar1 + 0x251c) = (int4)param_2[0xe] | (int4)param_2[0xf] << 0x10;
      *(int4 *)(iVar1 + 0x2520) = (int4)param_2[0x10] | (int4)param_2[0x11] << 0x10;
      *(int4 *)(iVar1 + 0x2524) = (int4)param_2[0x12] | (int4)param_2[0x13] << 0x10;
      *(int4 *)(iVar1 + 0x2528) = (int4)param_2[0x14] | (int4)param_2[0x15] << 0x10;
      *(int4 *)(iVar1 + 0x252c) = (int4)param_2[0x16] | (int4)param_2[0x17] << 0x10;
      *(int4 *)(iVar1 + 0x2530) = (int4)param_2[0x18] | (int4)param_2[0x19] << 0x10;
      *(int4 *)(iVar1 + 0x2534) = (int4)param_2[0x1a] | (int4)param_2[0x1b] << 0x10;
      *(int4 *)(iVar1 + 0x2538) = (int4)param_2[0x1c] | (int4)param_2[0x1d] << 0x10;
      *(int4 *)(iVar1 + 0x253c) = (int4)param_2[0x1e] | (int4)param_2[0x1f] << 0x10;
      *(int4 *)(iVar1 + 0x2540) = (int4)param_2[0x20] | (int4)param_2[0x21] << 0x10;
      *(int4 *)(iVar1 + 0x2544) = (int4)param_2[0x22] | (int4)param_2[0x23] << 0x10;
      *(int4 *)(iVar1 + 0x2548) = (int4)param_2[0x24] | (int4)param_2[0x25] << 0x10;
      *(int4 *)(iVar1 + 0x254c) = (int4)param_2[0x26] | (int4)param_2[0x27] << 0x10;
      *(int4 *)(iVar1 + 0x2550) = (int4)param_2[0x28] | (int4)param_2[0x29] << 0x10;
      *(int4 *)(iVar1 + 0x2554) = (int4)param_2[0x2a] | (int4)param_2[0x2b] << 0x10;
      *(int4 *)(iVar1 + 0x2558) = (int4)param_2[0x2c] | (int4)param_2[0x2d] << 0x10;
      *(int4 *)(iVar1 + 0x255c) = (int4)param_2[0x2e] | (int4)param_2[0x2f] << 0x10;
      *(int4 *)(iVar1 + 0x2560) = (int4)param_2[0x30];
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dadd4e0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dadd4f0);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
