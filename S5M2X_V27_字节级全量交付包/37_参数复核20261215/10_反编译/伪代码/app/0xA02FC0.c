
void F_A02FC0(xunknown4 param_1)

{
  int8 iVar1;
  uint4 uVar2;
  uint1 uVar3;
  int2 iVar4;
  char cVar5;
  int8 iVar6;
  code *pcVar7;
  int8 iVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d439478 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d439480 >> 3 & 1) != 0)) &&
     (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
    (*pcVar7)(xRam000000011d439498,xRam000000011d439490,0x1229,xRam000000011d439488,1);
  }
  iVar6 = iRam000000011d4394b8;
  iVar8 = iRam000000011d4394a0 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar8 + 8) != 1) {
    if ((((*puRam000000011d439478 & 1) != 0) && ((*(uint2 *)*pxRam000000011d439480 >> 2 & 1) != 0)) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d4394b0,0x122c,xRam000000011d4394a8,xRam000000011d439490,0x122c,xRam000000011d439488,
                param_1,*(xunknown4 *)(iVar8 + 8),1);
    }
    func_0x00011ca36de4();
    return;
  }
  do {
    func_0x00011ca364bc(*(xunknown4 *)(iVar6 + 4),0x1ff,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(*(xunknown4 *)(iVar6 + 4),~uStack_4);
    iVar8 = iRam000000011d4394c0;
    if ((uStack_4 & 0xf) != 0) {
      iVar1 = iRam000000011d4394c0 + (uint8)*(uint1 *)(iRam000000011d4394c0 + 0x2c) * 4;
      uVar9 = *(uint1 *)(iRam000000011d4394c0 + 0x2c) + 1;
      uVar3 = *(uint1 *)(iRam000000011d4394c0 + 0x2a);
      cVar5 = '\0';
      if (uVar3 != 0) {
        cVar5 = (char)(uVar9 / uVar3);
      }
      *(uint1 *)(iRam000000011d4394c0 + 0x2c) = (char)uVar9 - cVar5 * uVar3;
      func_0x00011d435f60(*(xunknown2 *)(iVar8 + 0x28),1,*(xunknown4 *)(iVar1 + 0x18));
    }
    if ((uStack_4 & 0xf0) != 0) {
      uVar2 = *(uint4 *)(iRam000000011d4394c8 + ((uint8)*(uint1 *)(iRam000000011d4394c8 + 0x2c) + 6) * 4);
      iVar4 = *(int2 *)(iRam000000011d4394c8 + 0x28);
      uVar9 = uVar2 & 0x40;
      iVar8 = *(int8 *)(iRam000000011d4394a0 + (int8)iVar4 * 0x2d0 + 0x28);
      if ((uVar2 >> 6 & 1) != 0) {
        if ((((*puRam000000011d439478 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d439480 >> 3 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d4394d8,xRam000000011d4394d0,0x142e,xRam000000011d439488,1);
        }
        uVar9 = (uint4)(*(char *)(iVar8 + 0x10) != '\0');
      }
      uVar10 = uVar9;
      if ((uVar2 >> 7 & 1) != 0) {
        if ((((*puRam000000011d439478 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d439480 >> 3 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d4394e0,xRam000000011d4394d0,0x1439,xRam000000011d439488,1);
        }
        uVar10 = uVar9 | 2;
        if (*(char *)(iVar8 + 0x11) == '\0') {
          uVar10 = uVar9;
        }
      }
      uVar9 = uVar10;
      if ((uVar2 >> 8 & 1) != 0) {
        if ((((*puRam000000011d439478 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d439480 >> 3 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d4394e8,xRam000000011d4394d0,0x1444,xRam000000011d439488,1);
        }
        uVar9 = uVar10 | 4;
        if (*(char *)(iVar8 + 0x12) == '\0') {
          uVar9 = uVar10;
        }
      }
      uVar10 = uVar9;
      if ((uVar2 >> 9 & 1) != 0) {
        if ((((*puRam000000011d439478 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d439480 >> 3 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d4394f0,xRam000000011d4394d0,0x144f,xRam000000011d439488,1);
        }
        uVar10 = uVar9 | 8;
        if (*(char *)(iVar8 + 0x13) == '\0') {
          uVar10 = uVar9;
        }
      }
      if ((uVar2 >> 10 & 1) == 0) {
code_r0x00011d439268:
        if ((uVar2 & 0x800) != 0) {
code_r0x00011d43926c:
          if ((((*puRam000000011d439478 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d439480 >> 3 & 1) != 0)) &&
             (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
            (*pcVar7)(xRam000000011d439500,xRam000000011d4394d0,0x1465,xRam000000011d439488,1);
          }
          if (*(char *)(iVar8 + 0x15) != '\0') {
            uVar10 = uVar10 | 0x20;
            goto code_r0x00011d4391f4;
          }
        }
        if (uVar10 != 0) goto code_r0x00011d4391f4;
      }
      else {
        if ((((*puRam000000011d439478 & 1) != 0) && ((*(uint2 *)*pxRam000000011d439480 >> 2 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d4394f8,0x145a,xRam000000011d4394a8,xRam000000011d4394d0,0x145a,xRam000000011d439488,
                    1);
        }
        if (*(char *)(iVar8 + 0x14) == '\0') goto code_r0x00011d439268;
        uVar10 = uVar10 | 0x10;
        if ((uVar2 & 0x800) != 0) goto code_r0x00011d43926c;
code_r0x00011d4391f4:
        func_0x00011d40b260((int8)iVar4 & 0xffffffff,0x10,uVar10);
      }
      uVar9 = *(uint1 *)(iRam000000011d4394c8 + 0x2c) + 1;
      uVar3 = *(uint1 *)(iRam000000011d4394c8 + 0x2a);
      cVar5 = '\0';
      if (uVar3 != 0) {
        cVar5 = (char)(uVar9 / uVar3);
      }
      *(uint1 *)(iRam000000011d4394c8 + 0x2c) = (char)uVar9 - cVar5 * uVar3;
    }
    if ((uStack_4 >> 8 & 1) != 0) {
      func_0x00011d435b50(*(xunknown2 *)(iRam000000011d439508 + 2));
    }
  } while( true );
}
