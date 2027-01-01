
void F_A0D2D0(xunknown4 param_1)

{
  xunknown4 xVar1;
  char cVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  uint8 uVar6;
  uint4 uVar7;
  uint4 uVar8;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4435e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4435f0 >> 3 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d443608,xRam000000011d443600,0xaad,xRam000000011d4435f8,2);
  }
  iVar5 = iRam000000011d443610 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar5 + 8) != 2) {
    if ((((*puRam000000011d4435e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4435f0 >> 2 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d443620,0xab3,xRam000000011d443618,xRam000000011d443600,0xab3,xRam000000011d4435f8,
                param_1,*(xunknown4 *)(iVar5 + 8),2);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar1 = *(xunknown4 *)(iRam000000011d443628 + 8);
code_r0x00011d4433a0:
  do {
    func_0x00011ca364bc(xVar1,0x84,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(xVar1,~uStack_4);
    uVar8 = uStack_4;
  } while ((uStack_4 & 0x84) == 0);
  uVar6 = (uint8)*(int2 *)(iRam000000011d443630 + 4);
  uVar7 = uStack_4 & 4;
  *(xunknown4 *)(iRam000000011d443610 + uVar6 * 0x2d0 + 0x154) = 0;
  if ((uStack_4 >> 2 & 1) != 0) {
    if ((((*puRam000000011d4435e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4435f0 >> 3 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d443640,xRam000000011d443638,0xba2,xRam000000011d4435f8,2);
    }
    iVar3 = func_0x00011d43e470(uVar6 & 0xffffffff,0);
    if (iVar3 != 0) {
      if ((((*puRam000000011d4435e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4435f0 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d443648,0xba7,xRam000000011d443618,xRam000000011d443638,0xba7,xRam000000011d4435f8,
                  (int8)*(int2 *)(iRam000000011d443610 + uVar6 * 0x2d0 + 4));
      }
      goto code_r0x00011d4433a0;
    }
    uVar7 = 1;
  }
  if ((uVar8 >> 7 & 1) != 0) {
    if ((((*puRam000000011d4435e8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4435f0 >> 3 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d443650,xRam000000011d443638,0xbad,xRam000000011d4435f8,2);
    }
    uVar7 = uVar7 | 0x20;
  }
  iVar5 = *(int8 *)(iRam000000011d443610 + uVar6 * 0x2d0 + 0x28);
  cVar2 = *(char *)(iVar5 + 4);
  if (*(char *)(iVar5 + 3) == '\0') goto code_r0x00011d443528;
  uVar8 = uVar7 & 1;
  if (cVar2 != '\0') {
    uVar8 = uVar7;
  }
  goto code_r0x00011d4434dc;
code_r0x00011d443528:
  uVar8 = uVar7 & 0x20;
  if (cVar2 != '\0') {
code_r0x00011d4434dc:
    if (uVar8 != 0) {
      func_0x00011d40b260(uVar6 & 0xffffffff,0x1d,uVar8);
    }
  }
  goto code_r0x00011d4433a0;
}
