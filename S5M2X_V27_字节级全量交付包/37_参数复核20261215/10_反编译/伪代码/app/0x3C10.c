
xunknown8 F_3C10(int8 *param_1,uint4 param_2,uint4 *param_3,int4 param_4,uint8 param_5,xunknown8 *param_6)

{
  int8 iVar1;
  uint4 *puVar2;
  uint4 *puVar3;
  uint4 uVar4;
  uint4 uVar5;
  uint4 uVar6;
  uint4 uVar7;
  uint4 uVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint4 uVar14;
  uint4 uVar15;
  uint4 uVar16;
  uint4 *puVar17;
  uint8 uVar18;
  int4 iVar19;
  uint4 uVar20;
  int8 iVar21;
  uint8 uVar22;
  
  if ((((param_3 == (uint4 *)0x0) || (param_6 == (xunknown8 *)0x0 || 0xfffe < param_4 - 1U)) ||
      (puVar17 = (uint4 *)*param_6, puVar17 == (uint4 *)0x0 || param_5 == 0)) || ((param_5 & 0xf) != 0)) {
    return 0xfffffffc;
  }
  if (*param_1 != 2) {
    return 0xffffffe8;
  }
  if ((int4)param_1[6] != 0) {
    return 0xffffffeb;
  }
  uVar4 = *param_3;
  puVar2 = (uint4 *)param_6[1];
  puVar3 = (uint4 *)param_6[2];
  if (9 < uVar4) {
    return 0xfffffff9;
  }
  uVar5 = *puVar17;
  if (9 < uVar5) {
    return 0xfffffff9;
  }
  uVar6 = *(uint4 *)(param_1 + 2);
  iVar21 = param_1[1];
  uVar20 = 0;
  if ((uVar6 & 1) != 0) {
    uVar20 = *(uint4 *)((int8)param_1 + 0x3c) & 1;
    *(uint4 *)((int8)param_1 + 0x3c) = *(uint4 *)((int8)param_1 + 0x3c) + 1;
  }
  uVar22 = (uint8)uVar20;
  uVar7 = param_3[1];
  iVar19 = (int4)param_1[9];
  iVar1 = iVar21 + uVar22 * 0x100;
  *(uint4 *)(iVar1 + 0x58) = param_2 & 0xfff;
  *(int4 *)(iVar1 + 8) = (int4)param_5 - iVar19;
  *(int4 *)(iVar1 + 0xc) = param_4;
  if (0x3fe0 < uVar7 - 0x20) {
    return 0xfffffff6;
  }
  uVar8 = param_3[2];
  if (0x21a0 < uVar8 - 0x20) {
    return 0xfffffff6;
  }
  if (((*(uint8 *)(param_3 + 4) & 0xf) != 0) || (uVar16 = param_3[3], (uVar16 & 0xf) != 0)) {
    return 0xfffffffc;
  }
  uVar9 = puVar17[1];
  *(int4 *)(iVar1 + 0x10) = (int4)*(uint8 *)(param_3 + 4) - iVar19;
  *(uint4 *)(iVar1 + 0x14) = uVar7 | uVar8 << 0x10;
  *(uint4 *)(iVar1 + 0x18) = uVar16;
  uVar7 = puVar17[2];
  if (0x3fe0 < uVar9 - 0x20) {
    return 0xfffffff6;
  }
  if (0x21a0 < uVar7 - 0x20) {
    return 0xfffffff6;
  }
  if ((*(uint8 *)(puVar17 + 4) & 0xf) != 0) {
    return 0xfffffffc;
  }
  uVar8 = puVar17[3];
  if ((uVar8 & 0xf) != 0) {
    return 0xfffffffc;
  }
  uVar16 = *(uint4 *)((int8)param_1 + 0x14);
  *(int4 *)(iVar1 + 0x34) = (int4)*(uint8 *)(puVar17 + 4) - iVar19;
  uVar5 = *(uint4 *)((uint8)uVar5 * 4 + 0x11db829e0);
  uVar15 = *(uint4 *)((uint8)uVar4 * 4 + 0x11db82a08);
  *(uint4 *)(iVar1 + 0x38) = uVar9 | uVar7 << 0x10;
  *(uint4 *)(iVar1 + 0x3c) = uVar8;
  uVar15 = param_2 >> 0xb & 0x40 | uVar5 | param_2 >> 0xb & 0x20 | uVar16 | uVar15;
  if (puVar2 != (uint4 *)0x0) {
    if (1 < *puVar2) {
      return 0xfffffff9;
    }
    if ((uVar4 & 1) != (*puVar2 & 1)) {
      return 0xfffffff9;
    }
    uVar5 = puVar2[1];
    uVar8 = puVar2[2];
    if (uVar9 >> 1 < uVar5) {
      return 0xfffffff6;
    }
    if (uVar7 >> 1 < uVar8) {
      return 0xfffffff6;
    }
    uVar16 = 0;
    if (uVar5 != 0) {
      uVar16 = uVar9 / uVar5;
    }
    uVar12 = 0;
    if (uVar8 != 0) {
      uVar12 = uVar7 / uVar8;
    }
    uVar16 = (int4)LZCOUNT(uVar16) + 1U & 0x1f;
    uVar10 = 1U >> uVar16 | 1 << 0x20 - uVar16;
    uVar16 = (int4)LZCOUNT(uVar12) + 1U & 0x1f;
    uVar16 = 1U >> uVar16 | 1 << 0x20 - uVar16;
    if (6 < uVar10 - 2) {
      return 0xfffffff6;
    }
    if (6 < uVar16 - 2) {
      return 0xfffffff6;
    }
    iVar1 = iVar21 + uVar22 * 0x100;
    uVar12 = uVar8 - 1;
    uVar13 = 0;
    if (uVar16 != 0) {
      uVar13 = uVar7 / uVar16;
    }
    uVar11 = uVar5 - 1;
    uVar14 = 0;
    if (uVar10 != 0) {
      uVar14 = uVar9 / uVar10;
    }
    *(uint4 *)(iVar1 + 0x1c) = uVar10 | uVar16 << 4;
    *(uint4 *)(iVar1 + 0x2c) = uVar11 | uVar12 * 0x10000;
    uVar16 = 0x800;
    if (uVar14 != uVar5 || uVar13 != uVar8) {
      uVar14 = uVar14 - 1;
      uVar13 = uVar13 - 1;
      uVar10 = 0;
      if (uVar13 != 0) {
        uVar10 = (uVar12 * 0x100) / uVar13;
      }
      uVar16 = 0;
      if (uVar12 != 0) {
        uVar16 = (uVar13 * 0x100) / uVar12;
      }
      uVar12 = 0;
      if (uVar11 != 0) {
        uVar12 = (uVar14 * 0x100) / uVar11;
      }
      *(uint4 *)(iVar1 + 0x20) = uVar12 | uVar16 << 0x10;
      uVar12 = 0;
      if (uVar14 != 0) {
        uVar12 = (uVar11 * 0x100) / uVar14;
      }
      uVar16 = 0;
      *(uint4 *)(iVar1 + 0x24) = uVar12 | uVar10 << 0x10;
      *(xunknown4 *)(iVar1 + 0x28) = 0;
    }
    if ((*(uint8 *)(puVar2 + 4) & 0xf) != 0) {
      return 0xfffffffc;
    }
    uVar12 = puVar2[3];
    if ((uVar12 & 0xf) != 0) {
      return 0xfffffffc;
    }
    iVar1 = iVar21 + uVar22 * 0x100;
    uVar15 = uVar15 | 0x80 | uVar16;
    *(int4 *)(iVar1 + 0x40) = (int4)*(uint8 *)(puVar2 + 4) - iVar19;
    *(uint4 *)(iVar1 + 0x44) = uVar5 | uVar8 << 0x10;
    *(uint4 *)(iVar1 + 0x48) = uVar12;
  }
  if (puVar3 != (uint4 *)0x0) {
    if (1 < *puVar3) {
      return 0xfffffff9;
    }
    if ((uVar4 & 1) != (*puVar3 & 1)) {
      return 0xfffffff9;
    }
    uVar4 = puVar3[1];
    uVar5 = puVar3[2];
    uVar8 = 0;
    if (uVar4 != 0) {
      uVar8 = (uVar9 << 0x10) / uVar4;
    }
    uVar16 = 0;
    if (uVar5 != 0) {
      uVar16 = (uVar7 << 0x10) / uVar5;
    }
    if ((0x1c0000 < uVar8 - 0x40000) || (0x1c0000 < uVar16 - 0x40000)) {
      return 0xfffffff6;
    }
    iVar1 = iVar21 + uVar22 * 0x100;
    uVar7 = (uint4)LZCOUNT(uVar16 - 1) & 0x1f;
    uVar18 = *(uint8 *)(puVar3 + 4);
    uVar8 = (uint4)LZCOUNT(uVar8 - 1) & 0x1f;
    *(uint4 *)(iVar1 + 0x30) =
         (1U >> uVar8 | 1 << 0x20 - uVar8) >> 0x10 | ((1U >> uVar7 | 1 << 0x20 - uVar7) >> 0x10) << 8;
    if ((uVar18 & 0xf) != 0) {
      return 0xfffffffc;
    }
    uVar7 = puVar3[3];
    if ((uVar7 & 0xf) != 0) {
      return 0xfffffffc;
    }
    *(int4 *)(iVar1 + 0x4c) = (int4)uVar18 - iVar19;
    uVar15 = uVar15 | 0x100;
    *(uint4 *)(iVar1 + 0x50) = uVar4 | uVar5 << 0x10;
    *(uint4 *)(iVar1 + 0x54) = uVar7;
  }
  if (param_6[3] != 0) {
    uVar15 = uVar15 | 0x1000;
    *(int4 *)(iVar21 + uVar22 * 0x100 + 0x5c) = (int4)param_6[3] - iVar19;
  }
  if (param_6[4] != 0) {
    uVar15 = uVar15 | 0x2000;
    *(int4 *)(iVar21 + uVar22 * 0x100 + 0x60) = (int4)param_6[4] - iVar19;
  }
  iVar1 = iVar21 + uVar22 * 0x100;
  if (param_6[5] == 0) {
    *(xunknown4 *)(iVar1 + 100) = 0;
  }
  else {
    uVar15 = uVar15 | 0x400;
    *(int4 *)(iVar1 + 100) = (int4)param_6[5] - iVar19;
  }
  *(uint4 *)(iVar21 + uVar22 * 0x100) = uVar15;
  *(uint4 *)(iVar21 + 0x200) = uVar6 >> 1 & 4 | uVar20 | (uVar6 & 1) << 1;
  *(xunknown4 *)(iVar21 + 0x208) = 1;
  return 1;
}
