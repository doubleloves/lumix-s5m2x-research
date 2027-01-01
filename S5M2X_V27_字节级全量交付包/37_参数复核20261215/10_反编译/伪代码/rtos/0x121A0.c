
void F_121A0(void)

{
  xunknown8 *pxVar1;
  xunknown1 *pxVar2;
  xunknown8 xVar3;
  int4 iVar4;
  int8 iVar5;
  int4 iVar6;
  xunknown4 *pxVar7;
  xunknown1 axStack_5c [4];
  xunknown1 axStack_58 [8];
  uint4 uStack_50;
  xunknown4 xStack_40;
  xunknown4 xStack_3c;
  xunknown4 xStack_38;
  xunknown8 xStack_10;
  
  iVar6 = 0;
  iVar5 = iRam000000010f9383a8;
  do {
    iVar4 = func_0x00010f93ce40(iVar5);
    if (iVar4 < 0) {
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    *(int4 *)(iRam000000010f9383b0 + (int8)iVar6 * 4) = iVar4;
    iVar6 = *(int4 *)(iVar5 + 0x20);
    iVar5 = iVar5 + 0x28;
  } while (iVar6 != -1);
  iVar6 = 0;
  iVar5 = iRam000000010f9383b8;
  do {
    iVar4 = func_0x00010f93cf40(iVar5);
    if (iVar4 < 0) {
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    *(int4 *)(iRam000000010f9383c0 + (int8)iVar6 * 4) = iVar4;
    iVar6 = *(int4 *)(iVar5 + 0x20);
    iVar5 = iVar5 + 0x28;
  } while (iVar6 != -1);
  iVar6 = 0;
  iVar5 = iRam000000010f9383c8 + 8;
  do {
    iVar4 = func_0x00010f93cff0(iVar5);
    if (iVar4 < 0) {
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    *(int4 *)(iRam000000010f9383d0 + (int8)iVar6 * 4) = iVar4;
    iVar6 = *(int4 *)(iVar5 + 0x20);
    iVar5 = iVar5 + 0x28;
  } while (iVar6 != -1);
  iVar6 = 0;
  iVar5 = iRam000000010f9383d8 + 8;
  do {
    iVar4 = func_0x00010f93d050(iVar5);
    if (iVar4 < 0) {
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    *(int4 *)(iRam000000010f9383e0 + (int8)iVar6 * 4) = iVar4;
    iVar6 = *(int4 *)(iVar5 + 0x20);
    iVar5 = iVar5 + 0x28;
  } while (iVar6 != -1);
  *pxRam000000010f9383e8 = 0;
  pxVar1 = pxRam000000010f9383f0;
  *pxRam000000010f9383f0 = xRam000000010f9383f8;
  pxVar2 = pxRam000000010f938400;
  *pxRam000000010f938400 = 1;
  func_0x00010f93d1f0(xRam000000010f938408,axStack_5c,1);
  xVar3 = xRam000000010f938420;
  iVar5 = iRam000000010f938410;
  pxVar7 = pxRam000000010f938418;
  iVar6 = 2;
  do {
    pxVar2[iVar6] = 0;
    pxVar1[iVar6] = xVar3;
    func_0x00010f98f780(axStack_58,iVar5);
    uStack_50 = uStack_50 | 0x20000;
    xStack_40 = *pxVar7;
    xStack_10 = *(xunknown8 *)(pxVar7 + 2);
    xStack_3c = xStack_38;
    xStack_38 = 0;
    iVar4 = func_0x00010f93cd60(axStack_58);
    if (iVar4 < 0) {
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    pxRam000000010f9383e8[iVar6] = iVar4;
    pxVar2[iVar6] = 1;
    pxVar7 = pxVar7 + 4;
    iVar4 = *(int4 *)(iVar5 + 0x58);
    pxVar1[iVar6] = *(xunknown8 *)(iVar5 + -8);
    iVar5 = iVar5 + 0x68;
    iVar6 = iVar4;
  } while (iVar4 != -1);
  return;
}
