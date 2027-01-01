
xunknown8 F_1079370(uint4 param_1,xunknown4 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (xunknown4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011daaf438 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaf440);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011daaf450 + (uint8)(param_1 & 0xff) * 0x2000;
      *(xunknown4 *)(iVar1 + 0x9d8) = *param_2;
      *(uint4 *)(iVar1 + 0x9dc) = (uint4)*(uint2 *)(param_2 + 1);
      *(xunknown4 *)(iVar1 + 0x9e0) = param_2[2];
      *(uint4 *)(iVar1 + 0x9e4) = (uint4)*(uint2 *)(param_2 + 3);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daaf438 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaf448);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
