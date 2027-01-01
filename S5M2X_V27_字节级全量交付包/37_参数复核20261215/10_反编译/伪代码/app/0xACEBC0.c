
xunknown8 F_ACEBC0(uint8 param_1,xunknown2 *param_2)

{
  int4 iVar1;
  code *pcVar2;
  xunknown2 xStack_8;
  xunknown2 xStack_6;
  xunknown2 xStack_4;
  xunknown2 xStack_2;
  
  if ((uint4)param_1 < 4) {
    xStack_8 = *param_2;
    xStack_6 = param_2[1];
    xStack_4 = param_2[2];
    xStack_2 = param_2[3];
    iVar1 = func_0x00011dad23d0(param_1,&xStack_8);
    if (iVar1 == 0) {
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011d504c98 >> 2 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d504cb0,0xa86,xRam000000011d504ca0,iVar1);
    }
  }
  else if (((*(uint2 *)*pxRam000000011d504c98 >> 2 & 1) != 0) &&
          (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d504ca8,0xa7a,xRam000000011d504ca0,param_1 & 0xffffffff);
    return 2;
  }
  return 2;
}
