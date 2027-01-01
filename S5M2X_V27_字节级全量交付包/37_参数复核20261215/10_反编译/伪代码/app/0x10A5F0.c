
void F_10A5F0(void)

{
  int2 iVar1;
  int2 iVar2;
  int2 iVar3;
  int2 iVar4;
  int2 iVar5;
  xunknown2 *pxVar6;
  xunknown2 *pxVar7;
  int2 *piVar8;
  int2 *piVar9;
  int2 *piVar10;
  int2 *piVar11;
  
  pxVar6 = pxRam000000011cb407c8;
  if (*pcRam000000011cb407b8 != '\x01') {
    return;
  }
  iVar2 = *(int2 *)(iRam000000011cb407c0 + 0x19020);
  iVar3 = *(int2 *)(iRam000000011cb407c0 + 0x19026);
  iVar1 = iVar3 + 3;
  iVar4 = *(int2 *)(iRam000000011cb407c0 + 0x19022);
  piVar8 = pxRam000000011cb407c8 + 5;
  piVar11 = pxRam000000011cb407c8 + -1;
  piVar9 = piVar8;
  iVar5 = iVar2;
  do {
    piVar10 = piVar9 + -1;
    *piVar9 = iVar1 + (int2)((iVar5 * 0xff) / 0x708) * 4;
    iVar5 = iVar5 - iVar4;
    piVar9 = piVar10;
  } while (piVar10 != piVar11);
  iVar2 = iVar2 + *(int2 *)(iRam000000011cb407c0 + 0x19024) + 1;
  piVar9 = pxRam000000011cb407c8 + 0xb;
  do {
    piVar11 = piVar9 + -1;
    *piVar9 = iVar1 + (int2)((iVar2 * 0xff) / 0x708) * 4;
    iVar2 = iVar2 - iVar4;
    piVar9 = piVar11;
  } while (piVar8 != piVar11);
  iVar2 = *(int2 *)(iRam000000011cb407c0 + 0x1902c);
  iVar4 = *(int2 *)(iRam000000011cb407c0 + 0x1902e);
  piVar8 = pxRam000000011cb407c8 + 0xc;
  iVar5 = iVar2;
  do {
    piVar9 = piVar8 + 1;
    *piVar8 = iVar1 + (int2)((iVar5 * 0xff) / 0x708) * 4;
    iVar5 = iVar4 + iVar5;
    piVar8 = piVar9;
  } while (pxVar6 + 0x12 != piVar9);
  iVar2 = iVar2 + ~*(uint2 *)(iRam000000011cb407c0 + 0x19030);
  piVar8 = pxRam000000011cb407c8 + 0x12;
  do {
    piVar9 = piVar8 + 1;
    *piVar8 = iVar3 + 3 + (int2)((iVar2 * 0xff) / 0x708) * 4;
    pxVar7 = pxRam000000011cb407c8;
    iVar2 = iVar4 + iVar2;
    piVar8 = piVar9;
  } while (pxVar6 + 0x18 != piVar9);
  pxRam000000011cb407c8[6] = 0;
  *pxVar7 = 0;
  pxVar7[0x17] = 0x3ff;
  pxVar7[0x11] = 0x3ff;
  *pcRam000000011cb407b8 = '\0';
  return;
}
