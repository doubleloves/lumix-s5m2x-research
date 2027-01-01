
void F_3408B0(int8 param_1)

{
  int8 iVar1;
  uint4 uVar2;
  
  uVar2 = (uint4)(uint1)(*puRam000000011cd769e0 + 1);
  if (uVar2 < 7) {
    *puRam000000011cd769e0 = *puRam000000011cd769e0 + 1;
  }
  else {
    *puRam000000011cd769e0 = 0;
    uVar2 = 0;
  }
  *piRam000000011cd769e8 = *piRam000000011cd769e8 + 1;
  *pxRam000000011cd769f0 = 3;
  iVar1 = iRam000000011cd769f8 + (int8)(int4)uVar2 * 0x50;
  *(int2 *)(iRam000000011cd769f8 + (int8)(int4)uVar2 * 0x50) = (int2)uVar2;
  *(xunknown4 *)(iVar1 + 4) = *(xunknown4 *)(param_1 + 4);
  *(xunknown4 *)(iVar1 + 8) = *(xunknown4 *)(param_1 + 8);
  *(xunknown4 *)(iVar1 + 0xc) = *(xunknown4 *)(param_1 + 0xc);
  *(xunknown4 *)(iVar1 + 0x10) = *(xunknown4 *)(param_1 + 0x10);
  *(xunknown4 *)(iVar1 + 0x14) = *(xunknown4 *)(param_1 + 0x14);
  *(xunknown4 *)(iVar1 + 0x18) = *(xunknown4 *)(param_1 + 0x18);
  *(xunknown2 *)(iVar1 + 0x1c) = *(xunknown2 *)(param_1 + 0x1c);
  *(xunknown2 *)(iVar1 + 0x1e) = *(xunknown2 *)(param_1 + 0x1e);
  *(xunknown2 *)(iVar1 + 0x20) = *(xunknown2 *)(param_1 + 0x20);
  *(xunknown4 *)(iVar1 + 0x24) = *(xunknown4 *)(param_1 + 0x24);
  *(xunknown4 *)(iVar1 + 0x28) = *(xunknown4 *)(param_1 + 0x28);
  *(xunknown2 *)(iVar1 + 0x2c) = *(xunknown2 *)(param_1 + 0x2c);
  *(xunknown2 *)(iVar1 + 0x2e) = *(xunknown2 *)(param_1 + 0x2e);
  *(xunknown2 *)(iVar1 + 0x30) = *(xunknown2 *)(param_1 + 0x30);
  *(xunknown2 *)(iVar1 + 0x32) = *(xunknown2 *)(param_1 + 0x32);
  *(xunknown4 *)(iVar1 + 0x34) = *(xunknown4 *)(param_1 + 0x34);
  *(xunknown4 *)(iVar1 + 0x38) = *(xunknown4 *)(param_1 + 0x38);
  *(xunknown4 *)(iVar1 + 0x3c) = *(xunknown4 *)(param_1 + 0x3c);
  *(xunknown4 *)(iVar1 + 0x40) = *(xunknown4 *)(param_1 + 0x40);
  *(xunknown4 *)(iVar1 + 0x44) = *(xunknown4 *)(param_1 + 0x44);
  *(xunknown4 *)(iVar1 + 0x48) = *(xunknown4 *)(param_1 + 0x48);
  *(xunknown4 *)(iVar1 + 0x4c) = *(xunknown4 *)(param_1 + 0x4c);
  return;
}
