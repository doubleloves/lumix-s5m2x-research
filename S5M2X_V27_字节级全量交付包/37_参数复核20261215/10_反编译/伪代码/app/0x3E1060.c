
void F_3E1060(char param_1)

{
  func_0x00011ce3f3c0(2,xRam000000011ce17108,param_1);
  if (param_1 == '\0') {
    F_3DFE80(0x980,0x10);
    F_3DFE80(0x988,0x11);
    F_3DFE80(0x990,0x12);
    F_3DFE80(0x998,0x13);
    *pcRam000000011ce17110 = '\0';
    return;
  }
  F_3DFE80(0x980,0x60);
  F_3DFE80(0x988,0x61);
  F_3DFE80(0x990,0x62);
  F_3DFE80(0x998,99);
  *pcRam000000011ce17110 = param_1;
  return;
}
