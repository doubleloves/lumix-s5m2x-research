
xunknown8 F_104F400(uint8 param_1,uint1 *param_2)

{
  uint4 uVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da854e8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011da854f0);
    }
  }
  else {
    param_1 = param_1 & 0xff;
    if ((uint4)param_1 < 3) {
      uVar1 = *param_2 & 1 | (param_2[1] & 1) << 1 | (param_2[2] & 1) << 2 | (param_2[3] & 1) << 3 |
              (param_2[4] & 1) << 4 | (param_2[5] & 1) << 5;
      *(uint4 *)(iRam000000011da85500 + param_1 * 0x1000 + 0x10) = uVar1;
      *(uint4 *)(iRam000000011da85508 + param_1 * 4) = uVar1;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da854e8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011da854f8);
      return 0x2000001;
    }
  }
  return 0x2000001;
}
