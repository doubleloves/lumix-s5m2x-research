
void F_9D5650(int2 param_1)

{
  int2 iVar1;
  int2 *piVar2;
  int8 iVar3;
  int2 *piVar4;
  int2 *extraout_x8;
  int8 iVar5;
  int8 extraout_x9;
  int8 iVar6;
  int8 extraout_x10;
  
  iVar5 = (int8)(int4)param_1 * 0x2d0;
  iVar6 = 0x11d40b000;
  piVar2 = (int2 *)(iVar5 + 0xe + iRam000000011d40b6e0);
  piVar4 = (int2 *)(iRam000000011d40b6e0 + 0x16 + iVar5);
  iVar3 = iRam000000011d40b6e0;
  do {
    iVar1 = *piVar2;
    if (iVar1 != -1) {
      iVar1 = func_0x00011d3fce30();
      piVar4 = extraout_x8;
      iVar5 = extraout_x9;
      iVar6 = extraout_x10;
    }
    piVar2[0x22] = iVar1;
    piVar2 = piVar2 + 1;
  } while (piVar2 != piVar4);
  piVar2 = (int2 *)(iVar5 + 0x16 + *(int8 *)(iVar6 + 0x6e0));
  piVar4 = (int2 *)(iVar3 + 0x22 + iVar5);
  do {
    iVar1 = *piVar2;
    if (iVar1 != -1) {
      iVar1 = func_0x00011d3fce30();
    }
    piVar2[0x22] = iVar1;
    piVar2 = piVar2 + 1;
  } while (piVar2 != piVar4);
  return;
}
