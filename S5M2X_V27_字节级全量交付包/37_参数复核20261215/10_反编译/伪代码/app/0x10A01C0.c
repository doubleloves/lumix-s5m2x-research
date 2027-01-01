
xunknown8 F_10A01C0(uint4 param_1,uint4 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  int8 iVar3;
  uint4 auStack_18 [6];
  
  iVar1 = iRam000000011dad6308;
  if (param_2 == (uint4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dad62f0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dad62f8);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      auStack_18[0] = *param_2 & 0x1ffff;
      auStack_18[1] = param_2[2] & 0x1ffff;
      auStack_18[2] = param_2[4] & 0x1ffff;
      auStack_18[3] = param_2[1] & 0x1ffff;
      auStack_18[4] = param_2[3] & 0x1ffff;
      iVar3 = 0;
      auStack_18[5] = param_2[5] & 0x1ffff;
      do {
        *(uint4 *)(iVar1 + ((uint8)(param_1 & 0xff) * 0x20000 + (int8)(int4)iVar3 + 0x18) * 4) = auStack_18[iVar3];
        iVar3 = iVar3 + 1;
      } while (iVar3 != 6);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dad62f0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dad6300);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
