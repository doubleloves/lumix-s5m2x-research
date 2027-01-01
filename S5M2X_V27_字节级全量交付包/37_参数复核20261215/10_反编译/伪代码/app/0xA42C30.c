
void F_A42C30(xunknown4 param_1)

{
  uint4 uVar1;
  uint1 uVar2;
  uint1 uVar3;
  uint1 uVar4;
  uint1 uVar5;
  xunknown4 xVar6;
  int2 iVar7;
  uint1 uVar8;
  uint4 uVar9;
  code *pcVar10;
  char *pcVar11;
  int8 iVar12;
  int4 iVar13;
  uint1 uVar14;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d479270 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d479278 >> 3 & 1) != 0)) &&
     (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
    (*pcVar10)(xRam000000011d479290,xRam000000011d479288,0xe54,xRam000000011d479280,0);
  }
  iVar12 = iRam000000011d479298 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar12 + 8) != 0) {
    if ((((*puRam000000011d479270 & 1) != 0) && ((*(uint2 *)*pxRam000000011d479278 >> 2 & 1) != 0)) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011d4792a8,0xe5a,xRam000000011d4792a0,xRam000000011d479288,0xe5a,xRam000000011d479280,
                 param_1,*(xunknown4 *)(iVar12 + 8),0);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar6 = *pxRam000000011d4792b0;
  do {
    func_0x00011ca364bc(xVar6,0x1ff,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(xVar6,~uStack_4);
    uVar9 = uStack_4;
    if ((uStack_4 & 0xff) != 0) {
      iVar7 = *piRam000000011d4792b8;
      uVar1 = uStack_4 & 2;
      iVar13 = (int4)iVar7;
      if ((uStack_4 & 1) == 0) {
        uVar14 = 0;
code_r0x00011d4790e0:
        if (((uVar1 != 0) && (uVar14 = uVar14 | 2, (*puRam000000011d479270 >> 3 & 1) != 0)) &&
           (((*(uint2 *)*pxRam000000011d479278 >> 3 & 1) != 0 &&
            (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)))) {
          (*pcVar10)(xRam000000011d4792d0,xRam000000011d4792c0,0xfce,xRam000000011d479280,
                     (int8)*(int2 *)(iRam000000011d479298 + (int8)iVar13 * 0x2d0 + 4),0);
        }
code_r0x00011d479140:
        if ((uVar9 >> 2 & 1) != 0) {
          if ((*puRam000000011d479270 >> 3 & 1) != 0) goto code_r0x00011d478d80;
          uVar14 = uVar14 | 4;
        }
      }
      else if ((*puRam000000011d479270 >> 3 & 1) == 0) {
        if (uVar1 != 0) {
code_r0x00011d479170:
          uVar14 = 3;
          goto code_r0x00011d479140;
        }
        if ((uStack_4 >> 2 & 1) == 0) {
code_r0x00011d47917c:
          uVar14 = 1;
        }
        else {
          uVar14 = 5;
        }
      }
      else {
        if ((*(uint2 *)*pxRam000000011d479278 >> 3 & 1) != 0) {
          pcVar10 = (code *)func_0x00011ca368dc();
          if (pcVar10 == (code *)0x0) {
            uVar14 = 1;
          }
          else {
            uVar14 = 1;
            (*pcVar10)(xRam000000011d4792c8,xRam000000011d4792c0,0xfc0,xRam000000011d479280,
                       (int8)*(int2 *)(iRam000000011d479298 + (int8)iVar13 * 0x2d0 + 4),0);
          }
          goto code_r0x00011d4790e0;
        }
        if (uVar1 != 0) goto code_r0x00011d479170;
        if ((uStack_4 >> 2 & 1) == 0) goto code_r0x00011d47917c;
        uVar14 = 1;
code_r0x00011d478d80:
        if (((*(uint2 *)*pxRam000000011d479278 >> 3 & 1) == 0) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar14 = uVar14 | 4;
        }
        else {
          (*pcVar10)(xRam000000011d4792d8,xRam000000011d4792c0,0xfd4,xRam000000011d479280,
                     (int8)*(int2 *)(iRam000000011d479298 + (int8)iVar13 * 0x2d0 + 4),0);
          uVar14 = uVar14 | 4;
        }
      }
      iVar12 = (int8)iVar13;
      if ((uVar9 >> 3 & 1) != 0) {
        if ((((*puRam000000011d479270 & 1) == 0) || ((*(uint2 *)*pxRam000000011d479278 >> 2 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar14 = uVar14 | 8;
        }
        else {
          (*pcVar10)(xRam000000011d4792e0,0xfda,xRam000000011d4792a0,xRam000000011d4792c0,0xfda,xRam000000011d479280,
                     (int8)*(int2 *)(iRam000000011d479298 + iVar12 * 0x2d0 + 4),0);
          uVar14 = uVar14 | 8;
        }
      }
      if ((uVar9 >> 4 & 1) != 0) {
        if ((((*puRam000000011d479270 & 1) == 0) || ((*(uint2 *)*pxRam000000011d479278 >> 2 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar14 = uVar14 | 0x10;
        }
        else {
          (*pcVar10)(xRam000000011d4792e8,0xfe0,xRam000000011d4792a0,xRam000000011d4792c0,0xfe0,xRam000000011d479280,
                     (int8)*(int2 *)(iRam000000011d479298 + iVar12 * 0x2d0 + 4),0);
          uVar14 = uVar14 | 0x10;
        }
      }
      if ((uVar9 >> 5 & 1) != 0) {
        if ((((*puRam000000011d479270 & 1) == 0) || ((*(uint2 *)*pxRam000000011d479278 >> 2 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar14 = uVar14 | 0x20;
        }
        else {
          (*pcVar10)(xRam000000011d4792f0,0xfe6,xRam000000011d4792a0,xRam000000011d4792c0,0xfe6,xRam000000011d479280,
                     (int8)*(int2 *)(iRam000000011d479298 + iVar12 * 0x2d0 + 4),0);
          uVar14 = uVar14 | 0x20;
        }
      }
      if ((uVar9 >> 6 & 1) != 0) {
        if ((((*puRam000000011d479270 & 1) == 0) || ((*(uint2 *)*pxRam000000011d479278 >> 2 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar14 = uVar14 | 0x40;
        }
        else {
          (*pcVar10)(xRam000000011d4792f8,0xfec,xRam000000011d4792a0,xRam000000011d4792c0,0xfec,xRam000000011d479280,
                     (int8)*(int2 *)(iRam000000011d479298 + iVar12 * 0x2d0 + 4),0);
          uVar14 = uVar14 | 0x40;
        }
      }
      if ((uVar9 >> 7 & 1) != 0) {
        if ((((*puRam000000011d479270 & 1) != 0) && ((*(uint2 *)*pxRam000000011d479278 >> 2 & 1) != 0)) &&
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
          (*pcVar10)(xRam000000011d479300,0xff2,xRam000000011d4792a0,xRam000000011d4792c0,0xff2,xRam000000011d479280,
                     (int8)*(int2 *)(iRam000000011d479298 + iVar12 * 0x2d0 + 4),0);
        }
        uVar14 = uVar14 | 0x80;
      }
      pcVar11 = *(char **)(iRam000000011d479298 + iVar12 * 0x2d0 + 0x28);
      uVar2 = *pcVar11 != '\0' | 2;
      if (pcVar11[1] == '\0') {
        uVar2 = *pcVar11 != '\0';
      }
      uVar4 = (pcVar11[2] != '\0') << 2;
      uVar3 = uVar4 | 8;
      if (pcVar11[3] == '\0') {
        uVar3 = uVar4;
      }
      uVar5 = (pcVar11[4] != '\0') << 4;
      uVar4 = uVar5 | 0x20;
      if (pcVar11[5] == '\0') {
        uVar4 = uVar5;
      }
      uVar8 = (pcVar11[6] != '\0') << 6;
      uVar5 = uVar8 | 0x80;
      if (pcVar11[7] == '\0') {
        uVar5 = uVar8;
      }
      uVar14 = (uVar4 | uVar5 | uVar3 | uVar2) & uVar14;
      if (uVar14 != 0) {
        func_0x00011d40b260((int4)iVar7,0x12,uVar14);
      }
    }
    if ((uStack_4 >> 8 & 1) != 0) {
      func_0x00011d476760(*piRam000000011d4792b8);
    }
  } while( true );
}
