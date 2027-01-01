
xunknown8 F_A808D0(int2 param_1)

{
  int8 iVar1;
  int8 iVar2;
  uint4 uVar3;
  int4 iVar4;
  code *pcVar5;
  int8 iVar6;
  xunknown1 axStack_2c [36];
  int2 iStack_8;
  int2 iStack_6;
  
  iVar6 = (int8)param_1 * 0x2d0;
  iVar1 = iRam000000011d4b6ab8 + iVar6;
  uVar3 = *(uint4 *)(iVar1 + 8);
  if (param_1 != -1) {
    iVar2 = iRam000000011d4b6ac0 + ((uint8)*(uint2 *)(iVar1 + 0x50) * 0x170 + (uint8)uVar3 + 0x120) * 2;
    iStack_8 = *(int2 *)(iVar2 + 0x14);
    if ((iStack_8 != 0) && (iStack_6 = *(int2 *)(iVar2 + 0x1a), iStack_6 != 0)) {
      if (*(char *)(iRam000000011d4b6ab8 + (int8)*(int2 *)(iVar1 + 0x5a) * 0x2d0 + 0xc) == '\x01') {
        return 0;
      }
      iVar4 = func_0x00011daeb230(*(int4 *)(iRam000000011d4b6ab8 + iVar6) + -0x11,axStack_2c);
      if (iVar4 == 0) {
        return 0;
      }
      if ((*puRam000000011d4b6ac8 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4b6ad0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar5 = (code *)func_0x00011ca368dc();
      if (pcVar5 == (code *)0x0) {
        return 2;
      }
      (*pcVar5)(xRam000000011d4b6af8,0x1581,xRam000000011d4b6ae8,xRam000000011d4b6ae0,0x1581,xRam000000011d4b6ad8,
                iVar4);
      return 2;
    }
  }
  if ((((*puRam000000011d4b6ac8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4b6ad0 >> 2 & 1) == 0)) ||
     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 == (code *)0x0)) {
    return 2;
  }
  iVar6 = iRam000000011d4b6ab8 + (int8)param_1 * 0x2d0;
  iVar1 = iRam000000011d4b6ac0 + ((uint8)*(uint2 *)(iVar6 + 0x50) * 0x170 + (uint8)uVar3 + 0x120) * 2;
  (*pcVar5)(xRam000000011d4b6af0,0x1574,xRam000000011d4b6ae8,xRam000000011d4b6ae0,0x1574,xRam000000011d4b6ad8,
            (int4)param_1,*(xunknown2 *)(iVar1 + 0x14),*(xunknown2 *)(iVar1 + 0x1a),(int4)*(int2 *)(iVar6 + 4));
  return 2;
}
