
void F_AB6AE0(void)

{
  xunknown4 *pxVar1;
  uint4 uStack_34;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  pxVar1 = pxRam000000011d4ecc10;
  func_0x00011ca36f14(*pxRam000000011d4ecc10,3,1,&uStack_34);
  func_0x00011ca375a4(*pxVar1,~uStack_34);
  if (uStack_34 == 1) {
    xStack_30 = *pxRam000000011d4ecc18;
    xStack_28 = pxRam000000011d4ecc18[1];
    if ((xStack_28 & 0x4e200000000) == 0) {
      xStack_28 = xStack_28 & 0xffffffff;
    }
    else {
      xStack_28 = CONCAT44(1,(xunknown4)xStack_28);
      if (*pcRam000000011d4ecc20 == '\0') {
        func_0x00011daad400();
      }
    }
    (*(code *)*pxRam000000011d4ecc28)(&xStack_30);
  }
  else {
    xStack_20 = *pxRam000000011d4ecc30;
    xStack_18 = pxRam000000011d4ecc30[1];
    xStack_10 = pxRam000000011d4ecc30[2];
    xStack_8._4_4_ = (uint4)((uint8)pxRam000000011d4ecc30[3] >> 0x20);
    if ((pxRam000000011d4ecc30[3] & 0x7ce0) == 0) {
      xStack_8 = (uint8)xStack_8._4_4_ << 0x20;
    }
    else {
      xStack_8 = CONCAT44(xStack_8._4_4_,1);
      if (*pcRam000000011d4ecc20 == '\0') {
        func_0x00011daad400();
      }
    }
    (*(code *)*pxRam000000011d4ecc38)(&xStack_20);
  }
  func_0x00011daaca10();
  if (*pcRam000000011d4ecc20 == '\0') {
    *(uint4 *)(iRam000000011d4ecc40 + 0x20b0) = *(uint4 *)(iRam000000011d4ecc40 + 0x20b0) | 0xc000000;
  }
  func_0x00011ca36de4();
  return;
}
