
void F_37D310(void)

{
  uint4 uVar1;
  xunknown1 *pxVar2;
  xunknown1 *pxVar3;
  xunknown8 xVar4;
  xunknown1 *pxVar5;
  uint8 uVar6;
  xunknown4 *pxVar7;
  int8 iVar8;
  uint4 uVar9;
  int4 iVar10;
  int8 iVar11;
  
  pxVar2 = pxRam000000011cdb34c0;
  iVar8 = 0;
  uVar9 = 0;
  *pxRam000000011cdb34c0 = 0;
  pxVar2[1] = 0;
  *(xunknown4 *)(pxVar2 + 4) = 0xffffffff;
  xVar4 = xRam000000011cdb34c8;
  do {
    iVar11 = 0;
    do {
      uVar1 = uVar9 + ((uint4)iVar11 & 0xffff);
      iVar10 = 2;
      pxVar5 = pxVar2 + (uint8)(uVar1 & 0xffff) * 0x10 + 8;
      while( true ) {
        func_0x00011d3c1460(1,iVar11,xVar4,0xc3);
        func_0x00011d3c1460(1,iVar8,xVar4,0xc4);
        *pxVar5 = (char)iVar11;
        pxVar5[1] = (char)iVar8;
        *(int2 *)(pxVar5 + 2) = (int2)uVar1;
        *(xunknown2 *)(pxVar5 + 0xc) = 0xff;
        *(xunknown2 *)(pxVar5 + 0xe) = 0xff;
        *(xunknown4 *)(pxVar5 + 4) = 0xff800000;
        *(xunknown4 *)(pxVar5 + 8) = 0xff800000;
        pxVar3 = pxRam000000011cdb34c0;
        pxVar5 = pxVar5 + 0x30b0;
        if (iVar10 == 1) break;
        iVar10 = 1;
      }
      iVar11 = iVar11 + 1;
    } while (iVar11 != 0x29);
    uVar9 = uVar9 + 0x29 & 0xffff;
    iVar8 = iVar8 + 1;
  } while (uVar9 != 0x30b);
  iVar10 = 1;
  iVar8 = iRam000000011cdb34d0;
  do {
    iVar8 = func_0x00011ca370a4(iVar8,pxVar3,0x96b8);
    *(char *)(iVar8 + 1) = (char)iVar10;
    iVar11 = iRam000000011cdb34e0;
    iVar10 = iVar10 + 1;
    iVar8 = iVar8 + 0x96b8;
  } while (iVar10 != 0x10);
  uVar6 = 0;
  pxVar7 = pxRam000000011cdb34d8;
  do {
    func_0x00011ca3625c(iVar11 + uVar6 * 0x3498,0,0x3498);
    uVar9 = (int4)uVar6 + 1;
    uVar6 = (uint8)uVar9;
    *pxVar7 = 0xffffffff;
    pxVar7 = pxVar7 + 0xd26;
  } while (uVar9 != 8);
  iVar8 = func_0x00011ca3625c(xRam000000011cdb34e8,0,0x3498);
  *(xunknown4 *)(iVar8 + 0x6c) = 0xffffffff;
  return;
}
