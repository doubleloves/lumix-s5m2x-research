
void F_364350(char param_1)

{
  uint2 uVar1;
  uint2 uVar2;
  uint1 uVar3;
  uint4 uVar4;
  char *pcVar5;
  int4 *piVar6;
  int8 iVar7;
  char *pcVar8;
  int2 *piVar9;
  char cVar10;
  char cVar11;
  char cVar12;
  xunknown2 xVar13;
  int2 iVar14;
  int4 iVar15;
  xunknown4 xVar16;
  uint4 uVar17;
  int8 iVar18;
  uint4 uVar19;
  int4 iStack_4;
  
  pcVar5 = pcRam000000011cd9ac80;
  iVar18 = iRam000000011cd9ac78;
  if (*(int4 *)(iRam000000011cd9ac78 + 0xb80) == 1) {
    pcRam000000011cd9ac80[0x560] = '\0';
  }
  else if (pcRam000000011cd9ac80[0x560] != '\0') {
    xVar13 = func_0x00011d1e6760();
    *(xunknown2 *)(iVar18 + 0xa2e) = xVar13;
    piVar9 = piRam000000011cd9ac88;
    pcVar8 = pcRam000000011cd9ac80;
    iVar7 = iRam000000011cd9ac78;
    uVar3 = pcVar5[0x560];
    if (uVar3 == 6) {
      if (*(char *)(iVar18 + 0xaa0) == '\a') {
        *(xunknown2 *)(iVar18 + 0x16ae) = 0;
      }
      else if (*(int4 *)(iVar18 + 0xd64) == 3) {
        *(xunknown2 *)(iVar18 + 0x16ae) = *(xunknown2 *)(iVar18 + 0xb78);
      }
      else {
        *(xunknown2 *)(iVar18 + 0x16ae) = *(xunknown2 *)(iVar18 + 0xb7a);
      }
      func_0x00011cd85690(0x23);
    }
    else if (uVar3 < 7) {
      if (uVar3 == 3) {
code_r0x00011cd9a6c4:
        iVar14 = piRam000000011cd9ac88[7];
        if (iVar14 == 0) {
code_r0x00011cd9a780:
          pcRam000000011cd9ac80[0x560] = '\0';
        }
        else {
          *(bool *)(iRam000000011cd9ac78 + 0xa78) = pcRam000000011cd9ac80[0x578] == '\x01';
          if ((*(char *)(iVar7 + 0xaa0) == '\b') && (iVar14 == 0x7fff)) {
            piVar9[7] = 0x7fff;
          }
          if (uVar3 == 10) {
            *(xunknown4 *)(iRam000000011cd9ac78 + 0xa24) = *(xunknown4 *)(pcRam000000011cd9ac80 + 0xc);
code_r0x00011cd9a910:
            xVar13 = func_0x00011cdc04c0();
            *(xunknown2 *)(iRam000000011cd9ac78 + 0xa2e) = xVar13;
          }
          else if (((*(int4 *)(iRam000000011cd9ac78 + 0x14f8) == 0x101) &&
                   (*(int2 *)(iRam000000011cd9ac78 + 0xba4) == -0xfff)) &&
                  ((*(int4 *)(iRam000000011cd9ac78 + 0xca8) == 5 ||
                   (((*(char *)(iRam000000011cd9ac90 + 0x10a) == '\x01' &&
                     (*(char *)(iRam000000011cd9ac78 + 0xd19) != '\0')) &&
                    (*(char *)(iRam000000011cd9ac90 + 0x1e2) == '\0')))))) {
            *(xunknown4 *)(iRam000000011cd9ac78 + 0xa24) = 0x3c00;
          }
          else {
            xVar16 = func_0x00011d1cb4c0();
            *(xunknown4 *)(iRam000000011cd9ac78 + 0xa24) = xVar16;
            if (pcRam000000011cd9ac80[0x560] == '\n') goto code_r0x00011cd9a910;
          }
          piVar9 = piRam000000011cd9ac88;
          iVar18 = iRam000000011cd9ac78;
          *(int2 *)(iRam000000011cd9ac78 + 0xa1c) = piRam000000011cd9ac88[6];
          iVar14 = piVar9[7];
          *(int2 *)(iVar18 + 0xa1e) = iVar14;
          *(int2 *)(iVar18 + 0x16ae) = piVar9[5];
          *(int2 *)(pcRam000000011cd9ac80 + 0x572) = iVar14;
          func_0x00011cd85690(0x20);
          piVar9[7] = 0;
        }
      }
      else if (uVar3 < 4) {
        if (uVar3 == 1) goto code_r0x00011cd9a790;
        if (uVar3 == 2) goto code_r0x00011cd9a950;
      }
      else if (uVar3 == 4) {
        iStack_4 = (int4)*piRam000000011cd9ac88;
        func_0x00011cd5b580(&iStack_4);
        iVar18 = (int8)(int2)iStack_4;
        *piVar9 = (int2)iStack_4;
        iVar14 = piVar9[2];
        iStack_4 = -(int4)iVar14;
        if (-1 < iVar14) {
          iStack_4 = (int4)iVar14;
        }
        func_0x00011cd5b600(iVar18,&iStack_4);
        iVar14 = piVar9[2];
        iVar15 = -(int4)iVar14;
        if (-1 < iVar14) {
          iVar15 = (int4)iVar14;
        }
        if (iStack_4 < iVar15) {
          iVar15 = -iStack_4;
          if (0 < iVar14) {
            iVar15 = iStack_4;
          }
          piVar9[2] = (int2)iVar15;
        }
        cVar11 = func_0x00011d1cd300();
        iVar18 = iRam000000011cd9ac78;
        if (cVar11 == '\0') {
          iVar15 = (int4)piRam000000011cd9ac88[2];
          cVar11 = (char)piRam000000011cd9ac88[8];
code_r0x00011cd9a640:
          *(int2 *)(iRam000000011cd9ac78 + 0xa30) = *piRam000000011cd9ac88;
          *(char *)(iVar18 + 0xa34) = cVar11;
          if (cVar11 == '\0') goto code_r0x00011cd9a4f8;
code_r0x00011cd9a658:
          iVar14 = (int2)(iVar15 / 2);
        }
        else {
          iVar14 = piRam000000011cd9ac88[2];
          iVar15 = (int4)iVar14;
          cVar11 = (char)piRam000000011cd9ac88[8];
          if (*(char *)((int8)piRam000000011cd9ac88 + 0xed) == '\0') goto code_r0x00011cd9a640;
          if (iVar14 < 0) {
            if (cVar11 == '\0') {
              *(int2 *)(iRam000000011cd9ac78 + 0xa30) = *piRam000000011cd9ac88;
              *(xunknown1 *)(iVar18 + 0xa34) = 0;
              goto code_r0x00011cd9a4f8;
            }
            *(xunknown2 *)(iRam000000011cd9ac78 + 0xa30) = 0;
            *(xunknown1 *)(iVar18 + 0xa34) = 1;
            goto code_r0x00011cd9a658;
          }
          if (iVar14 == 0) goto code_r0x00011cd9a640;
          if (cVar11 != '\0') {
            *(int2 *)(iRam000000011cd9ac78 + 0xa30) = *piRam000000011cd9ac88;
            *(xunknown1 *)(iVar18 + 0xa34) = 1;
            goto code_r0x00011cd9a658;
          }
          *(xunknown2 *)(iRam000000011cd9ac78 + 0xa30) = 0;
          *(xunknown1 *)(iVar18 + 0xa34) = 0;
code_r0x00011cd9a4f8:
          uVar1 = (uint2)iVar15 & 1;
          uVar2 = -uVar1;
          if (-1 < iVar15) {
            uVar2 = uVar1;
          }
          iVar14 = uVar2 + (int2)(iVar15 / 2);
        }
        iVar18 = iRam000000011cd9ac78;
        *(int2 *)(iRam000000011cd9ac78 + 0xa32) = iVar14;
        *(int2 *)(iVar18 + 0x16ae) = piRam000000011cd9ac88[5];
        func_0x00011cd85690(0x1f);
      }
      else if (uVar3 == 5) {
        if (*(char *)(iVar18 + 0xaa0) == '\b') goto code_r0x00011cd9a780;
        xVar16 = func_0x00011d1cb3f0();
        uVar17 = *(uint4 *)(pcVar5 + 0x594);
        xVar13 = (xunknown2)(uVar17 / 5);
        *(xunknown4 *)(iVar18 + 0xa24) = xVar16;
        iVar18 = iRam000000011cd9ac78;
        if (0x4ffff < uVar17) {
          xVar13 = 0xffff;
        }
        *(xunknown2 *)(iRam000000011cd9ac78 + 0xa36) = xVar13;
        xVar13 = *(xunknown2 *)(iVar18 + 0xb7a);
        if (*(int4 *)(iVar18 + 0xd64) == 3) {
          xVar13 = *(xunknown2 *)(iVar18 + 0xb78);
        }
        *(xunknown2 *)(iVar18 + 0x16ae) = xVar13;
        func_0x00011cd85690(0x21);
      }
    }
    else if (uVar3 < 10) {
      if (uVar3 < 8) {
        if (*(char *)(iVar18 + 0xaa0) == '\x01') {
          xVar13 = *(xunknown2 *)(pcVar5 + 0x84);
        }
        else {
          xVar13 = *(xunknown2 *)(pcVar5 + 0x5a4);
          *(char *)(iVar18 + 0xa2a) = pcVar5[0x5a6];
          *(xunknown2 *)(iVar18 + 0xa2c) = *(xunknown2 *)(pcVar5 + 0x5a8);
        }
        iVar7 = iRam000000011cd9ac78;
        *(xunknown2 *)(iRam000000011cd9ac78 + 0x16ae) = *(xunknown2 *)(iVar18 + 0xb7a);
        *(xunknown2 *)(iVar7 + 0xa28) = xVar13;
        func_0x00011cd85690(0x22);
      }
      else {
code_r0x00011cd9a790:
        cVar11 = *(char *)(iRam000000011cd9ac78 + 0xaa0);
        if (cVar11 == '\b') {
          iVar14 = (int2)*(xunknown4 *)(pcRam000000011cd9ac80 + 0x57c) -
                   (int2)*(xunknown4 *)(pcRam000000011cd9ac80 + 0x38);
          *(int2 *)(iRam000000011cd9ac78 + 0xa1e) = iVar14;
          pcVar8[0x560] = '\x03';
          *(int2 *)(pcVar8 + 0x572) = iVar14;
          func_0x00011cd85690(0x20);
        }
        else {
          if ((uVar3 == 9) && (*(int4 *)(pcRam000000011cd9ac80 + 0x6f0) != 1)) {
            *(xunknown4 *)(iRam000000011cd9ac78 + 0xa24) = *(xunknown4 *)(pcRam000000011cd9ac80 + 0xc);
            *(bool *)(iVar7 + 0xa20) = *pcVar8 == '\x01';
            *(xunknown4 *)(iVar7 + 0xa18) = *(xunknown4 *)(pcVar8 + 0x57c);
            cVar10 = '\t';
            cVar12 = '\t';
            if (cVar11 == '\a') {
code_r0x00011cd9a934:
              *(xunknown2 *)(iRam000000011cd9ac78 + 0x16ae) = 0;
            }
            else {
code_r0x00011cd9a7e0:
              cVar12 = cVar10;
              if (*(int4 *)(iRam000000011cd9ac78 + 0xd64) == 3) {
                *(xunknown2 *)(iRam000000011cd9ac78 + 0x16ae) = *(xunknown2 *)(iRam000000011cd9ac78 + 0xb78);
              }
              else {
                *(xunknown2 *)(iRam000000011cd9ac78 + 0x16ae) = *(xunknown2 *)(iRam000000011cd9ac78 + 0xb7a);
              }
            }
            if (cVar12 == '\t') {
              if (*(int4 *)(pcRam000000011cd9ac80 + 0x6f0) == 1) {
                *(xunknown2 *)(iRam000000011cd9ac78 + 0xa2e) = *(xunknown2 *)(pcRam000000011cd9ac80 + 0x708);
              }
              else {
                xVar13 = func_0x00011cdc04c0();
                *(xunknown2 *)(iRam000000011cd9ac78 + 0xa2e) = xVar13;
              }
            }
          }
          else {
            xVar16 = func_0x00011d1cb3f0();
            pcVar5 = pcRam000000011cd9ac80;
            iVar18 = iRam000000011cd9ac78;
            cVar11 = *(char *)(iRam000000011cd9ac78 + 0xaa0);
            *(bool *)(iRam000000011cd9ac78 + 0xa20) = *pcRam000000011cd9ac80 == '\x01';
            *(xunknown4 *)(iVar18 + 0xa24) = xVar16;
            cVar10 = pcVar5[0x560];
            *(xunknown4 *)(iVar18 + 0xa18) = *(xunknown4 *)(pcVar5 + 0x57c);
            cVar12 = cVar10;
            if (cVar11 == '\a') goto code_r0x00011cd9a934;
            if (cVar10 != '\b') goto code_r0x00011cd9a7e0;
            *(int2 *)(iVar18 + 0x16ae) = piRam000000011cd9ac88[5];
          }
          func_0x00011cd85690(0x1d);
        }
      }
    }
    else {
      if (uVar3 == 10) goto code_r0x00011cd9a6c4;
      if (uVar3 != 0xb) goto code_r0x00011cd9a394;
code_r0x00011cd9a950:
      cVar11 = *(char *)(iRam000000011cd9ac78 + 0xaa0);
      if (cVar11 == '\b') {
        cVar11 = func_0x00011d1cc670();
        if ((cVar11 == '\0') && (pcRam000000011cd9ac80[0x564] == '\x02')) {
          cVar11 = func_0x00011d1cccf0();
          if (cVar11 == '\x01') goto code_r0x00011cd9a780;
          cVar11 = *(char *)(iVar7 + 0xaa0);
        }
        else {
          cVar11 = *(char *)(iRam000000011cd9ac78 + 0xaa0);
        }
        pcVar5 = pcRam000000011cd9ac80;
        iVar18 = iRam000000011cd9ac78;
        cVar10 = *pcRam000000011cd9ac80 == '\x01';
        *(char *)(iRam000000011cd9ac78 + 0xa21) = cVar10;
        uVar17 = *(uint4 *)(pcVar5 + 0xc);
        xVar16 = *(xunknown4 *)(pcVar5 + 0x57c);
        *(xunknown4 *)(iVar18 + 0xa14) = xVar16;
        *(xunknown4 *)(iVar18 + 0xa18) = xVar16;
        *(uint4 *)(iVar18 + 0xa24) = uVar17;
        if (cVar11 == '\a') goto code_r0x00011cd9aa10;
        if (cVar11 != '\b') goto code_r0x00011cd9a990;
        uVar17 = func_0x00011d1cae40();
        uVar17 = ((uVar17 & 0xffff) * 10000) / 0x2e68;
        uVar19 = uVar17 * 100000;
        if (uVar17 == 0) {
          uVar19 = 100000;
        }
        uVar17 = *(uint4 *)(pcVar5 + 0xc);
        uVar4 = 0;
        if (uVar19 != 0) {
          uVar4 = ((uint4)*(uint2 *)(pcVar5 + 0x728) * uVar17 * 10) / uVar19;
        }
        if (uVar4 == 0) {
          uVar4 = 1;
        }
        *(uint4 *)(iVar18 + 0xa24) = uVar4;
        pcVar5 = pcRam000000011cd9ac80;
        if (pcRam000000011cd9ac80[0x564] == '\x02') {
          cVar11 = func_0x00011d1cccf0();
          if (cVar11 == '\x01') {
            uVar19 = *(uint4 *)(iRam000000011cd9ac78 + 0xa24);
            if (*(uint4 *)(pcVar5 + 0x56c) == uVar19) goto code_r0x00011cd9a780;
            cVar10 = *(char *)(iRam000000011cd9ac78 + 0xa21);
            uVar17 = *(uint4 *)(pcVar5 + 0xc);
            goto code_r0x00011cd9a9ac;
          }
          uVar17 = *(uint4 *)(pcVar5 + 0xc);
        }
        cVar10 = *(char *)(iRam000000011cd9ac78 + 0xa21);
        uVar19 = *(uint4 *)(iRam000000011cd9ac78 + 0xa24);
      }
      else {
        cVar10 = *pcRam000000011cd9ac80 == '\x01';
        *(char *)(iRam000000011cd9ac78 + 0xa21) = cVar10;
        xVar16 = *(xunknown4 *)(pcVar8 + 0x57c);
        uVar17 = *(uint4 *)(pcVar8 + 0xc);
        *(xunknown4 *)(iVar7 + 0xa14) = xVar16;
        *(xunknown4 *)(iVar7 + 0xa18) = xVar16;
        *(uint4 *)(iVar7 + 0xa24) = uVar17;
        if (cVar11 == '\a') {
code_r0x00011cd9aa10:
          iVar18 = iRam000000011cd9ac78;
          uVar19 = (uVar17 + 0x32) / 100;
          *(xunknown2 *)(iRam000000011cd9ac78 + 0x16ae) = 0;
          *(uint4 *)(iVar18 + 0xa24) = (uVar17 + 0x32) / 100;
        }
        else {
code_r0x00011cd9a990:
          uVar19 = uVar17;
          if (*(int4 *)(iRam000000011cd9ac78 + 0xd64) == 3) {
            *(xunknown2 *)(iRam000000011cd9ac78 + 0x16ae) = *(xunknown2 *)(iRam000000011cd9ac78 + 0xb78);
          }
          else {
            *(xunknown2 *)(iRam000000011cd9ac78 + 0x16ae) = *(xunknown2 *)(iRam000000011cd9ac78 + 0xb7a);
          }
        }
      }
code_r0x00011cd9a9ac:
      pcVar5 = pcRam000000011cd9ac80;
      *(uint4 *)(pcRam000000011cd9ac80 + 0x568) = uVar17;
      *(uint4 *)(pcVar5 + 0x56c) = uVar19;
      cVar11 = -1;
      if (cVar10 == '\x01') {
        cVar11 = '\x01';
      }
      pcVar5[0x570] = cVar11;
      func_0x00011cd85690(0x1e);
    }
  }
code_r0x00011cd9a394:
  if ((((*(int4 *)(iRam000000011cd9ac78 + 0xd3c) == 0) && (*(int4 *)(iRam000000011cd9ac78 + 0xd38) != 1)) &&
      (((uint1)pcRam000000011cd9ac80[0x6fd] >> 5 & 1) == 0)) || (param_1 == '\x03')) {
    if ((*(uint1 *)(iRam000000011cd9ac78 + 0x1484) & 1) == 0) {
      func_0x00011cd85690(0x38);
    }
  }
  else if ((*(uint1 *)(iRam000000011cd9ac78 + 0x1484) & 1) != 0) {
    if (*(char *)(iRam000000011cd9ac78 + 0x1810) == 'g' || *(char *)(iRam000000011cd9ac78 + 0x1810) == '\x1c') {
      func_0x00011d1f0410(1);
    }
    else {
      func_0x00011d1f0410(0);
    }
    func_0x00011cd85690(0x39);
    pcVar5 = pcRam000000011cd9ac80;
    pcRam000000011cd9ac80[0x578] = '\0';
    cVar11 = pcVar5[0x560];
    goto joined_r0x00011cd9a3d4;
  }
  pcVar5 = pcRam000000011cd9ac80;
  pcRam000000011cd9ac80[0x578] = '\0';
  cVar11 = pcVar5[0x560];
joined_r0x00011cd9a3d4:
  if (((cVar11 == '\0') || (pcVar5[0x564] = cVar11, cVar11 == '\x02')) ||
     (pcVar5[0x568] = '\0', pcVar5[0x569] = '\0', pcVar5[0x56a] = '\0', pcVar5[0x56b] = '\0', cVar11 != '\x04')) {
    *(xunknown1 *)(piRam000000011cd9ac88 + 0x76) = 0;
    cVar10 = *(char *)(iRam000000011cd9ac78 + 0xaa0);
    pcVar5 = pcRam000000011cd9ac98;
    piVar6 = piRam000000011cd9aca0;
  }
  else {
    pcVar5[0x574] = (char)piRam000000011cd9ac88[8];
    *(xunknown1 *)(piRam000000011cd9ac88 + 0x76) = 1;
    cVar10 = *(char *)(iRam000000011cd9ac78 + 0xaa0);
    pcVar5 = pcRam000000011cd9ac98;
    piVar6 = piRam000000011cd9aca0;
  }
  pcRam000000011cd9ac98 = pcVar5;
  piRam000000011cd9aca0 = piVar6;
  if (cVar10 == '\b') {
    if (*pcVar5 == '\0') {
      if ((uint1)(cVar11 - 2U) < 2 || cVar11 == '\n') {
        *pcVar5 = '\x01';
        *piVar6 = 1;
        return;
      }
    }
    else {
      cVar11 = func_0x00011d1cccf0();
      piVar6 = piRam000000011cd9aca0;
      if (cVar11 == '\x01') {
        *pcVar5 = '\0';
        *piVar6 = 0;
      }
      else {
        *piRam000000011cd9aca0 = *piRam000000011cd9aca0 + 1;
      }
    }
  }
  return;
}
