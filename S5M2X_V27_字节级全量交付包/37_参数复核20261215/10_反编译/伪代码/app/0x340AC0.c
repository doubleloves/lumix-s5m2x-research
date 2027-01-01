
xunknown4 F_340AC0(int8 param_1)

{
  if (*(uint4 *)(param_1 + 0x20) < 0x10) {
    return *(xunknown4 *)(iRam000000011cd76ae8 + (uint8)*(uint4 *)(param_1 + 0x20) * 4);
  }
  return 0;
}
