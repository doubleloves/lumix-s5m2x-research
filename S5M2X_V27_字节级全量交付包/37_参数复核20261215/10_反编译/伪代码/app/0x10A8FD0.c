
xunknown8 F_10A8FD0(uint8 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint1 uVar2;
  uint1 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  uint2 uVar6;
  int8 iVar7;
  code *pcVar8;
  int8 iVar9;
  
  iVar7 = iRam000000011dadf2f0;
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dadf2d8 >> 3 & 1) != 0) &&
       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011dadf2e0);
    }
  }
  else {
    param_1 = param_1 & 0xff;
    if ((uint4)param_1 < 2) {
      iVar9 = param_1 * 4;
      iVar1 = iRam000000011dadf2f0 + iVar9;
      uVar3 = *(uint1 *)(iRam000000011dadf2f0 + iVar9);
      uVar2 = *param_2;
      *(uint1 *)(iRam000000011dadf2f0 + iVar9) = uVar3 & 0xfe | uVar2 & 1;
      uVar2 = uVar2 & 1 | (param_2[1] & 1) << 1;
      *(uint1 *)(iVar7 + iVar9) = uVar3 & 0xfc | uVar2;
      *(uint1 *)(iVar7 + iVar9) = uVar3 & 0xf8 | uVar2 | (param_2[2] & 1) << 2;
      *(uint1 *)(iVar1 + 3) = *(uint1 *)(iVar1 + 3) & 0xf0 | param_2[3] & 0xf;
      iVar1 = iRam000000011dadf2f8 + param_1 * 0x80000;
      *(xunknown4 *)(iVar1 + 0x2f80) = *(xunknown4 *)(iVar7 + param_1 * 4);
      uVar4 = *(uint2 *)(param_2 + 10);
      uVar5 = *(uint2 *)(param_2 + 0xc);
      uVar6 = *(uint2 *)(param_2 + 0xe);
      *(uint4 *)(iVar1 + 0x2f88) =
           *(uint2 *)(param_2 + 4) & 0x3ff | (*(uint2 *)(param_2 + 6) & 0xff) << 0x10 |
           (uint4)*(uint2 *)(param_2 + 8) << 0x18;
      *(uint4 *)(iVar1 + 0x2f8c) =
           uVar4 & 0xff | (uint4)((((uint8)uVar5 & 0xff) << 0x28) >> 0x20) |
           (uint4)((((uint8)uVar6 & 0xff) << 0x30) >> 0x20);
      uVar4 = *(uint2 *)(param_2 + 0x14);
      uVar5 = *(uint2 *)(param_2 + 0x16);
      *(uint4 *)(iVar1 + 0x2f90) = *(uint2 *)(param_2 + 0x10) & 0x3ff | (*(uint2 *)(param_2 + 0x12) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x2f94) = uVar4 & 0x3ff | (uint4)((((uint8)uVar5 & 0x3ff) << 0x30) >> 0x20);
      *(xunknown4 *)(iVar1 + 0x2f98) = *(xunknown4 *)(param_2 + 0x18);
      uVar4 = *(uint2 *)(param_2 + 0x20);
      *(uint4 *)(iVar1 + 0x2fa0) = *(uint2 *)(param_2 + 0x1c) & 0x3ff | (*(uint2 *)(param_2 + 0x1e) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x2fa4) = uVar4 & 0x3ff;
      uVar4 = *(uint2 *)(param_2 + 0x26);
      uVar5 = *(uint2 *)(param_2 + 0x28);
      *(uint4 *)(iVar1 + 0x2fa8) = *(uint2 *)(param_2 + 0x22) & 0x3ff | (*(uint2 *)(param_2 + 0x24) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x2fac) = uVar4 & 0x3ff | (uint4)((((uint8)uVar5 & 0x3ff) << 0x30) >> 0x20);
      *(xunknown4 *)(iVar1 + 0x2fb0) = *(xunknown4 *)(param_2 + 0x2a);
      uVar4 = *(uint2 *)(param_2 + 0x32);
      *(uint4 *)(iVar1 + 0x2fb8) = *(uint2 *)(param_2 + 0x2e) & 0x3ff | (*(uint2 *)(param_2 + 0x30) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x2fbc) = uVar4 & 0x3ff;
      *(uint4 *)(iVar1 + 0x2fc0) = param_2[0x34] & 0x3f;
      uVar4 = *(uint2 *)(param_2 + 0x3a);
      *(uint4 *)(iVar1 + 0x2fc8) = *(uint2 *)(param_2 + 0x36) & 0x1ff | (*(uint2 *)(param_2 + 0x38) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x2fcc) = uVar4 & 0x1ff;
      *(uint4 *)(iVar1 + 0x2fd0) = (uint4)*(unkuint3 *)(param_2 + 0x3c);
      *(uint4 *)(iVar1 + 0x2fd4) = *(uint2 *)(param_2 + 0x40) & 0x3ff | (*(uint2 *)(param_2 + 0x42) & 0x3ff) << 0x10;
      uVar4 = *(uint2 *)(param_2 + 0x48);
      *(uint4 *)(iVar1 + 0x2fd8) = *(uint2 *)(param_2 + 0x44) & 0x1ff | (*(uint2 *)(param_2 + 0x46) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x2fdc) = uVar4 & 0x1ff;
      *(uint4 *)(iVar1 + 0x2fe0) = (uint4)*(unkuint3 *)(param_2 + 0x4a);
      *(uint4 *)(iVar1 + 0x2fe4) = *(uint2 *)(param_2 + 0x4e) & 0x3ff | (*(uint2 *)(param_2 + 0x50) & 0x3ff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dadf2d8 >> 3 & 1) != 0) &&
       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011dadf2e8);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
