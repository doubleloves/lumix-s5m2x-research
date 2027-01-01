
xunknown8 F_10A8890(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  uint2 uVar3;
  code *pcVar4;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dade9d8 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dade9e0);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dade9f0 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x2f00) = *param_2 & 3 | (param_2[1] & 7) << 4;
      uVar2 = *(uint2 *)(param_2 + 6);
      uVar3 = *(uint2 *)(param_2 + 8);
      *(uint4 *)(iVar1 + 0x2f08) = *(uint2 *)(param_2 + 2) & 0x3ff | (*(uint2 *)(param_2 + 4) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x2f0c) = uVar2 & 0x3ff | (uint4)((((uint8)uVar3 & 0x3ff) << 0x30) >> 0x20);
      uVar2 = *(uint2 *)(param_2 + 0xe);
      uVar3 = *(uint2 *)(param_2 + 0x10);
      *(uint4 *)(iVar1 + 0x2f10) = *(uint2 *)(param_2 + 10) & 0x7ff | (*(uint2 *)(param_2 + 0xc) & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x2f14) = uVar2 & 0x7ff | (uint4)((((uint8)uVar3 & 0x7ff) << 0x30) >> 0x20);
      uVar2 = *(uint2 *)(param_2 + 0x16);
      *(uint4 *)(iVar1 + 0x2f18) = *(uint2 *)(param_2 + 0x12) & 0x3ff | (*(uint2 *)(param_2 + 0x14) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x2f1c) = uVar2 & 0x3ff;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dade9d8 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dade9e8);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
