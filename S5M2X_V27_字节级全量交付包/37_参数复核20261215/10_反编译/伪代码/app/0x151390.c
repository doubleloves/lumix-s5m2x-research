
int4 * F_151390(int4 param_1)

{
  int4 *piVar1;
  xunknown8 xVar2;
  int4 iVar3;
  uint4 uVar4;
  int8 iVar5;
  int8 iVar6;
  int8 iVar7;
  int4 *piVar8;
  uint8 uVar9;
  uint4 extraout_w8;
  uint4 uVar10;
  uint4 extraout_w8_00;
  uint4 extraout_w8_01;
  uint4 extraout_w8_02;
  uint4 extraout_w9;
  uint4 uVar11;
  uint4 extraout_w9_00;
  uint4 extraout_w9_01;
  uint4 extraout_w9_02;
  uint4 extraout_w10;
  uint4 uVar12;
  uint4 extraout_w10_00;
  uint4 extraout_w10_01;
  uint4 extraout_w10_02;
  xunknown1 axStack_80 [128];
  
  iVar3 = 0;
  piVar8 = piRam000000011cb877a0;
  while (param_1 != *piVar8) {
    iVar3 = iVar3 + 1;
    piVar8 = piVar8 + 0x49a;
    if (iVar3 == 5) {
      return (int4 *)0x0;
    }
  }
  piVar8 = piRam000000011cb877a0 + (int8)iVar3 * 0x49a;
  if (piVar8 == (int4 *)0x0) {
    return (int4 *)0x0;
  }
  iVar5 = func_0x00011cb87270();
  piVar1 = piVar8 + 0x16;
  iVar6 = func_0x00011cb77050(piVar8[1],axStack_80);
  iVar7 = func_0x00011cb6ea00(piVar8[1],piVar1);
  if ((iVar5 == 0 || iVar6 == 0) || iVar7 == 0) {
    return (int4 *)0x0;
  }
  if ((uint4)piVar8[1] < 0x1000) {
    iVar3 = 0;
    if ((uint8)*(uint4 *)(iVar6 + 0x4c) != 0) {
      iVar3 = (int4)((int8)((int8)*(int4 *)(iVar7 + 0x14) * (uint8)*(uint4 *)(iVar5 + 0x4c)) /
                    (int8)(uint8)*(uint4 *)(iVar6 + 0x4c));
    }
    piVar8[0x1b] = iVar3;
    iVar3 = 0;
    if ((uint8)*(uint4 *)(iVar6 + 0x4c) != 0) {
      iVar3 = (int4)((int8)((int8)*(int4 *)(iVar7 + 0x18) * (uint8)*(uint4 *)(iVar5 + 0x4c)) /
                    (int8)(uint8)*(uint4 *)(iVar6 + 0x4c));
    }
    piVar8[0x1c] = iVar3;
    iVar3 = 0;
    if ((uint8)*(uint4 *)(iVar6 + 0x4c) != 0) {
      iVar3 = (int4)(((uint8)*(uint4 *)(iVar7 + 0x1ac) * (uint8)*(uint4 *)(iVar5 + 0x4c)) /
                    (uint8)*(uint4 *)(iVar6 + 0x4c));
    }
    piVar8[0x81] = iVar3;
    iVar3 = 0;
    if ((uint8)*(uint4 *)(iVar6 + 0x4c) != 0) {
      iVar3 = (int4)(((uint8)*(uint4 *)(iVar7 + 0x204) * (uint8)*(uint4 *)(iVar5 + 0x4c)) /
                    (uint8)*(uint4 *)(iVar6 + 0x4c));
    }
    piVar8[0x97] = iVar3;
    iVar3 = 0;
    if ((uint8)*(uint4 *)(iVar6 + 0x4c) != 0) {
      iVar3 = (int4)(((uint8)*(uint4 *)(iVar7 + 0x300) * (uint8)*(uint4 *)(iVar5 + 0x4c)) /
                    (uint8)*(uint4 *)(iVar6 + 0x4c));
    }
    piVar8[0xd6] = iVar3;
    iVar3 = 0;
    if ((uint8)*(uint4 *)(iVar6 + 0x4c) != 0) {
      iVar3 = (int4)(((uint8)*(uint4 *)(iVar7 + 0x304) * (uint8)*(uint4 *)(iVar5 + 0x4c)) /
                    (uint8)*(uint4 *)(iVar6 + 0x4c));
    }
    piVar8[0xd7] = iVar3;
    iVar3 = 0;
    if ((uint8)*(uint4 *)(iVar6 + 0x4c) != 0) {
      iVar3 = (int4)(((uint8)*(uint4 *)(iVar7 + 0x308) * (uint8)*(uint4 *)(iVar5 + 0x4c)) /
                    (uint8)*(uint4 *)(iVar6 + 0x4c));
    }
    uVar12 = piVar8[0x497];
    piVar8[0xd8] = iVar3;
    if (uVar12 != 100) {
      uVar9 = 0;
      uVar11 = *(int4 *)(iVar6 + 0x2c) - 0xe;
      if (uVar11 < 0xb) {
        uVar10 = 0;
        if (uVar12 != 0) {
          uVar10 = (uint4)(*(int4 *)(iRam000000011cb877a8 + (uint8)uVar11 * 4) * 100) / uVar12;
        }
        uVar9 = (uint8)uVar10;
        if (*(int4 *)(iVar6 + 0x5c) != 1) goto code_r0x00011cb87504;
code_r0x00011cb87654:
        if (*(int4 *)(iVar6 + 0x30) == 0) {
          iVar3 = func_0x00011cb86a20(uVar9,xRam000000011cb877b0);
          xVar2 = xRam000000011cb877b8;
          piVar8[0x52] = iVar3;
          iVar3 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          xVar2 = xRam000000011cb877c0;
          piVar8[0x53] = iVar3;
          iVar3 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          xVar2 = xRam000000011cb877c8;
          piVar8[0x55] = iVar3;
          uVar4 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          uVar12 = extraout_w10_00;
          uVar11 = extraout_w9_00;
          uVar10 = extraout_w8_00;
        }
        else {
          iVar3 = func_0x00011cb86a20(uVar9,xRam000000011cb877d0);
          xVar2 = xRam000000011cb877d8;
          piVar8[0x52] = iVar3;
          iVar3 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          xVar2 = xRam000000011cb877e0;
          piVar8[0x53] = iVar3;
          iVar3 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          xVar2 = xRam000000011cb877e8;
          piVar8[0x55] = iVar3;
          uVar4 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          uVar12 = extraout_w10_02;
          uVar11 = extraout_w9_02;
          uVar10 = extraout_w8_02;
        }
      }
      else {
        if (*(int4 *)(iVar6 + 0x5c) == 1) goto code_r0x00011cb87654;
code_r0x00011cb87504:
        if ((uint4)piVar8[0x47d] < 0x801) {
          iVar3 = func_0x00011cb86a20(uVar9,xRam000000011cb87810);
          xVar2 = xRam000000011cb87818;
          piVar8[0x52] = iVar3;
          iVar3 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          xVar2 = xRam000000011cb87820;
          piVar8[0x53] = iVar3;
          iVar3 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          xVar2 = xRam000000011cb87828;
          piVar8[0x55] = iVar3;
          uVar4 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          uVar12 = extraout_w10_01;
          uVar11 = extraout_w9_01;
          uVar10 = extraout_w8_01;
        }
        else {
          iVar3 = func_0x00011cb86a20(uVar9,xRam000000011cb877f0);
          xVar2 = xRam000000011cb877f8;
          piVar8[0x52] = iVar3;
          iVar3 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          xVar2 = xRam000000011cb87800;
          piVar8[0x53] = iVar3;
          iVar3 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          xVar2 = xRam000000011cb87808;
          piVar8[0x55] = iVar3;
          uVar4 = func_0x00011cb86a20(uVar9 & 0xffffffff,xVar2);
          uVar12 = extraout_w10;
          uVar11 = extraout_w9;
          uVar10 = extraout_w8;
        }
      }
      piVar8[0x52] = (uVar12 & 0xfffffff0) + 0x17;
      piVar8[0x53] = (uVar11 & 0xfffffffe) + 0x17;
      piVar8[0x55] = (uVar10 & 0xfffffff0) + 0x17;
      piVar8[0x56] = (uVar4 & 0xfffffffe) + 0x17;
    }
  }
  else if (((uint4)piVar8[1] < 0x2000) && (piVar8[0xcf] = piVar8[0x497], 500 < (uint4)piVar8[0x497])) {
    *(xunknown2 *)(piVar8 + 0x1b0) = 1;
    iVar3 = piVar8[0x479];
    goto joined_r0x00011cb87628;
  }
  iVar3 = piVar8[0x479];
joined_r0x00011cb87628:
  if ((iVar3 != 0xc) || ((int2)piVar8[0x499] != 1)) {
    return piVar1;
  }
  if (piVar8[0x498] == 0) {
    piVar8[0x39] = piVar8[0x39] + 5;
    piVar8[0x487] = *(uint4 *)(iVar6 + 0x4c) >> 1;
  }
  else if (piVar8[0x498] == 2) {
    piVar8[0x39] = piVar8[0x39] + -5;
    piVar8[0x487] = *(int4 *)(iVar6 + 0x4c) * 2;
  }
  *(xunknown2 *)(piVar8 + 0x499) = 0;
  return piVar1;
}
