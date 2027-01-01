
void F_202B50(void)

{
  uint2 uVar1;
  int8 iVar2;
  char cVar3;
  
  iVar2 = iRam000000011cc38bf8;
  uVar1 = *(uint2 *)(iRam000000011cc38bf8 + 0x4bda);
  if (uVar1 == 0x1df) {
    func_0x00011ccd7ff0(*(xunknown1 *)(iRam000000011cc38bf8 + 0x63b9));
  }
  else if (uVar1 < 0x1e0) {
    if (uVar1 == 0x1de) {
      func_0x00011ccd7ff0(*(xunknown1 *)(iRam000000011cc38bf8 + 0x63a6));
    }
  }
  else if (uVar1 == 0x1f5) {
    func_0x00011ccd7ff0(*(xunknown1 *)(iRam000000011cc38bf8 + 0x63a5));
  }
  else if (uVar1 == 0x1f9) {
    func_0x00011ccd80a0(xRam000000011cc38c00,2);
    func_0x00011cc386a0(0x5e,*(xunknown1 *)(iVar2 + 0x6998),xRam000000011cc38c08);
  }
  cVar3 = func_0x00011d06cad0(0);
  if (((cVar3 == '\0') && (cVar3 = func_0x00011d04cb50(), cVar3 == '\0')) ||
     ((cVar3 = func_0x00011cb8e9d0(), cVar3 == '\0' &&
      ((*(char *)(iRam000000011d035890 + 0x121b) != '\x01' && (*(char *)(iRam000000011d035890 + 0x1260) != '\x01')))))
     ) {
    *pxRam000000011d035898 = 1;
    *pxRam000000011d0358a0 = 1;
  }
  else {
    cVar3 = func_0x00011d03f870();
    if (cVar3 == '\0') {
      *pxRam000000011d035790 = 0xff;
      *pxRam000000011d035798 = 0xff;
      return;
    }
  }
  return;
}
