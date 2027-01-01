
xunknown8 F_AF3510(uint4 param_1,uint4 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  iVar1 = iRam000000011d529608;
  if (param_1 < 0x20) {
    if (param_2 != (uint4 *)0x0) {
      *param_2 = 0;
      *param_2 = (1 << (uint8)(param_1 & 0x1f) & *(uint4 *)(iVar1 + 0x3ff018)) >> (uint8)(param_1 & 0x1f) & 1;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011d5295e0 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d529600);
    }
  }
  else if (((*(uint2 *)*pxRam000000011d5295e0 >> 2 & 1) != 0) &&
          (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d5295f8,0x4a,xRam000000011d5295f0,xRam000000011d5295e8);
  }
  return 0x20001;
}
