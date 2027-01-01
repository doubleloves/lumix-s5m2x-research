
xunknown8 F_104C9F0(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint1 uVar2;
  uint1 uVar3;
  uint1 uVar4;
  uint1 uVar5;
  uint1 uVar6;
  uint1 uVar7;
  uint1 uVar8;
  uint1 uVar9;
  uint1 uVar10;
  code *pcVar11;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da82b10 >> 3 & 1) != 0) &&
       (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
      (*pcVar11)(xRam000000011da82b18);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      uVar2 = param_2[3];
      uVar3 = param_2[4];
      uVar4 = param_2[5];
      uVar5 = param_2[6];
      uVar6 = param_2[7];
      uVar7 = param_2[8];
      uVar8 = param_2[9];
      uVar9 = param_2[10];
      uVar10 = param_2[0xb];
      iVar1 = iRam000000011da82b28 + (uint8)(param_1 & 0xff) * 0x1000;
      *(uint4 *)(iVar1 + 0xa00) = *param_2 & 0xf | (param_2[1] & 7) << 4 | (param_2[2] & 0xf) << 8;
      *(uint4 *)(iVar1 + 0xa08) =
           uVar2 & 0xf | (uVar3 & 7) << 4 | (uVar4 & 0xf) << 8 | (uVar5 & 0xf) << 0x10 | (uVar6 & 7) << 0x14 |
           (uVar7 & 0xf) << 0x18;
      *(uint4 *)(iVar1 + 0xa0c) =
           uVar8 & 0xf | (uint4)((((uint8)uVar9 & 7) << 0x24) >> 0x20) |
           (uint4)((((uint8)uVar10 & 0xf) << 0x28) >> 0x20);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da82b10 >> 3 & 1) != 0) &&
       (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
      (*pcVar11)(xRam000000011da82b20);
      return 0x2000001;
    }
  }
  return 0x2000001;
}
