
xunknown8 F_9D4C10(int2 param_1,int8 param_2,uint1 param_3)

{
  uint4 uVar1;
  int2 iVar2;
  char *pcVar3;
  int8 iVar4;
  uint8 uVar5;
  int8 iVar6;
  int4 *piVar7;
  int2 *piVar8;
  int4 extraout_w8;
  int4 iVar9;
  int2 iVar10;
  uint8 extraout_x9;
  uint8 uVar11;
  uint8 extraout_x10;
  int4 *extraout_x11;
  int4 *piVar12;
  int8 extraout_x12;
  int8 extraout_x13;
  int8 extraout_x14;
  int2 *extraout_x15;
  int2 *piVar13;
  int8 extraout_x18;
  
  uVar11 = (uint8)(uint4)param_3;
  if (param_3 == 0) {
    return 1;
  }
  uVar5 = 0;
  iVar6 = (int8)(int4)param_1 * 0x2d0;
  do {
    iVar4 = param_2 + (-(uVar5 >> 0x1f) & 0xffffffe000000000 | uVar5 << 5);
    pcVar3 = (char *)(iVar4 + 4);
    do {
      if (*pcVar3 == -1) {
        *pcVar3 = (char)*(xunknown4 *)(iRam000000011d40ad98 + iVar6 + 8);
      }
      if (*(int2 *)(pcVar3 + 2) == 0xff) {
        *(int2 *)(pcVar3 + 2) = (int2)*(xunknown4 *)(iRam000000011d40ad98 + iVar6 + 8);
      }
      pcVar3 = pcVar3 + 8;
    } while ((char *)(iVar4 + 0x24) != pcVar3);
    uVar1 = (uint4)(int2)((int2)uVar5 + 1);
    uVar5 = (uint8)uVar1;
  } while ((int4)uVar1 < (int4)(uint4)param_3);
  uVar5 = 0;
  piVar8 = (int2 *)((int8)(int4)param_1 * 0x2d0 + 0xe + iRam000000011d40ad98);
code_r0x00011d40ad10:
  piVar7 = (int4 *)(param_2 + (-(uVar5 >> 0x1f) & 0xffffffe000000000 | uVar5 << 5));
  piVar12 = piVar7 + 8;
  piVar13 = piVar8;
  do {
    iVar9 = *piVar7;
    if (*piVar8 == -1) {
code_r0x00011d40ad30:
      iVar10 = (int2)uVar5;
      if (iVar9 != 0) break;
    }
    else {
      iVar2 = func_0x00011d3fce30();
      iVar10 = (int2)extraout_x9;
      uVar5 = extraout_x9;
      uVar11 = extraout_x10;
      piVar12 = extraout_x11;
      param_2 = extraout_x14;
      piVar13 = extraout_x15;
      iVar9 = extraout_w8;
      if (iVar2 == -1) goto code_r0x00011d40ad30;
      iVar6 = *(int8 *)(extraout_x12 + 0xd98);
      iVar4 = iVar2 * extraout_x18;
      if (((extraout_w8 == 0) || (*(int4 *)(iVar6 + iVar4) != extraout_w8)) ||
         ((char)piVar7[1] != *(char *)(iVar6 + iVar4 + 8))) break;
      if (*(int2 *)(iVar6 + extraout_x13 + 4) !=
          *(int2 *)(iVar6 + ((int8)*(int2 *)((int8)piVar7 + 6) + (int8)iVar2 * 0x168) * 2 + 0x16)) {
        uVar5 = (uint8)(uint4)(int4)(int2)(iVar10 + 1);
        piVar8 = extraout_x15;
        if ((int4)extraout_x10 <= (int4)(int2)(iVar10 + 1)) {
          return 1;
        }
        goto code_r0x00011d40ad10;
      }
    }
    piVar8 = piVar8 + 1;
    piVar7 = piVar7 + 2;
    if (piVar12 == piVar7) {
      return 0;
    }
  } while( true );
  uVar5 = (uint8)(uint4)(int4)(int2)(iVar10 + 1);
  piVar8 = piVar13;
  if ((int4)uVar11 <= (int4)(int2)(iVar10 + 1)) {
    return 1;
  }
  goto code_r0x00011d40ad10;
}
