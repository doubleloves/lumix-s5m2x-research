
void F_AFFD60(void)

{
  uint4 uVar1;
  code *pcVar2;
  
  if (((*(uint2 *)*pxRam000000011d535e70 >> 3 & 1) != 0) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d535e78);
  }
  do {
    func_0x00011ca3688c(100);
    uVar1 = *(uint4 *)(iRam000000011d535e80 + 0x3fb000);
    while( true ) {
      if ((uVar1 >> 8 & 1) != 0) {
        if (((*(uint2 *)*pxRam000000011d535e70 >> 3 & 1) == 0) ||
           (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 == (code *)0x0)) {
          uVar1 = *(uint4 *)(iRam000000011d535e90 + 0x1018);
        }
        else {
          (*pcVar2)(xRam000000011d535e88);
          uVar1 = *(uint4 *)(iRam000000011d535e90 + 0x1018);
        }
        if ((uVar1 >> 0xd & 1) == 0) {
          *(xunknown4 *)(iRam000000011d535e90 + 0x1018) = 0x20002000;
        }
        else {
          *(xunknown4 *)(iRam000000011d535e90 + 0x1018) = 0x20000000;
        }
      }
      if ((((*(uint4 *)(iRam000000011d535e80 + 0x3fb000) >> 9 & 1) == 0) ||
          ((*(uint2 *)*pxRam000000011d535e70 >> 3 & 1) == 0)) ||
         (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 == (code *)0x0)) break;
      (*pcVar2)(xRam000000011d535e98);
      func_0x00011ca3688c(100);
      uVar1 = *(uint4 *)(iRam000000011d535e80 + 0x3fb000);
    }
  } while( true );
}
