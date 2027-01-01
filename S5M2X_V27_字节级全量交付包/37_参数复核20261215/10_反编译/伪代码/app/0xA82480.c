
void F_A82480(void)

{
  uint4 uVar1;
  uint4 uVar2;
  int2 iVar3;
  xunknown4 *pxVar4;
  code *pcVar5;
  int2 *piVar6;
  int8 iVar7;
  int8 iVar8;
  uint4 uVar9;
  uint4 uStack_4;
  
  uStack_4 = 0;
  pxVar4 = pxRam000000011d4b86d0;
  if ((((*puRam000000011d4b86a8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b86b0 >> 3 & 1) != 0)) &&
     (pcVar5 = (code *)func_0x00011ca368dc(), pxVar4 = pxRam000000011d4b86d0, pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000011d4b86c8,xRam000000011d4b86c0,0x187f,xRam000000011d4b86b8);
    pxVar4 = pxRam000000011d4b86d0;
  }
  do {
    do {
      func_0x00011ca364bc(*pxVar4,1,1,&uStack_4,0xffffffff);
      uStack_4 = uStack_4 & 1;
    } while (uStack_4 == 0);
    uVar9 = 0;
    func_0x00011ca375a4(*pxVar4,0xfffffffe);
    uVar1 = *puRam000000011d4b86d8;
    uVar2 = puRam000000011d4b86d8[1];
    if ((uVar1 & 1) != 0) {
      if ((((*puRam000000011d4b86a8 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b86b0 >> 3 & 1) == 0)) ||
         (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
        uVar9 = 1;
      }
      else {
        (*pcVar5)(xRam000000011d4b86e8,xRam000000011d4b86e0,0x1bd7,xRam000000011d4b86b8);
        uVar9 = 1;
      }
    }
    if ((uVar1 >> 1 & 1) != 0) {
      if ((((*puRam000000011d4b86a8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b86b0 >> 2 & 1) != 0)) &&
         (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
        (*pcVar5)(xRam000000011d4b86f8,0x1bdd,xRam000000011d4b86f0,xRam000000011d4b86e0,0x1bdd,xRam000000011d4b86b8);
      }
      uVar9 = uVar9 | 2;
    }
    iVar8 = (uint8)(uVar2 & 0xffff) * 0x2e0;
    piVar6 = (int2 *)(iVar8 + 0x21c + iRam000000011d4b8700);
    do {
      iVar3 = *piVar6;
      if ((iVar3 != -1) &&
         (iVar7 = *(int8 *)(iRam000000011d4b8708 + (int8)(int4)iVar3 * 0x2d0 + 0x28), *(int4 *)(iVar7 + 0x7c) == 1)) {
        if (*(char *)(iVar7 + 8) == '\0') {
          uVar1 = uVar9 & 2;
          if (*(char *)(iVar7 + 9) == '\0') goto code_r0x00011d4b85a8;
        }
        else {
          uVar1 = uVar9 & 1;
          if (*(char *)(iVar7 + 9) != '\0') {
            uVar1 = uVar9;
          }
        }
        if (uVar1 != 0) {
          func_0x00011d40b260((int8)iVar3,0x21);
          break;
        }
      }
code_r0x00011d4b85a8:
      piVar6 = piVar6 + 1;
    } while ((int2 *)(iRam000000011d4b8700 + 0x226 + iVar8) != piVar6);
  } while( true );
}
