
void F_A0CF40(xunknown4 param_1)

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
  if ((((*puRam000000011d443258 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d443260 >> 3 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d443278,xRam000000011d443270,0xa59,xRam000000011d443268,1);
  }
  iVar5 = iRam000000011d443280 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar5 + 8) != 1) {
    if ((((*puRam000000011d443258 & 1) != 0) && ((*(uint2 *)*pxRam000000011d443260 >> 2 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d443290,0xa5f,xRam000000011d443288,xRam000000011d443270,0xa5f,xRam000000011d443268,
                param_1,*(xunknown4 *)(iVar5 + 8),1);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar1 = *(xunknown4 *)(iRam000000011d443298 + 4);
code_r0x00011d443010:
  do {
    func_0x00011ca364bc(xVar1,0x42,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(xVar1,~uStack_4);
    uVar8 = uStack_4;
  } while ((uStack_4 & 0x42) == 0);
  uVar6 = (uint8)*(int2 *)(iRam000000011d4432a0 + 2);
  uVar7 = uStack_4 & 2;
  *(xunknown4 *)(iRam000000011d443280 + uVar6 * 0x2d0 + 0x154) = 0;
  if ((uStack_4 >> 1 & 1) != 0) {
    if ((((*puRam000000011d443258 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d443260 >> 3 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d4432b0,xRam000000011d4432a8,0xb8a,xRam000000011d443268,1);
    }
    iVar3 = func_0x00011d43e470(uVar6 & 0xffffffff,0);
    if (iVar3 != 0) {
      if ((((*puRam000000011d443258 & 1) != 0) && ((*(uint2 *)*pxRam000000011d443260 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4432b8,0xb8f,xRam000000011d443288,xRam000000011d4432a8,0xb8f,xRam000000011d443268,
                  (int8)*(int2 *)(iRam000000011d443280 + uVar6 * 0x2d0 + 4));
      }
      goto code_r0x00011d443010;
    }
    uVar7 = 1;
  }
  if ((uVar8 >> 6 & 1) != 0) {
    if ((((*puRam000000011d443258 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d443260 >> 3 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d4432c0,xRam000000011d4432a8,0xb95,xRam000000011d443268,1);
    }
    uVar7 = uVar7 | 0x20;
  }
  iVar5 = *(int8 *)(iRam000000011d443280 + uVar6 * 0x2d0 + 0x28);
  cVar2 = *(char *)(iVar5 + 4);
  if (*(char *)(iVar5 + 3) == '\0') goto code_r0x00011d443198;
  uVar8 = uVar7 & 1;
  if (cVar2 != '\0') {
    uVar8 = uVar7;
  }
  goto code_r0x00011d44314c;
code_r0x00011d443198:
  uVar8 = uVar7 & 0x20;
  if (cVar2 != '\0') {
code_r0x00011d44314c:
    if (uVar8 != 0) {
      func_0x00011d40b260(uVar6 & 0xffffffff,0x1d,uVar8);
    }
  }
  goto code_r0x00011d443010;
}
