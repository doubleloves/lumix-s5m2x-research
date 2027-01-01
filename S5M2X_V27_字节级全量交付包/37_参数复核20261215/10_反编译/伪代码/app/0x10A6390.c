
xunknown8 F_10A6390(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  uint2 uVar3;
  code *pcVar4;
  
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dadc520 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dadc528);
      return 0xf000001;
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      uVar2 = param_2[2];
      uVar3 = param_2[3];
      iVar1 = iRam000000011dadc530 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x1c88) = *param_2 & 0xfff | (param_2[1] & 0xfff) << 0x10;
      *(uint4 *)(iVar1 + 0x1c8c) = uVar2 & 0xfff | (uint4)((((uint8)uVar3 & 0xfff) << 0x30) >> 0x20);
      uVar2 = param_2[6];
      uVar3 = param_2[7];
      *(uint4 *)(iVar1 + 0x1c90) = param_2[4] & 0x3fff | (param_2[5] & 0x3fff) << 0x10;
      *(uint4 *)(iVar1 + 0x1c94) = uVar2 & 0x3fff | (uint4)((((uint8)uVar3 & 0x3fff) << 0x30) >> 0x20);
      uVar2 = param_2[10];
      uVar3 = param_2[0xb];
      *(uint4 *)(iVar1 + 0x1c98) = param_2[8] & 0x1fff | (param_2[9] & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0x1c9c) = uVar2 & 0x1fff | (uint4)((((uint8)uVar3 & 0x1fff) << 0x30) >> 0x20);
      uVar2 = param_2[0xe];
      uVar3 = param_2[0xf];
      *(uint4 *)(iVar1 + 0x1ca0) = param_2[0xc] & 0x3ff | (param_2[0xd] & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x1ca4) = uVar2 & 0x3ff | (uint4)((((uint8)uVar3 & 0x3ff) << 0x30) >> 0x20);
      uVar2 = param_2[0x12];
      *(uint4 *)(iVar1 + 0x1ca8) = param_2[0x10] & 0x7fff | (param_2[0x11] & 0x7fff) << 0x10;
      *(uint4 *)(iVar1 + 0x1cac) = uVar2 & 0x7fff;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dadc520 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011dadc538);
    }
  }
  return 0xf000001;
}
