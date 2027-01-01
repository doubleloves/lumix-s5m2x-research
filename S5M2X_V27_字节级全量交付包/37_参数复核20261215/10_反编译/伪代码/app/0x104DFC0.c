
xunknown8 F_104DFC0(uint8 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  int8 iVar4;
  code *pcVar5;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da84100 >> 3 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011da84108);
    }
  }
  else {
    param_1 = param_1 & 0xff;
    if ((uint4)param_1 < 3) {
      iVar1 = iRam000000011da84118 + param_1 * 0x1000;
      *(xunknown4 *)(iVar1 + 0xa44) = 0x331f3;
      iVar4 = iRam000000011da84120;
      uVar2 = *param_2 & 1 | (param_2[1] & 1) << 1 | (param_2[2] & 1) << 4 | (param_2[3] & 1) << 5 |
              (param_2[4] & 1) << 6 | (param_2[5] & 1) << 7 | (param_2[6] & 1) << 8 | (param_2[7] & 1) << 0xc |
              (param_2[8] & 1) << 0xd | (param_2[9] & 1) << 0x10 | (param_2[10] & 1) << 0x11;
      uVar3 = param_2[0xb] & 1 | (param_2[0xc] & 1) << 4;
      *(uint4 *)(iVar1 + 0xa40) = uVar2;
      *(uint4 *)(iVar1 + 0x804) = uVar3;
      *(uint4 *)(iVar4 + param_1 * 4) = uVar2;
      *(uint4 *)(iRam000000011da84128 + param_1 * 4) = uVar3;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da84100 >> 3 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011da84110);
      return 0x2000001;
    }
  }
  return 0x2000001;
}
