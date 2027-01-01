
xunknown8 F_10AA4A0(uint4 param_1,uint1 *param_2)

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
  uint1 uVar11;
  uint1 uVar12;
  uint1 uVar13;
  uint2 uVar14;
  uint2 uVar15;
  code *pcVar16;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dae06f0 >> 3 & 1) != 0) &&
       (pcVar16 = (code *)func_0x00011ca368dc(), pcVar16 != (code *)0x0)) {
      (*pcVar16)(xRam000000011dae06f8);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dae0708 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x3180) = *param_2 & 3 | (param_2[1] & 1) << 4;
      uVar14 = *(uint2 *)(param_2 + 6);
      *(uint4 *)(iVar1 + 0x3188) = *(uint2 *)(param_2 + 2) & 0x3ff | (*(uint2 *)(param_2 + 4) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x318c) = uVar14 & 0x3ff;
      *(xunknown4 *)(iVar1 + 0x3190) = *(xunknown4 *)(param_2 + 8);
      uVar14 = *(uint2 *)(param_2 + 0x10);
      uVar15 = *(uint2 *)(param_2 + 0x12);
      *(uint4 *)(iVar1 + 0x3198) = *(uint2 *)(param_2 + 0xc) & 0x3ff | (*(uint2 *)(param_2 + 0xe) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x319c) = uVar14 & 0x3ff | (uint4)((((uint8)uVar15 & 0x3ff) << 0x30) >> 0x20);
      *(xunknown4 *)(iVar1 + 0x31a0) = *(xunknown4 *)(param_2 + 0x14);
      uVar14 = *(uint2 *)(param_2 + 0x1c);
      uVar15 = *(uint2 *)(param_2 + 0x1e);
      *(uint4 *)(iVar1 + 0x31a8) = *(uint2 *)(param_2 + 0x18) & 0x3ff | (*(uint2 *)(param_2 + 0x1a) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x31ac) = uVar14 & 0x3ff | (uint4)((((uint8)uVar15 & 0x3ff) << 0x30) >> 0x20);
      *(uint4 *)(iVar1 + 0x31b0) = *(uint2 *)(param_2 + 0x20) & 0x1ff | (*(uint2 *)(param_2 + 0x22) & 0x1ff) << 0x10;
      uVar2 = param_2[0x28];
      uVar3 = param_2[0x29];
      uVar4 = param_2[0x2a];
      uVar5 = param_2[0x2b];
      uVar6 = param_2[0x2c];
      uVar7 = param_2[0x2d];
      uVar8 = param_2[0x2e];
      uVar9 = param_2[0x2f];
      uVar10 = param_2[0x30];
      uVar11 = param_2[0x31];
      uVar12 = param_2[0x32];
      uVar13 = param_2[0x33];
      *(uint4 *)(iVar1 + 0x31c0) =
           param_2[0x24] & 0x1f | (param_2[0x25] & 0x1f) << 8 | (param_2[0x26] & 0x1f) << 0x10 |
           (param_2[0x27] & 0x1f) << 0x18;
      *(uint4 *)(iVar1 + 0x31c4) =
           uVar2 & 0x1f | (uint4)((((uint8)uVar3 & 0x1f) << 0x28) >> 0x20) |
           (uint4)((((uint8)uVar4 & 0x1f) << 0x30) >> 0x20) | (uint4)((((uint8)uVar5 & 0x1f) << 0x38) >> 0x20);
      *(uint4 *)(iVar1 + 0x31c8) =
           uVar6 & 0x1f | (uVar7 & 0x1f) << 8 | (uVar8 & 0x1f) << 0x10 | (uVar9 & 0x1f) << 0x18;
      *(uint4 *)(iVar1 + 0x31cc) =
           uVar10 & 0x1f | (uint4)((((uint8)uVar11 & 0x1f) << 0x28) >> 0x20) |
           (uint4)((((uint8)uVar12 & 0x1f) << 0x30) >> 0x20) | (uint4)((((uint8)uVar13 & 0x1f) << 0x38) >> 0x20);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dae06f0 >> 3 & 1) != 0) &&
       (pcVar16 = (code *)func_0x00011ca368dc(), pcVar16 != (code *)0x0)) {
      (*pcVar16)(xRam000000011dae0700);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
