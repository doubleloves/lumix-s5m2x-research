
xunknown8 F_18C4A0(int2 param_1,int2 param_2,int4 param_3,uint4 param_4,uint4 param_5,uint4 param_6,uint4 param_7)

{
  uint1 uVar1;
  uint2 uVar2;
  int2 *piVar3;
  int4 iVar4;
  uint4 uVar5;
  uint4 uVar6;
  uint4 uVar7;
  int8 iVar8;
  int2 *piVar9;
  uint2 *puVar10;
  int4 *piVar11;
  xunknown8 xVar12;
  int8 iVar13;
  
  param_4 = param_4 & 0xffff;
  param_5 = param_5 & 0xffff;
  param_6 = param_6 & 0xffff;
  param_7 = param_7 & 0xffff;
  iVar8 = func_0x00011eea3360();
  if ((*(char *)(iVar8 + 2) != '\0') ||
     (iVar4 = func_0x00011ef4aad0(), puVar10 = puRam000000011ef42728, piVar3 = piRam000000011ef42720, iVar4 == 1)) {
    return 0;
  }
  iVar4 = 0;
  piVar9 = piRam000000011ef42720;
  while ((*piVar9 != -1 && ((param_1 != *piVar9 || (piVar9[1] != param_2))))) {
    iVar4 = iVar4 + 1;
    piVar9 = piVar9 + 0x12a;
    if (iVar4 == 0x1e) {
      xVar12 = 0x7c;
code_r0x00011ef426c4:
      func_0x00011d3c1440(0,xRam000000011ef42730,xVar12);
      return 0;
    }
  }
  uVar7 = param_4;
  if (param_4 <= param_6) {
    uVar7 = param_6;
    param_6 = param_4;
  }
  uVar6 = param_5;
  if (param_5 <= param_7) {
    uVar6 = param_7;
    param_7 = param_5;
  }
  if (param_6 <= *puRam000000011ef42728) {
    param_6 = 0;
  }
  uVar5 = func_0x00011eef9d20();
  uVar2 = *puVar10;
  if ((int4)((uVar5 & 0xffff) - (uint4)uVar2) <= (int4)uVar7) {
    uVar7 = func_0x00011eef9d20();
    uVar7 = uVar7 & 0xffff;
    uVar2 = *puVar10;
  }
  if (param_7 <= uVar2) {
    param_7 = 0;
  }
  uVar5 = func_0x00011eef9d60();
  if ((int4)((uVar5 & 0xffff) - (uint4)*puRam000000011ef42728) <= (int4)uVar6) {
    uVar6 = func_0x00011eef9d60();
    uVar6 = uVar6 & 0xffff;
  }
  piVar9 = piRam000000011ef42720;
  iVar8 = (int8)iVar4;
  uVar1 = *(uint1 *)(piRam000000011ef42720 + iVar8 * 0x12a + 2);
  if (uVar1 != 0) {
    iVar13 = (int8)iVar4;
    puVar10 = (uint2 *)(piRam000000011ef42720 + iVar13 * 0x12a + 3);
    piVar11 = (int4 *)(piRam000000011ef42720 + iVar13 * 0x12a + 200);
    do {
      if ((((*puVar10 == param_6) && (puVar10[1] == param_7)) && (puVar10[2] == uVar7)) &&
         ((puVar10[3] == uVar6 && (param_3 == *piVar11)))) {
        return 1;
      }
      puVar10 = puVar10 + 4;
      piVar11 = piVar11 + 1;
    } while ((uint2 *)(piVar3 + (uint8)(uint1)(uVar1 - 1) * 4 + iVar13 * 0x12a + 7) != puVar10);
    if (0x30 < uVar1) {
      xVar12 = 0xa2;
      goto code_r0x00011ef426c4;
    }
  }
  piRam000000011ef42720[iVar8 * 0x12a] = param_1;
  piVar9[iVar8 * 0x12a + 1] = param_2;
  iVar13 = (int8)(int4)(uint4)uVar1;
  piVar9[iVar13 * 4 + iVar8 * 0x12a + 3] = (int2)param_6;
  piVar9[iVar13 * 4 + iVar8 * 0x12a + 4] = (int2)param_7;
  piVar9[iVar13 * 4 + iVar8 * 0x12a + 5] = (int2)uVar7;
  piVar9[iVar13 * 4 + iVar8 * 0x12a + 6] = (int2)uVar6;
  *(int4 *)(piVar9 + (iVar13 + iVar8 * 0x95 + 100) * 2) = param_3;
  *(uint1 *)(piVar9 + iVar8 * 0x12a + 2) = uVar1 + 1;
  return 1;
}
