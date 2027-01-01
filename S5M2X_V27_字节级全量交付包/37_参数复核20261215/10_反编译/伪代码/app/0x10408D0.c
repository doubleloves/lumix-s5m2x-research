
int4 F_10408D0(int8 *param_1)

{
  xunknown4 xVar1;
  uint4 uVar2;
  int8 iVar3;
  int8 *piVar4;
  int8 *piVar5;
  bool bVar6;
  int4 iVar7;
  int8 iVar8;
  int4 iStack_18;
  xunknown4 xStack_14;
  int2 iStack_10;
  xunknown2 xStack_e;
  int4 iStack_c;
  xunknown4 xStack_8;
  
  if (param_1 == (int8 *)0x0) {
    return 3;
  }
  if (*param_1 == 0) {
    return 3;
  }
  if ((int4)param_1[1] == 0) {
    return 3;
  }
  if ((param_1[1] & 0x300000003U) != 0) {
    return 3;
  }
  if (param_1[2] == 0) {
    return 3;
  }
  if ((int4)param_1[3] == 0) {
    return 3;
  }
  if ((param_1[3] & 0x300000003U) != 0) {
    return 3;
  }
  iVar7 = func_0x00011da767c0(*(xunknown4 *)((int8)param_1 + 0x24));
  piVar5 = piRam000000011da76c30;
  piVar4 = piRam000000011da76c28;
  if (iVar7 != 0) {
    return iVar7;
  }
  *piRam000000011da76c28 = *param_1;
  *(uint4 *)(piVar4 + 1) = *(uint4 *)(param_1 + 1) >> 2;
  *(uint4 *)((int8)piVar4 + 0xc) = *(uint4 *)((int8)param_1 + 0xc) >> 2;
  *piVar5 = param_1[2];
  *(uint4 *)(piVar5 + 1) = *(uint4 *)(param_1 + 3) >> 2;
  *(uint4 *)((int8)piVar5 + 0xc) = *(uint4 *)((int8)param_1 + 0x1c) >> 2;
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
  iStack_18 = (int4)*piRam000000011da76c28;
  xStack_14 = (xunknown4)((uint8)*piRam000000011da76c28 >> 0x20);
  iStack_10 = (int2)piRam000000011da76c28[1] << 2;
  iStack_c = *(int4 *)((int8)piRam000000011da76c28 + 0xc) << 2;
  iVar7 = func_0x00011d534ce0(&iStack_18);
  if (iVar7 != 0) {
    return 2;
  }
  iVar7 = func_0x00011da75830(param_1);
  if (iVar7 != 0) {
    return iVar7;
  }
  iVar8 = *piRam000000011da76c30;
  iStack_18 = 0;
  xStack_14 = 0;
  iStack_10 = 0;
  xStack_e = 0;
  iStack_c = 0;
  xStack_8 = 2;
  uVar2 = *(uint4 *)((int8)piRam000000011da76c30 + 0xc);
  if (uVar2 < 0x1d) {
    if ((0x1c - uVar2 < *(uint4 *)(piRam000000011da76c30 + 1)) &&
       (iVar3 = (uint8)(0x1c - uVar2) * 4, iVar8 + iVar3 != 0)) {
      iVar7 = *(int4 *)(iVar8 + iVar3);
      if ((iVar7 != 2) && ((iVar7 != 3 && (iVar7 != 1)))) goto code_r0x00011da76af4;
      iStack_18 = iVar7;
    }
code_r0x00011da76b6c:
    if ((0x1d - uVar2 < *(uint4 *)(piRam000000011da76c30 + 1)) &&
       (iVar3 = (uint8)(0x1d - uVar2) * 4, iVar8 + iVar3 != 0)) {
      xStack_14 = *(xunknown4 *)(iVar8 + iVar3);
    }
code_r0x00011da76b98:
    if ((0x1e - uVar2 < *(uint4 *)(piRam000000011da76c30 + 1)) &&
       (iVar3 = (uint8)(0x1e - uVar2) * 4, iVar8 + iVar3 != 0)) {
      xVar1 = *(xunknown4 *)(iVar8 + iVar3);
      iStack_10 = (int2)xVar1;
      xStack_e = (xunknown2)((uint4)xVar1 >> 0x10);
    }
code_r0x00011da76bc4:
    if ((0x1f - uVar2 < *(uint4 *)(piRam000000011da76c30 + 1)) &&
       (iVar3 = (uint8)(0x1f - uVar2) * 4, iVar8 + iVar3 != 0)) {
      iStack_c = *(xunknown4 *)(iVar8 + iVar3);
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
    xStack_8 = 1;
  }
code_r0x00011da76b14:
  iVar7 = func_0x00011d534f10(&iStack_18);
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
