
xunknown8 F_10A0680(uint8 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint1 uVar4;
  code *pcVar5;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dad6778 >> 3 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011dad6780);
    }
  }
  else {
    param_1 = param_1 & 0xff;
    if ((uint4)param_1 < 2) {
      iVar1 = iRam000000011dad6790 + param_1 * 0x80000;
      uVar4 = *param_2;
      uVar2 = *(uint4 *)(iVar1 + 0x110);
      uVar3 = *(uint4 *)(iRam000000011dad6798 + param_1 * 4);
      *(uint4 *)(iRam000000011dad6798 + param_1 * 4) = uVar3 & 0xfffffe00 | uVar3 & 0xff | (param_2[1] & 1) << 8;
      *(uint4 *)(iVar1 + 0x110) = uVar2 & 0xfffffffe | uVar4 & 1;
      *(uint4 *)(iVar1 + 0x118) = *(uint4 *)(iVar1 + 0x118) & 0xffffc000 | *(uint2 *)(param_2 + 2) & 0x3fff;
      *(uint4 *)(iVar1 + 0x11c) = (uint4)param_2[4] | (uint4)*(uint2 *)(param_2 + 6) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dad6778 >> 3 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011dad6788);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
