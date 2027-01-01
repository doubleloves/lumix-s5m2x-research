
void F_A0D660(xunknown4 param_1)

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
  if ((((*puRam000000011d443978 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d443980 >> 3 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d443998,xRam000000011d443990,0xaf2,xRam000000011d443988,3);
  }
  iVar5 = iRam000000011d4439a0 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar5 + 8) != 3) {
    if ((((*puRam000000011d443978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d443980 >> 2 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d4439b0,0xaf8,xRam000000011d4439a8,xRam000000011d443990,0xaf8,xRam000000011d443988,
                param_1,*(xunknown4 *)(iVar5 + 8),3);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar1 = *(xunknown4 *)(iRam000000011d4439b8 + 0xc);
code_r0x00011d443730:
  do {
    func_0x00011ca364bc(xVar1,0x108,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(xVar1,~uStack_4);
    uVar8 = uStack_4;
  } while ((uStack_4 & 0x108) == 0);
  uVar6 = (uint8)*(int2 *)(iRam000000011d4439c0 + 6);
  uVar7 = uStack_4 & 8;
  *(xunknown4 *)(iRam000000011d4439a0 + uVar6 * 0x2d0 + 0x154) = 0;
  if ((uStack_4 >> 3 & 1) != 0) {
    if ((((*puRam000000011d443978 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d443980 >> 3 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d4439d0,xRam000000011d4439c8,0xbbb,xRam000000011d443988,3);
    }
    iVar3 = func_0x00011d43e470(uVar6 & 0xffffffff,0);
    if (iVar3 != 0) {
      if ((((*puRam000000011d443978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d443980 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4439d8,0xbc0,xRam000000011d4439a8,xRam000000011d4439c8,0xbc0,xRam000000011d443988,
                  (int8)*(int2 *)(iRam000000011d4439a0 + uVar6 * 0x2d0 + 4));
      }
      goto code_r0x00011d443730;
    }
    uVar7 = 1;
  }
  if ((uVar8 >> 8 & 1) != 0) {
    if ((((*puRam000000011d443978 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d443980 >> 3 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d4439e0,xRam000000011d4439c8,0xbc6,xRam000000011d443988,3);
    }
    uVar7 = uVar7 | 0x20;
  }
  iVar5 = *(int8 *)(iRam000000011d4439a0 + uVar6 * 0x2d0 + 0x28);
  cVar2 = *(char *)(iVar5 + 4);
  if (*(char *)(iVar5 + 3) == '\0') goto code_r0x00011d4438b8;
  uVar8 = uVar7 & 1;
  if (cVar2 != '\0') {
    uVar8 = uVar7;
  }
  goto code_r0x00011d44386c;
code_r0x00011d4438b8:
  uVar8 = uVar7 & 0x20;
  if (cVar2 != '\0') {
code_r0x00011d44386c:
    if (uVar8 != 0) {
      func_0x00011d40b260(uVar6 & 0xffffffff,0x1d,uVar8);
    }
  }
  goto code_r0x00011d443730;
}
