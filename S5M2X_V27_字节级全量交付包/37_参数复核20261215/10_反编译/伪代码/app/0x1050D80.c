
xunknown8 F_1050D80(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  int8 iVar2;
  uint4 uVar3;
  code *pcVar4;
  uint2 *puVar5;
  int8 iVar6;
  int4 iVar7;
  int8 iVar8;
  
  iVar6 = iRam000000011da86f80;
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da86f68 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011da86f70);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar8 = (int8)(int4)(param_1 & 0xff);
      iVar2 = iRam000000011da86f80 + iVar8 * 0x1000;
      iVar7 = 0;
      uVar3 = *(uint4 *)(iVar2 + 0xe00);
      *(uint4 *)(iVar2 + 0xe00) =
           uVar3 & 0xffffffc0 | uVar3 & 0xf | (*(uint1 *)((int8)param_2 + 1) & 1) << 4 | ((uint1)param_2[1] & 1) << 5;
      puVar5 = param_2;
      do {
        iVar2 = iVar8 * 0x400 + (int8)iVar7;
        *(uint4 *)(iVar6 + (iVar2 + 0x388) * 4) = puVar5[2] & 0x7ff | (puVar5[3] & 0x7ff) << 0x10;
        *(uint4 *)(iVar6 + (iVar2 + 0x3a0) * 4) = puVar5[0x12] & 0x7ff | (puVar5[0x13] & 0x7ff) << 0x10;
        *(uint4 *)(iVar6 + (iVar2 + 0x3c0) * 4) = puVar5[0x33] & 0x7ff | (puVar5[0x34] & 0x7ff) << 0x10;
        *(uint4 *)(iVar6 + (iVar2 + 0x3e0) * 4) = puVar5[0x54] & 0x7ff | (puVar5[0x55] & 0x7ff) << 0x10;
        iVar2 = iRam000000011da86f80;
        iVar7 = iVar7 + 1;
        puVar5 = puVar5 + 2;
      } while (iVar7 != 8);
      puVar5 = param_2 + 0x22;
      iVar6 = 8;
      do {
        iVar1 = iVar8 * 0x400 + (int8)(int4)iVar6;
        *(uint4 *)(iVar2 + (iVar1 + 0x3a0) * 4) = *puVar5 & 0x7ff | (puVar5[1] & 0x7ff) << 0x10;
        *(uint4 *)(iVar2 + (iVar1 + 0x3c0) * 4) = puVar5[0x21] & 0x7ff | (puVar5[0x22] & 0x7ff) << 0x10;
        *(uint4 *)(iVar2 + (iVar1 + 0x3e0) * 4) = puVar5[0x42] & 0x7ff | (puVar5[0x43] & 0x7ff) << 0x10;
        iVar6 = iVar6 + 1;
        puVar5 = puVar5 + 2;
      } while (iVar6 != 0x10);
      iVar2 = iVar2 + iVar8 * 0x1000;
      *(uint4 *)(iVar2 + 0xec0) = param_2[0x32] & 0x7ff | (param_2[0x32] & 0x7ff) << 0x10;
      *(uint4 *)(iVar2 + 0xf40) = param_2[0x53] & 0x7ff | (param_2[0x53] & 0x7ff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da86f68 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011da86f78);
      return 0x2000001;
    }
  }
  return 0x2000001;
}
