
xunknown8 F_A2CFF0(int2 param_1,char param_2)

{
  uint4 uVar1;
  int4 iVar2;
  code *pcVar3;
  int8 iVar4;
  
  iVar2 = (int4)param_1;
  uVar1 = *puRam000000011d463198;
  if (param_2 == '\x01') {
    iVar4 = iRam000000011d4631a0 + (int8)iVar2 * 0x2d0;
    if (*(int4 *)(iVar4 + 0x7c) != 2) {
      if ((((uVar1 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4631a8 >> 2 & 1) != 0)) &&
         (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
        (*pcVar3)(xRam000000011d4631c8,0x66d,xRam000000011d4631c0,xRam000000011d4631b8,0x66d,xRam000000011d4631b0,
                  (int8)*(int2 *)(iVar4 + 4),*(xunknown4 *)(iVar4 + 0x7c));
      }
      return 4;
    }
    if ((((uVar1 >> 2 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4631a8 >> 3 & 1) == 0)) ||
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 == (code *)0x0)) {
      func_0x00011d40ba20(iVar2,3);
      return 0;
    }
  }
  else {
    if ((uVar1 >> 2 & 1) == 0) {
      return 0;
    }
    if ((*(uint2 *)*pxRam000000011d4631a8 >> 3 & 1) == 0) {
      return 0;
    }
    pcVar3 = (code *)func_0x00011ca368dc();
    if (pcVar3 == (code *)0x0) {
      return 0;
    }
  }
  (*pcVar3)(xRam000000011d4631d0,xRam000000011d4631b8,0x675,xRam000000011d4631b0,
            (int8)*(int2 *)(iRam000000011d4631a0 + (int8)iVar2 * 0x2d0 + 4),param_2);
  if (param_2 == '\x01') {
    func_0x00011d40ba20(iVar2,3);
    return 0;
  }
  return 0;
}
