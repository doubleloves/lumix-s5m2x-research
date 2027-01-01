
xunknown8 F_10A8440(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  uint4 uStack_14;
  uint4 uStack_10;
  uint4 uStack_c;
  uint4 uStack_8;
  uint4 uStack_4;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dade600 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dade608);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dade618 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x2e00) = *(uint4 *)(iVar1 + 0x2e00) & 0xfffffffc | *param_2 & 3;
      uStack_14 = *(uint4 *)(param_2 + 2) & 0xfff0fff;
      uStack_10 = *(uint4 *)(param_2 + 6) & 0xfff0fff;
      uStack_c = *(uint4 *)(param_2 + 10) & 0xfff0fff;
      uStack_8 = *(uint4 *)(param_2 + 0xe) & 0xfff0fff;
      uStack_4 = (uint4)(*(uint2 *)(param_2 + 0x12) & 0xfff);
      *(uint4 *)(iVar1 + 0x2e20) = uStack_14;
      *(uint4 *)(iVar1 + 0x2e24) = uStack_10;
      *(uint4 *)(iVar1 + 0x2e28) = uStack_c;
      *(uint4 *)(iVar1 + 0x2e2c) = uStack_8;
      *(uint4 *)(iVar1 + 0x2e30) = uStack_4;
      *(uint4 *)(iVar1 + 0x2e40) = *(uint2 *)(param_2 + 0x14) & 0x3ff | (*(uint2 *)(param_2 + 0x16) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x2e44) = *(uint2 *)(param_2 + 0x18) & 0x3ff | (*(uint2 *)(param_2 + 0x1a) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x2e48) = *(uint2 *)(param_2 + 0x1c) & 0x3ff | (*(uint2 *)(param_2 + 0x1e) & 0x3ff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dade600 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dade610);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
