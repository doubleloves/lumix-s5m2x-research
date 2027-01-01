
xunknown8 F_A9FD50(uint8 param_1,uint1 param_2,uint4 param_3,char param_4,uint8 *param_5)

{
  uint4 uVar1;
  uint4 uVar2;
  code *pcVar3;
  
  uVar1 = (uint4)param_2;
  if (0x40 < uVar1) {
    if ((((*puRam000000011d4d5e18 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4d5e20 >> 2 & 1) != 0)) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011d4d5e40,0x1e78,xRam000000011d4d5e38,xRam000000011d4d5e30,0x1e78,xRam000000011d4d5e28,
                uVar1);
    }
    return 2;
  }
  if ((param_2 != 0) && (param_4 != '\0')) {
    uVar2 = 0;
    if (param_2 != 0) {
      uVar2 = (param_3 & 0xffff) / uVar1;
    }
    uVar2 = (param_3 & 0xffff) - uVar2 * uVar1;
    if (uVar2 != 0) {
      param_1 = (param_1 >> ((uint8)(0x40 - uVar2) & 0x3f)) << ((uint8)(0x40 - uVar1) & 0x3f) |
                param_1 << ((uint8)uVar2 & 0x3f);
    }
  }
  *param_5 = param_1;
  return 0;
}
