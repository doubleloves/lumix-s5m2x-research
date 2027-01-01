
xunknown8 F_109D5E0(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint1 uVar2;
  uint1 uVar3;
  uint1 uVar4;
  code *pcVar5;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dad3720 >> 3 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011dad3728);
      return 0xf000001;
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      uVar2 = param_2[6];
      uVar3 = param_2[7];
      uVar4 = param_2[8];
      iVar1 = iRam000000011dad3730 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x9000) =
           *param_2 & 0xf | (param_2[1] & 7) << 4 | (param_2[2] & 0xf) << 8 | (param_2[3] & 0xf) << 0x10 |
           (param_2[4] & 7) << 0x14 | (param_2[5] & 0xf) << 0x18;
      *(uint4 *)(iVar1 + 0x9004) =
           uVar2 & 0xf | (uint4)((((uint8)uVar3 & 7) << 0x24) >> 0x20) |
           (uint4)((((uint8)uVar4 & 0xf) << 0x28) >> 0x20);
      *(uint4 *)(iVar1 + 0x9008) =
           param_2[9] & 0xf | (param_2[10] & 7) << 4 | (param_2[0xb] & 0xf) << 8 | (param_2[0xc] & 0xf) << 0x10 |
           (param_2[0xd] & 7) << 0x14 | (param_2[0xe] & 0xf) << 0x18;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dad3720 >> 3 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011dad3738);
    }
  }
  return 0xf000001;
}
