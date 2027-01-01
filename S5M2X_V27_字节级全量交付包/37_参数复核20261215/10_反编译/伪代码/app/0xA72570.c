
void F_A72570(xunknown4 param_1)

{
  int8 iVar1;
  xunknown4 xVar2;
  uint4 uVar3;
  code *pcVar4;
  int8 iVar5;
  uint4 uVar6;
  uint4 uVar7;
  int8 iVar8;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4a8970 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a8978 >> 3 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d4a8990,xRam000000011d4a8988,0x1608,xRam000000011d4a8980,1);
  }
  iVar5 = (int8)(int2)param_1 * 0x2d0;
  iVar1 = iRam000000011d4a8998 + iVar5;
  if (*(int4 *)(iVar1 + 8) != 1) {
    if ((((*puRam000000011d4a8970 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a8978 >> 2 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d4a89a8,0x160e,xRam000000011d4a89a0,xRam000000011d4a8988,0x160e,xRam000000011d4a8980,
                param_1,*(xunknown4 *)(iVar1 + 8),1);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar2 = *(xunknown4 *)(iRam000000011d4a89b0 + 4);
  while( true ) {
    do {
      func_0x00011ca364bc(xVar2,0x3f0000,1,&uStack_4,0xffffffff);
      func_0x00011ca375a4(xVar2,~uStack_4);
      uVar3 = uStack_4;
    } while ((uStack_4 & 0x3f0000) == 0);
    iVar1 = iRam000000011d4a8998 + iVar5;
    uVar6 = uStack_4 & 0x10000;
    iVar8 = *(int8 *)(iVar1 + 0x28);
    *(xunknown4 *)(iVar1 + 0x160) = 0;
    if ((uStack_4 >> 0x10 & 1) != 0) {
      if ((((*puRam000000011d4a8970 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a8978 >> 3 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4a89c0,xRam000000011d4a89b8,0x19de,xRam000000011d4a8980,1);
      }
      uVar6 = (uint4)(*(char *)(iVar8 + 0x16) != '\0');
    }
    uVar7 = uVar6;
    if ((uVar3 >> 0x11 & 1) != 0) {
      if ((((*puRam000000011d4a8970 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a8978 >> 3 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4a89c8,xRam000000011d4a89b8,0x19ea,xRam000000011d4a8980,1);
      }
      uVar7 = uVar6 | 2;
      if (*(char *)(iVar8 + 0x17) == '\0') {
        uVar7 = uVar6;
      }
    }
    uVar6 = uVar7;
    if ((uVar3 >> 0x12 & 1) != 0) {
      if ((((*puRam000000011d4a8970 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a8978 >> 3 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4a89d0,xRam000000011d4a89b8,0x19f6,xRam000000011d4a8980,1);
      }
      uVar6 = uVar7 | 4;
      if (*(char *)(iVar8 + 0x18) == '\0') {
        uVar6 = uVar7;
      }
    }
    uVar7 = uVar6;
    if ((uVar3 >> 0x13 & 1) != 0) {
      if ((((*puRam000000011d4a8970 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a8978 >> 3 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4a89d8,xRam000000011d4a89b8,0x1a02,xRam000000011d4a8980,1);
      }
      uVar7 = uVar6 | 8;
      if (*(char *)(iVar8 + 0x19) == '\0') {
        uVar7 = uVar6;
      }
    }
    if ((uVar3 >> 0x14 & 1) != 0) break;
code_r0x00011d4a8794:
    if ((uVar3 & 0x200000) != 0) {
code_r0x00011d4a8798:
      if ((((*puRam000000011d4a8970 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a8978 >> 3 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4a89e8,xRam000000011d4a89b8,0x1a1a,xRam000000011d4a8980,1);
      }
      if (*(char *)(iVar8 + 0x1b) != '\0') {
        uVar7 = uVar7 | 0x20;
        goto code_r0x00011d4a8780;
      }
    }
    if (uVar7 != 0) {
code_r0x00011d4a8780:
      func_0x00011d40b260((int2)param_1,0x1c,uVar7);
    }
  }
  if ((((*puRam000000011d4a8970 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a8978 >> 3 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d4a89e0,xRam000000011d4a89b8,0x1a0e,xRam000000011d4a8980,1);
  }
  if (*(char *)(iVar8 + 0x1a) == '\0') goto code_r0x00011d4a8794;
  uVar7 = uVar7 | 0x10;
  if ((uVar3 & 0x200000) != 0) goto code_r0x00011d4a8798;
  goto code_r0x00011d4a8780;
}
