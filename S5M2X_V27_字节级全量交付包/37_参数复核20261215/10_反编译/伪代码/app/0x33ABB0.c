
/* WARNING: Removing unreachable block (ram,0x00011cda88f0) */

void F_33ABB0(void)

{
  int8 iVar1;
  uint1 uVar2;
  int8 iVar3;
  int8 iVar4;
  bool bVar5;
  char cVar6;
  uint1 uVar7;
  xunknown8 *pxVar9;
  xunknown8 *pxVar8;
  int4 iVar10;
  
  iVar1 = iRam000000011cd70c20;
  *(uint1 *)(iRam000000011cd70c20 + 0xddc) = *(uint1 *)(iRam000000011cd70c20 + 0xddc) | 1;
  *(uint1 *)(iRam000000011cd70c28 + 0x6f8) = *(uint1 *)(iRam000000011cd70c28 + 0x6f8) | 2;
  *(xunknown4 *)(iVar1 + 0x143c) = 0xffffffff;
  *(xunknown4 *)(iVar1 + 0x1440) = 0xffff0400;
  *(xunknown4 *)(iVar1 + 0x1444) = 0x400ffff;
  iVar1 = iRam000000011cd70c30;
  *(xunknown1 *)(iRam000000011cd70c30 + 0xcbc) = 0xff;
  *(xunknown1 *)(iVar1 + 0xcbd) = 0xff;
  *(xunknown1 *)(iVar1 + 0xcbe) = 0xff;
  *(xunknown1 *)(iVar1 + 0xcbf) = 0xff;
  *(xunknown1 *)(iVar1 + 0xcb8) = 0xff;
  *(xunknown1 *)(iVar1 + 0xcb9) = 0xff;
  *(xunknown1 *)(iVar1 + 0xcba) = 0xff;
  *(xunknown1 *)(iVar1 + 0xcbb) = 0xff;
  cVar6 = func_0x00011d376300();
  iVar1 = iRam000000011cda8c28;
  if (cVar6 != '\x02') {
    iVar1 = iRam000000011cda8c28 + 0x250;
  }
  func_0x00011cda7ae0();
  iVar3 = iRam000000011cda8c30;
  if ((*(char *)(iRam000000011cda8c30 + 0xaa0) == '\b') && (*(int4 *)(iRam000000011cda8c38 + 0x6f0) == 1)) {
    iVar10 = 1;
    if (*(int4 *)(iRam000000011cda8c30 + 0x9ec) != 1) {
      cVar6 = func_0x00011d272180(xRam000000011cda8c40);
      if (cVar6 == '\0') goto code_r0x00011cda8a1c;
      iVar10 = *(int4 *)(iVar3 + 0x9ec);
    }
    *(xunknown2 *)(iRam000000011cda8c30 + 0xde8) = 1;
  }
  else {
code_r0x00011cda8a1c:
    iVar3 = iRam000000011cda8c30;
    if ((*(uint1 *)(iRam000000011cda8c30 + 0xddc) & 1) == 0) {
      cVar6 = func_0x00011cda7a80();
      iVar4 = iRam000000011cda8c30;
      if ((cVar6 == '\0') &&
         (((*(uint1 *)(*(int8 *)(iRam000000011cda8c38 + 0x7a0) + 1) & 1) != 0 ||
          ((*(char *)(iVar3 + 0xd56) == '\0' &&
           (((*(int4 *)(iRam000000011cda8c38 + 0x5c8) != 2 || (*(char *)(iVar3 + 0x470) == '\0')) ||
            (*(char *)(iRam000000011cda8c48 + 0x114) != '\x01')))))))) {
        if (((*(int2 *)(iRam000000011cda8c50 + 8) < 0) && (2 < *(uint1 *)(iRam000000011cda8c38 + 0x8a))) &&
           (*(int4 *)(iRam000000011cda8c38 + 0x6f0) == 1)) {
          *(xunknown2 *)(iRam000000011cda8c30 + 0xde8) = 5;
          iVar10 = *(int4 *)(iVar4 + 0x9ec);
        }
        else {
          *(xunknown2 *)(iRam000000011cda8c30 + 0xde8) = 0;
          iVar10 = *(int4 *)(iVar4 + 0x9ec);
        }
      }
      else {
        *(xunknown2 *)(iRam000000011cda8c30 + 0xde8) = 1;
        iVar10 = *(int4 *)(iVar4 + 0x9ec);
      }
    }
    else {
      *(xunknown2 *)(iRam000000011cda8c30 + 0xde8) = 2;
      iVar10 = *(int4 *)(iVar3 + 0x9ec);
    }
  }
  iVar3 = iRam000000011cda8c30;
  bVar5 = true;
  if ((1 < (uint1)(*(char *)(iRam000000011cda8c30 + 0xd68) - 5U)) &&
     (bVar5 = false, (uint1)(*pcRam000000011cda8c58 - 1U) < 2)) {
    bVar5 = *pcRam000000011cda8c60 == '\x01';
  }
  *(bool *)(iRam000000011cda8c30 + 0x1108) = bVar5;
  uVar2 = *(uint1 *)(iVar1 + 0xf0);
  uVar7 = uVar2;
  if ((((iVar10 == 0) && (*(char *)(iRam000000011cda8c48 + 0x115) != '\x01')) &&
      (uVar7 = *(uint1 *)(iRam000000011cda8c38 + 0x5d8), uVar2 < uVar7)) && (uVar7 = uVar2, uVar2 == 0)) {
    pxVar8 = (xunknown8 *)(iVar3 + 0xdea);
    do {
      pxVar9 = pxVar8 + 1;
      *pxVar8 = 0;
      iVar1 = iRam000000011cda8c30;
      pxVar8 = pxVar9;
    } while ((xunknown8 *)(iVar3 + 0xf22) != pxVar9);
    *(xunknown2 *)(iRam000000011cda8c30 + 0xf22) = 0;
    *(xunknown1 *)(iVar1 + 0xf24) = 0;
code_r0x00011cda89d0:
    *(xunknown1 *)(iRam000000011cda8c30 + 0xd60) = 1;
    return;
  }
  if (uVar7 == 0 || (uint1)(*(char *)(iRam000000011cda8c30 + 0x2e11) - 4U) < 3) goto code_r0x00011cda89d0;
  if (*(int4 *)(iRam000000011cda8c38 + 0x6f0) == 2) {
    cVar6 = func_0x00011cdc0720();
    if (cVar6 == '\0') {
      if (*(int4 *)(iRam000000011cda8c50 + 0xdc) == 5) goto code_r0x00011cda8acc;
      if (*(int4 *)(iRam000000011cda8c50 + 0xdc) == 4) goto code_r0x00011cda8bc4;
    }
  }
  else if ((*(int4 *)(iRam000000011cda8c50 + 0xdc) - 3U < 3) && (*(uint1 *)(iRam000000011cda8c38 + 0x8a) < 2)) {
    if (*(uint1 *)(iRam000000011cda8c38 + 0x8a) != 0) {
code_r0x00011cda8bc4:
      *(xunknown1 *)(iRam000000011cda8c30 + 0x1109) = 1;
      goto code_r0x00011cda8a78;
    }
code_r0x00011cda8acc:
    *(xunknown1 *)(iRam000000011cda8c30 + 0x1109) = 0;
    goto code_r0x00011cda8a78;
  }
  *(xunknown1 *)(iRam000000011cda8c30 + 0x1109) = 2;
code_r0x00011cda8a78:
  iVar3 = iRam000000011cda8c30;
  *(xunknown2 *)(iRam000000011cda8c30 + 0x1096) = *(xunknown2 *)(iVar1 + 0x108);
  *(xunknown2 *)(iVar3 + 0x1098) = *(xunknown2 *)(iVar1 + 0x10a);
  *(xunknown2 *)(iVar3 + 0x109a) = *(xunknown2 *)(iVar1 + 0x10c);
  *(xunknown2 *)(iVar3 + 0x109c) = *(xunknown2 *)(iVar1 + 0x10e);
  *(xunknown2 *)(iVar3 + 0x109e) = *(xunknown2 *)(iVar1 + 0x110);
  *(xunknown1 *)(iRam000000011cda8c30 + 0xd60) = 1;
  return;
}
