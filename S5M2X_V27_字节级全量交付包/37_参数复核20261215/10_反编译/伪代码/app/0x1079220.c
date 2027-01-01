
xunknown8 F_1079220(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint4 uVar2;
  uint1 uVar3;
  bool bVar4;
  xunknown8 *pxVar5;
  code *pcVar6;
  
  pxVar5 = pxRam000000011daaf358;
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011daaf340 >> 3 & 1) == 0) ||
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) {
      return 0xb000001;
    }
    (*pcVar6)(xRam000000011daaf348);
    return 0xb000001;
  }
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if ((*(uint2 *)*pxRam000000011daaf340 >> 3 & 1) == 0) {
      return 0xb000001;
    }
    pcVar6 = (code *)func_0x00011ca368dc();
    if (pcVar6 == (code *)0x0) {
      return 0xb000001;
    }
    (*pcVar6)(xRam000000011daaf350);
    return 0xb000001;
  }
  if (param_1 == 0) {
    bVar4 = false;
  }
  else {
    if (param_1 == 1) {
      pxRam000000011daaf358[5] = *(xunknown8 *)(param_2 + 2);
      goto code_r0x00011daaf260;
    }
    bVar4 = true;
  }
  *pxRam000000011daaf358 = *(xunknown8 *)(param_2 + 2);
  if (bVar4) {
    pxVar5[5] = *(xunknown8 *)(param_2 + 2);
  }
code_r0x00011daaf260:
  iVar1 = iRam000000011daaf360 + (uint8)param_1 * 0x2000;
  uVar3 = *param_2;
  uVar2 = *(uint4 *)(iVar1 + 0x8d4);
  *(uint4 *)(iVar1 + 0x8d4) = uVar2 & 0xfffffffc | uVar3 & 3;
  *(uint4 *)(iVar1 + 0x880) = (uint4)*(uint2 *)(param_2 + 6);
  *(uint4 *)(iVar1 + 0x888) = (uint4)*(uint2 *)(param_2 + 8);
  *(uint4 *)(iVar1 + 0x8d4) = uVar2 & 0x7ffffffc | uVar3 & 3 | (uint4)param_2[10] << 0x1f;
  return 0;
}
