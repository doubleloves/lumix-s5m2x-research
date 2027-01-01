
void F_0(void)

{
  xunknown8 xVar1;
  xunknown8 *pxVar2;
  uint8 uVar3;
  xunknown8 *pxVar5;
  xunknown8 *pxVar4;
  
  uVar3 = mpidr_el1;
  if ((uVar3 & 3) == 3) {
    WaitForEvent();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  uVar3 = daif;
  daif = uVar3 | 0xc0;
  vbar_el1 = xRam000000010f926040;
  uVar3 = mpidr_el1;
  if ((uVar3 & 3) == 0) {
    func_0x00010f926130();
    func_0x00010f926220();
    IC_IALLU();
    func_0x00010f9263d0();
    pxVar2 = pxRam000000010f9261e8;
    xVar1 = xRam000000010f9261d8;
    pxVar4 = pxRam000000010f9261e0;
    if (pxRam000000010f9261e0 < pxRam000000010f9261e8) {
      do {
        pxVar5 = pxVar4 + 1;
        *pxVar4 = xVar1;
        pxVar4 = pxVar5;
      } while (pxVar5 < pxVar2);
      DataMemoryBarrier(2,3);
    }
    *piRam000000010f9261f0 = (int4)xRam000000010f9261f8;
  }
  else {
    uVar3 = mpidr_el1;
    uVar3 = uVar3 & 3;
    if (((uVar3 != 1) && (uVar3 != 2)) && (uVar3 != 3)) {
      do {
        WaitForEvent();
      } while( true );
    }
    func_0x00010f926130();
    do {
    } while (*piRam000000010f9261f0 != iRam000000010f9261c4);
    IC_IALLU();
    func_0x00010f9263d0();
  }
  (*pcRam000000010f926218)();
  do {
    WaitForEvent();
  } while( true );
}
