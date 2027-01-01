
void F_38A620(void)

{
  uint1 uVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  int8 iVar5;
  int8 *piVar6;
  xunknown4 xVar7;
  int8 iVar8;
  uint4 uVar9;
  xunknown1 *pxVar10;
  
  xVar7 = func_0x00011ca37a4c(0xb);
  piVar6 = piRam000000011cdc0660;
  *piRam000000011cdc0660 = piRam000000011cdc0660[1];
  func_0x00011ca36c9c(0xb,xVar7);
  iVar5 = iRam000000011cdb3e28;
  iVar8 = *piVar6;
  if (iVar8 != 0) {
    if (*(int4 *)(iVar8 + 0xac) != *piRam000000011cdb3e18) {
      uVar1 = *puRam000000011cdb3e20;
      uVar9 = (uint4)uVar1;
      uVar2 = uVar1 - 0x10;
      uVar4 = (uint4)uVar1;
      if ((int4)uVar2 < (int4)(uint4)uVar1) {
        while( true ) {
          pxVar10 = (xunknown1 *)(iRam000000011cdb3e28 + (int8)(int4)uVar9 * 0x96b8);
          if (*(int4 *)(iVar8 + 0x6c) == *(int4 *)(pxVar10 + 4)) {
            *piRam000000011cdb3e18 = *(int4 *)(iVar8 + 0xac);
            pxVar10[0x6168] = *(xunknown1 *)(iVar8 + 0x1921);
            pxVar10[0x6169] = *(xunknown1 *)(iVar8 + 0x1922);
            pxVar10[0x616a] = *(xunknown1 *)(iVar8 + 0x1923);
            pxVar10[0x616b] = *(xunknown1 *)(iVar8 + 0x1924);
            *(xunknown4 *)(pxVar10 + 0x61cc) = *(xunknown4 *)(iRam000000011cdb3e30 + 0x38);
            F_37C400(iVar8,iVar5 + (int8)(int4)uVar9 * 0x96b8);
            *(xunknown4 *)(pxVar10 + 4) = *(xunknown4 *)(iVar8 + 0x6c);
            func_0x00011ca370a4(pxVar10 + 0x61d0,iVar8,0x3498);
            func_0x00011ca3625c(iVar5 + (int8)(int4)uVar9 * 0x96b8 + 0x9668,0,0x4c);
            *pxVar10 = 1;
            return;
          }
          uVar3 = uVar4 - 1;
          if (uVar3 == uVar2) break;
          uVar9 = uVar4 + 0xf;
          if (-1 < (int4)uVar3) {
            uVar9 = uVar3;
          }
          uVar4 = uVar3;
        }
      }
      return;
    }
  }
  return;
}
