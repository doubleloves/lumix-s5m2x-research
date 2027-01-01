
xunknown8 F_107F4C0(uint4 param_1,xunknown4 *param_2)

{
  int8 iVar1;
  bool bVar2;
  int4 iVar3;
  code *pcVar4;
  uint4 uVar5;
  uint4 uVar6;
  
  if (param_2 == (xunknown4 *)0x0) {
    if ((*(uint2 *)*pxRam000000011dab55e8 >> 3 & 1) != 0) {
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 != (code *)0x0) {
        (*pcVar4)(xRam000000011dab55f0);
      }
      return 0xe000001;
    }
  }
  else if (param_1 < 3) {
    uVar5 = *(uint4 *)(iRam000000011dab55f8 + (uint8)param_1 * 0x8000 + 0x200020);
    bVar2 = (param_2[1] & 1) != 0;
    if (bVar2) {
      uVar5 = uVar5 | 1;
    }
    uVar6 = (uint4)bVar2;
    if ((param_2[2] & 1) != 0) {
      uVar6 = 1;
      uVar5 = uVar5 & 0xfffffffe;
    }
    if (((uint4)param_2[3] >> 4 & 1) != 0) {
      uVar6 = uVar6 | 0x10;
      uVar5 = uVar5 | 0x10;
    }
    if (((uint4)param_2[4] >> 4 & 1) != 0) {
      uVar6 = uVar6 | 0x10;
      uVar5 = uVar5 & 0xffffffef;
    }
    if (((uint4)param_2[5] >> 8 & 1) != 0) {
      uVar6 = uVar6 | 0x100;
      uVar5 = uVar5 | 0x100;
    }
    if (((uint4)param_2[6] >> 8 & 1) != 0) {
      uVar6 = uVar6 | 0x100;
      uVar5 = uVar5 & 0xfffffeff;
    }
    if (((uint4)param_2[7] >> 0xc & 1) != 0) {
      uVar6 = uVar6 | 0x1000;
      uVar5 = uVar5 | 0x1000;
    }
    if (((uint4)param_2[8] >> 0xc & 1) != 0) {
      uVar6 = uVar6 | 0x1000;
      uVar5 = uVar5 & 0xffffefff;
    }
    iVar1 = iRam000000011dab55f8 + (uint8)param_1 * 0x8000;
    iVar3 = param_2[0xc];
    *(xunknown4 *)(iVar1 + 0x20001c) = *param_2;
    *(uint4 *)(iVar1 + 0x200024) = uVar6;
    *(uint4 *)(iVar1 + 0x200020) = uVar5;
    *(uint4 *)(iVar1 + 0x200080) = (uint4)(iVar3 == 1);
    return 0;
  }
  return 0xe000001;
}
