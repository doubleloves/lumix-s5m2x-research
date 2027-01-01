
void F_A0E50(int8 param_1,int2 *param_2,int4 param_3,int8 param_4,int8 param_5,int8 param_6,int4 *param_7,
            uint4 param_8,int4 param_9)

{
  int2 *piVar1;
  int4 iVar2;
  uint4 uVar3;
  int4 iVar4;
  uint4 uVar5;
  int8 iVar6;
  uint8 uVar7;
  int4 iVar8;
  int8 iVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  int4 iVar13;
  int4 iVar14;
  int4 iVar15;
  uint4 uVar16;
  uint8 uVar17;
  int4 iVar18;
  
  iVar6 = (int8)param_3;
  iVar2 = *(int4 *)(*(int8 *)(param_1 + 0x3b8) + iVar6 * 4);
  iVar8 = *(int4 *)(*(int8 *)(param_1 + 0x3b0) + iVar6 * 4);
  *(int4 *)(*(int8 *)(param_1 + 0x3b8) + iVar6 * 4) = iVar2 + param_9;
  iVar9 = *(int8 *)(param_1 + 0x3b8);
  iVar15 = -0x7fff;
  if (iVar8 != 2) {
    iVar15 = 0x7fff;
  }
  iVar8 = *(int4 *)(iVar9 + iVar6 * 4);
  if (0x1ff < iVar8) {
    *(int4 *)(iVar9 + iVar6 * 4) = iVar8 + -0x200;
    iVar9 = *(int8 *)(param_1 + 0x3b8);
    iVar8 = *(int4 *)(iVar9 + iVar6 * 4);
  }
  if (0 < param_9) {
    uVar3 = -param_8;
    uVar16 = param_8;
    if (0x1f < (int4)param_8) {
      uVar16 = 0x1f;
    }
    iVar9 = 0;
    piVar1 = param_2 + (uint8)(param_9 - 1) * 0x28 + 0x28;
    do {
      iVar14 = *(int4 *)(param_6 + iVar9 * 4);
      uVar7 = (int8)(int4)*param_2 * (int8)iVar14;
      uVar17 = (int8)(int4)param_2[1] * (int8)iVar14;
      iVar14 = (int4)((((int8)uVar7 >> 0x20) << 0x20 | uVar7 & 0xffffffff) >> 0x1f);
      iVar18 = (int4)((((int8)uVar17 >> 0x20) << 0x20 | uVar17 & 0xffffffff) >> 0x1f);
      uVar10 = (uint4)uVar7 >> 0xf & 0xffff | iVar14 << 0x10;
      if (iVar14 >> 0xf == 1) {
        uVar10 = 0x7fffffff;
      }
      uVar11 = (uint4)uVar17 >> 0xf & 0xffff | iVar18 << 0x10;
      if (iVar18 >> 0xf == 1) {
        uVar11 = 0x7fffffff;
      }
      if ((int4)param_8 < 0x20) {
        if ((int4)param_8 < -0x1f) {
          iVar14 = uVar10 << 0x1f;
          uVar12 = 0x1f;
          if (uVar10 != iVar14 >> 0x1f) {
            uVar12 = 0x1f;
            iVar14 = -0x80000000;
            if (-1 < (int4)uVar10) {
              iVar14 = 0x7fffffff;
            }
          }
        }
        else {
          iVar14 = (int4)uVar10 >> (param_8 & 0x1f);
          if (-1 < (int4)param_8) goto code_r0x00011cad6f7c;
          iVar14 = uVar10 << (uint8)(uVar3 & 0x1f);
          uVar12 = uVar3;
          if ((uVar10 != iVar14 >> (uVar3 & 0x1f)) && (iVar14 = 0x7fffffff, (int4)uVar10 < 0)) {
            iVar14 = -0x80000000;
          }
        }
        iVar18 = uVar11 << (uint8)(uVar12 & 0x1f);
        if ((iVar18 >> (uVar12 & 0x1f) != uVar11) && (iVar18 = -0x80000000, uVar11 < 0x80000000)) {
          iVar18 = 0x7fffffff;
        }
      }
      else {
        iVar14 = (int4)uVar10 >> 0x1f;
code_r0x00011cad6f7c:
        iVar18 = (int4)uVar11 >> (uVar16 & 0x1f);
      }
      uVar7 = (int8)(int4)*(int2 *)((int8)(iVar2 + 1) * 2 + 0x11db8d5e0 + iVar9 * 2) * (int8)*param_7;
      iVar13 = (int4)((((int8)uVar7 >> 0x20) << 0x20 | uVar7 & 0xffffffff) >> 0x1f);
      if (iVar13 >> 0xf == 1) {
        uVar10 = 0;
        iVar13 = 0x7fff;
        uVar11 = 0xffffffff;
      }
      else {
        uVar11 = (int4)uVar7 * 2;
        uVar10 = ~uVar11;
      }
      uVar7 = (int8)(int4)*(int2 *)((int8)(iVar8 + 1) * 2 + 0x11db8d5e0 + iVar9 * 2) * (int8)*param_7;
      uVar17 = (int8)iVar15 * (int8)param_7[1];
      iVar4 = (int4)((((int8)uVar7 >> 0x20) << 0x20 | uVar7 & 0xffffffff) >> 0x1f);
      uVar5 = (int4)uVar17 * 2;
      uVar12 = (uint4)uVar7 >> 0xf & 0xffff | iVar4 << 0x10;
      iVar13 = iVar13 + (int4)((((int8)uVar17 >> 0x20) << 0x20 | uVar17 & 0xffffffff) >> 0x1f);
      if (iVar4 >> 0xf == 1) {
        uVar12 = 0x7fffffff;
      }
      if (uVar10 < uVar5) {
        iVar13 = iVar13 + 1;
      }
      if ((iVar13 >> 0xf) + 1U < 2) {
        iVar4 = (int4)(CONCAT44(iVar13,uVar5 + uVar11) >> 0x10);
        iVar13 = iVar14 + iVar4;
        if (iVar14 < 0) goto joined_r0x00011cad713c;
        if (0 < iVar4 && 0 < iVar14) goto code_r0x00011cad700c;
      }
      else if (iVar13 < 0) {
        iVar13 = iVar14 + -0x80000000;
        iVar4 = iVar14;
joined_r0x00011cad713c:
        if ((iVar4 < 0) && (-1 < iVar13)) {
          iVar13 = -0x80000000;
        }
      }
      else {
        iVar13 = iVar14 + 0x7fffffff;
        if (0 < iVar14) {
code_r0x00011cad700c:
          if (iVar13 < 0) {
            iVar13 = 0x7fffffff;
          }
        }
      }
      *(int4 *)(param_4 + iVar9 * 4) = iVar13;
      iVar14 = iVar18 + uVar12;
      if (iVar18 < 0) {
        if ((-1 >= (int4)uVar12 && iVar14 < 0) == -1 < (int4)uVar12) {
          iVar14 = -0x80000000;
        }
      }
      else if ((0 < (int4)uVar12 && 0 < iVar18) && (iVar14 < 0)) {
        iVar14 = 0x7fffffff;
      }
      *(int4 *)(param_5 + iVar9 * 4) = iVar14;
      param_2 = param_2 + 0x28;
      param_7 = param_7 + 2;
      iVar9 = iVar9 + 1;
    } while (param_2 != piVar1);
    iVar9 = *(int8 *)(param_1 + 0x3b8);
    iVar8 = *(int4 *)(iVar9 + iVar6 * 4);
  }
  *(int4 *)(iVar9 + iVar6 * 4) = param_9 + iVar8;
  iVar15 = *(int4 *)(*(int8 *)(param_1 + 0x3b8) + iVar6 * 4);
  if (0x1ff < iVar15) {
    *(int4 *)(*(int8 *)(param_1 + 0x3b8) + iVar6 * 4) = iVar15 + -0x200;
  }
  *(uint4 *)(*(int8 *)(param_1 + 0x3b0) + iVar6 * 4) = *(int4 *)(*(int8 *)(param_1 + 0x3b0) + iVar6 * 4) + 1U & 3;
  return;
}
