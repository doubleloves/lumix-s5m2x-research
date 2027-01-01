
void F_99BB70(uint1 *param_1,uint1 *param_2,uint4 param_3,int8 param_4,int8 param_5)

{
  uint4 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  int4 iVar4;
  uint1 uVar5;
  int4 iVar6;
  int4 *piVar7;
  uint4 *puVar8;
  uint4 uVar9;
  uint4 *puVar10;
  int4 *piVar11;
  int4 iVar12;
  int8 iVar13;
  int4 *piVar14;
  uint1 *puVar15;
  uint1 *puVar16;
  uint4 *puVar17;
  uint2 *puVar18;
  int8 iVar19;
  uint4 uVar20;
  uint8 uVar21;
  uint8 uVar22;
  int8 iVar23;
  uint4 auStack_188 [49];
  int4 aiStack_c4 [49];
  
  if (param_4 == 0 || param_5 == 0) {
    func_0x00011ca370a4(param_1,param_2,0xd0);
    return;
  }
  uVar5 = *param_2;
  uVar21 = (uint8)uVar5;
  *param_1 = uVar5;
  param_1[1] = 0xe;
  param_1[2] = 10;
  *(xunknown2 *)(param_1 + 4) = *(xunknown2 *)(param_2 + 4);
  *(xunknown2 *)(param_1 + 6) = *(xunknown2 *)(param_2 + 6);
  *(xunknown2 *)(param_1 + 8) = *(xunknown2 *)(param_2 + 8);
  *(xunknown2 *)(param_1 + 10) = *(xunknown2 *)(param_2 + 10);
  uVar20 = (uint4)uVar5;
  if (uVar5 != 0) {
    param_3 = param_3 & 0xffff;
    uVar22 = (uint8)(uVar20 - 1);
    puVar8 = auStack_188 + 1;
    puVar17 = auStack_188;
    puVar18 = (uint2 *)(param_2 + 0x6e);
    while( true ) {
      puVar10 = puVar8;
      *puVar17 = (uint4)*puVar18 << 4;
      if (puVar10 == auStack_188 + 1 + uVar22) break;
      puVar8 = puVar10 + 1;
      puVar17 = puVar10;
      puVar18 = puVar18 + 1;
    }
    iVar23 = (uVar22 + 1) * 4;
    iVar19 = 0;
    uVar9 = 1;
    do {
      while ((int4)uVar9 < (int4)param_3) {
        iVar13 = (int8)(int4)uVar9 * 4;
        uVar2 = *(uint4 *)((int8)auStack_188 + iVar19);
        uVar1 = *(uint4 *)(param_4 + (int8)(int4)uVar9 * 4);
        while (uVar1 < uVar2) {
          if (uVar9 == param_3 - 1) {
            iVar12 = *(int4 *)(param_4 + iVar13 + -4);
            iVar4 = *(int4 *)(param_5 + iVar13 + -4);
            uVar1 = uVar1 - iVar12;
            iVar6 = 0;
            if ((uint8)uVar1 != 0) {
              iVar6 = (int4)(((uint8)(uVar1 >> 1) + (uint8)(uint4)(*(int4 *)(param_5 + iVar13) - iVar4) * 0x4000) /
                            (uint8)uVar1);
            }
            *(int4 *)(iVar19 + (int8)aiStack_c4) =
                 (int4)((uint8)((uVar2 * iVar6 + iVar4 * 0x4000) - iVar12 * iVar6) + 0x2000 >> 0xe);
            uVar9 = param_3 - 1;
            goto joined_r0x00011d3d1d9c;
          }
          iVar13 = iVar13 + 4;
          uVar9 = uVar9 + 1;
          if (uVar9 == param_3) goto code_r0x00011d3d1c80;
          uVar1 = *(uint4 *)(param_4 + iVar13);
        }
        uVar3 = *(uint4 *)(param_4 + iVar13 + -4);
        iVar4 = *(int4 *)(param_5 + iVar13 + -4);
        iVar12 = *(int4 *)(param_5 + iVar13);
        if (uVar1 < uVar3) {
code_r0x00011d3d1d90:
          *(int4 *)(iVar19 + (int8)aiStack_c4) = iVar12;
        }
        else {
          if (uVar3 < uVar2) {
            if (uVar2 < uVar1) {
              if (uVar3 == uVar1) goto code_r0x00011d3d1e08;
              uVar1 = uVar1 - uVar3;
              iVar6 = 0;
              if ((uint8)uVar1 != 0) {
                iVar6 = (int4)(((uint8)(uVar1 >> 1) + (uint8)(uint4)(iVar12 - iVar4) * ((uint8)uVar2 - (uint8)uVar3))
                              / (uint8)uVar1);
              }
              iVar12 = iVar4 + iVar6;
            }
            goto code_r0x00011d3d1d90;
          }
code_r0x00011d3d1e08:
          *(int4 *)(iVar19 + (int8)aiStack_c4) = iVar4;
        }
joined_r0x00011d3d1d9c:
        iVar19 = iVar19 + 4;
        if (iVar19 == iVar23) goto code_r0x00011d3d1c8c;
      }
code_r0x00011d3d1c80:
      iVar19 = iVar19 + 4;
    } while (iVar19 != iVar23);
code_r0x00011d3d1c8c:
    iVar19 = 0xc;
    do {
      *(xunknown2 *)(param_1 + iVar19) = *(xunknown2 *)(param_2 + iVar19);
      iVar19 = iVar19 + 2;
    } while ((uVar22 + 7) * 2 != iVar19);
    piVar7 = aiStack_c4 + 1;
    piVar14 = aiStack_c4;
    puVar15 = param_1 + 0x6e;
    while( true ) {
      piVar11 = piVar7;
      *(int2 *)puVar15 = (int2)*piVar14;
      if (aiStack_c4 + 1 + uVar22 == piVar11) break;
      piVar7 = piVar11 + 1;
      piVar14 = piVar11;
      puVar15 = puVar15 + 2;
    }
    if (uVar20 != 0x30 && 0x2f < uVar5) {
      return;
    }
  }
  iVar19 = ((0x30 - uVar20) + uVar21) * 2;
  puVar15 = param_1 + (uVar21 + 6) * 2;
  do {
    puVar16 = puVar15 + 2;
    puVar15[0] = 0;
    puVar15[1] = 0;
    puVar15 = puVar16;
  } while (param_1 + iVar19 + 0xe != puVar16);
  puVar15 = param_1 + (uVar21 + 0x37) * 2;
  do {
    puVar16 = puVar15 + 2;
    puVar15[0] = 0;
    puVar15[1] = 0;
    puVar15 = puVar16;
  } while (puVar16 != param_1 + iVar19 + 0x70);
  return;
}
