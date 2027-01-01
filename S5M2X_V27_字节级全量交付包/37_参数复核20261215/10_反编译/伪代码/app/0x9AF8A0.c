
void F_9AF8A0(void)

{
  xunknown8 *pxVar1;
  xunknown4 *pxVar2;
  int4 iVar3;
  code *pcVar4;
  uint4 uVar5;
  xunknown8 *pxVar6;
  uint4 uStack_4;
  
  pxVar2 = pxRam000000011d3e59d8;
  uStack_4 = 0;
  do {
    iVar3 = func_0x00011ca36f14(*pxVar2,0xfffff,1,&uStack_4);
    if (((iVar3 != 0) && ((*(uint2 *)*pxRam000000011d3e59e0 >> 2 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d3e59f0,0xaab,xRam000000011d3e59e8,iVar3);
    }
    pxVar1 = (xunknown8 *)(iRam000000011d3e59f8 + 0x148);
    uVar5 = 1;
    uStack_4 = uStack_4 & 0xfffff;
    pxVar6 = (xunknown8 *)(iRam000000011d3e59f8 + 8);
    while( true ) {
      if ((uVar5 & uStack_4) != 0) {
        iVar3 = func_0x00011ca375a4(*pxRam000000011d3e59d8,~uVar5);
        if (((iVar3 != 0) && ((*(uint2 *)*pxRam000000011d3e59e0 >> 2 & 1) != 0)) &&
           (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
          (*pcVar4)(xRam000000011d3e5a00,0xab5,xRam000000011d3e59e8,iVar3);
        }
        func_0x00011d3e3ef0();
        (*(code *)*pxVar6)();
        func_0x00011d3e3f80();
      }
      if (pxVar6 + 2 == pxVar1) break;
      uVar5 = *(uint4 *)(pxVar6 + 1);
      pxVar6 = pxVar6 + 2;
    }
  } while( true );
}
