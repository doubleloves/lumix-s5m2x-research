
xunknown8 F_28BCC0(int8 *param_1)

{
  uint1 *puVar1;
  int8 *piVar2;
  int8 *piVar3;
  uint4 uVar4;
  int4 iVar5;
  int4 iVar6;
  uint1 uVar7;
  uint2 uVar8;
  int8 iVar9;
  uint4 uVar10;
  int8 iVar11;
  code *pcVar12;
  int4 *piVar13;
  uint4 *puVar14;
  uint2 *puVar15;
  uint1 *puVar16;
  uint8 uVar17;
  
  uVar10 = *puRam000000011f041f88;
  *(xunknown8 *)((int8)param_1 + 0x764) = xRam000000011f041f80;
  iVar5 = *(int4 *)((int8)param_1 + 0x1c);
  iVar6 = (int4)param_1[6];
  if (iVar5 == 0) {
    iVar5 = (int4)((int8)((uint8)uVar10 << 0x28) >> 0x28) + -1;
    *(xunknown4 *)((int8)param_1 + 0x684) = 0;
    *(int4 *)(param_1 + 0xd1) = iVar5;
    *(xunknown4 *)((int8)param_1 + 0x6c4) = 0;
    *(int4 *)(param_1 + 0xd9) = iVar5;
    *(xunknown4 *)((int8)param_1 + 0x77c) = 0;
    *(xunknown4 *)(param_1 + 0xf0) = 0;
    *(int4 *)((int8)param_1 + 0x784) = iVar5;
    *(int4 *)(param_1 + 0xf1) = iVar5;
    *(int4 *)((int8)param_1 + 0x78c) = iVar5;
    *(int4 *)(param_1 + 0xf2) = iVar5;
    if (0 < iVar6) {
      puVar14 = (uint4 *)((int8)param_1 + 0x704);
      puVar16 = (uint1 *)((int8)param_1 + 0x34);
      do {
        uVar7 = *puVar16;
        *puVar14 = (uint4)uVar7;
        uVar4 = (int4)(uVar7 * uVar10) >> 8;
        puVar14[8] = uVar4;
        puVar14[0x10] = uVar4;
        puVar14 = puVar14 + 1;
        puVar16 = puVar16 + 1;
      } while (puVar14 != (uint4 *)((int8)param_1 + (uint8)(iVar6 - 1) * 4 + 0x708));
    }
  }
  else {
    puVar15 = (uint2 *)((int8)param_1 + 0x1a);
    puVar14 = (uint4 *)(param_1 + 0xe4);
    do {
      uVar8 = *puVar15;
      if (uVar8 != 0) {
        *puVar14 = (uint4)uVar8;
        uVar4 = (int4)(uVar8 * uVar10) >> 8;
        puVar14[8] = uVar4;
        puVar14[0x10] = uVar4;
      }
      puVar15 = puVar15 + -1;
      puVar14 = puVar14 + -1;
    } while (puVar14 != (uint4 *)(param_1 + 0xe0));
    if (0 < iVar5) {
      puVar16 = (uint1 *)(param_1 + 4);
      piVar13 = (int4 *)((int8)param_1 + 0x684);
      do {
        *piVar13 = (int4)(*puVar16 * uVar10) >> 8;
        puVar1 = puVar16 + 1;
        puVar16 = puVar16 + 2;
        piVar13[0x10] = (int4)(*puVar1 * uVar10) >> 8;
        piVar13 = piVar13 + 1;
      } while (piVar13 != (int4 *)((int8)param_1 + (uint8)(iVar5 - 1) * 4 + 0x688));
    }
    if (0 < iVar6) {
      puVar14 = (uint4 *)((int8)param_1 + 0x704);
      puVar16 = (uint1 *)((int8)param_1 + 0x34);
      do {
        uVar7 = *puVar16;
        *puVar14 = (uint4)uVar7;
        uVar4 = (int4)(uVar7 * uVar10) >> 8;
        puVar14[8] = uVar4;
        puVar14[0x10] = uVar4;
        puVar14 = puVar14 + 1;
        puVar16 = puVar16 + 1;
      } while (puVar14 != (uint4 *)((int8)param_1 + (uint8)(iVar6 - 1) * 4 + 0x708));
    }
  }
  piVar2 = param_1 + 0xe;
  piVar3 = param_1 + 0x6e;
  param_1[0xce] = (int8)piVar2;
  param_1[0xcf] = (int8)piVar3;
  do {
    iVar9 = iRam000000011f041f90;
    if (*(int4 *)((int8)param_1 + 0x3c) < 1) {
      return 0;
    }
    while( true ) {
      iVar11 = *param_1;
      iVar5 = *(int4 *)(iVar11 + 200);
      *(int4 *)(iVar11 + 200) = iVar5 + 1;
      *(xunknown1 *)(param_1 + 0xd0) = *(xunknown1 *)(*(int8 *)(iVar11 + 8) + (int8)iVar5);
      *(int4 *)(*param_1 + 0xc4) = *(int4 *)(*param_1 + 0xc4) + -1;
      iVar11 = *param_1;
      iVar5 = *(int4 *)(iVar11 + 200);
      *(int4 *)(iVar11 + 200) = iVar5 + 1;
      uVar7 = *(uint1 *)(*(int8 *)(iVar11 + 8) + (int8)iVar5);
      uVar17 = (uint8)CONCAT14(uVar7,(uint4)(uVar7 >> 4)) & 0xfffffffff;
      *(int4 *)(*param_1 + 0xc4) = *(int4 *)(*param_1 + 0xc4) + -1;
      *(uint8 *)((int8)param_1 + 0x76c) = uVar17;
      *(uint8 *)((int8)param_1 + 0x774) = uVar17;
      pcVar12 = *(code **)(iVar9 + (uint8)*(uint1 *)(param_1 + 0xd0) * 8);
      if (pcVar12 == (code *)0x0) {
        return 0xfffffffd;
      }
      uVar10 = (*pcVar12)(param_1);
      if (uVar10 != 0) break;
      if (*(int4 *)((int8)param_1 + 0x3c) < 1) {
        F_28A9F0(param_1);
        param_1[0xce] = (int8)piVar2;
        param_1[0xcf] = (int8)piVar3;
        return 0;
      }
    }
    if ((uVar10 & 0xffff) == 0xffff) {
      return 0xfffffffd;
    }
    param_1[0xce] = (int8)piVar2;
    param_1[0xcf] = (int8)piVar3;
  } while ((uVar10 & 0xffff) != 0x8003);
  return 0;
}
