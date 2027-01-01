
int8 F_BA5A0(int2 param_1)

{
  int8 iVar1;
  int8 iVar2;
  
  if (param_1 == 7) {
    return iRam000000011ee70860;
  }
  if (param_1 < 8) {
    if (param_1 == 3) {
      return iRam000000011ee70840;
    }
    if (3 < param_1) {
      if (param_1 == 5) {
        return iRam000000011ee70850;
      }
      iVar2 = iRam000000011ee70848;
      if (5 < param_1) {
        iVar2 = iRam000000011ee70858;
      }
      return iVar2;
    }
    if (param_1 == 1) {
      return iRam000000011ee70830;
    }
    if (param_1 == 2) {
      return iRam000000011ee70838;
    }
  }
  else {
    if (param_1 == 10) {
      return iRam000000011ee70878;
    }
    if (10 < param_1) {
      if (param_1 == 0xc) {
        iVar2 = iRam000000011ee70810;
        do {
          func_0x00011edb61dc(iVar2,0xeb,0xa0);
          func_0x00011edb61dc(iVar2 + 0xa0,0xeb,0x60);
          iVar2 = iVar2 + 0x100;
        } while (iVar2 != iRam000000011ee70898);
        iVar2 = iRam000000011ee70818;
        do {
          func_0x00011edb61dc(iVar2,0x80,0xa0);
          func_0x00011edb61dc(iVar2 + 0xa0,0x10,0x60);
          iVar1 = iRam000000011ee70888;
          iVar2 = iVar2 + 0x100;
        } while (iVar2 != iRam000000011ee708a0);
        *(int8 *)(iRam000000011ee70888 + 0x10) = iRam000000011ee70810;
        iVar2 = iRam000000011ee70818;
      }
      else {
        if (param_1 < 0xc) {
          return iRam000000011ee70880;
        }
        if (param_1 != 0xd) goto code_r0x00011ee707ac;
        iVar2 = iRam000000011ee70820;
        do {
          func_0x00011edb61dc(iVar2,0xeb,0xa0);
          func_0x00011edb61dc(iVar2 + 0xa0,0xeb,0x60);
          iVar2 = iVar2 + 0x100;
        } while (iVar2 != iRam000000011ee708a8);
        iVar2 = iRam000000011ee70828;
        do {
          func_0x00011edb61dc(iVar2,0x80,0xa0);
          func_0x00011edb61dc(iVar2 + 0xa0,0x10,0x60);
          iVar1 = iRam000000011ee70890;
          iVar2 = iVar2 + 0x100;
        } while (iVar2 != iRam000000011ee708b0);
        *(int8 *)(iRam000000011ee70890 + 0x10) = iRam000000011ee70820;
        iVar2 = iRam000000011ee70828;
      }
      *(int8 *)(iVar1 + 0x18) = iVar2;
      *(xunknown2 *)(iVar1 + 2) = 0xa0;
      *(xunknown2 *)(iVar1 + 4) = 0x78;
      *(xunknown2 *)(iVar1 + 8) = 0x100;
      return iVar1;
    }
    if (param_1 == 8) {
      return iRam000000011ee70868;
    }
    if (param_1 == 9) {
      return iRam000000011ee70870;
    }
  }
code_r0x00011ee707ac:
  func_0x00011d3c1440(0,xRam000000011ee708b8,0x29a);
  return 0;
}
