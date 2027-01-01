
int8 F_37DE40(int8 param_1)

{
  int8 iVar1;
  uint1 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 uVar5;
  uint4 uVar6;
  char *pcVar7;
  
  if (param_1 != 0) {
    uVar2 = *puRam000000011cdb3ec0;
    uVar5 = (uint4)uVar2;
    uVar3 = uVar2 - 0x10;
    uVar6 = (uint4)uVar2;
    if ((int4)uVar3 < (int4)(uint4)uVar2) {
      while( true ) {
        pcVar7 = (char *)(iRam000000011cdb3ec8 + (int8)(int4)uVar5 * 0x96b8);
        if (*(int4 *)(param_1 + 0x6c) == *(int4 *)(pcVar7 + 4)) {
          iVar1 = (int8)(int4)uVar5 * 0x96b8 + iRam000000011cdb3ec8;
          if (*pcVar7 == '\0') {
            iVar1 = 0;
          }
          return iVar1;
        }
        uVar4 = uVar6 - 1;
        if (uVar4 == uVar3) break;
        uVar5 = uVar6 + 0xf;
        if (-1 < (int4)uVar4) {
          uVar5 = uVar4;
        }
        uVar6 = uVar4;
      }
    }
  }
  return 0;
}
