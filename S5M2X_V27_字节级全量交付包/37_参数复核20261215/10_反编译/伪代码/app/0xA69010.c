
xunknown8 F_A69010(int8 param_1,int8 param_2,char *param_3,xunknown1 *param_4)

{
  uint2 uVar1;
  uint2 uVar2;
  int2 iVar3;
  uint4 *puVar4;
  uint4 *puVar5;
  uint4 uVar6;
  uint4 uVar7;
  int8 iVar8;
  code *pcVar9;
  uint4 uVar10;
  int8 iVar11;
  uint4 uVar12;
  int8 iVar13;
  uint4 uVar15;
  uint4 uVar14;
  xunknown1 *pxVar16;
  uint8 uVar17;
  uint4 uVar18;
  uint4 uVar19;
  
  pxVar16 = param_4;
  do {
    func_0x00011ca3625c(pxVar16,0,10);
    pxVar16 = pxVar16 + 10;
  } while (param_4 + 0x28 != pxVar16);
  if (*param_3 == '\0') {
    return 0;
  }
  uVar1 = *(uint2 *)(param_3 + 4);
  uVar2 = *(uint2 *)(param_2 + 10);
  uVar14 = (uint4)uVar1;
  uVar15 = (uint4)uVar1;
  uVar12 = (uint4)*(uint2 *)(param_3 + 6);
  if (uVar2 < uVar1) {
    if (*(uint2 *)(param_2 + 0x12) < uVar15) {
      if (*(uint2 *)(param_2 + 0x1a) < uVar15) {
        if ((uint4)*(uint2 *)(param_2 + 0x18) + (uint4)*(uint2 *)(param_2 + 0x1a) < uVar15) {
          if ((*puRam000000011d49f728 & 1) == 0) {
            return 1;
          }
          if ((*(uint2 *)*pxRam000000011d49f730 >> 2 & 1) == 0) {
            return 1;
          }
          pcVar9 = (code *)func_0x00011ca368dc();
          if (pcVar9 == (code *)0x0) {
            return 1;
          }
          (*pcVar9)(xRam000000011d49f750,0x659,xRam000000011d49f748,xRam000000011d49f740,0x659,xRam000000011d49f738,
                    uVar15);
          return 1;
        }
        iVar11 = 3;
      }
      else {
        iVar11 = 2;
      }
      goto code_r0x00011d49f080;
    }
    iVar11 = 1;
    if (uVar12 + uVar14 <= (uint4)uVar2) goto code_r0x00011d49f274;
code_r0x00011d49f08c:
    uVar18 = uVar12 + uVar14;
    if (uVar18 <= *(uint2 *)(param_2 + 0x12)) {
      uVar18 = 1;
      uVar19 = (uint4)*(uint2 *)(param_3 + 2) + (uint4)*(uint2 *)(param_3 + 8);
      if (*(uint4 *)(param_1 + 0x40) < uVar19) goto code_r0x00011d49f290;
      goto code_r0x00011d49f0b4;
    }
    if (*(uint2 *)(param_2 + 0x1a) < uVar18) {
      if ((uint4)*(uint2 *)(param_2 + 0x18) + (uint4)*(uint2 *)(param_2 + 0x1a) < uVar18) {
        if ((*puRam000000011d49f728 & 1) == 0) {
          return 1;
        }
        if ((*(uint2 *)*pxRam000000011d49f730 >> 2 & 1) == 0) {
          return 1;
        }
        pcVar9 = (code *)func_0x00011ca368dc();
        if (pcVar9 == (code *)0x0) {
          return 1;
        }
        (*pcVar9)(xRam000000011d49f758,0x66b,xRam000000011d49f748,xRam000000011d49f740,0x66b,xRam000000011d49f738,
                  uVar18,*(xunknown4 *)(param_1 + 0x3c));
        return 1;
      }
      uVar18 = 3;
    }
    else {
      uVar18 = 2;
    }
  }
  else {
    iVar11 = 0;
code_r0x00011d49f080:
    if ((uint4)uVar2 < uVar12 + uVar14) goto code_r0x00011d49f08c;
code_r0x00011d49f274:
    uVar18 = 0;
  }
  uVar19 = (uint4)*(uint2 *)(param_3 + 2) + (uint4)*(uint2 *)(param_3 + 8);
  if (*(uint4 *)(param_1 + 0x40) < uVar19) {
code_r0x00011d49f290:
    if ((*puRam000000011d49f728 & 1) == 0) {
      return 1;
    }
    if ((*(uint2 *)*pxRam000000011d49f730 >> 2 & 1) == 0) {
      return 1;
    }
    pcVar9 = (code *)func_0x00011ca368dc();
    if (pcVar9 == (code *)0x0) {
      return 1;
    }
    (*pcVar9)(xRam000000011d49f760,0x670,xRam000000011d49f748,xRam000000011d49f740,0x670,xRam000000011d49f738,uVar19);
    return 1;
  }
code_r0x00011d49f0b4:
  uVar10 = (uint4)iVar11;
  uVar19 = uVar18 - uVar10 & 0xff;
  uVar6 = (uint4)*(uint1 *)(param_1 + 0xe9);
  if (uVar19 == 1) {
    if (uVar10 <= uVar6 && uVar6 <= uVar18) {
      iVar13 = iVar11 * 10;
      *(xunknown8 *)(param_4 + iVar13) = *(xunknown8 *)param_3;
      *(xunknown2 *)(param_4 + iVar13 + 8) = *(xunknown2 *)(param_3 + 8);
      uVar14 = *(uint2 *)(param_2 + iVar11 * 8 + 10) - uVar14;
      *(int2 *)(param_4 + iVar13 + 6) = (int2)uVar14;
      param_4[iVar13] = (uVar14 & 0xffff) != 0;
      iVar11 = (int8)(int4)(uVar10 + 1) * 10;
      *(xunknown8 *)(param_4 + iVar11) = *(xunknown8 *)param_3;
      *(xunknown2 *)(param_4 + iVar11 + 8) = *(xunknown2 *)(param_3 + 8);
      *(xunknown2 *)(param_4 + iVar11 + 4) = *(xunknown2 *)(param_2 + (int8)(int4)(uVar10 + 1) * 8 + -4);
      *(int2 *)(param_4 + iVar11 + 6) = (int2)(uVar12 - *(uint2 *)(param_4 + iVar11 + -4));
      param_4[iVar11] = (uVar12 - *(uint2 *)(param_4 + iVar11 + -4) & 0xffff) != 0;
    }
  }
  else if (uVar19 == 0) {
    if (uVar10 <= uVar6 && uVar6 <= uVar18) {
      iVar11 = iVar11 * 10;
      *(xunknown8 *)(param_4 + iVar11) = *(xunknown8 *)param_3;
      *(xunknown2 *)(param_4 + iVar11 + 8) = *(xunknown2 *)(param_3 + 8);
      param_4[iVar11] = 1;
    }
  }
  else {
    uVar7 = (uint4)*(uint1 *)(param_1 + 0xe9);
    if (uVar19 == 2) {
      if (uVar10 <= uVar7 && (uVar7 < uVar18 || uVar6 == uVar18)) {
        iVar13 = iVar11 * 10;
        *(xunknown8 *)(param_4 + iVar13) = *(xunknown8 *)param_3;
        *(xunknown2 *)(param_4 + iVar13 + 8) = *(xunknown2 *)(param_3 + 8);
        uVar14 = *(uint2 *)(param_2 + iVar11 * 8 + 10) - uVar14;
        *(int2 *)(param_4 + iVar13 + 6) = (int2)uVar14;
        param_4[iVar13] = (uVar14 & 0xffff) != 0;
        iVar8 = (int8)(int4)(uVar10 + 1) * 10;
        iVar13 = (uint8)(uVar10 + 1) * 8;
        iVar11 = param_2 + iVar13;
        *(xunknown8 *)(param_4 + iVar8) = *(xunknown8 *)param_3;
        *(xunknown2 *)(param_4 + iVar8 + 8) = *(xunknown2 *)(param_3 + 8);
        *(xunknown2 *)(param_4 + iVar8 + 4) = *(xunknown2 *)(iVar11 + -4);
        iVar3 = *(int2 *)(param_2 + iVar13);
        *(int2 *)(param_4 + iVar8 + 6) = iVar3;
        param_4[iVar8] = iVar3 != 0;
        *(xunknown8 *)(param_4 + iVar8 + 10) = *(xunknown8 *)param_3;
        *(xunknown2 *)(param_4 + iVar8 + 0x12) = *(xunknown2 *)(param_3 + 8);
        *(xunknown2 *)(param_4 + iVar8 + 0xe) = *(xunknown2 *)(iVar11 + 4);
        uVar15 = (uVar12 - *(uint2 *)(param_4 + iVar8 + 6)) - (uint4)*(uint2 *)(param_4 + iVar8 + -4);
        *(int2 *)(param_4 + iVar8 + 0x10) = (int2)uVar15;
        param_4[iVar8 + 10] = (uVar15 & 0xffff) != 0;
      }
    }
    else {
      if (uVar19 != 3) {
        if ((((*puRam000000011d49f728 & 1) == 0) || ((*(uint2 *)*pxRam000000011d49f730 >> 2 & 1) == 0)) ||
           (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 == (code *)0x0)) {
          return 1;
        }
        (*pcVar9)(xRam000000011d49f768,0x705,xRam000000011d49f748,xRam000000011d49f740,0x705,xRam000000011d49f738,
                  uVar19);
        return 1;
      }
      if (uVar10 <= uVar6 && uVar7 <= uVar18) {
        iVar13 = iVar11 * 10;
        *(xunknown8 *)(param_4 + iVar13) = *(xunknown8 *)param_3;
        *(xunknown2 *)(param_4 + iVar13 + 8) = *(xunknown2 *)(param_3 + 8);
        uVar15 = *(uint2 *)(param_2 + iVar11 * 8 + 10) - uVar15;
        *(int2 *)(param_4 + iVar13 + 6) = (int2)uVar15;
        param_4[iVar13] = (uVar15 & 0xffff) != 0;
        iVar8 = (int8)(int4)(uVar10 + 1) * 10;
        iVar13 = (uint8)(uVar10 + 1) * 8;
        *(xunknown8 *)(param_4 + iVar8) = *(xunknown8 *)param_3;
        *(xunknown2 *)(param_4 + iVar8 + 8) = *(xunknown2 *)(param_3 + 8);
        iVar11 = param_2 + iVar13;
        *(xunknown2 *)(param_4 + iVar8 + 4) = *(xunknown2 *)(iVar11 + -4);
        iVar3 = *(int2 *)(param_2 + iVar13);
        *(int2 *)(param_4 + iVar8 + 6) = iVar3;
        param_4[iVar8] = iVar3 != 0;
        *(xunknown8 *)(param_4 + iVar8 + 10) = *(xunknown8 *)param_3;
        *(xunknown2 *)(param_4 + iVar8 + 0x12) = *(xunknown2 *)(param_3 + 8);
        *(xunknown2 *)(param_4 + iVar8 + 0xe) = *(xunknown2 *)(iVar11 + 4);
        iVar3 = *(int2 *)(iVar11 + 8);
        *(int2 *)(param_4 + iVar8 + 0x10) = iVar3;
        param_4[iVar8 + 10] = iVar3 != 0;
        *(xunknown8 *)(param_4 + iVar8 + 0x14) = *(xunknown8 *)param_3;
        *(xunknown2 *)(param_4 + iVar8 + 0x1c) = *(xunknown2 *)(param_3 + 8);
        *(xunknown2 *)(param_4 + iVar8 + 0x18) = *(xunknown2 *)(iVar11 + 0xc);
        uVar15 = ((uVar12 - *(uint2 *)(param_4 + iVar8 + 0x10)) - (uint4)*(uint2 *)(param_4 + iVar8 + 6)) -
                 (uint4)*(uint2 *)(param_4 + iVar8 + -4);
        *(int2 *)(param_4 + iVar8 + 0x1a) = (int2)uVar15;
        param_4[iVar8 + 0x14] = (uVar15 & 0xffff) != 0;
      }
    }
  }
  puVar4 = puRam000000011d49f728;
  uVar17 = 0;
  do {
    if (((*puVar4 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49f730 >> 3 & 1) != 0)) {
      pcVar9 = (code *)func_0x00011ca368dc();
      if (pcVar9 != (code *)0x0) {
        (*pcVar9)(xRam000000011d49f770,xRam000000011d49f740,0x70a,xRam000000011d49f738,uVar17 & 0xffffffff,
                  *(xunknown2 *)(param_4 + 4));
      }
      puVar5 = puRam000000011d49f728;
      if (((*puRam000000011d49f728 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49f730 >> 3 & 1) != 0)) {
        pcVar9 = (code *)func_0x00011ca368dc();
        if (pcVar9 != (code *)0x0) {
          (*pcVar9)(xRam000000011d49f778,xRam000000011d49f740,0x70b,xRam000000011d49f738,uVar17 & 0xffffffff,
                    *(xunknown2 *)(param_4 + 6));
        }
        if ((((*puVar5 & 4) != 0) && ((*(uint2 *)*pxRam000000011d49f730 >> 3 & 1) != 0)) &&
           (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
          (*pcVar9)(xRam000000011d49f780,xRam000000011d49f740,0x70c,xRam000000011d49f738,uVar17 & 0xffffffff,*param_4)
          ;
        }
      }
    }
    uVar17 = uVar17 + 1;
    param_4 = param_4 + 10;
  } while (uVar17 != 4);
  return 0;
}
