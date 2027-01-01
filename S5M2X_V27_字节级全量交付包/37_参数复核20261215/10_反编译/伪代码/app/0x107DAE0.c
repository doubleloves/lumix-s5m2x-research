
xunknown8 F_107DAE0(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  bool bVar2;
  xunknown8 *pxVar3;
  code *pcVar4;
  
  pxVar3 = pxRam000000011dab3ca8;
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab3c90 >> 3 & 1) == 0) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      return 0xb000001;
    }
    (*pcVar4)(xRam000000011dab3c98);
    return 0xb000001;
  }
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if ((*(uint2 *)*pxRam000000011dab3c90 >> 3 & 1) == 0) {
      return 0xb000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 == (code *)0x0) {
      return 0xb000001;
    }
    (*pcVar4)(xRam000000011dab3ca0);
    return 0xb000001;
  }
  if (param_1 == 0) {
    bVar2 = false;
  }
  else {
    if (param_1 == 1) {
      pxRam000000011dab3ca8[4] = *(xunknown8 *)(param_2 + 4);
      goto code_r0x00011dab3b20;
    }
    bVar2 = true;
  }
  *pxRam000000011dab3ca8 = *(xunknown8 *)(param_2 + 4);
  if (bVar2) {
    pxVar3[4] = *(xunknown8 *)(param_2 + 4);
  }
code_r0x00011dab3b20:
  iVar1 = iRam000000011dab3cb0 + (uint8)param_1 * 0x2000;
  *(uint4 *)(iVar1 + 0x5c) = *param_2 & 3 | (param_2[1] & 3) << 4;
  *(uint4 *)(iVar1 + 0x84) = (uint4)*(uint2 *)(param_2 + 2);
  *(uint4 *)(iVar1 + 0x80) = *(uint2 *)(param_2 + 8) & 0x3fff;
  *(uint4 *)(iVar1 + 0x88) = *(uint2 *)(param_2 + 10) & 0x3fff;
  *(uint4 *)(iVar1 + 0xa0) =
       *(uint4 *)(iVar1 + 0xa0) & 0xffffe000 |
       *(uint4 *)(iVar1 + 0xa0) & 0xfc | 1 | (param_2[0xc] & 3) << 8 | (param_2[0xd] & 1) << 10 |
       (param_2[0xe] & 1) << 0xb | (param_2[0xf] & 1) << 0xc;
  *(uint4 *)(iVar1 + 0x148) = param_2[0x10] & 7;
  *(uint4 *)(iVar1 + 0x168) =
       param_2[0x11] & 1 | (param_2[0x12] & 0xf) << 8 | (param_2[0x13] & 0xf) << 0x10 | (param_2[0x14] & 7) << 0x18;
  *(uint4 *)(iVar1 + 0x16c) = param_2[0x15] & 0xf;
  return 0;
}
