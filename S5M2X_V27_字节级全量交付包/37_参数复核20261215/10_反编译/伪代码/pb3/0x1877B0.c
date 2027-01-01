
xunknown8 F_1877B0(void)

{
  int4 iVar1;
  uint1 uVar2;
  char cVar3;
  uint4 uVar4;
  xunknown4 xVar5;
  xunknown8 xVar6;
  int8 unaff_x19;
  int8 unaff_x20;
  uint8 unaff_x23;
  xunknown8 unaff_x24;
  xunknown1 unaff_w25;
  
  *(xunknown4 *)(unaff_x20 + 0x38) = 4;
  if (*(int4 *)(unaff_x19 + 0x414) == 0xff) {
    xVar6 = 0x187;
    goto code_r0x00011f59d37c;
  }
  *(int4 *)(unaff_x20 + 0x3c) = *(int4 *)(unaff_x19 + 0x414);
  if (*(int4 *)(unaff_x19 + 0x410) == 0) {
    *(xunknown4 *)(unaff_x20 + 0x44) = 0x400;
  }
  else {
    if (*(int4 *)(unaff_x19 + 0x410) != 4) {
      xVar6 = 0x18e;
      goto code_r0x00011f59d37c;
    }
    *(xunknown4 *)(unaff_x20 + 0x44) = 0x800;
  }
  xVar5 = func_0x00011f560d10(*(xunknown4 *)(unaff_x19 + 0x418));
  *(xunknown4 *)(unaff_x20 + 0x40) = xVar5;
  xVar5 = func_0x00011f561180(*(xunknown4 *)(unaff_x19 + 0x418));
  *(xunknown4 *)(unaff_x20 + 0x48) = xVar5;
  xVar6 = func_0x00011f59d1d0();
  *(xunknown8 *)(unaff_x20 + 0x50) = xVar6;
  if (unaff_x23 < (uint8)*(uint4 *)(unaff_x20 + 0x48) * 0x32) {
    xVar6 = 0x199;
    goto code_r0x00011f59d37c;
  }
  *(xunknown8 *)(unaff_x20 + 0x58) = unaff_x24;
  *(int4 *)(unaff_x20 + 0x60) = (int4)unaff_x23;
  if (*(int4 *)(unaff_x19 + 0x42c) == 0) {
    *(xunknown4 *)(unaff_x20 + 0x6c) = 0;
  }
  else {
    if (*(int4 *)(unaff_x19 + 0x42c) != 1) {
      return 2;
    }
    *(xunknown4 *)(unaff_x20 + 0x6c) = 1;
  }
  iVar1 = *(int4 *)(unaff_x19 + 4);
  *(xunknown1 *)(unaff_x20 + 100) = unaff_w25;
  xVar5 = 0x20207471;
  if (1 < iVar1 - 0xcU && iVar1 != 0x11) {
    xVar5 = 0x3234706d;
  }
  *(xunknown4 *)(unaff_x20 + 0x65) = xVar5;
  iVar1 = *(int4 *)(unaff_x19 + 0x164);
  xVar5 = func_0x00011f56f9a0(*(xunknown4 *)(unaff_x19 + 4),iVar1,*(xunknown4 *)(unaff_x19 + 0x168),
                              *(xunknown1 *)(unaff_x19 + 0x24));
  *(xunknown4 *)(unaff_x20 + 0x70) = xVar5;
  xVar5 = func_0x00011f561400(*(xunknown4 *)(unaff_x19 + 0x400),*(xunknown1 *)(unaff_x19 + 0x423));
  *(xunknown4 *)(unaff_x20 + 0x74) = xVar5;
  if (iVar1 == 0x18) {
    xVar5 = func_0x00011f8b7130();
    *(xunknown4 *)(unaff_x20 + 0x7c) = xVar5;
  }
  cVar3 = func_0x00011f56ef70(*(xunknown4 *)(unaff_x19 + 4));
  if (cVar3 == '\0') {
    cVar3 = func_0x00011f56efb0(*(xunknown4 *)(unaff_x19 + 4));
    if (cVar3 == '\0') {
      uVar2 = *(uint1 *)(unaff_x19 + 0x2dc);
      goto code_r0x00011f59d4b4;
    }
code_r0x00011f59d7a4:
    *(xunknown4 *)(unaff_x20 + 0x78) = 1;
  }
  else {
    uVar2 = *(uint1 *)(unaff_x19 + 0x2f0);
code_r0x00011f59d4b4:
    uVar4 = (uint4)uVar2;
    if (uVar4 != 2) {
      if (uVar4 < 2) goto code_r0x00011f59d7a4;
      if ((uVar4 != 3) && (uVar4 != 4)) {
        xVar6 = 0x1da;
code_r0x00011f59d37c:
        func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f954270,xVar6);
        return 2;
      }
    }
    *(uint4 *)(unaff_x20 + 0x78) = uVar4;
  }
  *(xunknown4 *)(unaff_x20 + 0x80) = *(xunknown4 *)(unaff_x19 + 0x444);
  return 0;
}
