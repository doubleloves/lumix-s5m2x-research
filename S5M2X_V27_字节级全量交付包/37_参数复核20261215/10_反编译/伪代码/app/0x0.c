
void F_0(void)

{
  bool bVar1;
  uint4 uVar2;
  int4 iVar3;
  xunknown8 xVar4;
  uint4 uVar5;
  uint4 uVar6;
  uint4 uVar7;
  uint8 uVar8;
  uint4 in_w10;
  xunknown4 in_x10;
  uint8 uVar9;
  
  DataMemoryBarrier(2,3);
  uVar8 = clidr_el1;
  if (((uVar8 & 0x7000000) != 0) && (1 < ((uint4)uVar8 >> (uint8)(in_w10 + (in_w10 >> 1) & 0x1f) & 7))) {
    csselr_el1 = CONCAT44(in_x10,in_w10);
    InstructionSynchronizationBarrier();
    xVar4 = ccsidr_el1;
    uVar5 = (uint4)xVar4;
    uVar2 = (uVar5 & 7) + 4;
    uVar7 = uVar5 >> 3 & 0x3ff;
    uVar6 = (uint4)LZCOUNT(uVar7);
    uVar9 = (uint8)(uint4)(1 << (uint8)(uVar6 & 0x1f));
    uVar8 = (uint8)(uVar7 << (uint8)(uVar6 & 0x1f));
    do {
      iVar3 = 1 << (uint8)uVar2;
      uVar7 = (uVar5 >> 0xd & 0x7fff) << (uint8)uVar2;
      do {
        DC_CISW((uint8)(in_w10 | (uint4)uVar8 | uVar7));
        bVar1 = iVar3 <= (int4)uVar7;
        uVar7 = uVar7 - iVar3;
      } while (bVar1);
      bVar1 = (int8)uVar9 <= (int8)uVar8;
      uVar8 = uVar8 - uVar9;
    } while (bVar1);
  }
  DataSynchronizationBarrier(3,3,0);
  return;
}
