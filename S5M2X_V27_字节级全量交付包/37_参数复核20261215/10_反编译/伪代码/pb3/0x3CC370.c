
void F_3CC370(int8 param_1,uint4 param_2)

{
  int8 iVar1;
  int8 *piVar2;
  uint4 uVar3;
  int8 iVar4;
  int8 iVar5;
  int8 iVar6;
  uint4 uVar7;
  int8 iVar8;
  int8 *piVar9;
  
  uVar7 = param_2;
  if (6 < param_2) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9b7728,0x11f9370f8,0xf1);
    uVar7 = 6;
  }
  iVar8 = param_1 + 0x180;
  piVar9 = (int8 *)(param_1 + 0x38);
  *(uint4 *)(param_1 + 8) = uVar7;
  *(int8 *)(param_1 + 0x10) = param_1 + 0x5c;
  *(int8 *)(param_1 + 0x18) = param_1 + 0x168;
  *(int8 *)(param_1 + 0x28) = param_1 + 0x78;
  do {
    *piVar9 = iVar8;
    if (param_2 != 0) {
      piVar2 = (int8 *)(iVar8 + 0xf8);
      iVar1 = param_1 + 0x17d0;
      iVar5 = param_1 + 0x1890;
      iVar4 = param_1 + 0x1968;
      uVar3 = 0;
      iVar6 = param_1 + 6000;
      do {
        *piVar2 = iVar6;
        uVar3 = uVar3 + 1;
        piVar2[3] = iVar1;
        *(int8 *)(iVar1 + 0x10) = iVar5;
        *(int8 *)(iVar1 + 0x18) = iVar4;
        iVar6 = iVar6 + 0x10;
        piVar2 = piVar2 + 0x27;
        iVar1 = iVar1 + 0x20;
        iVar5 = iVar5 + 0x24;
        iVar4 = iVar4 + 0xa8;
      } while (uVar3 < uVar7);
    }
    iVar8 = iVar8 + 0x750;
    piVar9 = piVar9 + 1;
  } while (iVar8 != param_1 + 6000);
  return;
}
