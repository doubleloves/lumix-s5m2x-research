
void F_AB6900(void)

{
  int8 iVar1;
  xunknown1 xVar2;
  xunknown1 xVar3;
  uint4 uVar4;
  int8 iVar5;
  int8 iVar6;
  int4 iStack_50;
  xunknown1 axStack_4c [4];
  xunknown1 axStack_48 [8];
  xunknown4 xStack_40;
  xunknown4 xStack_38;
  uint4 uStack_34;
  int4 iStack_30;
  xunknown4 xStack_2c;
  uint4 uStack_28;
  xunknown4 xStack_24;
  xunknown4 xStack_20;
  xunknown4 xStack_1c;
  xunknown4 xStack_4;
  
  func_0x00011ca362dc(&iStack_50);
  iVar5 = iRam000000011d4ec9f0;
  uVar4 = iStack_50 - *piRam000000011d4ec9e8;
  iVar6 = (uint8)uVar4 * 4;
  do {
    func_0x00011ca363ec(*(xunknown4 *)(iVar5 + (uint8)uVar4 * 4),axStack_48);
    iVar1 = iRam000000011d4ec9f8 + iVar6;
    xVar3 = *(xunknown1 *)(iRam000000011d4ec9f8 + iVar6);
    xVar2 = *(xunknown1 *)(iVar1 + 1);
    uStack_34 = (uint4)*(uint1 *)(iVar1 + 3);
    xStack_38 = 1;
    xStack_2c = 0;
    xStack_4 = 0x10;
    iStack_30 = 1 << (uint8)(*(uint1 *)(iVar1 + 2) & 0x1f);
    xStack_1c = xStack_40;
    xStack_24 = axStack_48._0_4_;
    xStack_20 = axStack_48._4_4_;
    uStack_28 = uVar4;
    func_0x00011d528a80(xVar3,xVar2,&xStack_38);
    func_0x00011d528e40(xVar3,xVar2);
    func_0x00011ca364bc(*pxRam000000011d4eca00,0x80000000,1,axStack_4c,0xffffffff);
  } while( true );
}
