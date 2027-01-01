
xunknown8 F_1067410(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  int8 iVar2;
  uint1 uVar3;
  uint4 uVar4;
  xunknown8 xVar5;
  
  if (param_2 != (uint1 *)0x0 && param_1 < 3) {
    uVar4 = func_0x00011da9c0c0();
    if (uVar4 != 4) {
      if (uVar4 < 5) {
        if (uVar4 != 1) {
          if (uVar4 != 2) {
            return 0x6000001;
          }
          if (7 < (uint4)((uint8)*param_2 & 0x1f)) {
            return 0x6000001;
          }
          if ((1L << ((uint8)*param_2 & 0x1f) & 0x9fU) == 0) {
            return 0x6000001;
          }
          goto code_r0x00011da9d488;
        }
      }
      else if (((uVar4 != 0x20) && (uVar4 != 0x40)) && (uVar4 != 0x10)) {
        return 0x6000001;
      }
    }
    if (((uint4)((uint8)*param_2 & 0x1f) < 8) && ((1L << ((uint8)*param_2 & 0x1f) & 0x99U) != 0)) {
code_r0x00011da9d488:
      iVar1 = iRam000000011da9d578 + (uint8)param_1 * 4;
      xVar5 = func_0x00011ca363ac(iVar1);
      iVar2 = iRam000000011da9d580 + (uint8)param_1 * 0x4000;
      *(uint4 *)(iVar2 + 0x280) = *param_2 & 0x1f | (param_2[1] & 3) << 8 | (param_2[1] >> 4 & 3) << 0xc;
      uVar3 = param_2[5];
      *(uint4 *)(iVar2 + 0x284) =
           (uint4)(param_2[4] >> 4) << 4 | (uVar3 & 7) << 8 | (uVar3 >> 4 & 3) << 0xc | (uint4)(uVar3 >> 6) << 0xe |
           (param_2[6] & 0xf) << 0x10;
      func_0x00011ca379dc(iVar1);
      func_0x00011ca368cc(xVar5);
      return 0;
    }
  }
  return 0x6000001;
}
