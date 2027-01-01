
void F_A02A70(xunknown4 param_1)

{
  uint4 uVar1;
  xunknown4 xVar2;
  int2 iVar3;
  char cVar4;
  xunknown4 *pxVar5;
  bool bVar6;
  code *pcVar7;
  int8 iVar8;
  uint1 uVar9;
  uint1 uVar10;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d438f20 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d438f28 >> 3 & 1) != 0)) &&
     (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
    (*pcVar7)(xRam000000011d438f40,xRam000000011d438f38,0x119c,xRam000000011d438f30,0);
  }
  pxVar5 = pxRam000000011d438f60;
  iVar8 = iRam000000011d438f48 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar8 + 8) != 0) {
    if ((((*puRam000000011d438f20 & 1) != 0) && ((*(uint2 *)*pxRam000000011d438f28 >> 2 & 1) != 0)) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d438f58,0x119f,xRam000000011d438f50,xRam000000011d438f38,0x119f,xRam000000011d438f30,
                param_1,*(xunknown4 *)(iVar8 + 8),0);
    }
    func_0x00011ca36de4();
    return;
  }
  do {
    func_0x00011ca364bc(*pxVar5,0x1ff,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(*pxVar5,~uStack_4);
    iVar8 = iRam000000011d438f68;
    if ((uStack_4 & 0xf) != 0) {
      xVar2 = *(xunknown4 *)(iRam000000011d438f68 + (uint8)*(uint1 *)(iRam000000011d438f68 + 0x14) * 4);
      uVar1 = *(uint1 *)(iRam000000011d438f68 + 0x14) + 1;
      uVar9 = *(uint1 *)(iRam000000011d438f68 + 0x12);
      cVar4 = '\0';
      if (uVar9 != 0) {
        cVar4 = (char)(uVar1 / uVar9);
      }
      *(uint1 *)(iRam000000011d438f68 + 0x14) = (char)uVar1 - cVar4 * uVar9;
      func_0x00011d435f60(*(xunknown2 *)(iVar8 + 0x10),0,xVar2);
    }
    if ((uStack_4 & 0xf0) != 0) {
      uVar1 = *(uint4 *)(iRam000000011d438f70 + (uint8)*(uint1 *)(iRam000000011d438f70 + 0x14) * 4);
      iVar3 = *(int2 *)(iRam000000011d438f70 + 0x10);
      bVar6 = false;
      iVar8 = *(int8 *)(iRam000000011d438f48 + (int8)iVar3 * 0x2d0 + 0x28);
      if ((uVar1 & 1) != 0) {
        if ((((*puRam000000011d438f20 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d438f28 >> 3 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d438f80,xRam000000011d438f78,0x13e9,xRam000000011d438f30,0);
        }
        bVar6 = *(char *)(iVar8 + 0x10) != '\0';
      }
      uVar9 = bVar6;
      if ((uVar1 >> 1 & 1) != 0) {
        if ((((*puRam000000011d438f20 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d438f28 >> 3 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d438f88,xRam000000011d438f78,0x13f4,xRam000000011d438f30,0);
        }
        uVar9 = bVar6 | 2;
        if (*(char *)(iVar8 + 0x11) == '\0') {
          uVar9 = bVar6;
        }
      }
      uVar10 = uVar9;
      if ((uVar1 >> 2 & 1) != 0) {
        if ((((*puRam000000011d438f20 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d438f28 >> 3 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d438f90,xRam000000011d438f78,0x13ff,xRam000000011d438f30,0);
        }
        uVar10 = uVar9 | 4;
        if (*(char *)(iVar8 + 0x12) == '\0') {
          uVar10 = uVar9;
        }
      }
      uVar9 = uVar10;
      if ((uVar1 >> 3 & 1) != 0) {
        if ((((*puRam000000011d438f20 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d438f28 >> 3 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d438f98,xRam000000011d438f78,0x140a,xRam000000011d438f30,0);
        }
        uVar9 = uVar10 | 8;
        if (*(char *)(iVar8 + 0x13) == '\0') {
          uVar9 = uVar10;
        }
      }
      if ((uVar1 >> 4 & 1) == 0) {
code_r0x00011d438cd4:
        if ((uVar1 & 0x20) != 0) {
code_r0x00011d438cd8:
          if ((((*puRam000000011d438f20 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d438f28 >> 3 & 1) != 0)) &&
             (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
            (*pcVar7)(xRam000000011d438fa8,xRam000000011d438f78,0x1420,xRam000000011d438f30,0);
          }
          if (*(char *)(iVar8 + 0x15) != '\0') {
            uVar9 = uVar9 | 0x20;
            goto code_r0x00011d438c60;
          }
        }
        if (uVar9 != 0) goto code_r0x00011d438c60;
      }
      else {
        if ((((*puRam000000011d438f20 & 1) != 0) && ((*(uint2 *)*pxRam000000011d438f28 >> 2 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d438fa0,0x1415,xRam000000011d438f50,xRam000000011d438f78,0x1415,xRam000000011d438f30,
                    0);
        }
        if (*(char *)(iVar8 + 0x14) == '\0') goto code_r0x00011d438cd4;
        uVar9 = uVar9 | 0x10;
        if ((uVar1 & 0x20) != 0) goto code_r0x00011d438cd8;
code_r0x00011d438c60:
        func_0x00011d40b260((int8)iVar3 & 0xffffffff,0x10,uVar9);
      }
      uVar1 = *(uint1 *)(iRam000000011d438f70 + 0x14) + 1;
      uVar9 = *(uint1 *)(iRam000000011d438f70 + 0x12);
      cVar4 = '\0';
      if (uVar9 != 0) {
        cVar4 = (char)(uVar1 / uVar9);
      }
      *(uint1 *)(iRam000000011d438f70 + 0x14) = (char)uVar1 - cVar4 * uVar9;
    }
    if ((uStack_4 >> 8 & 1) != 0) {
      func_0x00011d435b50(*pxRam000000011d438fb0);
    }
  } while( true );
}
