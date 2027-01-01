
void F_202A00(void)

{
  uint2 uVar1;
  int8 iVar2;
  char cVar3;
  
  iVar2 = iRam000000011cc38b28;
  uVar1 = *(uint2 *)(iRam000000011cc38b28 + 0x4bda);
  if (uVar1 == 4) {
    func_0x00011ccd80a0(xRam000000011cc38b30,2);
    func_0x00011cc386a0(0x70a3,*(uint1 *)(iVar2 + 0x632a) >> 3 & 1,xRam000000011cc38b38);
  }
  else if (uVar1 < 5) {
    if (uVar1 == 1) {
      func_0x00011ccd80a0(xRam000000011cc38b30,2);
      func_0x00011cc9e9e0(1);
    }
    else if (uVar1 == 2) {
      func_0x00011ccd7ff0(*(uint1 *)(iRam000000011cc38b28 + 0x632a) >> 2 & 1);
    }
  }
  else if (uVar1 == 7) {
    func_0x00011ccd7ff0(*(uint1 *)(iRam000000011cc38b28 + 0x632a) >> 6 & 1);
  }
  else if (uVar1 == 8) {
    func_0x00011ccd80a0(xRam000000011cc38b30,2);
    cVar3 = func_0x00011cdd4b70();
    if (cVar3 == '\0') {
      func_0x00011cc37940();
      *pxRam000000011cc38b40 = 2;
    }
    else {
      func_0x00011cc386a0(0x7092,0,xRam000000011cc38b48);
    }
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
