
xunknown8 F_105D2F0(uint8 param_1,xunknown4 *param_2)

{
  int8 iVar1;
  int4 iVar2;
  code *pcVar3;
  
  if (param_2 == (xunknown4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da933e8 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011da933f8,xRam000000011da933f0);
    }
  }
  else {
    iVar2 = func_0x00011da8d490(*param_2,param_2[1],param_2[2],param_2[3]);
    if (iVar2 == 0) {
      iVar1 = iRam000000011da93410 + (param_1 & 0xffffffff) * 0x4000;
      *(xunknown4 *)(iVar1 + 0x400) = *param_2;
      *(xunknown4 *)(iVar1 + 0x404) = param_2[1];
      *(xunknown4 *)(iVar1 + 0x408) = param_2[2];
      *(xunknown4 *)(iVar1 + 0x40c) = param_2[3];
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da933e8 >> 2 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011da93408,0x10dc,xRam000000011da93400);
      return 0x6000001;
    }
  }
  return 0x6000001;
}
