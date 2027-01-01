
xunknown8 F_1078B40(uint4 param_1,xunknown4 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (xunknown4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011daaebf8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaec00);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011daaec10 + (uint8)(param_1 & 0xff) * 0x2000;
      *(xunknown4 *)(iVar1 + 0x8dc) = *param_2;
      *(int4 *)(iVar1 + 0xbe4) = (int4)*(int2 *)(param_2 + 1);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daaebf8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaec08);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
