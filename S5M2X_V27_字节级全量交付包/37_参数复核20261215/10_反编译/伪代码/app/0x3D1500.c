
int4 F_3D1500(void)

{
  int4 iVar1;
  int4 iVar2;
  
  iVar1 = func_0x00011ce22640();
  if (iVar1 == 1) {
    iVar1 = *piRam000000011ce07560;
  }
  else {
    iVar1 = *piRam000000011ce07568;
  }
  iVar2 = 0;
  if (iVar1 == 0xe) {
    iVar2 = (int4)((uint4)*(uint2 *)(iRam000000011ce07570 + 0x1af78) * 0x1b) >> 4;
  }
  return iVar2;
}
