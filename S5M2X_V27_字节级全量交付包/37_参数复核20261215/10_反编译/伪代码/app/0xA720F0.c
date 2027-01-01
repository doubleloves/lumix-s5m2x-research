
void F_A720F0(xunknown4 param_1)

{
  int8 iVar1;
  xunknown4 xVar2;
  uint4 uVar3;
  bool bVar4;
  code *pcVar5;
  int8 iVar6;
  uint1 uVar7;
  uint1 uVar8;
  int8 iVar9;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4a84e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a84f0 >> 3 & 1) != 0)) &&
     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000011d4a8508,xRam000000011d4a8500,0x15bf,xRam000000011d4a84f8,0);
  }
  iVar6 = (int8)(int2)param_1 * 0x2d0;
  iVar1 = iRam000000011d4a8510 + iVar6;
  if (*(int4 *)(iVar1 + 8) != 0) {
    if ((((*puRam000000011d4a84e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a84f0 >> 2 & 1) != 0)) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d4a8520,0x15c5,xRam000000011d4a8518,xRam000000011d4a8500,0x15c5,xRam000000011d4a84f8,
                param_1,*(xunknown4 *)(iVar1 + 8),0);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar2 = *pxRam000000011d4a8528;
  while( true ) {
    do {
      func_0x00011ca364bc(xVar2,0x3f,1,&uStack_4,0xffffffff);
      func_0x00011ca375a4(xVar2,~uStack_4);
      uVar3 = uStack_4;
    } while ((uStack_4 & 0x3f) == 0);
    iVar1 = iRam000000011d4a8510 + iVar6;
    bVar4 = false;
    iVar9 = *(int8 *)(iVar1 + 0x28);
    *(xunknown4 *)(iVar1 + 0x160) = 0;
    if ((uStack_4 & 1) != 0) {
      if ((((*puRam000000011d4a84e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a84f0 >> 3 & 1) != 0)) &&
         (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
        (*pcVar5)(xRam000000011d4a8538,xRam000000011d4a8530,0x1990,xRam000000011d4a84f8,0);
      }
      bVar4 = *(char *)(iVar9 + 0x16) != '\0';
    }
    uVar7 = bVar4;
    if ((uVar3 >> 1 & 1) != 0) {
      if ((((*puRam000000011d4a84e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a84f0 >> 3 & 1) != 0)) &&
         (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
        (*pcVar5)(xRam000000011d4a8540,xRam000000011d4a8530,0x199c,xRam000000011d4a84f8,0);
      }
      uVar7 = bVar4 | 2;
      if (*(char *)(iVar9 + 0x17) == '\0') {
        uVar7 = bVar4;
      }
    }
    uVar8 = uVar7;
    if ((uVar3 >> 2 & 1) != 0) {
      if ((((*puRam000000011d4a84e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a84f0 >> 3 & 1) != 0)) &&
         (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
        (*pcVar5)(xRam000000011d4a8548,xRam000000011d4a8530,0x19a8,xRam000000011d4a84f8,0);
      }
      uVar8 = uVar7 | 4;
      if (*(char *)(iVar9 + 0x18) == '\0') {
        uVar8 = uVar7;
      }
    }
    uVar7 = uVar8;
    if ((uVar3 >> 3 & 1) != 0) {
      if ((((*puRam000000011d4a84e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a84f0 >> 3 & 1) != 0)) &&
         (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
        (*pcVar5)(xRam000000011d4a8550,xRam000000011d4a8530,0x19b4,xRam000000011d4a84f8,0);
      }
      uVar7 = uVar8 | 8;
      if (*(char *)(iVar9 + 0x19) == '\0') {
        uVar7 = uVar8;
      }
    }
    if ((uVar3 >> 4 & 1) != 0) break;
code_r0x00011d4a830c:
    if ((uVar3 & 0x20) != 0) {
code_r0x00011d4a8310:
      if ((((*puRam000000011d4a84e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a84f0 >> 3 & 1) != 0)) &&
         (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
        (*pcVar5)(xRam000000011d4a8560,xRam000000011d4a8530,0x19cc,xRam000000011d4a84f8,0);
      }
      if (*(char *)(iVar9 + 0x1b) != '\0') {
        uVar7 = uVar7 | 0x20;
        goto code_r0x00011d4a82f8;
      }
    }
    if (uVar7 != 0) {
code_r0x00011d4a82f8:
      func_0x00011d40b260((int2)param_1,0x1c,uVar7);
    }
  }
  if ((((*puRam000000011d4a84e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a84f0 >> 3 & 1) != 0)) &&
     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000011d4a8558,xRam000000011d4a8530,0x19c0,xRam000000011d4a84f8,0);
  }
  if (*(char *)(iVar9 + 0x1a) == '\0') goto code_r0x00011d4a830c;
  uVar7 = uVar7 | 0x10;
  if ((uVar3 & 0x20) != 0) goto code_r0x00011d4a8310;
  goto code_r0x00011d4a82f8;
}
