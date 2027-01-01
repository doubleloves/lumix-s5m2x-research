
void F_AB67D0(void)

{
  int8 iVar1;
  xunknown1 xVar2;
  xunknown1 xVar3;
  xunknown1 xVar4;
  uint4 uVar5;
  uint4 uVar6;
  xunknown4 *pxVar7;
  xunknown4 *pxVar8;
  code *pcVar9;
  uint8 uVar10;
  xunknown1 xStack_14;
  int4 iStack_8;
  xunknown1 axStack_4 [4];
  
  func_0x00011ca362dc(&iStack_8);
  pxVar7 = pxRam000000011d4ec8d8;
  uVar6 = iStack_8 - *piRam000000011d4ec8c8;
  uVar10 = (uint8)uVar6;
  uVar5 = 1 << (uint8)(uVar6 & 0x1f);
  iVar1 = iRam000000011d4ec8d0 + uVar10 * 4;
  xVar4 = *(xunknown1 *)(iRam000000011d4ec8d0 + uVar10 * 4);
  xVar2 = *(xunknown1 *)(iVar1 + 1);
  xVar3 = *(xunknown1 *)(iVar1 + 2);
  do {
    func_0x00011ca36f14(*pxVar7,uVar5,1,axStack_4);
    pxVar8 = pxRam000000011d4ec8e0;
    func_0x00011ca36d34(*pxRam000000011d4ec8e0);
    func_0x00011ca375a4(*pxVar7,~uVar5);
    func_0x00011ca372f4(*pxVar8);
    iVar1 = iRam000000011d4ec8e8 + uVar10 * 0x24;
    pcVar9 = *(code **)(iRam000000011d4ec8f0 + uVar10 * 8);
    if (pcVar9 != (code *)0x0) {
      xStack_14 = (xunknown1)uVar6;
      (*pcVar9)(xStack_14,*(xunknown8 *)(iVar1 + 4),*(xunknown4 *)(iVar1 + 0xc));
    }
    func_0x00011d529240(xVar4,xVar2,xVar3);
  } while( true );
}
