
xunknown8 F_1094260(uint4 param_1,xunknown4 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (xunknown4 *)0x0) {
    if ((*(uint2 *)*pxRam000000011daca2d8 >> 3 & 1) != 0) {
      pcVar2 = (code *)func_0x00011ca368dc();
      if (pcVar2 != (code *)0x0) {
        (*pcVar2)(xRam000000011daca2e0);
      }
      return 0xe000001;
    }
  }
  else if ((param_1 < 4) && (iVar1 = (uint8)param_1 * 0x100 + 0x2c00 + iRam000000011daca2e8, iVar1 != 0)) {
    *(xunknown4 *)(iVar1 + 4) = *param_2;
    *(uint4 *)(iVar1 + 0x38) = (uint4)*(uint2 *)(param_2 + 1);
    *(xunknown4 *)(iVar1 + 0x3c) = param_2[2];
    *(xunknown4 *)(iVar1 + 0x40) = param_2[3];
    *(xunknown4 *)(iVar1 + 0x44) = param_2[4];
    *(uint4 *)(iVar1 + 0x48) = (uint4)*(uint2 *)(param_2 + 5);
    *(xunknown8 *)(iVar1 + 0x50) = *(xunknown8 *)(param_2 + 6);
    return 0;
  }
  return 0xe000001;
}
