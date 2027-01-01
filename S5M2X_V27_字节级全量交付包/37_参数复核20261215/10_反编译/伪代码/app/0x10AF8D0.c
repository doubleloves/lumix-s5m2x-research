
xunknown8 F_10AF8D0(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  code *pcVar3;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dae5ba8 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011dae5bb0);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dae5bc0 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x3300) =
           *param_2 & 1 | (param_2[1] & 1) << 4 | (param_2[2] & 1) << 0x10 | (param_2[3] & 1) << 0x14 |
           (param_2[4] & 1) << 0x18 | (param_2[5] & 3) << 0x1c;
      *(uint4 *)(iVar1 + 0x3304) = *(uint2 *)(param_2 + 6) & 0x3ff;
      *(uint4 *)(iVar1 + 0x3308) =
           *(uint4 *)(iVar1 + 0x3308) & 0xe0000000 |
           *(uint4 *)(iVar1 + 0x3308) & 0xe000 | *(uint2 *)(param_2 + 8) & 0x1fff |
           (*(uint2 *)(param_2 + 10) & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0x330c) = *(uint2 *)(param_2 + 0xc) & 0x1ff;
      *(uint4 *)(iVar1 + 0x3310) = *(uint2 *)(param_2 + 0xe) & 0x3ff | (*(uint2 *)(param_2 + 0x10) & 0x3ff) << 0x10;
      uVar2 = *(uint2 *)(param_2 + 0x16);
      *(uint4 *)(iVar1 + 0x3318) = *(uint2 *)(param_2 + 0x12) & 0x7ff | (*(uint2 *)(param_2 + 0x14) & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x331c) = uVar2 & 0x7ff;
      *(uint4 *)(iVar1 + 0x3320) = *(uint2 *)(param_2 + 0x18) & 0x1ff | (*(uint2 *)(param_2 + 0x1a) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3324) = *(uint2 *)(param_2 + 0x1c) & 0x3ff | (*(uint2 *)(param_2 + 0x1e) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3328) = *(uint2 *)(param_2 + 0x20) & 0x3ff;
      *(uint4 *)(iVar1 + 0x332c) = *(uint2 *)(param_2 + 0x22) & 0x1fff | (*(uint2 *)(param_2 + 0x24) & 0x1fff) << 0x10
      ;
      *(uint4 *)(iVar1 + 0x3330) = *(uint2 *)(param_2 + 0x26) & 0x1ff;
      *(uint4 *)(iVar1 + 0x3334) = *(uint2 *)(param_2 + 0x28) & 0x3ff | (*(uint2 *)(param_2 + 0x2a) & 0x3ff) << 0x10;
      uVar2 = *(uint2 *)(param_2 + 0x30);
      *(uint4 *)(iVar1 + 0x3338) = *(uint2 *)(param_2 + 0x2c) & 0x7ff | (*(uint2 *)(param_2 + 0x2e) & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x333c) = uVar2 & 0x7ff;
      *(uint4 *)(iVar1 + 0x3340) = *(uint2 *)(param_2 + 0x32) & 0x1ff | (*(uint2 *)(param_2 + 0x34) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3344) = *(uint2 *)(param_2 + 0x36) & 0x3ff | (*(uint2 *)(param_2 + 0x38) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3348) = *(uint2 *)(param_2 + 0x3a) & 0x3ff;
      *(uint4 *)(iVar1 + 0x334c) = *(uint2 *)(param_2 + 0x3c) & 0x1fff | (*(uint2 *)(param_2 + 0x3e) & 0x1fff) << 0x10
      ;
      *(uint4 *)(iVar1 + 0x3350) = *(uint4 *)(iVar1 + 0x3350) & 0xfffffe00 | *(uint2 *)(param_2 + 0x40) & 0x1ff;
      *(uint4 *)(iVar1 + 0x3354) = *(uint2 *)(param_2 + 0x42) & 0x3ff | (*(uint2 *)(param_2 + 0x44) & 0x3ff) << 0x10;
      uVar2 = *(uint2 *)(param_2 + 0x4a);
      *(uint4 *)(iVar1 + 0x3358) = *(uint2 *)(param_2 + 0x46) & 0x7ff | (*(uint2 *)(param_2 + 0x48) & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x335c) = uVar2 & 0x7ff;
      *(uint4 *)(iVar1 + 0x3360) = *(uint2 *)(param_2 + 0x4c) & 0x1ff | (*(uint2 *)(param_2 + 0x4e) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3364) = *(uint2 *)(param_2 + 0x50) & 0x3ff | (*(uint2 *)(param_2 + 0x52) & 0x3ff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dae5ba8 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011dae5bb8);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
