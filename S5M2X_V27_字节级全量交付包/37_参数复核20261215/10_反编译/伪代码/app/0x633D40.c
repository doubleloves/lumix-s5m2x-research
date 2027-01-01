
void F_633D40(void)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  int8 iVar6;
  char cVar7;
  char cVar8;
  uint1 uVar9;
  int8 iVar10;
  
  iVar10 = iRam000000011d069f68;
  cVar7 = *(char *)(iRam000000011d069f68 + 0xf5f);
  cVar1 = *(char *)(iRam000000011d069f68 + 0xebc);
  cVar2 = *(char *)(iRam000000011d069f68 + 0xe2c);
  cVar3 = *(char *)(iRam000000011d069f68 + 0xe2f);
  cVar4 = *(char *)(iRam000000011d069f68 + 0xe2d);
  cVar5 = *(char *)(iRam000000011d069f68 + 0x12b3);
  cVar8 = func_0x00011d0666d0();
  iVar6 = iRam000000011d069f68;
  if (cVar8 == '\0') {
    uVar9 = *(uint1 *)(iVar10 + 0xf5f) & 0xfe;
  }
  else {
    uVar9 = *(uint1 *)(iVar10 + 0xf5f) | 1;
  }
  *(uint1 *)(iRam000000011d069f68 + 0xf5f) = uVar9 & 0xfd;
  cVar8 = func_0x00011d066580();
  iVar10 = iRam000000011d069f68;
  if ((cVar8 == '\0') || (*(char *)(iVar6 + 0x6245) == '\x03')) {
    *(bool *)(iRam000000011d069f68 + 0xebc) = *(uint1 *)(iVar6 + 0xf5f) != 0;
    cVar8 = func_0x00011d066560();
    if (cVar8 != '\0') goto code_r0x00011d069e18;
code_r0x00011d069ddc:
    *(xunknown2 *)(iVar10 + 0xe2c) = 0;
    *(xunknown1 *)(iVar10 + 0xe2f) = 0;
    func_0x00011d069c60(0);
    *(xunknown1 *)(iRam000000011d069f78 + 0x643) = 0;
  }
  else {
    *(uint1 *)(iVar6 + 0xf5f) = *(uint1 *)(iVar6 + 0xf5f) | 2;
    iVar10 = iRam000000011d069f68;
    *(xunknown1 *)(iRam000000011d069f68 + 0xebc) = 1;
    cVar8 = func_0x00011d066560();
    if (cVar8 == '\0') goto code_r0x00011d069ddc;
code_r0x00011d069e18:
    *(xunknown1 *)(iVar10 + 0xe2c) = 1;
    if (((*(char *)(iVar10 + 0x6245) == '\x03') || (*(char *)(iRam000000011d069f70 + 6) != '\0')) ||
       (*(char *)(iVar10 + 0x1541) == '\x01')) {
      cVar8 = func_0x00011d0665c0();
      if ((cVar8 == '\0') && (cVar8 = func_0x00011d066640(), iVar10 = iRam000000011d069f68, cVar8 == '\0')) {
        *(xunknown1 *)(iRam000000011d069f68 + 0xe2f) = 0;
        *(xunknown1 *)(iVar10 + 0xe2d) = 0;
        func_0x00011d069c60(0);
      }
      else {
        cVar8 = func_0x00011d067530();
        if (cVar8 == '\x01') goto code_r0x00011d069ee0;
code_r0x00011d069e5c:
        iVar10 = iRam000000011d069f68;
        if (cVar8 == '\x02') {
          *(xunknown1 *)(iRam000000011d069f68 + 0xe2f) = 1;
          *(xunknown1 *)(iVar10 + 0xe2d) = 1;
        }
        else {
          *(xunknown1 *)(iRam000000011d069f68 + 0xe2d) = 0;
        }
      }
    }
    else {
      cVar8 = func_0x00011d067530();
      if (cVar8 != '\x01') goto code_r0x00011d069e5c;
code_r0x00011d069ee0:
      iVar10 = iRam000000011d069f68;
      *(xunknown1 *)(iRam000000011d069f68 + 0xe2f) = 0;
      *(xunknown1 *)(iVar10 + 0xe2d) = 1;
    }
  }
  cVar8 = func_0x00011d0675c0();
  iVar10 = iRam000000011d069f68;
  *(char *)(iRam000000011d069f68 + 0x12b3) = cVar8;
  if (((*(char *)(iVar10 + 0xf5f) == cVar7) && (*(char *)(iVar10 + 0xebc) == cVar1)) &&
     ((*(char *)(iVar10 + 0xe2c) == cVar2 &&
      (((*(char *)(iVar10 + 0xe2f) == cVar3 && (*(char *)(iVar10 + 0xe2d) == cVar4)) && (cVar5 == cVar8)))))) {
    return;
  }
  cVar7 = func_0x00011d06cad0(0);
  if ((cVar7 == '\0') && (cVar7 = func_0x00011d04cb50(), cVar7 == '\0')) {
code_r0x00011d035820:
    *pxRam000000011d035898 = 1;
    *pxRam000000011d0358a0 = 1;
  }
  else {
    cVar7 = func_0x00011cb8e9d0();
    if (cVar7 == '\0') {
      if ((*(char *)(iRam000000011d035890 + 0x121b) != '\x01') && (*(char *)(iRam000000011d035890 + 0x1260) != '\x01')
         ) goto code_r0x00011d035820;
    }
    cVar7 = func_0x00011d03f870();
    if (cVar7 == '\0') {
      *pxRam000000011d035790 = 0xff;
      *pxRam000000011d035798 = 0xff;
      return;
    }
  }
  return;
}
