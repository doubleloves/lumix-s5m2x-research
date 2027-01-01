
xunknown8 F_105E0B0(uint8 param_1,xunknown4 *param_2)

{
  int4 iVar1;
  code *pcVar2;
  
  if (param_2 == (xunknown4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da94190 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011da941a0,xRam000000011da94198);
    }
  }
  else {
    iVar1 = func_0x00011da8d330(param_2);
    if (iVar1 == 0) {
      *(xunknown4 *)(iRam000000011da941b8 + (param_1 & 0xffffffff) * 0x4000 + 0x800) = *param_2;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da94190 >> 2 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011da941b0,0x12c4,xRam000000011da941a8);
      return 0x6000001;
    }
  }
  return 0x6000001;
}
