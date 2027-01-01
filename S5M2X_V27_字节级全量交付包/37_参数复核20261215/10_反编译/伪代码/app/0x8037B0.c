
/* WARNING: Possible PIC construction at 0x00011d25e498: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d25e660: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d25e50c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d25e4dc: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d25e218: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d25dfd0: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d25e008: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d25e040: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d25e484: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d25e5b0: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d25e570: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d25e55c: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d25e574) */
/* WARNING: Removing unreachable block (ram,0x00011d25e5b4) */
/* WARNING: Removing unreachable block (ram,0x00011d25e488) */
/* WARNING: Removing unreachable block (ram,0x00011d25e044) */
/* WARNING: Removing unreachable block (ram,0x00011d25e258) */
/* WARNING: Removing unreachable block (ram,0x00011d25e268) */
/* WARNING: Removing unreachable block (ram,0x00011d25e270) */
/* WARNING: Removing unreachable block (ram,0x00011d25e050) */
/* WARNING: Removing unreachable block (ram,0x00011d25e05c) */
/* WARNING: Removing unreachable block (ram,0x00011d25e0b4) */
/* WARNING: Removing unreachable block (ram,0x00011d25e220) */
/* WARNING: Removing unreachable block (ram,0x00011d25e0cc) */
/* WARNING: Removing unreachable block (ram,0x00011d25e0d0) */
/* WARNING: Removing unreachable block (ram,0x00011d25e550) */
/* WARNING: Removing unreachable block (ram,0x00011d25e00c) */
/* WARNING: Removing unreachable block (ram,0x00011d25dfd4) */
/* WARNING: Removing unreachable block (ram,0x00011d25e21c) */
/* WARNING: Removing unreachable block (ram,0x00011d25e4e0) */
/* WARNING: Removing unreachable block (ram,0x00011d25e510) */
/* WARNING: Removing unreachable block (ram,0x00011d25e664) */
/* WARNING: Removing unreachable block (ram,0x00011d25e49c) */
/* WARNING: Removing unreachable block (ram,0x00011d25e560) */
/* WARNING: Removing unreachable block (ram,0x00011d25e0f8) */
/* WARNING: Removing unreachable block (ram,0x00011d25e578) */
/* WARNING: Removing unreachable block (ram,0x00011d25e10c) */
/* WARNING: Removing unreachable block (ram,0x00011d25e564) */
/* WARNING: Removing unreachable block (ram,0x00011d25e150) */
/* WARNING: Removing unreachable block (ram,0x00011d25e5b8) */
/* WARNING: Removing unreachable block (ram,0x00011d25e180) */
/* WARNING: Removing unreachable block (ram,0x00011d25e5a4) */
/* WARNING: Removing unreachable block (ram,0x00011d25e198) */
/* WARNING: Removing unreachable block (ram,0x00011d25e58c) */
/* WARNING: Removing unreachable block (ram,0x00011d25e1a0) */
/* WARNING: Removing unreachable block (ram,0x00011d25e450) */
/* WARNING: Removing unreachable block (ram,0x00011d25e1c4) */
/* WARNING: Removing unreachable block (ram,0x00011d25e478) */

xunknown1  [16] F_8037B0(uint4 param_1,char param_2,int8 param_3,int8 param_4)

{
  int8 iVar1;
  int8 iVar2;
  int8 iVar3;
  int8 iVar4;
  xunknown4 xVar5;
  xunknown4 xVar6;
  char cVar7;
  xunknown1 xVar8;
  char cVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint4 uVar14;
  uint4 uVar15;
  uint4 uVar16;
  uint4 uVar17;
  int4 iVar18;
  uint4 uVar19;
  uint4 uVar20;
  uint8 uVar21;
  uint1 uVar22;
  xunknown8 xVar23;
  xunknown1 xVar24;
  xunknown8 xVar25;
  xunknown1 axVar26 [16];
  xunknown1 axVar27 [16];
  
  iVar3 = iRam000000011d239840;
  if (((0x108 < param_1) || (param_3 == 0)) ||
     (*(char *)(iRam000000011d239828 + (uint8)param_1 * 0x9a00 + 0x6898) == '\0')) {
    uVar21 = 0;
    xVar23 = xRam000000011d239830;
    goto code_r0x00011d3c1440;
  }
  iVar1 = iRam000000011d239838 + 0xd4;
  iVar2 = iRam000000011d239828 + (uint8)param_1 * 0x9a00 + 0x6898;
  if (*(int4 *)(param_3 + 8) == 0) {
    xVar25 = 0;
  }
  else {
    xVar25 = 1;
    if (*(int4 *)(param_3 + 8) != 1) {
      uVar21 = 0;
      xVar23 = xRam000000011d25e6b0;
      goto code_r0x00011d3c1440;
    }
  }
  xVar5 = *(xunknown4 *)(iVar2 + -0x6898);
  xVar6 = *(xunknown4 *)(iVar2 + 4);
  cVar7 = func_0x00011d2391a0(xVar5,xVar6,param_3,iVar1);
  xVar23 = xRam000000011d25e6b0;
  if (param_2 == '\0') {
    func_0x00011d3c1440(*(int4 *)(param_3 + 0x14) == 2,xRam000000011d25e6b0,0x184);
    if ((*(int4 *)(param_3 + 0x18) == 3) || (*(int4 *)(iVar2 + 0xd8) == 7)) {
      *(xunknown1 *)(iVar2 + 0xd) = 0;
      xVar8 = 0;
      *(xunknown8 *)(iVar2 + 0xc0) = 0;
      *(xunknown8 *)(iVar2 + 200) = 0;
      *(xunknown8 *)(iVar2 + 0xd0) = 0;
    }
    else {
      *(xunknown1 *)(iVar2 + 0xd) = 1;
      xVar23 = xRam000000011d25e6b8;
      *(xunknown8 *)(iVar2 + 0xc0) = xRam000000011d25e6b8;
      *(xunknown8 *)(iVar2 + 200) = xVar23;
      *(xunknown8 *)(iVar2 + 0xd0) = xVar23;
      xVar8 = 1;
    }
    *(xunknown1 *)(iVar2 + 0xbe) = xVar8;
    uVar10 = *(uint4 *)(param_3 + 8);
    if (cVar7 == '\0' || *(char *)(iVar2 + 0x108) != '\x01') {
code_r0x00011d25df64:
      xVar8 = *(xunknown1 *)(iVar1 + (uint8)uVar10 * 8 + 0x14);
      *(xunknown1 *)(iVar2 + 0x109) = xVar8;
      xVar24 = 0;
    }
    else {
      iVar3 = iVar1 + (uint8)uVar10 * 8;
      iVar18 = *(int4 *)(iVar2 + 0x110);
      if (iVar18 == *(int4 *)(iVar3 + 0x10)) {
        cVar9 = func_0x00011d239100(param_3);
        if (cVar9 == '\0') goto code_r0x00011d25df64;
        iVar18 = *(int4 *)(iVar2 + 0x110);
      }
      *(uint1 *)(iVar2 + 0x109) = *(uint1 *)(iVar3 + 0x14) ^ 1;
      xVar24 = 1;
      *(int4 *)(iVar3 + 0x10) = iVar18;
      *(xunknown1 *)(iVar3 + 0x14) = *(xunknown1 *)(iVar2 + 0x109);
      xVar8 = *(xunknown1 *)(iVar2 + 0x109);
    }
    *(xunknown1 *)(iVar2 + 0x68) = xVar24;
    *(xunknown1 *)(iVar2 + 0x69) = xVar8;
    uVar10 = *(uint4 *)(param_3 + 8);
    if (cVar7 == '\0' || *(char *)(iVar2 + 0xa24) != '\x01') {
code_r0x00011d25df90:
      xVar8 = *(xunknown1 *)(iVar1 + (uint8)uVar10 * 8 + 0x20);
      *(xunknown1 *)(iVar2 + 0x48) = xVar8;
      xVar24 = 0;
    }
    else {
      iVar3 = iVar1 + (uint8)uVar10 * 8;
      iVar18 = *(int4 *)(iVar2 + 0x1238);
      if ((iVar18 == *(int4 *)(iVar3 + 0x24)) && (cVar7 = func_0x00011d239100(param_3), cVar7 == '\0'))
      goto code_r0x00011d25df90;
      uVar22 = *(uint1 *)(iVar3 + 0x20) ^ 1;
      *(uint1 *)(iVar2 + 0x48) = uVar22;
      *(uint1 *)(iVar3 + 0x20) = uVar22;
      xVar24 = 1;
      *(int4 *)(iVar3 + 0x24) = iVar18;
      xVar8 = *(xunknown1 *)(iVar2 + 0x48);
    }
    *(xunknown1 *)(iVar2 + 0x49) = xVar24;
    *(xunknown1 *)(iVar2 + 0x4a) = xVar8;
    uVar21 = (uint8)(*(char *)(iVar2 + 0x58) == *(char *)(iVar2 + 0x5c));
    xVar23 = xRam000000011d25e6b0;
    goto code_r0x00011d3c1440;
  }
  func_0x00011d3c1460(xVar25,xVar25,xRam000000011d25e6b0,0x5bb);
  if (*(char *)(iVar2 + 0x2620) == '\0') {
    uVar21 = 0;
    goto code_r0x00011d3c1440;
  }
  uVar10 = *(uint4 *)(param_3 + 8);
  if (cVar7 == '\0' || *(char *)(iVar2 + 0x2728) != '\x01') {
code_r0x00011d25de14:
    xVar8 = *(xunknown1 *)(iVar1 + (uint8)uVar10 * 8 + 0x14);
    *(xunknown1 *)(iVar2 + 0x2729) = xVar8;
    xVar24 = 0;
  }
  else {
    iVar4 = iVar1 + (uint8)uVar10 * 8;
    iVar18 = *(int4 *)(iVar2 + 0x2730);
    if (iVar18 == *(int4 *)(iVar4 + 0x10)) {
      cVar9 = func_0x00011d239100(param_3);
      if (cVar9 == '\0') goto code_r0x00011d25de14;
      iVar18 = *(int4 *)(iVar2 + 0x2730);
    }
    *(uint1 *)(iVar2 + 0x2729) = *(uint1 *)(iVar4 + 0x14) ^ 1;
    xVar24 = 1;
    *(int4 *)(iVar4 + 0x10) = iVar18;
    *(xunknown1 *)(iVar4 + 0x14) = *(xunknown1 *)(iVar2 + 0x2729);
    xVar8 = *(xunknown1 *)(iVar2 + 0x2729);
  }
  *(xunknown1 *)(iVar2 + 0x2688) = xVar24;
  *(xunknown1 *)(iVar2 + 0x2689) = xVar8;
  uVar10 = *(uint4 *)(param_3 + 8);
  if (cVar7 == '\0' || *(char *)(iVar3 + 0xa24) != '\x01') {
code_r0x00011d25de40:
    uVar22 = *(uint1 *)(iVar1 + (uint8)uVar10 * 8 + 0x20);
    *(uint1 *)(iVar2 + 0x2668) = uVar22;
    xVar8 = 0;
  }
  else {
    iVar4 = iVar1 + (uint8)uVar10 * 8;
    iVar18 = *(int4 *)(iVar3 + 0x1238);
    if ((iVar18 == *(int4 *)(iVar4 + 0x24)) && (cVar9 = func_0x00011d239100(param_3), cVar9 == '\0'))
    goto code_r0x00011d25de40;
    uVar22 = *(uint1 *)(iVar4 + 0x20) ^ 1;
    *(uint1 *)(iVar2 + 0x2668) = uVar22;
    *(uint1 *)(iVar4 + 0x20) = uVar22;
    *(int4 *)(iVar4 + 0x24) = iVar18;
    uVar22 = *(uint1 *)(iVar2 + 0x2668);
    xVar8 = 1;
  }
  *(xunknown1 *)(iVar2 + 0x2669) = xVar8;
  *(uint1 *)(iVar2 + 0x266a) = uVar22;
  func_0x00011ca370a4(param_4,iVar2 + 0x2628,0xa0);
  xVar8 = 8;
  if (*(int4 *)(param_3 + 0x30) == 0) {
    xVar8 = 0xc;
  }
  *(xunknown1 *)(param_4 + 0xd) = xVar8;
  cVar9 = func_0x00011d239100(param_3);
  if (cVar9 == '\0') {
    if (cVar7 == '\0') goto code_r0x00011d239210;
    uVar10 = 0;
    goto code_r0x00011d25e380;
  }
  uVar10 = func_0x00011d252cc0(xVar25,iVar2 + 0x26c8,iVar2 + 0x262d);
  uVar17 = func_0x00011d252490(xVar25,*(xunknown2 *)(param_3 + 4),iVar3 + 0xe0);
  uVar19 = func_0x00011dad6590(xVar25,iVar3 + 0x104);
  if (uVar19 != 0) {
    func_0x00011d3c1440(0,xRam000000011d25e6b0,0x17a);
  }
  uVar11 = func_0x00011d252e10(xVar25,iVar3 + 0x120);
  uVar12 = func_0x00011d2526b0(xVar25,iVar3 + 0x125c);
  uVar13 = func_0x00011dade440(xVar25,iVar3 + 0x1670);
  if (uVar13 != 0) {
    uVar21 = 0;
    xVar23 = xRam000000011d25e6b0;
    goto code_r0x00011d3c1440;
  }
  uVar14 = func_0x00011d252e90(xVar25,iVar3 + 0x14c0);
  uVar20 = 0;
  if (*(char *)(param_4 + 0xc) == '\0') {
    uVar20 = func_0x00011d252f10(xVar25,iVar3 + 0x16b0);
  }
  uVar15 = func_0x00011dae2060(xVar25,iVar3 + 0x25f8);
  if (uVar15 != 0) {
    uVar21 = 0;
    xVar23 = xRam000000011d25e6b0;
    goto code_r0x00011d3c1440;
  }
  axVar27 = func_0x00011dad3dd0(xVar25,iVar3 + 0x261c);
  uVar16 = axVar27._0_4_;
  uVar10 = uVar14 | uVar16 | uVar20 | uVar15 | uVar19 | uVar13 | uVar11 | uVar12 | uVar10 | uVar17;
  if (uVar16 == 0) {
    if (cVar7 != '\0') goto code_r0x00011d25e380;
  }
  else {
    axVar27 = func_0x00011d3c1460(0,(int8)(int4)uVar16,xRam000000011d25e6b0,0x594);
    if (cVar7 == '\0') {
      return axVar27;
    }
code_r0x00011d25e380:
    uVar17 = func_0x00011d253320(xVar25,iVar2 + 0x2700);
    iVar18 = func_0x00011dad6680(xVar25,(char *)(iVar2 + 0x2728));
    if (iVar18 != 0) {
      uVar21 = 0;
      xVar23 = xRam000000011d25e6b0;
code_r0x00011d3c1440:
      axVar27._8_8_ = xVar23;
      axVar27._0_8_ = uVar21;
      return axVar27;
    }
    uVar19 = func_0x00011dade620(xVar25,iVar2 + 0x2740);
    uVar10 = uVar19 | uVar17 | uVar10;
    if (uVar19 != 0) {
      func_0x00011d3c1440(0,xRam000000011d25e6b0,0x365);
    }
    axVar27 = func_0x00011daddfd0(xVar25,iVar2 + 0x2754);
    if (axVar27._0_4_ != 0) {
      uVar21 = 0;
      xVar23 = xRam000000011d25e6b0;
      goto code_r0x00011d3c1440;
    }
  }
  if (uVar10 != 0) {
    return axVar27;
  }
code_r0x00011d239210:
  *(xunknown4 *)(iVar1 + (uint8)*(uint4 *)(param_3 + 8) * 8) = xVar5;
  axVar26._0_8_ = CONCAT44(0,*(uint4 *)(param_3 + 8));
  *(xunknown4 *)(iVar1 + axVar26._0_8_ * 8 + 4) = xVar6;
  axVar26._8_4_ = xVar6;
  axVar26._12_4_ = 0;
  return axVar26;
}
