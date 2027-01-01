
void F_1083350(uint8 param_1)

{
  uint4 uVar1;
  uint4 uVar2;
  int8 iVar3;
  uint4 uVar4;
  uint4 uVar5;
  uint4 uVar6;
  int8 iVar7;
  xunknown8 *pxVar8;
  uint8 uVar9;
  int8 iVar10;
  uint4 auStack_8c [22];
  xunknown8 xStack_34;
  xunknown8 xStack_2c;
  xunknown8 xStack_24;
  xunknown8 xStack_1c;
  xunknown8 xStack_14;
  xunknown8 xStack_c;
  uint4 uStack_4;
  
  iVar10 = iRam000000011dab95e8;
  param_1 = param_1 & 0xff;
  auStack_8c[8] = 0;
  auStack_8c[9] = 0;
  auStack_8c[10] = 0;
  auStack_8c[0xb] = 0;
  auStack_8c[0xc] = 0;
  auStack_8c[0xd] = 0;
  auStack_8c[0xe] = 0;
  auStack_8c[0xf] = 0;
  auStack_8c[0x10] = 0;
  auStack_8c[0x11] = 0;
  auStack_8c[0x12] = 0;
  auStack_8c[0x13] = 0;
  auStack_8c[0x14] = 0;
  auStack_8c[0x15] = 0;
  auStack_8c[0] = 0;
  auStack_8c[1] = 0;
  auStack_8c[2] = 0;
  auStack_8c[3] = 0;
  auStack_8c[4] = 0;
  auStack_8c[5] = 0;
  auStack_8c[6] = 0;
  auStack_8c[7] = 0;
  xStack_34 = 0;
  xStack_2c = 0;
  xStack_24 = 0;
  xStack_1c = 0;
  xStack_14 = 0;
  xStack_c = 0;
  uStack_4 = 0;
  uVar9 = 0;
  do {
    iVar3 = iRam000000011dab95e8 + (param_1 * 0x80 + uVar9) * 0x100;
    uVar1 = (int4)uVar9 + 1;
    auStack_8c[uVar9 + 8] = *(uint4 *)(iVar3 + 0x203614);
    auStack_8c[uVar9 + 0xf] = *(uint4 *)(iVar3 + 0x203610);
    uVar9 = (uint8)uVar1;
  } while (uVar1 != 7);
  uVar9 = 0;
  do {
    iVar3 = iRam000000011dab95e8 + (param_1 * 0x80 + uVar9) * 0x100;
    uVar1 = (int4)uVar9 + 1;
    auStack_8c[uVar9] = *(uint4 *)(iVar3 + 0x202a20);
    auStack_8c[uVar9 + 4] = *(uint4 *)(iVar3 + 0x202a1c);
    uVar9 = (uint8)uVar1;
  } while (uVar1 != 4);
  iVar3 = iRam000000011dab95e8 + param_1 * 0x8000;
  uVar1 = *(uint4 *)(iVar3 + 0x207814);
  uVar4 = *(uint4 *)(iVar3 + 0x207810);
  uVar5 = *(uint4 *)(iVar3 + 0x200084);
  uVar6 = *(uint4 *)(iVar3 + 0x200080);
  uVar9 = 0;
  do {
    auStack_8c[uVar9 + 0x16] = auStack_8c[uVar9 + 8] & auStack_8c[uVar9 + 0xf];
    uVar2 = (int4)uVar9 + 1;
    uVar9 = (uint8)uVar2;
  } while (uVar2 != 7);
  uVar9 = 0;
  do {
    *(uint4 *)((int8)&xStack_2c + (uVar9 + 4) * 4 + 4) = auStack_8c[uVar9] & auStack_8c[uVar9 + 4];
    uVar2 = (int4)uVar9 + 1;
    uVar9 = (uint8)uVar2;
  } while (uVar2 != 4);
  uVar1 = uVar1 & uVar4;
  xStack_c = CONCAT44(uVar1,(xunknown4)xStack_c);
  uStack_4 = uVar5 & uVar6;
  uVar9 = 0;
  do {
    iVar7 = uVar9 + 0x16;
    iVar3 = param_1 * 0x80 + uVar9;
    uVar4 = (int4)uVar9 + 1;
    uVar9 = (uint8)uVar4;
    *(uint4 *)(iVar10 + iVar3 * 0x100 + 0x203614) = auStack_8c[iVar7];
  } while (uVar4 != 7);
  iVar10 = iVar10 + param_1 * 0x8000;
  *(xunknown4 *)(iVar10 + 0x202a20) = xStack_1c._4_4_;
  *(xunknown4 *)(iVar10 + 0x202b20) = (xunknown4)xStack_14;
  *(xunknown4 *)(iVar10 + 0x202c20) = xStack_14._4_4_;
  *(xunknown4 *)(iVar10 + 0x202d20) = (xunknown4)xStack_c;
  *(uint4 *)(iVar10 + 0x207814) = uVar1;
  if ((uStack_4 & 1) != 0) {
    func_0x00011da807c0(param_1);
  }
  iVar10 = iRam000000011dab95f0 + param_1 * 0x10;
  if (*(int8 *)(iVar10 + 8) != 0) {
    pxVar8 = *(xunknown8 **)(iVar10 + 8);
    *pxVar8 = xStack_34;
    pxVar8[1] = xStack_2c;
    pxVar8[2] = xStack_24;
    pxVar8[3] = xStack_1c;
    pxVar8[4] = xStack_14;
    pxVar8[5] = xStack_c;
    *(uint4 *)(pxVar8 + 6) = uStack_4;
  }
  iVar10 = param_1 * 0x10;
  if (*(int8 *)(iRam000000011dab95f0 + iVar10) == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00011dab95d0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(iRam000000011dab95f0 + iVar10))(*(xunknown8 *)(iRam000000011dab95f0 + iVar10 + 8));
  return;
}
