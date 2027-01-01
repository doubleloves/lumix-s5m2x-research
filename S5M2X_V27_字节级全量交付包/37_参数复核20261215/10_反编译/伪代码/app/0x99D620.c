
xunknown8 F_99D620(int8 *param_1)

{
  uint4 uVar1;
  int4 iVar2;
  int4 iVar3;
  int8 iVar4;
  code *pcVar5;
  int4 iVar6;
  xunknown8 xVar7;
  int8 iVar8;
  int4 iVar9;
  
  xVar7 = 2;
  if (param_1 != (int8 *)0x0) {
    xRam000000000e200100 = 0;
    func_0x00011ca3663c(0x2a);
    if (*(uint2 *)(param_1 + 1) >> 2 != 0) {
      iVar8 = 0;
      iVar9 = 0;
      iVar4 = *param_1;
      do {
        iVar6 = 1;
        *(xunknown4 *)((uint8)(iVar9 + (*(uint4 *)((int8)param_1 + 0xc) >> 2)) * 4 + 0xe200400) =
             *(xunknown4 *)(iVar4 + iVar8);
        func_0x00011ca377ec(100);
        while( true ) {
          iVar3 = *(int4 *)((uint8)(iVar9 + (*(uint4 *)((int8)param_1 + 0xc) >> 2)) * 4 + 0xe200400);
          func_0x00011ca377ec(100);
          iVar4 = *param_1;
          if (*(int4 *)(iVar4 + iVar8) == iVar3) break;
          if (((*(uint2 *)*pxRam000000011d3d3790 & 1) != 0) &&
             (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
            iVar2 = iVar9 + (*(uint4 *)((int8)param_1 + 0xc) >> 2);
            (*pcVar5)(xRam000000011d3d3798,iVar6,iVar2,iVar2,*(xunknown4 *)(*param_1 + iVar8),iVar3);
          }
          iVar6 = iVar6 + 1;
          if (iVar6 == 7) {
            xVar7 = 1;
            goto code_r0x00011d3d36fc;
          }
        }
        uVar1 = iVar9 + 1;
        iVar8 = iVar8 + 4;
        iVar9 = iVar9 + 1;
      } while ((uVar1 & 0xffff) < (uint4)(*(uint2 *)(param_1 + 1) >> 2));
    }
    xVar7 = 0;
code_r0x00011d3d36fc:
    xRam000000000e200100 = 1;
    func_0x00011ca3663c(0x2a);
  }
  return xVar7;
}
