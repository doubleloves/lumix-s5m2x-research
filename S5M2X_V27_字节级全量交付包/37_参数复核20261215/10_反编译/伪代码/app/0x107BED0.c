
xunknown8 F_107BED0(uint4 param_1,uint8 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint8 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab1fb8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab1fc0);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dab1fd0 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint8 *)(iVar1 + 0x470) = *param_2 & 0xfffffffff;
      *(uint4 *)(iVar1 + 0x498) = (uint4)(uint2)param_2[1];
      *(uint8 *)(iVar1 + 0x478) = param_2[2] & 0xfffffffff;
      *(uint4 *)(iVar1 + 0x4a0) = (uint4)(uint2)param_2[3];
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab1fb8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab1fc8);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
