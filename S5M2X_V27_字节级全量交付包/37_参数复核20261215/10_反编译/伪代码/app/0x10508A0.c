
xunknown8 F_10508A0(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  uint2 uVar6;
  uint2 uVar7;
  uint2 uVar8;
  uint2 uVar9;
  code *pcVar10;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da86d60 >> 3 & 1) != 0) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011da86d68);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011da86d78 + (uint8)(param_1 & 0xff) * 0x1000;
      *(uint4 *)(iVar1 + 0x900) = *param_2 & 1 | (param_2[1] & 1) << 4 | (param_2[2] & 1) << 8;
      uVar2 = *(uint2 *)(param_2 + 8);
      uVar3 = *(uint2 *)(param_2 + 10);
      uVar4 = *(uint2 *)(param_2 + 0xc);
      uVar5 = *(uint2 *)(param_2 + 0xe);
      uVar6 = *(uint2 *)(param_2 + 0x10);
      uVar7 = *(uint2 *)(param_2 + 0x12);
      uVar8 = *(uint2 *)(param_2 + 0x14);
      uVar9 = *(uint2 *)(param_2 + 0x16);
      *(uint4 *)(iVar1 + 0x910) = *(uint2 *)(param_2 + 4) & 0x3ff | (*(uint2 *)(param_2 + 6) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x914) = uVar2 & 0xfff | (uint4)((((uint8)uVar3 & 0xff) << 0x30) >> 0x20);
      *(uint4 *)(iVar1 + 0x918) = uVar4 & 0x3ff | (uVar5 & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x91c) =
           uVar6 & 0xff | (uint4)((((uint8)uVar7 & 0xff) << 0x28) >> 0x20) |
           (uint4)((((uint8)uVar8 & 0x3f) << 0x30) >> 0x20) | (uint4)((((uint8)uVar9 & 0x3f) << 0x38) >> 0x20);
      *(uint4 *)(iVar1 + 0x920) = *(uint2 *)(param_2 + 0x18) & 0x7ff | (*(uint2 *)(param_2 + 0x1a) & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x924) = param_2[0x1c] & 0xf | (*(uint2 *)(param_2 + 0x1e) & 0x3fff) << 0x10;
      *(uint4 *)(iVar1 + 0x928) = *(uint4 *)(iVar1 + 0x928) & 0xffffc000 | *(uint2 *)(param_2 + 0x20) & 0x3fff;
      *(uint4 *)(iVar1 + 0x92c) = *(uint2 *)(param_2 + 0x22) & 0x7ff | (*(uint2 *)(param_2 + 0x24) & 0x7ff) << 0x10;
      uVar2 = *(uint2 *)(param_2 + 0x2c);
      uVar3 = *(uint2 *)(param_2 + 0x2e);
      uVar4 = *(uint2 *)(param_2 + 0x30);
      uVar5 = *(uint2 *)(param_2 + 0x32);
      uVar6 = *(uint2 *)(param_2 + 0x34);
      uVar7 = *(uint2 *)(param_2 + 0x36);
      *(uint4 *)(iVar1 + 0x930) =
           *(uint2 *)(param_2 + 0x26) & 0xff | (*(uint2 *)(param_2 + 0x28) & 0xff) << 8 |
           (*(uint2 *)(param_2 + 0x2a) & 0xff) << 0x10;
      *(uint4 *)(iVar1 + 0x934) = uVar2 & 0x1ff | (uint4)((((uint8)uVar3 & 0x1ff) << 0x30) >> 0x20);
      *(uint4 *)(iVar1 + 0x938) = uVar4 & 0x1ff | (uVar5 & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x93c) = uVar6 & 0x1ff | (uint4)((((uint8)uVar7 & 0x1ff) << 0x30) >> 0x20);
      uVar2 = *(uint2 *)(param_2 + 0x3c);
      uVar3 = *(uint2 *)(param_2 + 0x3e);
      *(uint4 *)(iVar1 + 0x940) = *(uint2 *)(param_2 + 0x38) & 0x3fff | (*(uint2 *)(param_2 + 0x3a) & 0x3fff) << 0x10;
      *(uint4 *)(iVar1 + 0x944) = uVar2 & 0x3fff | (uint4)((((uint8)uVar3 & 0x3fff) << 0x30) >> 0x20);
      *(xunknown4 *)(iVar1 + 0x948) = *(xunknown4 *)(param_2 + 0x40);
      uVar2 = *(uint2 *)(param_2 + 0x48);
      uVar3 = *(uint2 *)(param_2 + 0x4a);
      *(uint4 *)(iVar1 + 0x950) = *(uint2 *)(param_2 + 0x44) & 0x3fff | (*(uint2 *)(param_2 + 0x46) & 0x3fff) << 0x10;
      *(uint4 *)(iVar1 + 0x954) = uVar2 & 0x3fff | (uint4)((((uint8)uVar3 & 0x3fff) << 0x30) >> 0x20);
      *(uint4 *)(iVar1 + 0x958) = param_2[0x4c] & 7 | (param_2[0x4d] & 0xf) << 4;
      *(uint4 *)(iVar1 + 0x95c) = *(uint2 *)(param_2 + 0x4e) & 0x7ff | (*(uint2 *)(param_2 + 0x50) & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x960) = (uint4)*(uint2 *)(param_2 + 0x52);
      *(uint8 *)(iVar1 + 0x9b8) =
           (uint8)*(uint2 *)(param_2 + 0x54) & 0x3fff | ((uint8)*(uint2 *)(param_2 + 0x56) & 0x3fff) << 0x10 |
           ((uint8)*(uint2 *)(param_2 + 0x58) & 0x3fff) << 0x20;
      *(uint4 *)(iVar1 + 0x964) = param_2[0x5a] & 1 | (param_2[0x5b] & 1) << 4 | (param_2[0x5c] & 3) << 8;
      *(uint8 *)(iVar1 + 0x968) =
           (uint8)*(uint2 *)(param_2 + 0x5e) & 0x3ff | ((uint8)*(uint2 *)(param_2 + 0x60) & 0x3ff) << 0x10 |
           ((uint8)*(uint2 *)(param_2 + 0x62) & 0x3ff) << 0x20 | ((uint8)*(uint2 *)(param_2 + 100) & 0x3ff) << 0x30;
      *(uint4 *)(iVar1 + 0x970) = *(uint4 *)(iVar1 + 0x970) & 0xfffffc00 | *(uint2 *)(param_2 + 0x66) & 0x3ff;
      *(uint4 *)(iVar1 + 0x974) = *(uint2 *)(param_2 + 0x68) & 0x1fff | (*(uint2 *)(param_2 + 0x6a) & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0x978) = *(uint4 *)(iVar1 + 0x978) & 0xfffffe00 | *(uint2 *)(param_2 + 0x6c) & 0x1ff;
      *(uint4 *)(iVar1 + 0x97c) = *(uint2 *)(param_2 + 0x6e) & 0x3ff | (*(uint2 *)(param_2 + 0x70) & 0x3ff) << 0x10;
      uVar2 = *(uint2 *)(param_2 + 0x76);
      *(uint4 *)(iVar1 + 0x980) = *(uint2 *)(param_2 + 0x72) & 0x7ff | (*(uint2 *)(param_2 + 0x74) & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x984) = uVar2 & 0x7ff;
      *(uint4 *)(iVar1 + 0x988) = *(uint2 *)(param_2 + 0x78) & 0x1ff | (*(uint2 *)(param_2 + 0x7a) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x98c) = *(uint2 *)(param_2 + 0x7c) & 0x3fff | (*(uint2 *)(param_2 + 0x7e) & 0x3fff) << 0x10;
      *(uint8 *)(iVar1 + 0x990) =
           (uint8)*(uint2 *)(param_2 + 0x80) & 0x3ff | ((uint8)*(uint2 *)(param_2 + 0x82) & 0x3ff) << 0x10 |
           ((uint8)*(uint2 *)(param_2 + 0x84) & 0x3ff) << 0x20 | ((uint8)*(uint2 *)(param_2 + 0x86) & 0x3ff) << 0x30;
      *(uint4 *)(iVar1 + 0x998) = *(uint4 *)(iVar1 + 0x998) & 0xfffffc00 | *(uint2 *)(param_2 + 0x88) & 0x3ff;
      *(uint4 *)(iVar1 + 0x99c) = *(uint2 *)(param_2 + 0x8a) & 0x1fff | (*(uint2 *)(param_2 + 0x8c) & 0x1fff) << 0x10;
      *(uint4 *)(iVar1 + 0x9a0) = *(uint4 *)(iVar1 + 0x9a0) & 0xfffffe00 | *(uint2 *)(param_2 + 0x8e) & 0x1ff;
      *(uint4 *)(iVar1 + 0x9a4) = *(uint2 *)(param_2 + 0x90) & 0x3ff | (*(uint2 *)(param_2 + 0x92) & 0x3ff) << 0x10;
      uVar2 = *(uint2 *)(param_2 + 0x98);
      *(uint4 *)(iVar1 + 0x9a8) = *(uint2 *)(param_2 + 0x94) & 0x7ff | (*(uint2 *)(param_2 + 0x96) & 0x7ff) << 0x10;
      *(uint4 *)(iVar1 + 0x9ac) = uVar2 & 0x7ff;
      *(uint4 *)(iVar1 + 0x9b0) = *(uint2 *)(param_2 + 0x9a) & 0x1ff | (*(uint2 *)(param_2 + 0x9c) & 0x1ff) << 0x10;
      *(uint4 *)(iVar1 + 0x9b4) = *(uint2 *)(param_2 + 0x9e) & 0x3fff | (*(uint2 *)(param_2 + 0xa0) & 0x3fff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da86d60 >> 3 & 1) != 0) &&
       (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
      (*pcVar10)(xRam000000011da86d70);
      return 0x2000001;
    }
  }
  return 0x2000001;
}
