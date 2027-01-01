
xunknown8 F_10A6540(uint8 param_1,uint1 *param_2)

{
  int8 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint1 uVar4;
  uint1 uVar5;
  uint1 uVar6;
  uint1 uVar7;
  uint1 uVar8;
  uint1 uVar9;
  int8 iVar10;
  code *pcVar11;
  
  iVar10 = iRam000000011dadc708;
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dadc6e8 >> 3 & 1) != 0) &&
       (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
      (*pcVar11)(xRam000000011dadc6f0);
    }
  }
  else {
    param_1 = param_1 & 0xff;
    if ((uint4)param_1 < 2) {
      iVar1 = iRam000000011dadc700 + param_1 * 0x80000;
      uVar4 = *param_2;
      uVar2 = *(uint4 *)(iVar1 + 0x2000);
      uVar5 = param_2[1];
      uVar6 = param_2[2];
      uVar7 = param_2[3];
      uVar8 = param_2[4];
      uVar9 = param_2[5];
      uVar3 = *(uint4 *)(iRam000000011dadc708 + param_1 * 4);
      *(uint4 *)(iRam000000011dadc708 + param_1 * 4) =
           uVar3 & 0xfe000000 | uVar3 & 0xffffff | (param_2[6] & 1) << 0x18;
      uVar3 = *(uint4 *)(iVar10 + param_1 * 4);
      *(uint4 *)(iVar10 + param_1 * 4) = uVar3 & 0xfc000000 | uVar3 & 0x1ffffff | (param_2[7] & 1) << 0x19;
      *(uint4 *)(iVar1 + 0x2000) =
           uVar2 & 0xffff8000 |
           uVar2 & 0xc0 | uVar2 & 8 | uVar4 & 1 | (uVar5 & 1) << 1 | (uVar6 & 1) << 2 | (uVar7 & 3) << 4 |
           (uVar8 & 0xf) << 8 | (uVar9 & 7) << 0xc;
      *(uint4 *)(iVar1 + 0x2004) = *(uint2 *)(param_2 + 8) & 0x7fff | (*(uint2 *)(param_2 + 10) & 0x7fff) << 0x10;
      *(uint4 *)(iVar1 + 0x2008) = *(uint2 *)(param_2 + 0xc) & 0x3ff | (*(uint2 *)(param_2 + 0xe) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x200c) = param_2[0x10] & 0x7f | (param_2[0x11] & 0x7f) << 8;
      *(uint4 *)(iVar1 + 0x2010) = (uint4)param_2[0x12];
      *(uint4 *)(iVar1 + 0x2014) = *(uint2 *)(param_2 + 0x14) & 0x3fff | (*(uint2 *)(param_2 + 0x16) & 0x3fff) << 0x10
      ;
      *(uint4 *)(iVar1 + 0x2018) = *(uint2 *)(param_2 + 0x18) & 0x7fff | (*(uint2 *)(param_2 + 0x1a) & 0x7fff) << 0x10
      ;
      *(uint4 *)(iVar1 + 0x201c) = *(uint2 *)(param_2 + 0x1c) & 0x3fff | (uint4)param_2[0x1e] << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dadc6e8 >> 3 & 1) != 0) &&
       (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
      (*pcVar11)(xRam000000011dadc6f8);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
