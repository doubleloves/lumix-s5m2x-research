
void F_28A9F0(int8 param_1)

{
  xunknown4 xVar1;
  int4 iVar2;
  xunknown2 xVar3;
  int2 iVar4;
  bool bVar5;
  xunknown4 *pxVar6;
  int4 iVar7;
  xunknown2 *pxVar8;
  int2 *piVar9;
  xunknown2 *pxVar10;
  int2 iVar11;
  int4 iVar12;
  int2 iVar13;
  int8 iVar14;
  xunknown2 xVar15;
  int2 iVar16;
  int2 *piVar17;
  int4 iVar18;
  int2 iVar19;
  int2 iVar20;
  int4 aiStack_8 [2];
  
  aiStack_8[0] = (int4)((*(int8 *)(param_1 + 0x670) - (param_1 + 0x70) >> 1) / 6);
  aiStack_8[1] = (int4)((*(int8 *)(param_1 + 0x678) - (param_1 + 0x370) >> 1) / 6);
  if (aiStack_8[1] != 0 && aiStack_8[0] != 0) {
    piVar17 = (int2 *)0x0;
    iVar18 = *(int4 *)(param_1 + 0x60);
    iVar7 = *(int4 *)(param_1 + 100) + 2;
    if (iVar7 <= iVar18) {
      piVar17 = *(int2 **)(param_1 + 0x58);
      *(int2 **)(param_1 + 0x58) = piVar17 + 1;
      *piVar17 = 0;
      pxVar8 = *(xunknown2 **)(param_1 + 0x58);
      *(xunknown2 **)(param_1 + 0x58) = pxVar8 + 1;
      *pxVar8 = 0;
      iVar18 = *(int4 *)(param_1 + 0x60);
      iVar7 = *(int4 *)(param_1 + 100) + 2;
    }
    iVar14 = 0;
    iVar13 = 0;
    iVar11 = 0;
    *(int4 *)(param_1 + 100) = iVar7;
    pxVar8 = (xunknown2 *)(param_1 + 0x70);
    while( true ) {
      iVar2 = aiStack_8[iVar14];
      if (0 < iVar2) {
        iVar12 = 0;
        do {
          if (iVar14 == 0) {
            xVar3 = *pxVar8;
            iVar4 = pxVar8[1];
            iVar20 = pxVar8[2];
            iVar19 = pxVar8[3];
            xVar15 = pxVar8[4];
            pxVar10 = pxVar8 + 6;
            iVar16 = pxVar8[5];
            bVar5 = iVar19 != -1 && iVar20 != -1;
            if (iVar12 == 0) {
              iVar7 = iVar7 + 3;
              if (iVar7 <= iVar18) {
                pxVar8 = *(xunknown2 **)(param_1 + 0x58);
                *(xunknown2 **)(param_1 + 0x58) = pxVar8 + 1;
                *pxVar8 = 1;
                if (*(int4 *)(param_1 + 8) == 0) {
                  pxVar8 = *(xunknown2 **)(param_1 + 0x58);
                  *(xunknown2 **)(param_1 + 0x58) = pxVar8 + 1;
                  *pxVar8 = xVar3;
                  piVar9 = *(int2 **)(param_1 + 0x58);
                  *(int2 **)(param_1 + 0x58) = piVar9 + 1;
                  *piVar9 = iVar4;
                  iVar18 = *(int4 *)(param_1 + 0x60);
                  iVar7 = *(int4 *)(param_1 + 100) + 3;
                }
                else {
                  xVar1 = *pxRam000000011f040db8;
                  piVar9 = *(int2 **)(param_1 + 0x58);
                  *(int2 **)(param_1 + 0x58) = piVar9 + 1;
                  *piVar9 = (int2)xVar1 - iVar4;
                  pxVar8 = *(xunknown2 **)(param_1 + 0x58);
                  *(xunknown2 **)(param_1 + 0x58) = pxVar8 + 1;
                  *pxVar8 = xVar3;
                  iVar18 = *(int4 *)(param_1 + 0x60);
                  iVar7 = *(int4 *)(param_1 + 100) + 3;
                }
              }
              iVar11 = iVar11 + 1;
              iVar13 = iVar13 + 1;
              *(int4 *)(param_1 + 100) = iVar7;
            }
          }
          else {
            iVar19 = pxVar8[-2];
            iVar20 = pxVar8[-3];
            iVar16 = pxVar8[-4];
            xVar15 = pxVar8[-5];
            bVar5 = iVar19 != -1 && iVar20 != -1;
            pxVar10 = pxVar8 + -6;
          }
          if (bVar5) {
            iVar7 = iVar7 + 5;
            if (iVar7 <= iVar18) {
              pxVar8 = *(xunknown2 **)(param_1 + 0x58);
              *(xunknown2 **)(param_1 + 0x58) = pxVar8 + 1;
              *pxVar8 = 3;
              pxVar6 = pxRam000000011f040db8;
              if (*(int4 *)(param_1 + 8) == 0) {
                piVar9 = *(int2 **)(param_1 + 0x58);
                *(int2 **)(param_1 + 0x58) = piVar9 + 1;
                *piVar9 = iVar20;
                piVar9 = *(int2 **)(param_1 + 0x58);
                *(int2 **)(param_1 + 0x58) = piVar9 + 1;
                *piVar9 = iVar19;
                pxVar8 = *(xunknown2 **)(param_1 + 0x58);
                *(xunknown2 **)(param_1 + 0x58) = pxVar8 + 1;
                *pxVar8 = xVar15;
                piVar9 = *(int2 **)(param_1 + 0x58);
                *(int2 **)(param_1 + 0x58) = piVar9 + 1;
                *piVar9 = iVar16;
                iVar18 = *(int4 *)(param_1 + 0x60);
                iVar7 = *(int4 *)(param_1 + 100) + 5;
              }
              else {
                xVar1 = *pxRam000000011f040db8;
                piVar9 = *(int2 **)(param_1 + 0x58);
                *(int2 **)(param_1 + 0x58) = piVar9 + 1;
                *piVar9 = (int2)xVar1 - iVar19;
                piVar9 = *(int2 **)(param_1 + 0x58);
                *(int2 **)(param_1 + 0x58) = piVar9 + 1;
                *piVar9 = iVar20;
                xVar1 = *pxVar6;
                piVar9 = *(int2 **)(param_1 + 0x58);
                *(int2 **)(param_1 + 0x58) = piVar9 + 1;
                *piVar9 = (int2)xVar1 - iVar16;
                pxVar8 = *(xunknown2 **)(param_1 + 0x58);
                *(xunknown2 **)(param_1 + 0x58) = pxVar8 + 1;
                *pxVar8 = xVar15;
                iVar18 = *(int4 *)(param_1 + 0x60);
                iVar7 = *(int4 *)(param_1 + 100) + 5;
              }
            }
            iVar13 = iVar13 + 2;
            *(int4 *)(param_1 + 100) = iVar7;
          }
          else {
            iVar7 = iVar7 + 3;
            if (iVar7 <= iVar18) {
              pxVar8 = *(xunknown2 **)(param_1 + 0x58);
              *(xunknown2 **)(param_1 + 0x58) = pxVar8 + 1;
              *pxVar8 = 2;
              if (*(int4 *)(param_1 + 8) == 0) {
                pxVar8 = *(xunknown2 **)(param_1 + 0x58);
                *(xunknown2 **)(param_1 + 0x58) = pxVar8 + 1;
                *pxVar8 = xVar15;
                piVar9 = *(int2 **)(param_1 + 0x58);
                *(int2 **)(param_1 + 0x58) = piVar9 + 1;
                *piVar9 = iVar16;
                iVar18 = *(int4 *)(param_1 + 0x60);
                iVar7 = *(int4 *)(param_1 + 100) + 3;
              }
              else {
                xVar1 = *pxRam000000011f040db8;
                piVar9 = *(int2 **)(param_1 + 0x58);
                *(int2 **)(param_1 + 0x58) = piVar9 + 1;
                *piVar9 = (int2)xVar1 - iVar16;
                pxVar8 = *(xunknown2 **)(param_1 + 0x58);
                *(xunknown2 **)(param_1 + 0x58) = pxVar8 + 1;
                *pxVar8 = xVar15;
                iVar18 = *(int4 *)(param_1 + 0x60);
                iVar7 = *(int4 *)(param_1 + 100) + 3;
              }
            }
            iVar13 = iVar13 + 1;
            *(int4 *)(param_1 + 100) = iVar7;
          }
          iVar11 = iVar11 + 1;
          iVar12 = iVar12 + 1;
          pxVar8 = pxVar10;
        } while (iVar2 != iVar12);
      }
      if (iVar14 != 0) break;
      iVar14 = 1;
      pxVar8 = (xunknown2 *)(param_1 + 0x370 + (int8)aiStack_8[1] * 0xc + -2);
    }
    iVar7 = iVar7 + 1;
    if (iVar7 <= iVar18) {
      pxVar8 = *(xunknown2 **)(param_1 + 0x58);
      *(xunknown2 **)(param_1 + 0x58) = pxVar8 + 1;
      *pxVar8 = 4;
      iVar7 = *(int4 *)(param_1 + 100) + 1;
    }
    *(int4 *)(param_1 + 100) = iVar7;
    if (piVar17 != (int2 *)0x0) {
      *piVar17 = iVar11 + 1;
      piVar17[1] = iVar13;
      return;
    }
  }
  return;
}
