
int4 F_1040950(void)

{
  xunknown4 xVar1;
  uint4 uVar2;
  int8 iVar3;
  xunknown8 *pxVar4;
  int8 *piVar5;
  bool bVar6;
  int4 iVar7;
  int8 iVar8;
  xunknown8 *unaff_x19;
  xunknown4 xStack0000000000000038;
  xunknown4 xStack000000000000003c;
  int2 in_stack_00000040;
  xunknown2 xStack0000000000000042;
  int4 iStack0000000000000044;
  xunknown4 in_stack_00000048;
  
  piVar5 = piRam000000011da76c30;
  pxVar4 = piRam000000011da76c28;
  *piRam000000011da76c28 = *unaff_x19;
  *(uint4 *)(pxVar4 + 1) = *(uint4 *)(unaff_x19 + 1) >> 2;
  *(uint4 *)((int8)pxVar4 + 0xc) = *(uint4 *)((int8)unaff_x19 + 0xc) >> 2;
  *piVar5 = unaff_x19[2];
  *(uint4 *)(piVar5 + 1) = *(uint4 *)(unaff_x19 + 3) >> 2;
  *(uint4 *)((int8)piVar5 + 0xc) = *(uint4 *)((int8)unaff_x19 + 0x1c) >> 2;
  func_0x00011d535060();
  func_0x00011d5350c0(0);
  func_0x00011d534cc0();
  bVar6 = false;
  if ((*(uint4 *)((int8)piVar5 + 0xc) < 0x16) &&
     (uVar2 = 0x15 - *(uint4 *)((int8)piVar5 + 0xc), uVar2 < *(uint4 *)(piVar5 + 1))) {
    bVar6 = false;
    if (*piRam000000011da76c30 + (uint8)uVar2 * 4 != 0) {
      bVar6 = *(int4 *)(*piRam000000011da76c30 + (uint8)uVar2 * 4) == 1;
    }
  }
  func_0x00011d535080(bVar6);
  bVar6 = false;
  if (((*(uint4 *)((int8)piRam000000011da76c30 + 0xc) < 0x15) &&
      (uVar2 = 0x14 - *(uint4 *)((int8)piRam000000011da76c30 + 0xc), uVar2 < *(uint4 *)(piRam000000011da76c30 + 1)))
     && (*piRam000000011da76c30 + (uint8)uVar2 * 4 != 0)) {
    bVar6 = *(int4 *)(*piRam000000011da76c30 + (uint8)uVar2 * 4) == 1;
  }
  func_0x00011d5350a0(bVar6);
  xStack0000000000000038 = (int4)*piRam000000011da76c28;
  xStack000000000000003c = (xunknown4)((uint8)*piRam000000011da76c28 >> 0x20);
  in_stack_00000040 = (int2)*(xunknown4 *)(piRam000000011da76c28 + 1) << 2;
  iStack0000000000000044 = *(int4 *)((int8)piRam000000011da76c28 + 0xc) << 2;
  iVar7 = func_0x00011d534ce0(&xStack0000000000000038);
  if (iVar7 != 0) {
    return 2;
  }
  iVar7 = func_0x00011da75830();
  if (iVar7 != 0) {
    return iVar7;
  }
  iVar8 = *piRam000000011da76c30;
  xStack0000000000000038 = 0;
  xStack000000000000003c = 0;
  in_stack_00000040 = 0;
  xStack0000000000000042 = 0;
  iStack0000000000000044 = 0;
  in_stack_00000048 = 2;
  uVar2 = *(uint4 *)((int8)piRam000000011da76c30 + 0xc);
  if (uVar2 < 0x1d) {
    if ((0x1c - uVar2 < *(uint4 *)(piRam000000011da76c30 + 1)) &&
       (iVar3 = (uint8)(0x1c - uVar2) * 4, iVar8 + iVar3 != 0)) {
      iVar7 = *(int4 *)(iVar8 + iVar3);
      if ((iVar7 != 2) && ((iVar7 != 3 && (iVar7 != 1)))) goto code_r0x00011da76af4;
      xStack0000000000000038 = iVar7;
    }
code_r0x00011da76b6c:
    if ((0x1d - uVar2 < *(uint4 *)(piRam000000011da76c30 + 1)) &&
       (iVar3 = (uint8)(0x1d - uVar2) * 4, iVar8 + iVar3 != 0)) {
      xStack000000000000003c = *(xunknown4 *)(iVar8 + iVar3);
    }
code_r0x00011da76b98:
    if ((0x1e - uVar2 < *(uint4 *)(piRam000000011da76c30 + 1)) &&
       (iVar3 = (uint8)(0x1e - uVar2) * 4, iVar8 + iVar3 != 0)) {
      xVar1 = *(xunknown4 *)(iVar8 + iVar3);
      in_stack_00000040 = (int2)xVar1;
      xStack0000000000000042 = (xunknown2)((uint4)xVar1 >> 0x10);
    }
code_r0x00011da76bc4:
    if ((0x1f - uVar2 < *(uint4 *)(piRam000000011da76c30 + 1)) &&
       (iVar3 = (uint8)(0x1f - uVar2) * 4, iVar8 + iVar3 != 0)) {
      iStack0000000000000044 = *(xunknown4 *)(iVar8 + iVar3);
    }
  }
  else {
code_r0x00011da76af4:
    if (uVar2 < 0x1e) goto code_r0x00011da76b6c;
    if (uVar2 == 0x1e) goto code_r0x00011da76b98;
    if (uVar2 == 0x1f) goto code_r0x00011da76bc4;
    if (uVar2 != 0x20) goto code_r0x00011da76b14;
  }
  if (((0x20 - uVar2 < *(uint4 *)(piRam000000011da76c30 + 1)) &&
      (iVar3 = (uint8)(0x20 - uVar2) * 4, iVar8 + iVar3 != 0)) && (*(int4 *)(iVar8 + iVar3) == 1)) {
    in_stack_00000048 = 1;
  }
code_r0x00011da76b14:
  iVar7 = func_0x00011d534f10(&xStack0000000000000038);
  if (iVar7 == 0) {
    func_0x00011da75480(0);
    func_0x00011da75610(0);
    func_0x00011da75760(0);
    func_0x00011d535040(1);
    func_0x00011ca3663c(0x2a);
    func_0x00011d535040(0);
    func_0x00011d535060(0);
    func_0x00011d535020(0);
    return 0;
  }
  return 2;
}
