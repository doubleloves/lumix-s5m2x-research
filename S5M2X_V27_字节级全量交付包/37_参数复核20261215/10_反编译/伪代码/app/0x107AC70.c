
xunknown8 F_107AC70(uint4 param_1,char param_2,int8 param_3)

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
  
  iVar5 = iRam000000011dab0ee8;
  auStack_8[0] = 0;
  auStack_8[1] = 0;
  if (param_3 == 0) {
    if ((*(uint2 *)*pxRam000000011dab0ed0 >> 3 & 1) == 0) {
      return 0xb000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 == (code *)0x0) {
      return 0xb000001;
    }
    (*pcVar4)(xRam000000011dab0ed8);
    return 0xb000001;
  }
  param_1 = param_1 & 0xff;
  uVar8 = (uint8)param_1;
  if (2 < param_1) {
    if ((*(uint2 *)*pxRam000000011dab0ed0 >> 3 & 1) == 0) {
      return 0xb000001;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 == (code *)0x0) {
      return 0xb000001;
    }
    (*pcVar4)(xRam000000011dab0ee0);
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
      goto code_r0x00011dab0cac;
    }
  }
  uVar10 = 0;
code_r0x00011dab0cac:
  uVar6 = uVar10;
  do {
    iVar7 = (int8)(int4)uVar6;
    iVar1 = iVar5 + iVar7 * 0x2000;
    uVar6 = uVar6 + 1;
    uVar2 = *(uint4 *)(iVar1 + 0x804);
    auStack_8[iVar7] = uVar2;
    *(uint4 *)(iVar1 + 0x804) = uVar2 | 1;
  } while ((uVar6 & 0xff) <= uVar9);
  if (param_2 == '\x01') {
    uVar3 = uVar8 * 0x10000 + 0x2000 + iRam000000011dab0ef0;
    *(xunknown4 *)(iVar5 + uVar8 * 0x2000 + 0xbcc) = *(xunknown4 *)(param_3 + 0x800);
  }
  else if (param_2 == '\0') {
    uVar3 = uVar8 * 0x10000 + 0x1000 + iRam000000011dab0ef0;
    *(xunknown4 *)(iVar5 + uVar8 * 0x2000 + 0xbc8) = *(xunknown4 *)(param_3 + 0x800);
  }
  else if (param_2 == '\x02') {
    uVar3 = uVar8 * 0x10000 + 0x1800 + iRam000000011dab0ef0;
    *(xunknown4 *)(iVar5 + uVar8 * 0x2000 + 0xbd0) = *(xunknown4 *)(param_3 + 0x800);
  }
  else {
    if (param_2 != '\x03') {
      return 0xb000001;
    }
    uVar3 = uVar8 * 0x10000 + 0x2800 + iRam000000011dab0ef0;
    *(xunknown4 *)(iVar5 + uVar8 * 0x2000 + 0xbd4) = *(xunknown4 *)(param_3 + 0x800);
  }
  iVar5 = 0;
  if ((uVar3 & 0xf) == 0) {
    func_0x00011ca370a4(uVar3,param_3,0x800);
  }
  else {
    do {
      *(xunknown4 *)(uVar3 + iVar5) = *(xunknown4 *)(param_3 + iVar5);
      iVar5 = iVar5 + 4;
    } while (iVar5 != 0x800);
  }
  iVar5 = iRam000000011dab0ee8;
  if ((uVar10 <= uVar9) &&
     (*(uint4 *)(iRam000000011dab0ee8 + (int8)(int4)uVar10 * 0x2000 + 0x804) = auStack_8[(int4)uVar10],
     uVar10 + 1 <= uVar9)) {
    *(uint4 *)(iVar5 + 0x2804) = auStack_8[1];
  }
  return 0;
}
