
xunknown8 F_107B4D0(uint4 param_1)

{
  code *pcVar1;
  int8 iVar2;
  xunknown8 xVar3;
  
  param_1 = param_1 & 0xff;
  if (param_1 < 3) {
    if (param_1 == 2) {
      xVar3 = 0x40;
      iVar2 = iRam000000011dab1578;
    }
    else {
      xVar3 = 0x20;
      iVar2 = iRam000000011dab1578 + (uint8)param_1 * 0x20;
    }
    func_0x00011ca3625c(iVar2,0,xVar3);
    iVar2 = iRam000000011dab1590 + (uint8)param_1 * 0x2000;
    *(xunknown4 *)(iVar2 + 0x400) = 0;
    *(xunknown4 *)(iVar2 + 0x404) = 1;
    return 0;
  }
  if (((*(uint2 *)*pxRam000000011dab1580 >> 3 & 1) != 0) &&
     (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
    (*pcVar1)(xRam000000011dab1588);
  }
  return 0xb000001;
}
