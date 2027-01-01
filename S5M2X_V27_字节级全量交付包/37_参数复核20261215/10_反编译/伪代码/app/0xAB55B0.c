
xunknown8 F_AB55B0(uint8 param_1,uint8 param_2)

{
  uint4 *puVar1;
  int4 iVar2;
  uint2 uVar3;
  int2 iVar4;
  xunknown8 xVar5;
  bool bVar6;
  uint4 uVar7;
  int8 iVar8;
  int2 *piVar9;
  uint4 uVar10;
  uint8 uVar11;
  int8 iVar12;
  uint4 *puVar13;
  uint4 *puVar14;
  uint4 uVar15;
  uint4 uVar16;
  int2 *piVar17;
  int4 *piVar18;
  
  param_1 = param_1 & 0xffff;
  uVar15 = (uint4)param_1;
  piVar18 = *(int4 **)(iRam000000011d4ebe40 + (param_2 & 0xffffffff) * 8);
  uVar3 = *(uint2 *)(iRam000000011d4ebe48 + param_1 * 2);
  puVar14 = (uint4 *)(iRam000000011d4ebe50 + (uint8)uVar3 * 0x2d0);
  piVar17 = (int2 *)((int8)puVar14 + 0x16);
  uVar16 = 0;
  puVar13 = puVar14;
  do {
    iVar8 = func_0x00011ca370a4(puVar13,piVar18,0x2d0);
    iVar4 = (int2)(uVar15 * 0x14);
    *(int2 *)(iVar8 + 4) = iVar4 + (int2)uVar16;
    piVar9 = (int2 *)(iVar8 + 0xe);
    do {
      if (*piVar9 != -1) {
        *piVar9 = iVar4 + *piVar9;
      }
      piVar9 = piVar9 + 1;
    } while (piVar9 != piVar17);
    do {
      if (*piVar9 != -1) {
        *piVar9 = iVar4 + *piVar9;
      }
      xVar5 = xRam000000011d4ebe58;
      piVar9 = piVar9 + 1;
    } while ((int2 *)(iVar8 + 0x22) != piVar9);
    puVar13 = (uint4 *)(iVar8 + 0x2d0);
    uVar16 = uVar16 + 1 & 0xffff;
    iVar2 = *piVar18;
    piVar18 = piVar18 + 0xb4;
    if (uVar16 == 0x14) goto code_r0x00011d4eb6f0;
    piVar17 = piVar17 + 0x168;
  } while (iVar2 != 0x16);
  uVar10 = (uVar15 * 0x14 & 0xffff) + uVar16;
  puVar1 = puVar13 + ((uint8)(0x13 - uVar16) & 0xffff) * 0xb4 + 0xb4;
  do {
    iVar8 = func_0x00011ca370a4(puVar13,xVar5,0x2d0);
    *(int2 *)(iVar8 + 4) = (int2)uVar10;
    puVar13 = (uint4 *)(iVar8 + 0x2d0);
    uVar10 = (uVar10 & 0xffff) + 1;
  } while (puVar13 != puVar1);
code_r0x00011d4eb6f0:
  uVar16 = (uint4)uVar3;
  if (uVar15 < 4) {
    uVar16 = *(uint4 *)(iRam000000011d4ebe50 + (int8)(int4)uVar16 * 0x2d0);
    if (uVar16 != 0x16) {
      uVar15 = 0;
      iVar8 = param_1 * 0xd0;
      do {
        if (uVar16 == 5) {
          if ((puVar14[2] & 0xfffffffd) != 0) {
            if (puVar14[2] == 1) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0x80);
            }
            goto code_r0x00011d4eb830;
          }
          *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0x78);
          uVar16 = puVar14[0xb4];
        }
        else if (uVar16 < 6) {
          if (uVar16 == 2) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0x50);
            uVar16 = puVar14[0xb4];
          }
          else if (uVar16 < 3) {
            if (uVar16 != 1) {
              return 1;
            }
            if (7 < uVar15) goto code_r0x00011d4eb830;
            uVar11 = (uint8)uVar15;
            uVar15 = uVar15 + 1;
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + (param_1 * 0x1a + uVar11 + 2) * 8);
            uVar16 = puVar14[0xb4];
          }
          else if (uVar16 == 3) {
            if ((puVar14[2] & 0xfffffffd) != 0) {
              if (puVar14[2] == 1) {
                *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0x60);
              }
              goto code_r0x00011d4eb830;
            }
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0x58);
            uVar16 = puVar14[0xb4];
          }
          else {
            if (uVar16 != 4) {
              return 1;
            }
            if ((puVar14[2] & 0xfffffffd) != 0) {
              if (puVar14[2] == 1) {
                *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0x70);
              }
              goto code_r0x00011d4eb830;
            }
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0x68);
            uVar16 = puVar14[0xb4];
          }
        }
        else if (uVar16 == 8) {
          if ((puVar14[2] & 0xfffffffd) != 0) {
            if (puVar14[2] == 1) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0xa8);
            }
            goto code_r0x00011d4eb830;
          }
          *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0xa0);
          uVar16 = puVar14[0xb4];
        }
        else if (uVar16 < 9) {
          if (uVar16 != 6) {
            if (uVar16 != 7) {
              return 1;
            }
            if ((puVar14[2] & 0xfffffffd) == 0) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0x90);
            }
            else if (puVar14[2] == 1) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0x98);
            }
            goto code_r0x00011d4eb830;
          }
          *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0x88);
          uVar16 = puVar14[0xb4];
        }
        else if (uVar16 == 9) {
          if ((puVar14[2] & 0xfffffffd) != 0) {
            if (puVar14[2] == 1) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0xb8);
            }
            goto code_r0x00011d4eb830;
          }
          *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0xb0);
          uVar16 = puVar14[0xb4];
        }
        else {
          if (uVar16 != 10) {
            return 1;
          }
          if ((puVar14[2] & 0xfffffffd) == 0) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 0xc0);
            uVar16 = puVar14[0xb4];
          }
          else {
            if (puVar14[2] == 1) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe60 + iVar8 + 200);
            }
code_r0x00011d4eb830:
            uVar16 = puVar14[0xb4];
          }
        }
        puVar14 = puVar14 + 0xb4;
      } while (uVar16 != 0x16);
    }
  }
  else if (uVar15 < 8) {
    uVar10 = *(uint4 *)(iRam000000011d4ebe50 + (int8)(int4)uVar16 * 0x2d0);
    uVar16 = 0;
    if (uVar10 != 0x16) {
      iVar8 = (int8)(int4)(uVar15 - 4 & 0xffff);
      iVar12 = iVar8 * 0xd0;
      do {
        if (uVar10 == 5) {
          if ((puVar14[2] & 0xfffffffd) == 0) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0x78);
          }
          else if (puVar14[2] == 1) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0x80);
          }
        }
        else if (uVar10 < 6) {
          if (uVar10 == 2) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0x50);
          }
          else if (uVar10 < 3) {
            if (uVar10 != 1) {
              return 1;
            }
            if (uVar16 < 8) {
              uVar11 = (uint8)uVar16;
              uVar16 = uVar16 + 1;
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + (iVar8 * 0x1a + uVar11 + 2) * 8);
            }
          }
          else if (uVar10 == 3) {
            if ((puVar14[2] & 0xfffffffd) == 0) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0x58);
            }
            else if (puVar14[2] == 1) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0x60);
            }
          }
          else {
            if (uVar10 != 4) {
              return 1;
            }
            if ((puVar14[2] & 0xfffffffd) == 0) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0x68);
            }
            else if (puVar14[2] == 1) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0x70);
            }
          }
        }
        else if (uVar10 == 8) {
          if ((puVar14[2] & 0xfffffffd) == 0) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0xa0);
          }
          else if (puVar14[2] == 1) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0xa8);
          }
        }
        else if (uVar10 < 9) {
          if (uVar10 == 6) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0x88);
          }
          else {
            if (uVar10 != 7) {
              return 1;
            }
            if ((puVar14[2] & 0xfffffffd) == 0) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0x90);
            }
            else if (puVar14[2] == 1) {
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0x98);
            }
          }
        }
        else if (uVar10 == 9) {
          if ((puVar14[2] & 0xfffffffd) == 0) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0xb0);
          }
          else if (puVar14[2] == 1) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0xb8);
          }
        }
        else {
          if (uVar10 != 10) {
            return 1;
          }
          if ((puVar14[2] & 0xfffffffd) == 0) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 0xc0);
          }
          else if (puVar14[2] == 1) {
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe68 + iVar12 + 200);
          }
        }
        puVar14 = puVar14 + 0xb4;
        uVar10 = *puVar14;
      } while (uVar10 != 0x16);
    }
  }
  else {
    if (0xf < uVar15) {
      return 1;
    }
    uVar11 = (uint8)(uVar15 - 8) & 0xffff;
    uVar7 = *(uint4 *)(iRam000000011d4ebe50 + (int8)(int4)uVar16 * 0x2d0);
    uVar16 = 0;
    uVar15 = 0;
    uVar10 = 0;
    if (uVar7 != 0x16) {
      iVar12 = uVar11 * 0xa0;
      iVar8 = uVar11 * 0x14;
      bVar6 = false;
      if (uVar7 == 0xe) goto code_r0x00011d4ebc6c;
      do {
        if (uVar7 < 0xe || bVar6) {
          if (uVar7 == 1) {
            if (uVar10 < 8) {
              uVar11 = (uint8)uVar10;
              uVar10 = uVar10 + 1;
              *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe70 + (iVar8 + uVar11 + 2) * 8);
            }
          }
          else {
            if (uVar7 == 0) {
              return 1;
            }
            if (uVar7 < 0xb) {
              return 1;
            }
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe70 + iVar12 + 0x50);
          }
        }
        else if (uVar7 < 0x11) {
          if (uVar15 < 4) {
            uVar11 = (uint8)uVar15;
            uVar15 = uVar15 + 1;
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe70 + (iVar8 + uVar11 + 0xc) * 8);
          }
        }
        else {
          if (0x15 < uVar7) {
            return 1;
          }
          if (uVar16 < 4) {
            uVar11 = (uint8)uVar16;
            uVar16 = uVar16 + 1;
            *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe70 + (iVar8 + uVar11 + 0x10) * 8);
          }
        }
        while( true ) {
          puVar14 = puVar14 + 0xb4;
          uVar7 = *puVar14;
          if (uVar7 == 0x16) {
            return 0;
          }
          bVar6 = uVar7 == 0xe;
          if (!bVar6) break;
code_r0x00011d4ebc6c:
          *(xunknown8 *)(puVar14 + 10) = *(xunknown8 *)(iRam000000011d4ebe70 + iVar12 + 0x58);
        }
      } while( true );
    }
  }
  return 0;
}
