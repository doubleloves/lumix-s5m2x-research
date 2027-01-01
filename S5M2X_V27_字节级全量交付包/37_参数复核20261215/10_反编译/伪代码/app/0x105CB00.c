
xunknown8 F_105CB00(uint8 param_1,xunknown4 *param_2)

{
  int8 iVar1;
  int4 iVar2;
  code *pcVar3;
  
  if (param_2 == (xunknown4 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da92bd8 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011da92be0);
    }
  }
  else {
    iVar2 = func_0x00011da8d050();
    if (iVar2 == 0) {
      iVar1 = iRam000000011da92bf8 + (param_1 & 0xffffffff) * 0x4000;
      *(xunknown4 *)(iVar1 + 0x200) = *param_2;
      *(xunknown4 *)(iVar1 + 0x204) = param_2[1];
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da92bd8 >> 2 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011da92bf0,0xf93,xRam000000011da92be8);
      return 0x6000001;
    }
  }
  return 0x6000001;
}
