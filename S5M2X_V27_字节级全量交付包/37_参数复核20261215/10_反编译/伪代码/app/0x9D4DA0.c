
xunknown8 F_9D4DA0(int2 param_1,int8 param_2,uint1 param_3)

{
  int2 iVar1;
  char *pcVar2;
  int8 iVar3;
  int4 iVar4;
  int4 iVar5;
  int8 iVar6;
  uint8 uVar7;
  int4 *piVar8;
  int4 *extraout_x8;
  int2 *extraout_x9;
  int2 *piVar9;
  int2 iVar10;
  uint8 uVar11;
  uint8 extraout_x10;
  int8 extraout_x11;
  int8 extraout_x12;
  uint8 uVar12;
  uint8 extraout_x13;
  int4 iVar13;
  xunknown8 xVar14;
  xunknown8 extraout_x14;
  int8 extraout_x15;
  int2 *extraout_x18;
  int2 *piVar15;
  int2 iVar16;
  
  uVar12 = (uint8)(uint4)param_3;
  if (param_3 == 0) {
    return 1;
  }
  iVar4 = 0;
  iVar6 = (int8)(int4)param_1 * 0x2d0;
  do {
    iVar3 = param_2 + (int8)iVar4 * 0x30;
    pcVar2 = (char *)(iVar3 + 4);
    do {
      if (*pcVar2 == -1) {
        *pcVar2 = (char)*(xunknown4 *)(iRam000000011d40af78 + iVar6 + 8);
      }
      if (*(int2 *)(pcVar2 + 2) == 0xff) {
        *(int2 *)(pcVar2 + 2) = (int2)*(xunknown4 *)(iRam000000011d40af78 + iVar6 + 8);
      }
      pcVar2 = pcVar2 + 8;
    } while ((char *)(iVar3 + 0x34) != pcVar2);
    iVar4 = (int4)(int2)((int2)iVar4 + 1);
  } while (iVar4 < (int4)(uint4)param_3);
  uVar11 = 0;
  piVar9 = (int2 *)((int8)(int4)param_1 * 0x2d0 + 0x16 + iRam000000011d40af78);
  do {
    piVar8 = (int4 *)(param_2 + (int8)(int4)uVar11 * 0x30);
    uVar7 = 1;
    xVar14 = 0;
    iVar16 = 0;
    iVar4 = *piVar8;
    piVar15 = piVar9;
    if (*piVar9 == -1) goto code_r0x00011d40aed8;
    while( true ) {
      iVar1 = func_0x00011d3fce30();
      iVar10 = (int2)extraout_x10;
      iVar13 = (int4)extraout_x14;
      piVar8 = extraout_x8;
      piVar9 = extraout_x9;
      uVar11 = extraout_x10;
      param_2 = extraout_x12;
      uVar12 = extraout_x13;
      xVar14 = extraout_x14;
      piVar15 = extraout_x18;
      if (iVar1 == -1) goto code_r0x00011d40aed8;
      iVar6 = *(int8 *)(extraout_x11 + 0xf78);
      iVar3 = iVar1 * extraout_x15;
      if (iVar4 == 0) break;
      iVar5 = (int4)uVar7;
      if (*(int4 *)(iVar6 + iVar3) != iVar4) goto joined_r0x00011d40aeb4;
      if ((char)extraout_x8[1] != *(char *)(iVar6 + iVar3 + 8)) goto joined_r0x00011d40aeb4;
      if (*(int2 *)(iVar6 + ((int8)*(int2 *)((int8)extraout_x8 + 6) + (int8)iVar1 * 0x168) * 2 + 0xe) !=
          *(int2 *)(iVar6 + (int8)param_1 * 0x2d0 + 4)) goto joined_r0x00011d40aeb4;
      if (iVar5 == 6) {
        return 0;
      }
      xVar14 = 1;
      while( true ) {
        piVar9 = piVar9 + 1;
        piVar8 = piVar8 + 2;
        uVar7 = (uint8)((int4)uVar7 + 1U & 0xffff);
        iVar4 = *piVar8;
        if (*piVar9 != -1) break;
code_r0x00011d40aed8:
        iVar10 = (int2)uVar11;
        iVar13 = (int4)xVar14;
        iVar1 = iVar16 + 1;
        if (iVar4 != 0) {
          iVar1 = iVar16;
        }
        iVar5 = (int4)uVar7;
        iVar16 = iVar1;
joined_r0x00011d40aeb4:
        if (iVar5 == 6) {
          if (iVar13 != 0 || iVar16 == 6) {
            return 0;
          }
          goto code_r0x00011d40aefc;
        }
      }
    }
code_r0x00011d40aefc:
    uVar11 = (uint8)(uint4)(int4)(int2)(iVar10 + 1);
    piVar9 = piVar15;
    if ((int4)uVar12 <= (int4)(int2)(iVar10 + 1)) {
      return 1;
    }
  } while( true );
}
