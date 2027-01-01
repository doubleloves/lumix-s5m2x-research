
xunknown8 F_A3000(void)

{
  int8 *piVar1;
  int8 iVar2;
  
  iVar2 = func_0x00011ee9e840(0x3f800000,0,0,3,0,0,0xfff);
  *piRam000000011ee590d0 = iVar2;
  if (iVar2 != 0) {
    *pxRam000000011ee590d8 = 0;
    iVar2 = func_0x00011ee9e840(0x3f800000,0,0,3,0,0,0xfff);
    piVar1 = piRam000000011ee590e0;
    *piRam000000011ee590e0 = iVar2;
    if (iVar2 != 0) {
      iVar2 = func_0x00011ee9e840(0x3f800000,0,0,3,0,0,0xfff);
      *piRam000000011ee590e8 = iVar2;
      if (iVar2 != 0) {
        *piRam000000011ee590f0 = *piVar1;
        *piRam000000011ee590f8 = iVar2;
        return 0;
      }
    }
  }
  return 0xffffffff;
}
