
xunknown8 F_10A97E0(uint8 param_1,uint1 *param_2)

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
  
  iVar7 = iRam000000011dadfb00;
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dadfae8 >> 3 & 1) != 0) &&
       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011dadfaf0);
    }
  }
  else {
    param_1 = param_1 & 0xff;
    if ((uint4)param_1 < 2) {
      iVar9 = param_1 * 4;
      iVar1 = iRam000000011dadfb00 + iVar9;
      uVar3 = *(uint1 *)(iRam000000011dadfb00 + iVar9);
      uVar2 = *param_2;
      *(uint1 *)(iRam000000011dadfb00 + iVar9) = uVar3 & 0xfe | uVar2 & 1;
      uVar2 = uVar2 & 1 | (param_2[1] & 1) << 1;
      *(uint1 *)(iVar7 + iVar9) = uVar3 & 0xfc | uVar2;
      *(uint1 *)(iVar7 + iVar9) = uVar3 & 0xf8 | uVar2 | (param_2[2] & 1) << 2;
      *(uint1 *)(iVar1 + 3) = *(uint1 *)(iVar1 + 3) & 0xf0 | param_2[3] & 0xf;
      iVar1 = iRam000000011dadfb08 + param_1 * 0x80000;
      *(xunknown4 *)(iVar1 + 0x3000) = *(xunknown4 *)(iVar7 + param_1 * 4);
      uVar4 = *(uint2 *)(param_2 + 10);
      uVar5 = *(uint2 *)(param_2 + 0xc);
      uVar6 = *(uint2 *)(param_2 + 0xe);
      *(uint4 *)(iVar1 + 0x3008) =
           *(uint2 *)(param_2 + 4) & 0x3ff | (*(uint2 *)(param_2 + 6) & 0xff) << 0x10 |
           (uint4)*(uint2 *)(param_2 + 8) << 0x18;
      *(uint4 *)(iVar1 + 0x300c) =
           uVar4 & 0xff | (uint4)((((uint8)uVar5 & 0xff) << 0x28) >> 0x20) |
           (uint4)((((uint8)uVar6 & 0xff) << 0x30) >> 0x20);
      uVar4 = *(uint2 *)(param_2 + 0x14);
      uVar5 = *(uint2 *)(param_2 + 0x16);
      *(uint4 *)(iVar1 + 0x3010) = *(uint2 *)(param_2 + 0x10) & 0x3ff | (*(uint2 *)(param_2 + 0x12) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3014) = uVar4 & 0x3ff | (uint4)((((uint8)uVar5 & 0x3ff) << 0x30) >> 0x20);
      *(xunknown4 *)(iVar1 + 0x3018) = *(xunknown4 *)(param_2 + 0x18);
      uVar4 = *(uint2 *)(param_2 + 0x20);
      *(uint4 *)(iVar1 + 0x3020) = *(uint2 *)(param_2 + 0x1c) & 0x3ff | (*(uint2 *)(param_2 + 0x1e) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3024) = uVar4 & 0x3ff;
      uVar4 = *(uint2 *)(param_2 + 0x26);
      uVar5 = *(uint2 *)(param_2 + 0x28);
      *(uint4 *)(iVar1 + 0x3028) = *(uint2 *)(param_2 + 0x22) & 0x3ff | (*(uint2 *)(param_2 + 0x24) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x302c) = uVar4 & 0x3ff | (uint4)((((uint8)uVar5 & 0x3ff) << 0x30) >> 0x20);
      *(xunknown4 *)(iVar1 + 0x3030) = *(xunknown4 *)(param_2 + 0x2a);
      uVar4 = *(uint2 *)(param_2 + 0x32);
      *(uint4 *)(iVar1 + 0x3038) = *(uint2 *)(param_2 + 0x2e) & 0x3ff | (*(uint2 *)(param_2 + 0x30) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x303c) = uVar4 & 0x3ff;
      *(uint4 *)(iVar1 + 0x3040) = *(uint4 *)(iVar1 + 0x3040) & 0xffffffc0 | param_2[0x34] & 0x3f;
      uVar4 = *(uint2 *)(param_2 + 0x3a);
      *(uint4 *)(iVar1 + 0x3048) = *(uint2 *)(param_2 + 0x36) & 0x1ff | (*(uint2 *)(param_2 + 0x38) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x304c) = uVar4 & 0x1ff;
      *(uint4 *)(iVar1 + 0x3050) = (uint4)*(unkuint3 *)(param_2 + 0x3c);
      *(uint4 *)(iVar1 + 0x3054) = *(uint2 *)(param_2 + 0x40) & 0x3ff | (*(uint2 *)(param_2 + 0x42) & 0x3ff) << 0x10;
      uVar4 = *(uint2 *)(param_2 + 0x48);
      *(uint4 *)(iVar1 + 0x3058) = *(uint2 *)(param_2 + 0x44) & 0x1ff | (*(uint2 *)(param_2 + 0x46) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x305c) = uVar4 & 0x1ff;
      *(uint4 *)(iVar1 + 0x3060) = (uint4)*(unkuint3 *)(param_2 + 0x4a);
      *(uint4 *)(iVar1 + 0x3064) = *(uint2 *)(param_2 + 0x4e) & 0x3ff | (*(uint2 *)(param_2 + 0x50) & 0x3ff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dadfae8 >> 3 & 1) != 0) &&
       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011dadfaf8);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
