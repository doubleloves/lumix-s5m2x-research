
void F_155C20(char param_1,char param_2,uint2 param_3)

{
  uint2 uVar1;
  char cVar2;
  
  uVar1 = *puRam000000011cb8bd30 & (param_3 ^ 0xffff);
  if (param_1 == '\x01') {
    uVar1 = *puRam000000011cb8bd30 | param_3;
  }
  *puRam000000011cb8bd30 = uVar1;
  if ((uVar1 & 0xf) == 0) {
    *(xunknown1 *)(iRam000000011cb8bd38 + 0x10739) = 0;
    func_0x00011cf9e6b0(7);
  }
  else {
    *(xunknown1 *)(iRam000000011cb8bd38 + 0x10739) = 1;
    func_0x00011cf9e670(0x10);
  }
  if (param_3 == 4) {
    if (param_2 == '\x01') {
      func_0x00011cd0de10(0xcf,10000);
    }
    else {
      func_0x00011cd0ddf0(0xcf);
    }
  }
  else if (param_3 == 0xf) {
    if (param_2 != '\x01') {
      func_0x00011cd0ddf0(0xcd);
      func_0x00011cd0ddf0(0xcf);
    }
  }
  else if (param_3 != 1) {
    if (param_2 == '\x01') {
      func_0x00011cd0de10(0xcd,(uint4)*(uint2 *)(iRam000000011cb8bd40 + 0x1e000) * 1000);
    }
    else {
      func_0x00011cd0ddf0(0xcd);
    }
  }
  cVar2 = func_0x00011d06cad0(0);
  if (((cVar2 == '\0') && (cVar2 = func_0x00011d04cb50(), cVar2 == '\0')) ||
     ((cVar2 = func_0x00011cb8e9d0(), cVar2 == '\0' &&
      ((*(char *)(iRam000000011d035890 + 0x121b) != '\x01' && (*(char *)(iRam000000011d035890 + 0x1260) != '\x01')))))
     ) {
    *pxRam000000011d035898 = 1;
    *pxRam000000011d0358a0 = 1;
  }
  else {
    cVar2 = func_0x00011d03f870();
    if (cVar2 == '\0') {
      *pxRam000000011d035790 = 0xff;
      *pxRam000000011d035798 = 0xff;
      return;
    }
  }
  return;
}
