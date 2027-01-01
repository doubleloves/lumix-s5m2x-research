
xunknown8 F_BB5D80(void)

{
  int4 iVar1;
  uint8 uVar2;
  xunknown8 xStack_48;
  xunknown8 xStack_40;
  xunknown1 axStack_38 [4];
  uint1 uStack_34;
  xunknown1 axStack_30 [16];
  uint8 uStack_20;
  int4 iStack_18;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  
  uVar2 = 0;
  xStack_48 = 0x200000001;
  xStack_40 = 0x800000004;
  do {
    iVar1 = func_0x00011d606380(uVar2 & 0xffffffff,axStack_38);
    if ((iVar1 == 0 & (uStack_34 ^ 1)) != 0) {
      *(xunknown8 *)(iRam000000011d5ebe70 + uVar2 * 8) = 0;
      uStack_20 = (uint8)*(uint4 *)(axStack_38 + uStack_20 * 4 + -0x10);
      iVar1 = func_0x00011ca368fc(uVar2 & 0xffffffff,axStack_30);
      if (iVar1 != 0) {
        return 9;
      }
      func_0x00011ca37454(uVar2 & 0xffffffff,xStack_14);
      iVar1 = func_0x00011d5ebd20(uVar2 & 0xffffffff,xStack_10);
      if (iVar1 != 0) {
        return 9;
      }
      if (iStack_18 == 0) {
        func_0x00011d5ebc20(uVar2 & 0xffffffff);
      }
    }
    uVar2 = uVar2 + 1;
    if (uVar2 == 0x1c0) {
      return 0;
    }
  } while( true );
}
