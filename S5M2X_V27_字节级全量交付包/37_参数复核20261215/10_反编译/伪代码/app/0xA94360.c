
void F_A94360(void)

{
  uint4 uVar1;
  xunknown4 xVar2;
  int2 iVar3;
  uint4 uVar4;
  uint4 uVar5;
  code *pcVar6;
  int8 iVar7;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4ca520 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4ca528 >> 3 & 1) != 0)) &&
     (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
    (*pcVar6)(xRam000000011d4ca540,xRam000000011d4ca538,0x1694,xRam000000011d4ca530);
  }
  xVar2 = *pxRam000000011d4ca548;
  do {
    do {
      func_0x00011ca364bc(xVar2,0x11111111,1,&uStack_4,0xffffffff);
      func_0x00011ca375a4(xVar2,~uStack_4);
      uVar4 = uStack_4;
    } while ((uStack_4 & 0x11111111) == 0);
    iVar3 = *piRam000000011d4ca550;
    if ((((*puRam000000011d4ca520 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4ca528 >> 3 & 1) != 0)) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011d4ca560,xRam000000011d4ca558,0x17e8,xRam000000011d4ca530,uVar4);
    }
    iVar7 = *(int8 *)(iRam000000011d4ca568 + (int8)(int4)iVar3 * 0x2d0 + 0x28);
    uVar5 = (uint4)(*(int4 *)(iVar7 + 0x44) != 0);
    uVar1 = uVar5 | 0x10;
    if (*(int4 *)(iVar7 + 0x4c) == 0) {
      uVar1 = uVar5;
    }
    uVar5 = uVar1 | 0x100;
    if (*(int4 *)(iVar7 + 0x54) == 0) {
      uVar5 = uVar1;
    }
    uVar1 = uVar5 | 0x1000;
    if (*(int4 *)(iVar7 + 0x5c) == 0) {
      uVar1 = uVar5;
    }
    uVar5 = uVar1 | 0x10000;
    if (*(int4 *)(iVar7 + 100) == 0) {
      uVar5 = uVar1;
    }
    uVar1 = uVar5 | 0x100000;
    if (*(int4 *)(iVar7 + 0x6c) == 0) {
      uVar1 = uVar5;
    }
    uVar5 = uVar1 | 0x1000000;
    if (*(int4 *)(iVar7 + 0x74) == 0) {
      uVar5 = uVar1;
    }
    uVar1 = uVar5 | 0x10000000;
    if (*(int4 *)(iVar7 + 0x7c) == 0) {
      uVar1 = uVar5;
    }
    if ((uVar4 & uVar1) != 0) {
      func_0x00011d40b260((int4)iVar3,4,uVar4);
    }
  } while( true );
}
