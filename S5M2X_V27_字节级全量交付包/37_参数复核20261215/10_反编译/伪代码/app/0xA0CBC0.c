
void F_A0CBC0(xunknown4 param_1)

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
  if ((((*puRam000000011d442ed0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d442ed8 >> 3 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d442ef0,xRam000000011d442ee8,0xa06,xRam000000011d442ee0,0);
  }
  iVar5 = iRam000000011d442ef8 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar5 + 8) != 0) {
    if ((((*puRam000000011d442ed0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d442ed8 >> 2 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d442f08,0xa0c,xRam000000011d442f00,xRam000000011d442ee8,0xa0c,xRam000000011d442ee0,
                param_1,*(xunknown4 *)(iVar5 + 8),0);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar1 = *pxRam000000011d442f10;
code_r0x00011d442c88:
  do {
    func_0x00011ca364bc(xVar1,0x21,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(xVar1,~uStack_4);
    uVar8 = uStack_4;
  } while ((uStack_4 & 0x21) == 0);
  uVar6 = (uint8)*piRam000000011d442f18;
  *(xunknown4 *)(iRam000000011d442ef8 + uVar6 * 0x2d0 + 0x154) = 0;
  if ((uStack_4 & 1) == 0) {
    uVar7 = 0;
  }
  else {
    if ((((*puRam000000011d442ed0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d442ed8 >> 3 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d442f28,xRam000000011d442f20,0xb73,xRam000000011d442ee0,0);
    }
    iVar3 = func_0x00011d43e470(uVar6 & 0xffffffff,0);
    if (iVar3 != 0) {
      if ((((*puRam000000011d442ed0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d442ed8 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d442f30,0xb78,xRam000000011d442f00,xRam000000011d442f20,0xb78,xRam000000011d442ee0,
                  (int8)*(int2 *)(iRam000000011d442ef8 + uVar6 * 0x2d0 + 4));
      }
      goto code_r0x00011d442c88;
    }
    uVar7 = 1;
  }
  if ((uVar8 >> 5 & 1) != 0) {
    if ((((*puRam000000011d442ed0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d442ed8 >> 3 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d442f38,xRam000000011d442f20,0xb7e,xRam000000011d442ee0,0);
    }
    uVar7 = uVar7 | 0x20;
  }
  iVar5 = *(int8 *)(iRam000000011d442ef8 + uVar6 * 0x2d0 + 0x28);
  cVar2 = *(char *)(iVar5 + 4);
  if (*(char *)(iVar5 + 3) == '\0') goto code_r0x00011d442e0c;
  uVar8 = uVar7 & 1;
  if (cVar2 != '\0') {
    uVar8 = uVar7;
  }
  goto code_r0x00011d442dc0;
code_r0x00011d442e0c:
  uVar8 = uVar7 & 0x20;
  if (cVar2 != '\0') {
code_r0x00011d442dc0:
    if (uVar8 != 0) {
      func_0x00011d40b260(uVar6 & 0xffffffff,0x1d,uVar8);
    }
  }
  goto code_r0x00011d442c88;
}
