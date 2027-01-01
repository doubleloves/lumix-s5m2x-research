
xunknown8 F_107EFF0(uint4 param_1,xunknown4 param_2)

{
  uint4 uVar1;
  int8 iVar2;
  int8 iVar3;
  uint8 uVar4;
  uint8 uVar5;
  
  iVar2 = iRam000000011dab50b8;
  uVar5 = (uint8)param_1;
  *(xunknown4 *)(iRam000000011dab50b8 + (uVar5 + 0x40) * 0x8000) = param_2;
  iVar3 = (uVar5 * 0x80 + 0x202a) * 0x100;
  iVar2 = iVar3 + iVar2;
  uVar4 = 0;
  do {
    if (iVar2 != 0) {
      *(xunknown4 *)(iRam000000011dab50b8 + (uVar5 * 0x80 + uVar4) * 0x100 + 0x202a10) = param_2;
    }
    uVar1 = (int4)uVar4 + 1;
    uVar4 = (uint8)uVar1;
    iVar2 = iVar2 + 0x100;
  } while (uVar1 != 4);
  iVar2 = iVar3 + 0xc00 + iRam000000011dab50b8;
  uVar1 = 0;
  do {
    if ((param_1 == 0 || uVar1 != 4) && (iVar2 != 0)) {
      *(xunknown4 *)(iRam000000011dab50b8 + (uVar5 * 0x80 + (uint8)uVar1 + 0x2036) * 0x100 + 4) = 3;
    }
    uVar1 = uVar1 + 1;
    iVar2 = iVar2 + 0x100;
  } while (uVar1 != 7);
  return 0;
}
