
xunknown8 F_10AA870(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  code *pcVar3;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dae0b58 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011dae0b60);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dae0b70 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x3214) = *param_2 & 1 | (param_2[1] & 1) << 4 | (param_2[3] & 3) << 8;
      *(uint4 *)(iVar1 + 0x3218) = *(uint2 *)(param_2 + 4) & 0x3ff;
      *(uint4 *)(iVar1 + 0x321c) = *(uint2 *)(param_2 + 10) & 0x1fff | (*(uint2 *)(param_2 + 0xc) & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0x3220) = *(uint4 *)(iVar1 + 0x3220) & 0xfffffe00 | *(uint2 *)(param_2 + 0x16) & 0x1ff;
      *(uint4 *)(iVar1 + 0x3224) = *(uint2 *)(param_2 + 0x1c) & 0x3ff | (*(uint2 *)(param_2 + 0x22) & 0x3ff) << 0x10;
      uVar2 = *(uint2 *)(param_2 + 0x2c);
      *(uint4 *)(iVar1 + 0x3228) = *(uint2 *)(param_2 + 0x28) & 0x7ff | (*(uint2 *)(param_2 + 0x2a) & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x322c) = uVar2 & 0x7ff;
      *(uint4 *)(iVar1 + 0x3230) = *(uint2 *)(param_2 + 0x3a) & 0x1ff | (*(uint2 *)(param_2 + 0x3c) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3234) = *(uint2 *)(param_2 + 0x46) & 0x3ff | (*(uint2 *)(param_2 + 0x48) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3238) = *(uint2 *)(param_2 + 6) & 0x3ff;
      *(uint4 *)(iVar1 + 0x323c) = *(uint2 *)(param_2 + 0xe) & 0x1fff | (*(uint2 *)(param_2 + 0x10) & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0x3240) = *(uint4 *)(iVar1 + 0x3240) & 0xfffffe00 | *(uint2 *)(param_2 + 0x18) & 0x1ff;
      *(uint4 *)(iVar1 + 0x3244) = *(uint2 *)(param_2 + 0x1e) & 0x3ff | (*(uint2 *)(param_2 + 0x24) & 0x3ff) << 0x10;
      uVar2 = *(uint2 *)(param_2 + 0x32);
      *(uint4 *)(iVar1 + 0x3248) = *(uint2 *)(param_2 + 0x2e) & 0x7ff | (*(uint2 *)(param_2 + 0x30) & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x324c) = uVar2 & 0x7ff;
      *(uint4 *)(iVar1 + 0x3250) = *(uint2 *)(param_2 + 0x3e) & 0x1ff | (*(uint2 *)(param_2 + 0x40) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3254) = *(uint2 *)(param_2 + 0x4a) & 0x3ff | (*(uint2 *)(param_2 + 0x4c) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3258) = *(uint2 *)(param_2 + 0x52) & 0x1ff | (*(uint2 *)(param_2 + 0x54) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x3288) = param_2[2] & 1;
      *(uint4 *)(iVar1 + 0x328c) = *(uint2 *)(param_2 + 8) & 0x3ff;
      *(uint4 *)(iVar1 + 0x3290) = *(uint2 *)(param_2 + 0x12) & 0x1fff | (*(uint2 *)(param_2 + 0x14) & 0x1fff) << 0x10
      ;
      *(uint4 *)(iVar1 + 0x3294) = *(uint2 *)(param_2 + 0x1a) & 0x1ff;
      *(uint4 *)(iVar1 + 0x3298) = *(uint2 *)(param_2 + 0x20) & 0x3ff | (*(uint2 *)(param_2 + 0x26) & 0x3ff) << 0x10;
      uVar2 = *(uint2 *)(param_2 + 0x38);
      *(uint4 *)(iVar1 + 0x32a0) = *(uint2 *)(param_2 + 0x34) & 0x7ff | (*(uint2 *)(param_2 + 0x36) & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x32a4) = uVar2 & 0x7ff;
      *(uint4 *)(iVar1 + 0x32a8) = *(uint2 *)(param_2 + 0x42) & 0x1ff | (*(uint2 *)(param_2 + 0x44) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x32ac) = *(uint2 *)(param_2 + 0x4e) & 0x3ff | (*(uint2 *)(param_2 + 0x50) & 0x3ff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dae0b58 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011dae0b68);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
