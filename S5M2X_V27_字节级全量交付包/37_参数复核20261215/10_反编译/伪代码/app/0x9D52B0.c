
uint8 F_9D52B0(int2 param_1)

{
  uint4 uVar1;
  int2 iVar2;
  code *pcVar3;
  int2 *piVar4;
  int8 iVar5;
  int2 *piVar6;
  uint8 uVar7;
  uint8 extraout_x8;
  
  iVar5 = (int8)(int4)param_1 * 0x2d0;
  piVar4 = (int2 *)(iVar5 + 0xe + iRam000000011d40b438);
  piVar6 = (int2 *)(iRam000000011d40b438 + 0x16 + iVar5);
  uVar7 = 0xffffffff;
  do {
    if (*piVar4 != -1) {
      iVar2 = func_0x00011d3fce30();
      iVar5 = iRam000000011d40b438;
      if (iVar2 == -1) {
        if ((((*puRam000000011d40b440 & 1) == 0) || ((*(uint2 *)*pxRam000000011d40b448 >> 2 & 1) == 0)) ||
           (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 == (code *)0x0)) {
code_r0x00011d40b42c:
          uVar7 = 0xffffffff;
        }
        else {
          (*pcVar3)(xRam000000011d40b468,0x1d34,xRam000000011d40b460,xRam000000011d40b458,0x1d34,xRam000000011d40b450,
                    (int8)*(int2 *)(iRam000000011d40b438 + (int8)(int4)param_1 * 0x2d0 + 4));
          uVar7 = 0xffffffff;
        }
        break;
      }
      uVar1 = *(uint4 *)(iRam000000011d40b438 + (int8)iVar2 * 0x2d0 + 0x130);
      if ((uint4)extraout_x8 == 0xffffffff) {
        uVar7 = (uint8)uVar1;
      }
      else {
        uVar7 = extraout_x8;
        if (uVar1 != (uint4)extraout_x8) {
          if ((((*puRam000000011d40b440 & 1) == 0) || ((*(uint2 *)*pxRam000000011d40b448 >> 2 & 1) == 0)) ||
             (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 == (code *)0x0)) goto code_r0x00011d40b42c;
          (*pcVar3)(xRam000000011d40b470,0x1d39,xRam000000011d40b460,xRam000000011d40b458,0x1d39,xRam000000011d40b450,
                    (int8)*(int2 *)(iVar5 + (int8)param_1 * 0x2d0 + 4));
          uVar7 = 0xffffffff;
          break;
        }
      }
    }
    piVar4 = piVar4 + 1;
  } while (piVar4 != piVar6);
  return uVar7 & 0xffffffff;
}
