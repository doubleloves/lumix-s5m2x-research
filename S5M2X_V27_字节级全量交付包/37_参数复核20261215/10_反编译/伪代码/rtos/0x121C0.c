
void F_121C0(int4 param_1)

{
  xunknown8 *pxVar1;
  xunknown1 *pxVar2;
  xunknown8 xVar3;
  int4 iVar4;
  int8 unaff_x19;
  int8 iVar5;
  int4 unaff_w20;
  int4 iVar6;
  int8 unaff_x21;
  xunknown4 *pxVar7;
  xunknown1 xStack0000000000000054;
  xunknown1 xStack0000000000000058;
  uint4 in_stack_00000060;
  xunknown4 xStack0000000000000070;
  xunknown4 xStack0000000000000074;
  xunknown4 in_stack_00000078;
  xunknown8 in_stack_000000a0;
  
  do {
    *(int4 *)(*(int8 *)(unaff_x21 + 0x3b0) + (int8)unaff_w20 * 4) = param_1;
    unaff_w20 = *(int4 *)(unaff_x19 + 0x20);
    if (unaff_w20 == -1) {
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
      func_0x00010f93d1f0(xRam000000010f938408,&xStack0000000000000054,1);
      xVar3 = xRam000000010f938420;
      iVar5 = iRam000000010f938410;
      pxVar7 = pxRam000000010f938418;
      iVar6 = 2;
      do {
        pxVar2[iVar6] = 0;
        pxVar1[iVar6] = xVar3;
        func_0x00010f98f780(&xStack0000000000000058,iVar5);
        in_stack_00000060 = in_stack_00000060 | 0x20000;
        xStack0000000000000070 = *pxVar7;
        in_stack_000000a0 = *(xunknown8 *)(pxVar7 + 2);
        xStack0000000000000074 = in_stack_00000078;
        in_stack_00000078 = 0;
        iVar4 = func_0x00010f93cd60(&xStack0000000000000058);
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
    param_1 = func_0x00010f93ce40(unaff_x19 + 0x28);
    unaff_x19 = unaff_x19 + 0x28;
  } while (-1 < param_1);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}
