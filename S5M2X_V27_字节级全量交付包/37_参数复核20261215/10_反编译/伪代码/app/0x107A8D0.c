
xunknown8 F_107A8D0(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  uint2 uVar6;
  uint2 uVar7;
  code *pcVar8;
  
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab0a90 >> 3 & 1) != 0) &&
       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011dab0a98);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      uVar2 = param_2[2];
      uVar3 = param_2[3];
      uVar4 = param_2[4];
      uVar5 = param_2[5];
      uVar6 = param_2[6];
      uVar7 = param_2[7];
      iVar1 = iRam000000011dab0aa8 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0xb60) = *param_2 & 0x1fff | (param_2[1] & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0xb64) = uVar2 & 0x1fff | (uint4)((((uint8)uVar3 & 0x1fff) << 0x30) >> 0x20);
      *(uint4 *)(iVar1 + 0xb68) = uVar4 & 0x1fff | (uVar5 & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0xb6c) = uVar6 & 0x1fff | (uint4)((((uint8)uVar7 & 0x1fff) << 0x30) >> 0x20);
      uVar2 = param_2[10];
      uVar3 = param_2[0xb];
      uVar4 = param_2[0xc];
      uVar5 = param_2[0xd];
      uVar6 = param_2[0xe];
      uVar7 = param_2[0xf];
      *(uint4 *)(iVar1 + 0xb70) = param_2[8] & 0x1fff | (param_2[9] & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0xb74) = uVar2 & 0x1fff | (uint4)((((uint8)uVar3 & 0x1fff) << 0x30) >> 0x20);
      *(uint4 *)(iVar1 + 0xb78) = uVar4 & 0x1fff | (uVar5 & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0xb7c) = uVar6 & 0x1fff | (uint4)((((uint8)uVar7 & 0x1fff) << 0x30) >> 0x20);
      uVar2 = param_2[0x11];
      uVar3 = param_2[0x12];
      uVar4 = param_2[0x13];
      uVar5 = param_2[0x14];
      uVar6 = param_2[0x15];
      uVar7 = param_2[0x16];
      *(uint4 *)(iVar1 + 0xb80) = (param_2[0x10] & 0xfff) << 0x10;
      *(uint4 *)(iVar1 + 0xb84) = uVar2 & 0xfff | (uint4)((((uint8)uVar3 & 0xfff) << 0x30) >> 0x20);
      *(uint4 *)(iVar1 + 0xb88) = uVar4 & 0xfff | (uVar5 & 0xfff) << 0x10;
      *(uint4 *)(iVar1 + 0xb8c) = uVar6 & 0xfff | (uint4)((((uint8)uVar7 & 0xfff) << 0x30) >> 0x20);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab0a90 >> 3 & 1) != 0) &&
       (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011dab0aa0);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
