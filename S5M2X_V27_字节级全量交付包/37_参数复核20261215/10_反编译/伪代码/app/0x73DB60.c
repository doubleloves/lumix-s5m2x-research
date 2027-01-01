
void F_73DB60(void)

{
  xunknown4 xVar1;
  xunknown4 xVar2;
  bool bVar3;
  int8 iVar4;
  int4 iVar5;
  uint4 uVar6;
  code *pcVar7;
  uint2 *puVar8;
  uint4 uVar9;
  uint4 uStack_40;
  xunknown1 axStack_3c [8];
  int4 iStack_34;
  xunknown1 axStack_30 [16];
  xunknown1 axStack_20 [8];
  int4 iStack_18;
  int8 iStack_10;
  
  bVar3 = false;
  uVar9 = 0;
  xVar1 = *pxRam000000011d173ce8;
  uStack_40 = 0;
  do {
    while( true ) {
      do {
        iVar5 = func_0x00011cb65780(xVar1,axStack_20,0xffffffff);
        iVar4 = iStack_10;
      } while (iVar5 != 0);
      if (!bVar3) break;
      func_0x00011ca37524(xVar1,axStack_3c);
      if (iStack_34 == 0) {
        func_0x00011d3b4020();
        bVar3 = false;
      }
    }
    puVar8 = (uint2 *)**(xunknown8 **)(iStack_10 + 0x30);
    uVar6 = 0;
    do {
      if (((int4)(uint4)*puVar8 >> (uVar6 & 0x1f) & 1U) != 0) {
        uVar9 = (int4)(uint4)puVar8[1] >> (uVar6 & 0x1f) & 1;
        break;
      }
      uVar6 = uVar6 + 1;
    } while (uVar6 != 0x10);
    if (iStack_18 == 2) {
      func_0x00011d1737f0(iStack_10 + 0x10);
    }
    else if (iStack_18 == 3) {
      func_0x00011ca3636c(*(xunknown2 *)(iStack_10 + 0x2a));
    }
    else if (iStack_18 == 1) {
      func_0x00011d173560(iStack_10,uVar9);
    }
    xVar2 = *pxRam000000011d173cf0;
    iVar5 = func_0x00011ca376ec(xVar2,3,1,&uStack_40,300);
    if ((uStack_40 >> 1 & 1) == 0) {
      pcVar7 = *(code **)(*(int8 *)(iVar4 + 0x30) + 8);
      if (pcVar7 != (code *)0x0) {
        (*pcVar7)(puVar8,axStack_30);
      }
    }
    else {
      func_0x00011d173ae0();
      func_0x00011ca37524(xVar1,axStack_3c);
      if (iStack_34 == 0) {
        func_0x00011d3b4020();
      }
      else {
        bVar3 = true;
      }
    }
    func_0x00011ca36dd4(xVar2,~uStack_40);
    if (iVar5 != 0) {
      func_0x00011d3c1460(0,(int8)iVar5,xRam000000011d173cf8,0xa4);
    }
  } while( true );
}
