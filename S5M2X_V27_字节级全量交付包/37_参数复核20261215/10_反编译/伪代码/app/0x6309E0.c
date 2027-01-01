
void F_6309E0(uint4 param_1,uint4 param_2,uint8 param_3)

{
  int4 iVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  int8 iVar7;
  uint4 *puVar8;
  int8 iVar9;
  char cVar10;
  char cVar11;
  uint1 uVar12;
  uint4 uVar13;
  uint4 uVar14;
  
  if ((param_1 >> 1 & 1) != 0) {
    *puRam000000011d066c90 = *puRam000000011d066c90 | param_2;
  }
  if ((param_1 & 1) != 0) {
    *puRam000000011d066c98 = *puRam000000011d066c98 | param_2;
  }
  if ((param_1 >> 2 & 1) != 0) {
    *puRam000000011d066ca0 = *puRam000000011d066ca0 | param_2;
  }
  uVar13 = func_0x00011d0662f0();
  cVar10 = func_0x00011cfe77d0();
  if (cVar10 == '\0') {
    return;
  }
  if ((*puRam000000011d066c90 >> 3 & 1) == 0) {
    *pxRam000000011d066cb0 = 0;
  }
  else if (*piRam000000011d066ca8 == 0) {
    *pxRam000000011d066cb0 = 1;
  }
  else {
    *pxRam000000011d066cb0 = 2;
  }
  func_0x00011cf94950();
  puVar8 = puRam000000011d066cb8;
  uVar13 = uVar13 | param_1 | *puRam000000011d066cb8;
  cVar10 = func_0x00011d0728b0();
  uVar14 = uVar13 & 0xfffffffa;
  if (cVar10 == '\0') {
    uVar14 = uVar13;
  }
  uVar13 = *puVar8;
  if (uVar13 != uVar14) {
    if (((uVar14 >> 1 & 1) != 0) && (*piRam000000011d066cc0 == 0)) {
      *piRam000000011d066cc0 = 1;
      *puRam000000011d066cc8 = *puRam000000011d066cc8 | 8;
    }
    uVar13 = uVar13 & 3;
    if ((uVar14 & 1) == 0) {
      if (((uVar13 == 0) && ((uVar14 & 3) == 3)) && (cVar10 = func_0x00011cfe78a0(), cVar10 != '\0'))
      goto code_r0x00011d066c50;
      func_0x00011d0ae4b0();
      *puRam000000011d066cb8 = uVar14;
    }
    else {
      if (*piRam000000011d066cd0 == 0) {
        *piRam000000011d066cd0 = 1;
        *pxRam000000011d066cd8 = 0;
        *puRam000000011d066cc8 = *puRam000000011d066cc8 | 4;
      }
      if (((uVar13 == 0) && ((uVar14 & 3) == 3)) && (cVar10 = func_0x00011cfe78a0(), cVar10 != '\0')) {
code_r0x00011d066c50:
        func_0x00011d069a50(1);
        *(xunknown1 *)(iRam000000011d066ce0 + 0x15a4) = 1;
        func_0x00011d0ae4b0();
        *puRam000000011d066cb8 = uVar14;
        if ((uVar14 & 1) == 0) goto code_r0x00011d066b8c;
      }
      else {
        func_0x00011d0ae4b0();
        *puRam000000011d066cb8 = uVar14;
      }
      *(xunknown1 *)(iRam000000011d066ce0 + 0x1380) = 1;
      uVar13 = uVar14 | 4;
      if ((param_3 & 1) == 0) {
        uVar13 = uVar14;
      }
      uVar14 = uVar13;
    }
code_r0x00011d066b8c:
    iVar1 = *piRam000000011d066ce8;
    func_0x00011d12d930(iVar1 << 0x18,3,uVar14,*pxRam000000011d066cf0);
    func_0x00011cb65590(iVar1,*pxRam000000011d066d00,*pxRam000000011d066cf8,0,3,uVar14,0,0xffffffff);
    func_0x00011d040e90();
  }
  iVar7 = iRam000000011d069f68;
  cVar10 = *(char *)(iRam000000011d069f68 + 0xf5f);
  cVar2 = *(char *)(iRam000000011d069f68 + 0xebc);
  cVar3 = *(char *)(iRam000000011d069f68 + 0xe2c);
  cVar4 = *(char *)(iRam000000011d069f68 + 0xe2f);
  cVar5 = *(char *)(iRam000000011d069f68 + 0xe2d);
  cVar6 = *(char *)(iRam000000011d069f68 + 0x12b3);
  cVar11 = func_0x00011d0666d0();
  iVar9 = iRam000000011d069f68;
  if (cVar11 == '\0') {
    uVar12 = *(uint1 *)(iVar7 + 0xf5f) & 0xfe;
  }
  else {
    uVar12 = *(uint1 *)(iVar7 + 0xf5f) | 1;
  }
  *(uint1 *)(iRam000000011d069f68 + 0xf5f) = uVar12 & 0xfd;
  cVar11 = func_0x00011d066580();
  iVar7 = iRam000000011d069f68;
  if ((cVar11 == '\0') || (*(char *)(iVar9 + 0x6245) == '\x03')) {
    *(bool *)(iRam000000011d069f68 + 0xebc) = *(uint1 *)(iVar9 + 0xf5f) != 0;
    cVar11 = func_0x00011d066560();
  }
  else {
    *(uint1 *)(iVar9 + 0xf5f) = *(uint1 *)(iVar9 + 0xf5f) | 2;
    iVar7 = iRam000000011d069f68;
    *(xunknown1 *)(iRam000000011d069f68 + 0xebc) = 1;
    cVar11 = func_0x00011d066560();
  }
  if (cVar11 == '\0') {
    *(xunknown2 *)(iVar7 + 0xe2c) = 0;
    *(xunknown1 *)(iVar7 + 0xe2f) = 0;
    func_0x00011d069c60(0);
    *(xunknown1 *)(iRam000000011d069f78 + 0x643) = 0;
  }
  else {
    *(xunknown1 *)(iVar7 + 0xe2c) = 1;
    if (((*(char *)(iVar7 + 0x6245) == '\x03') || (*(char *)(iRam000000011d069f70 + 6) != '\0')) ||
       (*(char *)(iVar7 + 0x1541) == '\x01')) {
      cVar11 = func_0x00011d0665c0();
      if ((cVar11 == '\0') && (cVar11 = func_0x00011d066640(), iVar7 = iRam000000011d069f68, cVar11 == '\0')) {
        *(xunknown1 *)(iRam000000011d069f68 + 0xe2f) = 0;
        *(xunknown1 *)(iVar7 + 0xe2d) = 0;
        func_0x00011d069c60(0);
        goto code_r0x00011d069e74;
      }
      cVar11 = func_0x00011d067530();
      iVar7 = iRam000000011d069f68;
    }
    else {
      cVar11 = func_0x00011d067530();
      iVar7 = iRam000000011d069f68;
    }
    iRam000000011d069f68 = iVar7;
    if (cVar11 == '\x01') {
      *(xunknown1 *)(iVar7 + 0xe2f) = 0;
      *(xunknown1 *)(iVar7 + 0xe2d) = 1;
    }
    else if (cVar11 == '\x02') {
      *(xunknown1 *)(iVar7 + 0xe2f) = 1;
      *(xunknown1 *)(iVar7 + 0xe2d) = 1;
    }
    else {
      *(xunknown1 *)(iVar7 + 0xe2d) = 0;
    }
  }
code_r0x00011d069e74:
  cVar11 = func_0x00011d0675c0();
  iVar7 = iRam000000011d069f68;
  *(char *)(iRam000000011d069f68 + 0x12b3) = cVar11;
  if (((*(char *)(iVar7 + 0xf5f) == cVar10) && (*(char *)(iVar7 + 0xebc) == cVar2)) &&
     ((*(char *)(iVar7 + 0xe2c) == cVar3 &&
      (((*(char *)(iVar7 + 0xe2f) == cVar4 && (*(char *)(iVar7 + 0xe2d) == cVar5)) && (cVar6 == cVar11)))))) {
    return;
  }
  cVar10 = func_0x00011d06cad0(0);
  if (((cVar10 == '\0') && (cVar10 = func_0x00011d04cb50(), cVar10 == '\0')) ||
     ((cVar10 = func_0x00011cb8e9d0(), cVar10 == '\0' &&
      ((*(char *)(iRam000000011d035890 + 0x121b) != '\x01' && (*(char *)(iRam000000011d035890 + 0x1260) != '\x01')))))
     ) {
    *pxRam000000011d035898 = 1;
    *pxRam000000011d0358a0 = 1;
  }
  else {
    cVar10 = func_0x00011d03f870();
    if (cVar10 == '\0') {
      *pxRam000000011d035790 = 0xff;
      *pxRam000000011d035798 = 0xff;
      return;
    }
  }
  return;
}
