
xunknown1 F_379430(void)

{
  char cVar1;
  xunknown8 unaff_x19;
  xunknown8 unaff_x30;
  xunknown1 axStack_90 [128];
  
  if (*(int4 *)(iRam000000011cdaf490 + 0x6f0) == 1) {
    cVar1 = func_0x00011cdc0000();
    if (((cVar1 != '\0') && (cVar1 = func_0x00011cdc0110(), cVar1 != '\0')) ||
       ((*(uint1 *)(iRam000000011cdaf490 + 0x706) & 0x22) == 0x22)) {
      func_0x00011d274c90(xRam000000011cd838a0,axStack_90 + 0x88);
      func_0x00011d3ae2c0(unaff_x30,axStack_90 + 0x83);
      return (char)((uint8)unaff_x19 >> 0x38);
    }
  }
  return 0;
}
