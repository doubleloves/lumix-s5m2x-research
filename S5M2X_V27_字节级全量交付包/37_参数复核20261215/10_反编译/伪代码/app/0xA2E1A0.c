
xunknown8 F_A2E1A0(int2 param_1)

{
  int8 iVar1;
  int8 iVar2;
  int8 iVar3;
  uint4 uVar4;
  int8 iVar5;
  uint4 uVar6;
  int4 iVar7;
  int8 iVar8;
  code *pcVar9;
  int8 iVar10;
  uint8 uVar11;
  int8 iVar12;
  uint4 uVar13;
  uint4 uVar14;
  xunknown4 xVar15;
  int8 iVar16;
  xunknown1 xStack_d;
  char cStack_c;
  char cStack_b;
  uint4 auStack_8 [2];
  
  iVar12 = (int8)param_1;
  auStack_8[0] = 0;
  auStack_8[1] = 1;
  iVar10 = iRam000000011d4645c8 + iVar12 * 0x2d0;
  uVar11 = (uint8)*(uint4 *)(iVar10 + 8);
  if ((*(char *)(iVar10 + 0x124) != '\x02' || (*(uint4 *)(iVar10 + 8) & 0xff) != 1) ||
     (*(int2 *)(iVar10 + 0x138) != 0x303)) {
    func_0x00011d462a90(iVar12,&xStack_d);
    iVar10 = iRam000000011d4645c8;
    uVar13 = (uint4)(cStack_c != -1);
    if (cStack_b == -1) {
      if (cStack_c == -1) {
        return 0;
      }
    }
    else {
      uVar14 = (uint4)(cStack_c != -1);
      uVar13 = uVar14 + 1;
      auStack_8[(int4)uVar14] = 1;
    }
    iVar16 = 0;
    uVar14 = 0;
    iVar1 = iRam000000011d4645c8 + iVar12 * 0x2d0;
    uVar11 = uVar11 & 0xff;
    do {
      uVar4 = auStack_8[iVar16];
      xVar15 = (xunknown4)iVar16;
      if (uVar4 == 0) {
        uVar6 = (uint4)cStack_c;
        if (cStack_c == '\0') {
          uVar6 = 0;
          uVar14 = 0;
          goto code_r0x00011d46428c;
        }
        if (cStack_c != '\x02') goto code_r0x00011d464288;
code_r0x00011d464340:
        iVar7 = *(int4 *)(*(int8 *)(iVar10 + (int8)*(int2 *)(iVar1 + 0x52) * 0x2d0 + 0x28) + 0x28);
        uVar14 = uVar6;
      }
      else {
        uVar6 = (uint4)cStack_b;
        if ((cStack_b == '\x01') || (cStack_b == '\x03')) goto code_r0x00011d464340;
code_r0x00011d464288:
        uVar6 = uVar14 & 0xff;
code_r0x00011d46428c:
        iVar7 = *(int4 *)(*(int8 *)(iVar10 + (int8)*(int2 *)(iVar1 + 0x52) * 0x2d0 + 0x28) + 0x28);
      }
      if ((iVar7 == 5) &&
         (iVar7 = func_0x00011ca3647c(0x33,uVar6,
                                      *(xunknown8 *)(iRam000000011d4645d0 + (uVar11 * 3 + (uint8)uVar4) * 8),0,0),
         iVar7 != 0)) {
        if (((*puRam000000011d4645d8 & 1) != 0) &&
           (((*(uint2 *)*pxRam000000011d4645e0 >> 2 & 1) != 0 &&
            (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)))) {
          (*pcVar9)(xRam000000011d464600,0x10b1,xRam000000011d4645f8,xRam000000011d4645f0,0x10b1,xRam000000011d4645e8,
                    iVar7,(int8)*(int2 *)(iVar1 + 4),xVar15);
        }
        return 1;
      }
      iVar5 = iRam000000011d4645c8;
      iVar2 = iRam000000011d4645c8 + iVar12 * 0x2d0;
      iVar7 = func_0x00011ca3647c(0x33,uVar6,*(xunknown8 *)(*(int8 *)(iVar2 + 0x28) + 0x10),0,1);
      if (iVar7 != 0) {
        if ((*puRam000000011d4645d8 & 1) == 0) {
          return 1;
        }
        if ((*(uint2 *)*pxRam000000011d4645e0 >> 2 & 1) == 0) {
          return 1;
        }
        pcVar9 = (code *)func_0x00011ca368dc();
        if (pcVar9 == (code *)0x0) {
          return 1;
        }
        (*pcVar9)(xRam000000011d464608,0x10bb,xRam000000011d4645f8,xRam000000011d4645f0,0x10bb,xRam000000011d4645e8,
                  iVar7,(int8)*(int2 *)(iVar2 + 4),xVar15);
        return 1;
      }
      if ((((*(int2 *)(iVar2 + 0x5a) != -1) &&
           (iVar8 = (int8)*(int2 *)(iVar2 + 0x5a) * 0x2d0, iVar3 = iVar5 + iVar8, *(int4 *)(iVar5 + iVar8) == 1)) &&
          (*(char *)(iVar3 + 0xc) != '\x01')) &&
         ((*(int4 *)(*(int8 *)(iVar3 + 0x28) + 0x28) == 5 &&
          (iVar7 = func_0x00011ca3647c(0x33,uVar6,
                                       (uint8)*(uint4 *)(iRam000000011d464618 + uVar11 * 0x10 + 0xc) +
                                       *(int8 *)(iRam000000011d464610 + (uVar11 * 3 + (uint8)uVar4) * 8),1,0),
          iVar7 != 0)))) {
        if ((*puRam000000011d4645d8 & 1) == 0) {
          return 1;
        }
        if ((*(uint2 *)*pxRam000000011d4645e0 >> 2 & 1) == 0) {
          return 1;
        }
        pcVar9 = (code *)func_0x00011ca368dc();
        if (pcVar9 == (code *)0x0) {
          return 1;
        }
        (*pcVar9)(xRam000000011d464620,0x10ce,xRam000000011d4645f8,xRam000000011d4645f0,0x10ce,xRam000000011d4645e8,
                  iVar7,(int8)*(int2 *)(iVar2 + 4),xVar15);
        return 1;
      }
      iVar16 = iVar16 + 1;
    } while (((uint4)iVar16 & 0xff) < uVar13);
  }
  return 0;
}
