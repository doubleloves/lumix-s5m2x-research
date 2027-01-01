
xunknown8 F_38A4E0(int8 param_1)

{
  char cVar1;
  xunknown4 xVar2;
  int8 iStack_38;
  int8 iStack_30;
  xunknown4 xStack_28;
  xunknown4 xStack_20;
  xunknown1 xStack_1c;
  xunknown1 xStack_18;
  xunknown4 xStack_14;
  xunknown8 xStack_10;
  xunknown1 axStack_8 [8];
  
  if ((*(uint1 *)(iRam000000011cdc05f0 + 0xde4) & 1) == 0) {
    return 1;
  }
  if (((*(uint1 *)(iRam000000011cdc05f8 + 0x706) >> 2 & 1) == 0) || (*(int4 *)(iRam000000011cdc05f8 + 0x6f0) != 2)) {
    cVar1 = func_0x00011cdaf4a0();
    if (cVar1 == '\0') {
      return 1;
    }
  }
  else {
    cVar1 = '\0';
  }
  func_0x00011cdac8d0(5);
  iStack_30 = param_1 + 0x10;
  xStack_28 = 0x10001;
  iStack_38 = param_1;
  xVar2 = func_0x00011cee0a40(xRam000000011cdc0600,0,*(xunknown2 *)(iRam000000011cdc05f0 + 0xd58));
  *(char *)(iRam000000011cdc0608 + 100) = (char)xVar2;
  F_385CE0(*(xunknown8 *)(iRam000000011cdc0610 + 0xc0),xVar2,&iStack_38,iRam000000011cdc0610 + 0x84,
           iRam000000011cdc0610 + 0xa8);
  xStack_20 = 0;
  xStack_10 = func_0x00011cdb3a40(param_1,cVar1);
  xStack_1c = 0;
  xStack_18 = 1;
  xStack_14 = *(xunknown4 *)(param_1 + 0x20);
  func_0x00011cdbb9d0(axStack_8);
  func_0x00011cdaf800(&xStack_20);
  func_0x00011cdb1240();
  return 0;
}
