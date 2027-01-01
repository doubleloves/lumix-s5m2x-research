
char F_A23B40(int4 *param_1,int4 *param_2)

{
  int4 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 uVar5;
  int4 iVar6;
  int4 iVar7;
  uint4 uVar8;
  char cVar9;
  code *pcVar10;
  int4 iVar11;
  int4 iVar12;
  uint4 uVar13;
  int4 iVar14;
  uint4 uVar15;
  char cVar16;
  int4 iVar17;
  uint4 uVar18;
  
  if (param_1 == (int4 *)0x0) {
    if ((((*puRam000000011d45a338 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011d45a358,0x12f5,xRam000000011d45a350,xRam000000011d45a348);
    }
    return '\x02';
  }
  if (param_2 == (int4 *)0x0) {
    if ((*puRam000000011d45a338 & 1) == 0) {
      return '\x02';
    }
    if ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) == 0) {
      return '\x02';
    }
    pcVar10 = (code *)func_0x00011ca368dc();
    if (pcVar10 == (code *)0x0) {
      return '\x02';
    }
    (*pcVar10)(xRam000000011d45a360,0x12fa,xRam000000011d45a350,xRam000000011d45a348);
    return '\x02';
  }
  uVar2 = param_1[1];
  if ((uVar2 & 1) != 0) {
    if ((((*puRam000000011d45a338 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011d45a368,0x1300,xRam000000011d45a350,xRam000000011d45a348,0x1300,uVar2);
    }
    return '\x03';
  }
  uVar3 = param_1[3];
  if ((uVar3 & 1) != 0) {
    if ((*puRam000000011d45a338 & 1) == 0) {
      return '\x03';
    }
    if ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) == 0) {
      return '\x03';
    }
    pcVar10 = (code *)func_0x00011ca368dc();
    if (pcVar10 == (code *)0x0) {
      return '\x03';
    }
    (*pcVar10)(xRam000000011d45a370,0x1304,xRam000000011d45a350,xRam000000011d45a348,0x1304,uVar3);
    return '\x03';
  }
  uVar4 = param_1[5];
  if ((uVar4 & 1) == 0) {
    if ((((*puRam000000011d45a338 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011d45a368,0x1308,xRam000000011d45a350,xRam000000011d45a348,0x1308,uVar4);
    }
    return '\x01';
  }
  uVar5 = param_1[7];
  if (uVar5 == 0) {
    if ((*puRam000000011d45a338 & 1) == 0) {
      return '\x01';
    }
    if ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) == 0) {
      return '\x01';
    }
    pcVar10 = (code *)func_0x00011ca368dc();
    if (pcVar10 == (code *)0x0) {
      return '\x01';
    }
    (*pcVar10)(xRam000000011d45a378,0x130c,xRam000000011d45a350,xRam000000011d45a348,0x130c,0);
    return '\x01';
  }
  iVar17 = param_1[6];
  if (iVar17 == 0) {
    if ((*puRam000000011d45a338 & 1) == 0) {
      return '\x01';
    }
    if ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) == 0) {
      return '\x01';
    }
    pcVar10 = (code *)func_0x00011ca368dc();
    if (pcVar10 == (code *)0x0) {
      return '\x01';
    }
    (*pcVar10)(xRam000000011d45a380,0x1310,xRam000000011d45a350,xRam000000011d45a348,0x1310,0);
    return '\x01';
  }
  uVar18 = param_1[10];
  if (uVar18 == 0) {
    if ((*puRam000000011d45a338 & 1) == 0) {
      return '\x01';
    }
    if ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) == 0) {
      return '\x01';
    }
    pcVar10 = (code *)func_0x00011ca368dc();
    if (pcVar10 == (code *)0x0) {
      return '\x01';
    }
    (*pcVar10)(xRam000000011d45a388,0x1314,xRam000000011d45a350,xRam000000011d45a348,0x1314,0);
    return '\x01';
  }
  if ((uVar5 & 1) != 0) {
    if ((((*puRam000000011d45a338 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011d45a378,0x1318,xRam000000011d45a350,xRam000000011d45a348,0x1318,uVar5);
    }
    return '\x03';
  }
  if (iVar17 < (int4)uVar18) {
    if ((*puRam000000011d45a338 & 1) == 0) {
      return '\x01';
    }
    if ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) == 0) {
      return '\x01';
    }
    pcVar10 = (code *)func_0x00011ca368dc();
    if (pcVar10 == (code *)0x0) {
      return '\x01';
    }
    (*pcVar10)(xRam000000011d45a390,0x131c,xRam000000011d45a350,xRam000000011d45a348,0x131c,uVar18,iVar17);
    return '\x01';
  }
  if (iVar17 == uVar18 + 1) {
    iVar17 = 0x1000;
    uVar18 = 0xfff;
  }
  iVar7 = iVar17 - uVar18;
  iVar11 = *param_1;
  iVar12 = param_1[2];
  iVar1 = param_1[8];
  iVar6 = 0;
  if (iVar17 != 0) {
    iVar6 = param_1[4] / iVar17;
  }
  iVar6 = param_1[4] - iVar6 * iVar17;
  iVar14 = iVar11 - iVar1;
  if (iVar14 < 0) {
    iVar12 = (iVar11 + iVar12) - iVar1;
    iVar14 = 0;
    iVar11 = iVar1;
  }
  iVar12 = (iVar12 + iVar1) - iVar11;
  uVar8 = uVar2 - param_1[9];
  iVar1 = 0;
  if (iVar17 != 0) {
    iVar1 = ((iVar11 - iVar6) + iVar17 + -1) / iVar17;
  }
  iVar6 = iVar6 + iVar1 * iVar17;
  uVar13 = iVar6 - iVar11;
  uVar15 = uVar18;
  if (iVar7 < (int4)uVar13) {
    uVar15 = (iVar6 - iVar7) - iVar11;
    uVar13 = uVar15 & 1;
    if ((uVar15 & 1) == 0) {
      uVar15 = uVar15 - 1;
    }
    else {
      uVar13 = 0;
    }
  }
  cVar9 = '\x03';
  if ((uVar8 & 1) == 0) {
    cVar9 = '\0';
  }
  iVar17 = iVar12 + iVar14;
  cVar16 = '\x05';
  if ((iVar14 < 0x4000) && (cVar16 = cVar9, 0x36d3 < iVar17)) {
    cVar16 = '\x05';
  }
  iVar1 = uVar3 + uVar8 + -1;
  *param_2 = iVar14;
  param_2[1] = iVar17 + -1;
  param_2[2] = uVar8;
  param_2[3] = iVar1;
  if (((int4)uVar8 < 0x4000) && ((int4)(uVar3 + uVar8) < 0x248c)) {
    if (cVar16 == '\0') {
      param_2[4] = iVar14;
      param_2[5] = iVar17 + -1;
      param_2[6] = uVar8;
      param_2[7] = iVar1;
      cVar16 = '\x05';
      if ((iVar17 < 0x36d4 && iVar14 < 0x4000) && (cVar16 = cVar9, cVar9 == '\0')) {
        iVar17 = 0;
        if (uVar5 != 0) {
          iVar17 = (int4)uVar4 / (int4)uVar5;
        }
        iVar17 = uVar4 - iVar17 * uVar5;
        uVar3 = uVar5 - 1;
        iVar1 = 0;
        if (uVar5 != 0) {
          iVar1 = (int4)((uVar2 - iVar17) + uVar3) / (int4)uVar5;
        }
        uVar2 = (iVar17 + iVar1 * uVar5) - uVar2;
        cVar16 = uVar3 == 1 || ((uVar3 & 1) == 0 || ((uVar2 & 1) == 0 || ((uVar15 & 1) == 0 || (uVar18 & 1) == 0)));
        if (0x7f < (int4)uVar13) {
          cVar16 = '\x05';
        }
        if (0xfff < (int4)uVar18 || 0xfff < (int4)uVar15) {
          cVar16 = '\x05';
        }
        if (0x1f < iVar7) {
          cVar16 = '\x05';
        }
        if ((uVar3 & 1) == 0) {
          cVar16 = '\x01';
        }
        if (0x1ff < (int4)uVar2) {
          cVar16 = '\x05';
        }
        param_2[8] = uVar13;
        param_2[9] = uVar15;
        param_2[10] = uVar18;
        param_2[0xb] = iVar7;
        param_2[0xc] = uVar2;
        param_2[0xd] = uVar3;
        if ((int4)uVar3 < 0x400) {
          if (cVar16 == '\0') goto code_r0x00011d45a11c;
        }
        else {
          cVar16 = '\x05';
        }
        if ((((*puRam000000011d45a338 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) != 0)) &&
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
          (*pcVar10)(xRam000000011d45a3a8,0x13e4,xRam000000011d45a350,xRam000000011d45a348,0x13e4,uVar13,uVar2,uVar15,
                     uVar18,iVar7,uVar3,cVar16);
        }
      }
      else if (((*puRam000000011d45a338 & 1) != 0) &&
              (((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) != 0 &&
               (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)))) {
        (*pcVar10)(xRam000000011d45a3a0,0x13a1,xRam000000011d45a350,xRam000000011d45a348,0x13a1,iVar14,uVar8,iVar12,
                   uVar3,cVar16);
      }
      goto code_r0x00011d45a11c;
    }
  }
  else {
    cVar16 = '\x05';
  }
  if ((((*puRam000000011d45a338 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45a340 >> 2 & 1) != 0)) &&
     (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
    (*pcVar10)(xRam000000011d45a398,0x137b,xRam000000011d45a350,xRam000000011d45a348,0x137b,iVar14,uVar8,iVar12,uVar3,
               cVar16);
  }
code_r0x00011d45a11c:
  *(xunknown1 *)(param_2 + 0xe) = 0;
  return cVar16;
}
