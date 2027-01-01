
void F_A94090(void)

{
  uint4 uVar1;
  xunknown4 xVar2;
  int2 iVar3;
  int2 iVar4;
  uint4 uVar5;
  int4 iVar6;
  int8 iVar7;
  code *pcVar8;
  uint4 uVar9;
  int4 iVar10;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4ca300 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4ca308 >> 3 & 1) != 0)) &&
     (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
    (*pcVar8)(xRam000000011d4ca320,xRam000000011d4ca318,0x15f5,xRam000000011d4ca310);
  }
  xVar2 = *pxRam000000011d4ca328;
  do {
    while( true ) {
      do {
        func_0x00011ca364bc(xVar2,0x11111111,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar2,~uStack_4);
        uVar5 = uStack_4;
      } while ((uStack_4 & 0x11111111) == 0);
      iVar3 = *piRam000000011d4ca330;
      iVar10 = (int4)iVar3;
      if ((uStack_4 & 1) != 0) break;
code_r0x00011d4ca12c:
      iVar7 = *(int8 *)(iRam000000011d4ca338 + (int8)iVar10 * 0x2d0 + 0x28);
      uVar9 = (uint4)(*(int4 *)(iVar7 + 4) != 0);
      uVar1 = uVar9 | 0x10;
      if (*(int4 *)(iVar7 + 0xc) == 0) {
        uVar1 = uVar9;
      }
      uVar9 = uVar1 | 0x100;
      if (*(int4 *)(iVar7 + 0x14) == 0) {
        uVar9 = uVar1;
      }
      uVar1 = uVar9 | 0x1000;
      if (*(int4 *)(iVar7 + 0x1c) == 0) {
        uVar1 = uVar9;
      }
      uVar9 = uVar1 | 0x10000;
      if (*(int4 *)(iVar7 + 0x24) == 0) {
        uVar9 = uVar1;
      }
      uVar1 = uVar9 | 0x100000;
      if (*(int4 *)(iVar7 + 0x2c) == 0) {
        uVar1 = uVar9;
      }
      uVar9 = uVar1 | 0x1000000;
      if (*(int4 *)(iVar7 + 0x34) == 0) {
        uVar9 = uVar1;
      }
      uVar1 = uVar9 | 0x10000000;
      if (*(int4 *)(iVar7 + 0x3c) == 0) {
        uVar1 = uVar9;
      }
      if ((uVar5 & uVar1) != 0) {
        func_0x00011d40b260((int4)iVar3,3,uVar5 & uVar1);
      }
    }
    iVar6 = func_0x00011d4c3490((int4)iVar3,0);
    if (iVar6 == 0) {
      iVar4 = *(int2 *)(iRam000000011d4ca338 + (int8)iVar10 * 0x2d0 + 0x5a);
      if ((iVar4 != -1) && (*(int4 *)(iRam000000011d4ca338 + (int8)iVar4 * 0x2d0) == 3)) {
        func_0x00011ca366bc(*pxRam000000011d4ca358,0x100);
      }
      iVar4 = *(int2 *)(iRam000000011d4ca338 + (int8)iVar10 * 0x2d0 + 0x5c);
      if ((iVar4 != -1) && (*(int4 *)(iRam000000011d4ca338 + (int8)iVar4 * 0x2d0) == 3)) {
        func_0x00011ca366bc(pxRam000000011d4ca358[1],0x100);
      }
      goto code_r0x00011d4ca12c;
    }
    if ((((*puRam000000011d4ca300 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4ca308 >> 2 & 1) != 0)) &&
       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011d4ca350,0x17a9,xRam000000011d4ca348,xRam000000011d4ca340,0x17a9,xRam000000011d4ca310,
                (int8)*(int2 *)(iRam000000011d4ca338 + (int8)iVar10 * 0x2d0 + 4));
    }
  } while( true );
}
