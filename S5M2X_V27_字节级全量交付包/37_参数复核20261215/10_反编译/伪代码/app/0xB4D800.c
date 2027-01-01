
void F_B4D800(void)

{
  xunknown4 *pxVar1;
  xunknown4 *pxVar2;
  xunknown8 xVar3;
  int8 iVar4;
  int8 iStack_10;
  int8 iStack_8;
  
  pxVar2 = pxRam000000011d5839b8;
  if (*piRam000000011d5839b0 == 0) {
    do {
      xVar3 = 1000;
      func_0x00011d56be70(*pxVar2,0,&iStack_10);
      if (iStack_10 != 0) {
        func_0x00011d5836e0();
        xVar3 = 100;
      }
      func_0x00011d56be70(*pxRam000000011d5839c0,0,&iStack_8);
      if ((iStack_8 != 0) && (iVar4 = *piRam000000011d5839c8, iVar4 != 0)) {
        *(int8 *)(iVar4 + 0x30) = *(int8 *)(iVar4 + 0x30) - *(int8 *)(iStack_8 + -0x10);
        *(int8 *)(iVar4 + 0x48) = *(int8 *)(iVar4 + 0x48) + *(int8 *)(iStack_8 + -0x10);
        func_0x00011d56b6f0();
        *(int4 *)(iVar4 + 0x40) = *(int4 *)(iVar4 + 0x40) + 1;
      }
      func_0x00011d56b050(xVar3);
    } while (*piRam000000011d5839b0 == 0);
  }
  pxVar2 = pxRam000000011d5839b8;
  do {
    func_0x00011d56be70(*pxVar2,1,&iStack_10);
    pxVar1 = pxRam000000011d5839c0;
    if (iStack_10 == 0) break;
    func_0x00011d5836e0();
    pxVar1 = pxRam000000011d5839c0;
  } while (iStack_10 != 0);
  do {
    do {
      func_0x00011d56be70(*pxVar1,1,&iStack_8);
      if (iStack_8 == 0) goto code_r0x00011d58396c;
      iVar4 = *piRam000000011d5839c8;
    } while (iVar4 == 0);
    *(int8 *)(iVar4 + 0x30) = *(int8 *)(iVar4 + 0x30) - *(int8 *)(iStack_8 + -0x10);
    *(int8 *)(iVar4 + 0x48) = *(int8 *)(iVar4 + 0x48) + *(int8 *)(iStack_8 + -0x10);
    func_0x00011d56b6f0();
    *(int4 *)(iVar4 + 0x40) = *(int4 *)(iVar4 + 0x40) + 1;
  } while (iStack_8 != 0);
code_r0x00011d58396c:
  *pxRam000000011d5839d0 = 1;
  func_0x00011ca36d04();
  return;
}
