
void F_7F26F0(char *param_1,xunknown1 *param_2)

{
  uint1 uVar1;
  uint2 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 uVar5;
  uint4 uVar6;
  uint2 uVar7;
  int8 iVar8;
  uint4 uVar9;
  
  *(xunknown4 *)(param_2 + 4) = 0;
  *(xunknown4 *)(param_2 + 0xa8) = 1;
  uVar1 = param_1[1];
  uVar9 = (uint4)uVar1;
  *(uint4 *)(param_2 + 0x28) = (uint4)uVar1;
  uVar3 = *(int4 *)(param_1 + 0xc) + *(int4 *)(param_1 + 0x40) * *(int4 *)(param_1 + 0xc);
  uVar4 = 0;
  if (uVar3 != 0) {
    uVar4 = *(uint4 *)(param_1 + 0x54) / uVar3;
  }
  *(uint4 *)(param_2 + 8) = uVar4;
  uVar3 = *(int4 *)(param_1 + 0x28) + *(int4 *)(param_1 + 0x40) * *(int4 *)(param_1 + 0x28);
  uVar5 = 0;
  if (uVar3 != 0) {
    uVar5 = *(uint4 *)(param_1 + 0x54) / uVar3;
  }
  *(uint4 *)(param_2 + 0x10) = uVar5;
  uVar3 = *(int4 *)(param_1 + 0xc) + *(int4 *)(param_1 + 0x48) * *(int4 *)(param_1 + 0xc);
  uVar6 = 0;
  if (uVar3 != 0) {
    uVar6 = *(uint4 *)(param_1 + 0x54) / uVar3;
  }
  *(uint4 *)(param_2 + 0x18) = uVar6;
  uVar3 = *(int4 *)(param_1 + 0x28) + *(int4 *)(param_1 + 0x48) * *(int4 *)(param_1 + 0x28);
  uVar6 = 0;
  if (uVar3 != 0) {
    uVar6 = *(uint4 *)(param_1 + 0x54) / uVar3;
  }
  *(uint4 *)(param_2 + 0x20) = uVar6;
  if (((uVar5 >= 0x48 && 0x46 < uVar4) && (uVar5 < 0x48 || uVar4 != 0x47)) || (*(uint4 *)(param_1 + 0x40) < 5)) {
    *(xunknown4 *)(param_2 + 0x2c) = *(xunknown4 *)(param_1 + 0x4c);
    *(xunknown4 *)(param_2 + 0x34) = *(xunknown4 *)(param_1 + 0x54);
    if (uVar1 != 0) goto code_r0x00011d2287a4;
code_r0x00011d228b28:
    uVar9 = 0;
    if (*(uint4 *)(param_1 + 0x10) != 0) {
      uVar9 = *(uint4 *)(param_1 + 0x58) / *(uint4 *)(param_1 + 0x10);
    }
    *(uint4 *)(param_2 + 0xc) = uVar9;
    uVar9 = 0;
    if (*(uint4 *)(param_1 + 0x2c) != 0) {
      uVar9 = *(uint4 *)(param_1 + 0x58) / *(uint4 *)(param_1 + 0x2c);
    }
    *(uint4 *)(param_2 + 0x14) = uVar9;
    uVar9 = 0;
    if (*(uint4 *)(param_1 + 0x10) != 0) {
      uVar9 = *(uint4 *)(param_1 + 0x58) / *(uint4 *)(param_1 + 0x10);
    }
    *(uint4 *)(param_2 + 0x1c) = uVar9;
    uVar9 = 0;
    if (*(uint4 *)(param_1 + 0x2c) != 0) {
      uVar9 = *(uint4 *)(param_1 + 0x58) / *(uint4 *)(param_1 + 0x2c);
    }
    *(uint4 *)(param_2 + 0x24) = uVar9;
    *(xunknown4 *)(param_2 + 0x30) = *(xunknown4 *)(param_1 + 0x50);
    *(xunknown4 *)(param_2 + 0x38) = *(xunknown4 *)(param_1 + 0x58);
  }
  else {
    param_1[0x40] = '\x04';
    param_1[0x41] = '\0';
    param_1[0x42] = '\0';
    param_1[0x43] = '\0';
    uVar9 = *(uint4 *)(param_2 + 0x28);
    uVar3 = 0;
    if (*(int4 *)(param_1 + 0xc) * 5 != 0) {
      uVar3 = *(uint4 *)(param_1 + 0x54) / (uint4)(*(int4 *)(param_1 + 0xc) * 5);
    }
    *(uint4 *)(param_2 + 8) = uVar3;
    uVar3 = *(int4 *)(param_1 + 0x28) + *(int4 *)(param_1 + 0x40) * *(int4 *)(param_1 + 0x28);
    uVar4 = 0;
    if (uVar3 != 0) {
      uVar4 = *(uint4 *)(param_1 + 0x54) / uVar3;
    }
    *(uint4 *)(param_2 + 0x10) = uVar4;
    *(xunknown4 *)(param_2 + 0x2c) = *(xunknown4 *)(param_1 + 0x4c);
    *(xunknown4 *)(param_2 + 0x34) = *(xunknown4 *)(param_1 + 0x54);
    if (uVar9 == 0) goto code_r0x00011d228b28;
code_r0x00011d2287a4:
    if (uVar9 == 1) {
      *(xunknown4 *)(param_2 + 0xc) = *(xunknown4 *)(param_1 + 0x18);
      *(xunknown4 *)(param_2 + 0x14) = *(xunknown4 *)(param_1 + 0x34);
      *(xunknown4 *)(param_2 + 0x1c) = *(xunknown4 *)(param_1 + 0x18);
      *(xunknown4 *)(param_2 + 0x24) = *(xunknown4 *)(param_1 + 0x34);
      *(xunknown4 *)(param_2 + 0x30) = *(xunknown4 *)(param_1 + 8);
      *(xunknown4 *)(param_2 + 0x38) = *(xunknown4 *)(param_1 + 0x18);
    }
    else {
      func_0x00011d3c1440(0,xRam000000011d228c68,0x41b);
    }
  }
  *(xunknown4 *)(param_2 + 0x3c) = *(xunknown4 *)(param_1 + 4);
  *(xunknown4 *)(param_2 + 0x40) = *(xunknown4 *)(param_1 + 8);
  *(int4 *)(param_2 + 0x44) = *(int4 *)(param_1 + 0xc) + *(int4 *)(param_1 + 0x40) * *(int4 *)(param_1 + 0xc);
  *(xunknown4 *)(param_2 + 0x48) = *(xunknown4 *)(param_1 + 0x10);
  *(xunknown4 *)(param_2 + 0x54) = *(xunknown4 *)(param_1 + 0x20);
  *(xunknown4 *)(param_2 + 0x58) = *(xunknown4 *)(param_1 + 0x24);
  *(int4 *)(param_2 + 0x5c) = *(int4 *)(param_1 + 0x28) + *(int4 *)(param_1 + 0x40) * *(int4 *)(param_1 + 0x28);
  *(xunknown4 *)(param_2 + 0x60) = *(xunknown4 *)(param_1 + 0x2c);
  *(xunknown4 *)(param_2 + 0x6c) = *(xunknown4 *)(param_1 + 4);
  *(xunknown4 *)(param_2 + 0x70) = *(xunknown4 *)(param_1 + 8);
  *(int4 *)(param_2 + 0x74) = *(int4 *)(param_1 + 0xc) + *(int4 *)(param_1 + 0x48) * *(int4 *)(param_1 + 0xc);
  *(xunknown4 *)(param_2 + 0x78) = *(xunknown4 *)(param_1 + 0x10);
  *(xunknown4 *)(param_2 + 0x84) = *(xunknown4 *)(param_1 + 0x20);
  *(xunknown4 *)(param_2 + 0x88) = *(xunknown4 *)(param_1 + 0x24);
  *(int4 *)(param_2 + 0x8c) = *(int4 *)(param_1 + 0x28) + *(int4 *)(param_1 + 0x48) * *(int4 *)(param_1 + 0x28);
  *(xunknown4 *)(param_2 + 0x90) = *(xunknown4 *)(param_1 + 0x2c);
  if ((*(int2 *)(iRam000000011d228c70 + 0x5c10) == 1) || (*(uint4 *)(param_1 + 0x40) < 2)) {
    *(xunknown4 *)(param_2 + 0x4c) = 0;
    *(xunknown4 *)(param_2 + 0x50) = 0;
    *(xunknown4 *)(param_2 + 100) = 0;
    *(xunknown4 *)(param_2 + 0x68) = 0;
    if (*(int2 *)(iRam000000011d228c70 + 0x5c10) != 1) goto code_r0x00011d2288c0;
code_r0x00011d228c58:
    *(xunknown4 *)(param_2 + 0x7c) = 0;
    *(xunknown4 *)(param_2 + 0x80) = 0;
    *(xunknown4 *)(param_2 + 0x94) = 0;
    *(xunknown4 *)(param_2 + 0x98) = 0;
  }
  else {
    *(xunknown4 *)(param_2 + 0x4c) = *(xunknown4 *)(param_1 + 0xc);
    *(int4 *)(param_2 + 0x50) = *(int4 *)(param_1 + 0xc) * 2;
    *(xunknown4 *)(param_2 + 100) = *(xunknown4 *)(param_1 + 0x28);
    *(int4 *)(param_2 + 0x68) = *(int4 *)(param_1 + 0x28) * 2;
    if (*(int2 *)(iRam000000011d228c70 + 0x5c10) == 1) goto code_r0x00011d228c58;
code_r0x00011d2288c0:
    if (*(uint4 *)(param_1 + 0x48) < 2) goto code_r0x00011d228c58;
    *(xunknown4 *)(param_2 + 0x7c) = *(xunknown4 *)(param_1 + 0xc);
    *(int4 *)(param_2 + 0x80) = *(int4 *)(param_1 + 0xc) * 2;
    *(xunknown4 *)(param_2 + 0x94) = *(xunknown4 *)(param_1 + 0x28);
    *(int4 *)(param_2 + 0x98) = *(int4 *)(param_1 + 0x28) * 2;
  }
  param_2[0xb0] = 0;
  uVar9 = *(uint4 *)(param_2 + 0x2c) & 1;
  uVar3 = -uVar9;
  if (-1 < (int4)*(uint4 *)(param_2 + 0x2c)) {
    uVar3 = uVar9;
  }
  uVar9 = *(uint4 *)(param_2 + 0x3c) & 1;
  uVar4 = -uVar9;
  if (-1 < (int4)*(uint4 *)(param_2 + 0x3c)) {
    uVar4 = uVar9;
  }
  *(uint4 *)(param_2 + 0x9c) = (uVar3 != uVar4) + 2;
  *(xunknown4 *)(param_2 + 0xa0) = 0;
  *(xunknown4 *)(param_2 + 0xa4) = 0;
  *(xunknown4 *)(param_2 + 0xac) = 0;
  param_2[0xb1] = 1;
  param_2[0xb2] = 1;
  param_2[0xb3] = 1;
  if (*param_1 == '\0') {
    *param_2 = 0;
    param_2[1] = 0;
code_r0x00011d228c30:
    param_2[2] = 0;
    param_2[3] = 0;
  }
  else {
    *param_2 = 1;
    param_2[1] = 1;
    if (param_1[0x44] == '\0') goto code_r0x00011d228c30;
    param_2[2] = 1;
    param_2[3] = 1;
  }
  if ((*(uint4 *)(param_2 + 8) < 0x40) || (*(uint4 *)(param_2 + 0x10) < 0x40)) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
  }
  if ((*(uint4 *)(param_2 + 0x18) < 0x40) || (*(uint4 *)(param_2 + 0x20) < 0x40)) {
    param_2[2] = 0;
    param_2[3] = 0;
  }
  uVar9 = *(uint2 *)(iRam000000011d228c70 + 0x5c0e) & 3;
  if (uVar9 != 2) {
    if (uVar9 == 3) {
      uVar9 = 4;
    }
    else if (uVar9 != 1) {
      uVar9 = *(uint4 *)(param_2 + 0xa8);
      uVar2 = *(uint2 *)(iRam000000011d228c70 + 0x5c0c);
      iVar8 = iRam000000011d228c70;
      goto joined_r0x00011d228bd0;
    }
  }
  *(uint4 *)(param_2 + 0xa8) = uVar9;
  uVar2 = *(uint2 *)(iRam000000011d228c70 + 0x5c0c);
  iVar8 = iRam000000011d228c70;
joined_r0x00011d228bd0:
  iRam000000011d228c70 = iVar8;
  if ((uVar2 & 3) == 1) {
    param_2[0xb0] = 0;
    uVar2 = *(uint2 *)(iVar8 + 0x5c0c);
  }
  else if ((uVar2 & 3) == 2) {
    param_2[0xb0] = 1;
    uVar2 = *(uint2 *)(iVar8 + 0x5c0c);
  }
  uVar7 = uVar2 >> 4 & 3;
  if (uVar7 == 1) {
    param_2[0xb1] = 0;
    uVar2 = *(uint2 *)(iRam000000011d228c70 + 0x5c0c);
    uVar7 = uVar2 >> 8;
  }
  else {
    if (uVar7 == 2) {
      param_2[0xb1] = 1;
      uVar2 = *(uint2 *)(iRam000000011d228c70 + 0x5c0c);
    }
    uVar7 = uVar2 >> 8;
  }
  if ((uVar7 & 3) == 1) {
    param_2[0xb2] = 0;
    uVar2 = *(uint2 *)(iRam000000011d228c70 + 0x5c0c);
  }
  else if ((uVar7 & 3) == 2) {
    param_2[0xb2] = 1;
    uVar2 = *(uint2 *)(iRam000000011d228c70 + 0x5c0c);
  }
  uVar2 = uVar2 >> 0xc & 3;
  if (uVar2 == 1) {
    param_2[0xb3] = 0;
  }
  else if (uVar2 == 2) {
    param_2[0xb3] = 1;
  }
  func_0x00011ca370a4(param_2 + 0xb4,param_1 + 4,0x1c);
  func_0x00011ca370a4(param_2 + 0xd0,param_1 + 0x20,0x1c);
  *(xunknown4 *)(param_2 + 0xec) = *(xunknown4 *)(param_1 + 0x3c);
  *(xunknown4 *)(param_2 + 0xf0) = *(xunknown4 *)(param_1 + 0x40);
  *(xunknown4 *)(param_2 + 0xf4) = *(xunknown4 *)(param_1 + 0x44);
  *(xunknown4 *)(param_2 + 0xf8) = *(xunknown4 *)(param_1 + 0x48);
  *(xunknown4 *)(param_2 + 0xfc) = *(xunknown4 *)(param_1 + 0x4c);
  *(xunknown4 *)(param_2 + 0x100) = *(xunknown4 *)(param_1 + 0x50);
  *(xunknown4 *)(param_2 + 0x104) = *(xunknown4 *)(param_1 + 0x54);
  *(xunknown4 *)(param_2 + 0x108) = *(xunknown4 *)(param_1 + 0x58);
  *(uint4 *)(param_2 + 0x10c) = uVar9;
  return;
}
