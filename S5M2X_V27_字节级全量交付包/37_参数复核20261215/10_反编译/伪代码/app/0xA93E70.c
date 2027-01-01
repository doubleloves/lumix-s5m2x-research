
void F_A93E70(void)

{
  uint4 uVar1;
  uint4 uVar2;
  xunknown4 xVar3;
  int2 iVar4;
  uint4 uVar5;
  code *pcVar6;
  uint4 uVar7;
  uint4 uVar8;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4ca038 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4ca040 >> 3 & 1) != 0)) &&
     (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
    (*pcVar6)(xRam000000011d4ca058,xRam000000011d4ca050,0x1561,xRam000000011d4ca048);
  }
  xVar3 = *pxRam000000011d4ca060;
code_r0x00011d4c9ed0:
  do {
    func_0x00011ca364bc(xVar3,0xfffffff,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(xVar3,~uStack_4);
  } while ((uStack_4 & 0xfffffff) == 0);
  uVar8 = 0;
  uVar5 = uStack_4;
  do {
    if ((0x1000000 << (uint8)(uVar8 & 0x1f) & uVar5) != 0) {
      iVar4 = *piRam000000011d4ca068;
      if ((((*puRam000000011d4ca038 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4ca040 >> 2 & 1) != 0)) &&
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        (*pcVar6)(xRam000000011d4ca080,0x170b,xRam000000011d4ca078,xRam000000011d4ca070,0x170b,xRam000000011d4ca048,
                  uVar8);
      }
      func_0x00011d40b260((int4)iVar4,1,0x10000 << (uint8)(uVar8 & 0x1f));
      uVar5 = uStack_4;
    }
    uVar8 = uVar8 + 1;
  } while (uVar8 != 4);
  uVar8 = 0;
  do {
    uVar2 = 1 << (uint8)(uVar8 & 0x1f) & uVar5;
    uVar7 = (uint4)(uVar2 != 0);
    uVar1 = 0x100 << (uint8)(uVar8 & 0x1f) & uVar5;
    if ((0x10000 << (uint8)(uVar8 & 0x1f) & uVar5) == 0) {
      if (uVar1 != 0) {
code_r0x00011d4c9f88:
        uVar7 = uVar7 | 0x100;
        goto code_r0x00011d4c9f38;
      }
      if (uVar2 != 0) {
        uVar7 = 1;
        goto code_r0x00011d4c9f38;
      }
    }
    else {
      uVar7 = uVar2 != 0 | 0x10;
      if (uVar1 != 0) goto code_r0x00011d4c9f88;
code_r0x00011d4c9f38:
      func_0x00011d4c4c90(*piRam000000011d4ca068,uVar8,uVar7);
    }
    uVar8 = uVar8 + 1;
    if (uVar8 == 8) goto code_r0x00011d4c9ed0;
    uVar5 = uStack_4;
  } while( true );
}
