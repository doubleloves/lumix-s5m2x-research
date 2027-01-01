
xunknown8 F_10781B0(uint4 param_1)

{
  code *pcVar1;
  int8 iVar2;
  xunknown8 xVar3;
  
  param_1 = param_1 & 0xff;
  if (param_1 < 3) {
    if (param_1 == 2) {
      xVar3 = 0x50;
      iVar2 = iRam000000011daae250;
    }
    else {
      xVar3 = 0x28;
      iVar2 = iRam000000011daae250 + (uint8)param_1 * 0x28;
    }
    func_0x00011ca3625c(iVar2,0,xVar3);
    *(xunknown4 *)(iRam000000011daae268 + (uint8)param_1 * 0x2000 + 0x800) = 0;
    return 0;
  }
  if (((*(uint2 *)*pxRam000000011daae258 >> 3 & 1) != 0) &&
     (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
    (*pcVar1)(xRam000000011daae260);
  }
  return 0xb000001;
}
