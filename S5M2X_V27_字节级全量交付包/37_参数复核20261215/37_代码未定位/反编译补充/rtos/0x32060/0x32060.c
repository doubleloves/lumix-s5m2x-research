
void F_32060(void)

{
  int4 iVar1;
  
  if (cRam0000000400080108 != '\0') {
    return;
  }
  if (0x7dffffff < (uint8)uRam0000000400080104 - 1) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  iVar1 = func_0x00010f9580e0(0x12d0e0000,0x11ca36000,(uint8)uRam0000000400080104,0x2380000);
  if (iVar1 < 1) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((uint8)uRam0000000400080100 == (int8)iVar1) {
    func_0x00010f9373d4();
    func_0x00010f937294();
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}
