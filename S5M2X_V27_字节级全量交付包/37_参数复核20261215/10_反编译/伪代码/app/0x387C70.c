
void F_387C70(xunknown1 param_1)

{
  xunknown8 *pxVar1;
  xunknown4 xVar2;
  char cVar3;
  xunknown8 *pxVar4;
  int8 iVar5;
  int8 iVar6;
  xunknown8 *pxVar7;
  xunknown8 *pxVar8;
  
  iVar6 = iRam000000011cdbdcf0;
  iVar5 = iRam000000011cdbdce8;
  *(xunknown1 *)(iRam000000011cdbdce8 + 0xd8) = 0;
  *(xunknown1 *)(iVar5 + 0xb5) = param_1;
  *(xunknown1 *)(iVar5 + 0x6c) = 0;
  *(xunknown1 *)(iVar5 + 0x6d) = 0;
  *(xunknown1 *)(iVar5 + 0x6e) = 0;
  *(xunknown1 *)(iVar5 + 0x7c) = 0;
  xVar2 = *(xunknown4 *)(iVar6 + 0x6ec);
  *(xunknown8 *)(iVar5 + 0x70) = 0xff800000030b1329;
  *(xunknown4 *)(iVar5 + 0x80) = 0;
  *(xunknown4 *)(iVar5 + 0x98) = 0;
  *(xunknown8 *)(iVar5 + 0xa0) = 0;
  *(xunknown4 *)(iVar5 + 0xd4) = xVar2;
  *(xunknown4 *)(iVar5 + 0xdc) = xVar2;
  *(xunknown4 *)(iVar5 + 0x78) = 6;
  func_0x00011cdb7cc0();
  func_0x00011cdba1b0();
  cVar3 = *(char *)(iVar5 + 0xb5);
  if (*(int4 *)(pxRam000000011cdb35b0 + 0x30b) != 9) {
    pxVar1 = pxRam000000011cdb35b0 + 0x184;
    pxVar8 = pxRam000000011cdb35b0;
    do {
      pxVar7 = pxVar8 + 2;
      pxVar8[1] = 0xff800000ff800000;
      *pxVar8 = 0xff800000ff800000;
      pxVar4 = pxRam000000011cdb35b0;
      pxVar8 = pxVar7;
    } while (pxVar1 != pxVar7);
    pxRam000000011cdb35b0[0x184] = 0xff800000ff800000;
    *(xunknown4 *)(pxVar4 + 0x185) = 0xff800000;
    *(xunknown4 *)(pxVar4 + 0x30b) = 9;
  }
  if (*(int4 *)((int8)pxRam000000011cdb35b0 + 0x185c) != 9) {
    pxVar1 = (xunknown8 *)((int8)pxRam000000011cdb35b0 + 0x184c);
    pxVar8 = (xunknown8 *)((int8)pxRam000000011cdb35b0 + 0xc2c);
    do {
      pxVar7 = pxVar8 + 2;
      pxVar8[1] = 0xff800000ff800000;
      *pxVar8 = 0xff800000ff800000;
      pxVar4 = pxRam000000011cdb35b0;
      pxVar8 = pxVar7;
    } while (pxVar7 != pxVar1);
    *(xunknown4 *)((int8)pxRam000000011cdb35b0 + 0x184c) = 0xff800000;
    *(xunknown4 *)(pxVar4 + 0x30a) = 0xff800000;
    *(xunknown4 *)((int8)pxVar4 + 0x1854) = 0xff800000;
    *(xunknown4 *)((int8)pxVar4 + 0x185c) = 9;
  }
  pxVar1 = pxRam000000011cdb35b0;
  *(xunknown4 *)(pxRam000000011cdb35b0 + 0x30c) = 0;
  *(uint4 *)((int8)pxVar1 + 0x1864) = (uint4)(cVar3 != '\0') << 0x10;
  *(xunknown2 *)(pxVar1 + 0x30d) = *(xunknown2 *)(iRam000000011cdb35b8 + 0x4a);
  return;
}
