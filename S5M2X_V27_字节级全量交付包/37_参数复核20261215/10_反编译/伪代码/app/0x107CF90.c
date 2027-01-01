
xunknown8 F_107CF90(uint4 param_1,char param_2,int8 param_3)

{
  int8 iVar1;
  uint4 uVar2;
  uint8 uVar3;
  code *pcVar4;
  int8 iVar5;
  uint4 uVar6;
  int8 iVar7;
  uint8 uVar8;
  uint4 uVar9;
  uint4 uVar10;
  uint4 auStack_8 [2];
  
  iVar5 = iRam000000011dab3218;
  auStack_8[0] = 0;
  auStack_8[1] = 0;
  if (param_3 == 0) {
    if ((*(uint2 *)*pxRam000000011dab3200 >> 3 & 1) == 0) {
      return 0xb000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 == (code *)0x0) {
      return 0xb000001;
    }
    (*pcVar4)(xRam000000011dab3208);
    return 0xb000001;
  }
  param_1 = param_1 & 0xff;
  uVar8 = (uint8)param_1;
  if (2 < param_1) {
    if ((*(uint2 *)*pxRam000000011dab3200 >> 3 & 1) == 0) {
      return 0xb000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 == (code *)0x0) {
      return 0xb000001;
    }
    (*pcVar4)(xRam000000011dab3210);
    return 0xb000001;
  }
  if (param_1 == 0) {
    uVar9 = 0;
  }
  else {
    uVar9 = 1;
    if (param_1 == 1) {
      uVar10 = 1;
      uVar9 = 1;
      goto code_r0x00011dab2fcc;
    }
  }
  uVar10 = 0;
code_r0x00011dab2fcc:
  uVar6 = uVar10;
  do {
    iVar7 = (int8)(int4)uVar6;
    iVar1 = iVar5 + iVar7 * 0x2000;
    uVar6 = uVar6 + 1;
    uVar2 = *(uint4 *)(iVar1 + 0x404);
    auStack_8[iVar7] = uVar2;
    *(uint4 *)(iVar1 + 0x404) = uVar2 | 1;
  } while ((uVar6 & 0xff) <= uVar9);
  if (param_2 == '\x01') {
    uVar3 = uVar8 * 0x10000 + 0x800 + iRam000000011dab3220;
    *(uint4 *)(iVar5 + uVar8 * 0x2000 + 0x6b8) = *(uint2 *)(param_3 + 0x400) & 0xfff;
  }
  else if (param_2 == '\0') {
    uVar3 = uVar8 * 0x10000 + iRam000000011dab3220;
    *(uint4 *)(iVar5 + uVar8 * 0x2000 + 0x6b4) = *(uint2 *)(param_3 + 0x400) & 0xfff;
  }
  else if (param_2 == '\x02') {
    uVar3 = uVar8 * 0x10000 + 0x400 + iRam000000011dab3220;
    *(uint4 *)(iVar5 + uVar8 * 0x2000 + 0x6bc) = *(uint2 *)(param_3 + 0x400) & 0xfff;
  }
  else {
    if (param_2 != '\x03') {
      return 0xb000001;
    }
    uVar3 = uVar8 * 0x10000 + 0xc00 + iRam000000011dab3220;
    *(uint4 *)(iVar5 + uVar8 * 0x2000 + 0x6c0) = *(uint2 *)(param_3 + 0x400) & 0xfff;
  }
  iVar5 = 0;
  if ((uVar3 & 0xf) == 0) {
    func_0x00011ca370a4(uVar3,param_3,0x400);
  }
  else {
    do {
      *(xunknown2 *)(uVar3 + iVar5) = *(xunknown2 *)(param_3 + iVar5);
      iVar5 = iVar5 + 2;
    } while (iVar5 != 0x400);
  }
  iVar5 = iRam000000011dab3218;
  if ((uVar10 <= uVar9) &&
     (*(uint4 *)(iRam000000011dab3218 + (int8)(int4)uVar10 * 0x2000 + 0x404) = auStack_8[(int4)uVar10],
     uVar10 + 1 <= uVar9)) {
    *(uint4 *)(iVar5 + 0x2404) = auStack_8[1];
  }
  return 0;
}
