
xunknown8 F_1078E20(uint4 param_1,int8 param_2)

{
  int8 iVar1;
  uint4 uVar2;
  code *pcVar3;
  
  if (param_2 == 0) {
    if (((*(uint2 *)*pxRam000000011daaeef8 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011daaef00);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011daaef10 + (uint8)(param_1 & 0xff) * 0x2000;
      uVar2 = *(uint4 *)(iVar1 + 0x8d4);
      *(uint4 *)(iVar1 + 0x8d4) =
           uVar2 & 0x7fff8000 |
           uVar2 & 0x3fc | 1 | (*(uint1 *)(param_2 + 0xc) & 3) << 10 | (*(uint1 *)(param_2 + 0xd) & 1) << 0xc |
           (*(uint1 *)(param_2 + 0xe) & 1) << 0xd | (*(uint1 *)(param_2 + 0xf) & 1) << 0xe;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daaeef8 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011daaef08);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
