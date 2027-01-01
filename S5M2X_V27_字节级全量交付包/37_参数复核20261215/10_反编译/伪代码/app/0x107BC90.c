
xunknown8 F_107BC90(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  bool bVar2;
  xunknown8 *pxVar3;
  code *pcVar4;
  
  pxVar3 = pxRam000000011dab1dd8;
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab1dc0 >> 3 & 1) == 0) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      return 0xb000001;
    }
    (*pcVar4)(xRam000000011dab1dc8);
    return 0xb000001;
  }
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if ((*(uint2 *)*pxRam000000011dab1dc0 >> 3 & 1) == 0) {
      return 0xb000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 == (code *)0x0) {
      return 0xb000001;
    }
    (*pcVar4)(xRam000000011dab1dd0);
    return 0xb000001;
  }
  if (param_1 == 0) {
    bVar2 = false;
  }
  else {
    if (param_1 == 1) {
      pxRam000000011dab1dd8[4] = *(xunknown8 *)(param_2 + 1);
      goto code_r0x00011dab1cd0;
    }
    bVar2 = true;
  }
  *pxRam000000011dab1dd8 = *(xunknown8 *)(param_2 + 1);
  if (bVar2) {
    pxVar3[4] = *(xunknown8 *)(param_2 + 1);
  }
code_r0x00011dab1cd0:
  iVar1 = iRam000000011dab1de0 + (uint8)param_1 * 0x2000;
  *(uint4 *)(iVar1 + 0x484) = (uint4)*param_2;
  *(uint4 *)(iVar1 + 0x480) = param_2[3] & 0xfff;
  *(uint4 *)(iVar1 + 0x488) = param_2[4] & 0x7ff;
  *(uint4 *)(iVar1 + 0x4ac) = *(uint4 *)(iVar1 + 0x4ac) | 1;
  return 0;
}
