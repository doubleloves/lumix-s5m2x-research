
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

uint8 F_827D60(int8 param_1,char param_2,int8 param_3,int8 param_4,int8 param_5,int8 param_6)

{
  int8 iVar1;
  xunknown4 xVar2;
  xunknown4 xVar3;
  char cVar4;
  xunknown1 xVar5;
  char cVar6;
  uint4 uVar7;
  uint4 uVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint4 uVar14;
  int4 iVar15;
  uint4 uVar16;
  uint4 uVar17;
  uint8 uVar18;
  uint1 uVar19;
  xunknown1 xVar20;
  xunknown8 xVar21;
  
  if (*(int4 *)(param_1 + 8) == 0) {
    xVar21 = 0;
  }
  else {
    xVar21 = 1;
    if (*(int4 *)(param_1 + 8) != 1) {
      return 0;
    }
  }
  xVar2 = *(xunknown4 *)(param_4 + -0x6898);
  xVar3 = *(xunknown4 *)(param_4 + 4);
  cVar4 = func_0x00011d2391a0(xVar2,xVar3,param_1,param_6);
  if (param_2 == '\0') {
    func_0x00011d3c1440(*(int4 *)(param_1 + 0x14) == 2,xRam000000011d25e6b0,0x184);
    if ((*(int4 *)(param_1 + 0x18) == 3) || (*(int4 *)(param_4 + 0xd8) == 7)) {
      *(xunknown1 *)(param_4 + 0xd) = 0;
      xVar5 = 0;
      *(xunknown8 *)(param_4 + 0xc0) = 0;
      *(xunknown8 *)(param_4 + 200) = 0;
      *(xunknown8 *)(param_4 + 0xd0) = 0;
    }
    else {
      *(xunknown1 *)(param_4 + 0xd) = 1;
      xVar21 = xRam000000011d25e6b8;
      *(xunknown8 *)(param_4 + 0xc0) = xRam000000011d25e6b8;
      *(xunknown8 *)(param_4 + 200) = xVar21;
      *(xunknown8 *)(param_4 + 0xd0) = xVar21;
      xVar5 = 1;
    }
    *(xunknown1 *)(param_4 + 0xbe) = xVar5;
    uVar7 = *(uint4 *)(param_1 + 8);
    if (cVar4 == '\0' || *(char *)(param_4 + 0x108) != '\x01') {
code_r0x00011d25df64:
      xVar5 = *(xunknown1 *)(param_6 + (uint8)uVar7 * 8 + 0x14);
      *(xunknown1 *)(param_4 + 0x109) = xVar5;
      xVar20 = 0;
    }
    else {
      iVar1 = param_6 + (uint8)uVar7 * 8;
      iVar15 = *(int4 *)(param_4 + 0x110);
      if (iVar15 == *(int4 *)(iVar1 + 0x10)) {
        cVar6 = func_0x00011d239100(param_1);
        if (cVar6 == '\0') goto code_r0x00011d25df64;
        iVar15 = *(int4 *)(param_4 + 0x110);
      }
      *(uint1 *)(param_4 + 0x109) = *(uint1 *)(iVar1 + 0x14) ^ 1;
      xVar20 = 1;
      *(int4 *)(iVar1 + 0x10) = iVar15;
      *(xunknown1 *)(iVar1 + 0x14) = *(xunknown1 *)(param_4 + 0x109);
      xVar5 = *(xunknown1 *)(param_4 + 0x109);
    }
    *(xunknown1 *)(param_4 + 0x68) = xVar20;
    *(xunknown1 *)(param_4 + 0x69) = xVar5;
    uVar7 = *(uint4 *)(param_1 + 8);
    if (cVar4 != '\0' && *(char *)(param_4 + 0xa24) == '\x01') {
      iVar1 = param_6 + (uint8)uVar7 * 8;
      iVar15 = *(int4 *)(param_4 + 0x1238);
      if ((iVar15 != *(int4 *)(iVar1 + 0x24)) || (cVar4 = func_0x00011d239100(param_1), cVar4 != '\0')) {
        uVar19 = *(uint1 *)(iVar1 + 0x20) ^ 1;
        *(uint1 *)(param_4 + 0x48) = uVar19;
        *(uint1 *)(iVar1 + 0x20) = uVar19;
        xVar20 = 1;
        *(int4 *)(iVar1 + 0x24) = iVar15;
        xVar5 = *(xunknown1 *)(param_4 + 0x48);
        goto code_r0x00011d25dfa0;
      }
    }
    xVar5 = *(xunknown1 *)(param_6 + (uint8)uVar7 * 8 + 0x20);
    *(xunknown1 *)(param_4 + 0x48) = xVar5;
    xVar20 = 0;
code_r0x00011d25dfa0:
    *(xunknown1 *)(param_4 + 0x49) = xVar20;
    *(xunknown1 *)(param_4 + 0x4a) = xVar5;
    return (uint8)(*(char *)(param_4 + 0x58) == *(char *)(param_4 + 0x5c));
  }
  func_0x00011d3c1460(xVar21,xVar21,xRam000000011d25e6b0,0x5bb);
  if (*(char *)(param_4 + 0x2620) == '\0') {
    return 0;
  }
  uVar7 = *(uint4 *)(param_1 + 8);
  if (cVar4 == '\0' || *(char *)(param_4 + 0x2728) != '\x01') {
code_r0x00011d25de14:
    xVar5 = *(xunknown1 *)(param_6 + (uint8)uVar7 * 8 + 0x14);
    *(xunknown1 *)(param_4 + 0x2729) = xVar5;
    xVar20 = 0;
  }
  else {
    iVar1 = param_6 + (uint8)uVar7 * 8;
    iVar15 = *(int4 *)(param_4 + 0x2730);
    if (iVar15 == *(int4 *)(iVar1 + 0x10)) {
      cVar6 = func_0x00011d239100(param_1);
      if (cVar6 == '\0') goto code_r0x00011d25de14;
      iVar15 = *(int4 *)(param_4 + 0x2730);
    }
    *(uint1 *)(param_4 + 0x2729) = *(uint1 *)(iVar1 + 0x14) ^ 1;
    xVar20 = 1;
    *(int4 *)(iVar1 + 0x10) = iVar15;
    *(xunknown1 *)(iVar1 + 0x14) = *(xunknown1 *)(param_4 + 0x2729);
    xVar5 = *(xunknown1 *)(param_4 + 0x2729);
  }
  *(xunknown1 *)(param_4 + 0x2688) = xVar20;
  *(xunknown1 *)(param_4 + 0x2689) = xVar5;
  uVar7 = *(uint4 *)(param_1 + 8);
  if (cVar4 == '\0' || *(char *)(param_3 + 0xa24) != '\x01') {
code_r0x00011d25de40:
    uVar19 = *(uint1 *)(param_6 + (uint8)uVar7 * 8 + 0x20);
    *(uint1 *)(param_4 + 0x2668) = uVar19;
    xVar5 = 0;
  }
  else {
    iVar1 = param_6 + (uint8)uVar7 * 8;
    iVar15 = *(int4 *)(param_3 + 0x1238);
    if ((iVar15 == *(int4 *)(iVar1 + 0x24)) && (cVar6 = func_0x00011d239100(param_1), cVar6 == '\0'))
    goto code_r0x00011d25de40;
    uVar19 = *(uint1 *)(iVar1 + 0x20) ^ 1;
    *(uint1 *)(param_4 + 0x2668) = uVar19;
    *(uint1 *)(iVar1 + 0x20) = uVar19;
    *(int4 *)(iVar1 + 0x24) = iVar15;
    uVar19 = *(uint1 *)(param_4 + 0x2668);
    xVar5 = 1;
  }
  *(xunknown1 *)(param_4 + 0x2669) = xVar5;
  *(uint1 *)(param_4 + 0x266a) = uVar19;
  func_0x00011ca370a4(param_5,param_4 + 0x2628,0xa0);
  xVar5 = 8;
  if (*(int4 *)(param_1 + 0x30) == 0) {
    xVar5 = 0xc;
  }
  *(xunknown1 *)(param_5 + 0xd) = xVar5;
  cVar6 = func_0x00011d239100(param_1);
  if (cVar6 == '\0') {
    if (cVar4 == '\0') goto code_r0x00011d239210;
    uVar7 = 0;
code_r0x00011d25e380:
    uVar14 = func_0x00011d253320(xVar21,param_4 + 0x2700);
    iVar15 = func_0x00011dad6680(xVar21,(char *)(param_4 + 0x2728));
    if (iVar15 != 0) {
      return 0;
    }
    uVar16 = func_0x00011dade620(xVar21,param_4 + 0x2740);
    uVar7 = uVar16 | uVar14 | uVar7;
    if (uVar16 != 0) {
      func_0x00011d3c1440(0,xRam000000011d25e6b0,0x365);
    }
    uVar18 = func_0x00011daddfd0(xVar21,param_4 + 0x2754);
    if ((int4)uVar18 != 0) {
      return 0;
    }
  }
  else {
    uVar7 = func_0x00011d252cc0(xVar21,param_4 + 0x26c8,param_4 + 0x262d);
    uVar14 = func_0x00011d252490(xVar21,*(xunknown2 *)(param_1 + 4),param_3 + 0xe0);
    uVar16 = func_0x00011dad6590(xVar21,param_3 + 0x104);
    if (uVar16 != 0) {
      func_0x00011d3c1440(0,xRam000000011d25e6b0,0x17a);
    }
    uVar8 = func_0x00011d252e10(xVar21,param_3 + 0x120);
    uVar9 = func_0x00011d2526b0(xVar21,param_3 + 0x125c);
    uVar10 = func_0x00011dade440(xVar21,param_3 + 0x1670);
    if (uVar10 != 0) {
      return 0;
    }
    uVar11 = func_0x00011d252e90(xVar21,param_3 + 0x14c0);
    uVar17 = 0;
    if (*(char *)(param_5 + 0xc) == '\0') {
      uVar17 = func_0x00011d252f10(xVar21,param_3 + 0x16b0);
    }
    uVar12 = func_0x00011dae2060(xVar21,param_3 + 0x25f8);
    if (uVar12 != 0) {
      return 0;
    }
    uVar18 = func_0x00011dad3dd0(xVar21,param_3 + 0x261c);
    uVar13 = (uint4)uVar18;
    uVar7 = uVar11 | uVar13 | uVar17 | uVar12 | uVar16 | uVar10 | uVar8 | uVar9 | uVar7 | uVar14;
    if (uVar13 != 0) {
      uVar18 = func_0x00011d3c1460(0,(int8)(int4)uVar13,xRam000000011d25e6b0,0x594);
      if (cVar4 == '\0') {
        return uVar18;
      }
      goto code_r0x00011d25e380;
    }
    if (cVar4 != '\0') goto code_r0x00011d25e380;
  }
  if (uVar7 != 0) {
    return uVar18;
  }
code_r0x00011d239210:
  *(xunknown4 *)(param_6 + (uint8)*(uint4 *)(param_1 + 8) * 8) = xVar2;
  uVar7 = *(uint4 *)(param_1 + 8);
  *(xunknown4 *)(param_6 + (uint8)uVar7 * 8 + 4) = xVar3;
  return (uint8)uVar7;
}
