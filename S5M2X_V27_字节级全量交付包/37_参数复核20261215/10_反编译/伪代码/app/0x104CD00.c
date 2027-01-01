
xunknown8 F_104CD00(uint4 param_1,xunknown1 *param_2)

{
  int8 iVar1;
  int8 iVar2;
  uint1 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  uint2 uVar6;
  code *pcVar7;
  int8 iVar8;
  uint2 *puVar9;
  uint4 uVar10;
  int8 iVar11;
  uint4 uVar12;
  uint4 uVar13;
  xunknown8 xStack_14;
  xunknown8 xStack_c;
  uint4 uStack_4;
  
  iVar1 = iRam000000011da83138;
  if (param_2 == (xunknown1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da83120 >> 3 & 1) == 0) ||
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 == (code *)0x0)) {
      return 0x2000001;
    }
    (*pcVar7)(xRam000000011da83128);
    return 0x2000001;
  }
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if ((*(uint2 *)*pxRam000000011da83120 >> 3 & 1) == 0) {
      return 0x2000001;
    }
    pcVar7 = (code *)func_0x00011ca368dc();
    if (pcVar7 == (code *)0x0) {
      return 0x2000001;
    }
    (*pcVar7)(xRam000000011da83130);
    return 0x2000001;
  }
  if (param_1 == 0) {
    uVar12 = 0;
  }
  else {
    uVar12 = 1;
    if (param_1 == 1) {
      uVar12 = 1;
      uVar13 = 1;
      goto code_r0x00011da82d30;
    }
  }
  uVar13 = 0;
code_r0x00011da82d30:
  uVar10 = uVar13;
  do {
    iVar8 = iVar1 + (int8)(int4)uVar10 * 0x58;
    *(xunknown1 *)(iVar8 + 0x2d) = *param_2;
    *(xunknown1 *)(iVar8 + 3) = param_2[0x1a];
    *(xunknown1 *)(iVar8 + 4) = param_2[0x1b];
    uVar10 = uVar10 + 1;
    *(xunknown8 *)(iVar8 + 0x10) = *(xunknown8 *)(param_2 + 0x48);
    *(xunknown4 *)(iVar8 + 0x18) = *(xunknown4 *)(param_2 + 0x50);
    iVar8 = iRam000000011da83140;
  } while ((uVar10 & 0xff) <= uVar12);
  iVar1 = iRam000000011da83140 + (int8)(int4)param_1 * 0x1000;
  uVar10 = *(uint4 *)(iVar1 + 0xa84);
  *(uint4 *)(iVar1 + 0xa84) =
       uVar10 & 0xfffe0000 |
       uVar10 & 0xe000 | uVar10 & 0xfff | ((uint1)param_2[2] & 1) << 0xc | ((uint1)param_2[3] & 1) << 0x10;
  *(uint4 *)(iVar1 + 0xa9c) = (uint4)*(uint2 *)(param_2 + 0x22);
  uVar4 = *(uint2 *)(param_2 + 0x12);
  uVar5 = *(uint2 *)(param_2 + 0x14);
  uVar6 = *(uint2 *)(param_2 + 0x16);
  *(uint4 *)(iVar1 + 0xa1c) =
       (uint1)param_2[4] & 3 | ((uint1)param_2[5] & 1) << 4 | ((uint1)param_2[6] & 7) << 8 |
       ((uint1)param_2[7] & 3) << 0xc;
  *(uint4 *)(iVar1 + 0xa28) = uVar4 & 0xfff | (uVar5 & 0xfff) << 0x10;
  *(uint4 *)(iVar1 + 0xa2c) = uVar6 & 0xfff;
  *(uint4 *)(iVar1 + 0xa50) = (uint4)*(uint2 *)(param_2 + 0x18);
  iVar1 = iRam000000011da83138;
  uVar10 = uVar13;
  while (uVar10 <= uVar12) {
    iVar2 = iVar8 + (int8)(int4)uVar13 * 0x1000;
    iVar11 = iVar1 + (int8)(int4)uVar13 * 0x58;
    uVar13 = uVar13 + 1;
    *(uint4 *)(iVar2 + 0xa4c) =
         *(uint4 *)(iVar2 + 0xa4c) & 0xfffffffc | *(uint1 *)(iVar11 + 3) & 1 | (*(uint1 *)(iVar11 + 4) & 1) << 1;
    uVar10 = uVar13 & 0xff;
  }
  iVar1 = iRam000000011da83140 + (int8)(int4)param_1 * 0x1000;
  *(uint4 *)(iVar1 + 0xa54) =
       (uint1)param_2[0x1c] & 1 | ((uint1)param_2[0x1d] & 3) << 8 | ((uint1)param_2[0x1e] & 1) << 0x10 |
       ((uint1)param_2[0x1f] & 1) << 0x18;
  *(uint4 *)(iVar1 + 0xa58) = (uint4)(uint1)param_2[0x20];
  *(uint4 *)(iVar1 + 0xc04) =
       (uint1)param_2[8] & 1 | ((uint1)param_2[9] & 1) << 4 | ((uint1)param_2[10] & 1) << 5 |
       ((uint1)param_2[0xb] & 1) << 8;
  *(uint4 *)(iVar1 + 0xc08) =
       *(uint4 *)(iVar1 + 0xc08) & 0xffffff00 | *(uint4 *)(iVar1 + 0xc08) & 0xf | ((uint1)param_2[0xc] & 0xf) << 4;
  uVar12 = *(uint4 *)(iVar1 + 0xc08);
  *(uint4 *)(iVar1 + 0xc08) =
       uVar12 & 0xfe000000 |
       uVar12 & 0xc00000 |
       uVar12 & 0xc0000 |
       uVar12 & 0xe000 | uVar12 & 0xfff | ((uint1)param_2[0xd] & 1) << 0xc | ((uint1)param_2[0xe] & 3) << 0x10 |
       ((uint1)param_2[0xf] & 3) << 0x14 | ((uint1)param_2[0x10] & 1) << 0x18;
  *(uint4 *)(iVar1 + 0xe00) = *(uint4 *)(iVar1 + 0xe00) & 0xfffffffe | (uint1)param_2[0x24] & 1;
  *(uint4 *)(iVar1 + 0xb00) =
       (uint1)param_2[0x25] & 1 | ((uint1)param_2[0x26] & 1) << 4 | ((uint1)param_2[0x27] & 3) << 5;
  *(xunknown4 *)(iVar1 + 0xb04) = *(xunknown4 *)(param_2 + 0x28);
  *(uint4 *)(iVar1 + 0xb08) = (uint4)*(uint2 *)(param_2 + 0x2c);
  *(xunknown4 *)(iVar1 + 0xb0c) = *(xunknown4 *)(param_2 + 0x30);
  *(uint4 *)(iVar1 + 0xb10) = (uint4)*(uint2 *)(param_2 + 0x34);
  uVar4 = *(uint2 *)(param_2 + 0x3a);
  uVar5 = *(uint2 *)(param_2 + 0x3c);
  *(uint4 *)(iVar1 + 0xb28) = *(uint2 *)(param_2 + 0x36) & 0x3fff | (*(uint2 *)(param_2 + 0x38) & 0x3fff) << 0x10;
  *(uint4 *)(iVar1 + 0xb2c) = uVar4 & 0x3fff | (uVar5 & 0x3fff) << 0x10;
  func_0x00011da825c0();
  puVar9 = *(uint2 **)(param_2 + 0x40);
  if (puVar9 == (uint2 *)0x0) {
    return 0;
  }
  uVar4 = puVar9[2];
  uVar3 = *(uint1 *)((int8)puVar9 + 5);
  xStack_14 = *(uint8 *)(puVar9 + 3) & 0x1ff01ff01ff01ff;
  xStack_c = *(uint8 *)(puVar9 + 7) & 0x1ff01ff01ff01ff;
  uStack_4 = (uint4)(puVar9[0xb] & 0x1ff);
  *(uint4 *)(iVar1 + 0xad0) = (uint4)*puVar9;
  *(uint4 *)(iVar1 + 0xc08) =
       *(uint4 *)(iVar1 + 0xc08) & 0xfffffe00 | *(uint4 *)(iVar1 + 0xc08) & 0xfe | (uint1)uVar4 & 1 | (uVar3 & 1) << 8
  ;
  *(xunknown4 *)(iVar1 + 0xc20) = (xunknown4)xStack_14;
  *(xunknown4 *)(iVar1 + 0xc24) = xStack_14._4_4_;
  *(xunknown4 *)(iVar1 + 0xc28) = (xunknown4)xStack_c;
  *(xunknown4 *)(iVar1 + 0xc2c) = xStack_c._4_4_;
  *(uint4 *)(iVar1 + 0xc30) = uStack_4;
  *(int4 *)(iVar1 + 0xc40) = (int4)*(int2 *)(*(int8 *)(param_2 + 0x40) + 0x18);
  *(int4 *)(iVar1 + 0xc4c) = (int4)*(int2 *)(*(int8 *)(param_2 + 0x40) + 0x1a);
  *(int4 *)(iVar1 + 0xb20) = (int4)*(int2 *)(*(int8 *)(param_2 + 0x40) + 2);
  return 0;
}
