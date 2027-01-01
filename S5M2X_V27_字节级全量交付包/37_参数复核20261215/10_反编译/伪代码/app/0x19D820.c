
/* WARNING: Possible PIC construction at 0x00011cb5ec24: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011cb5ec4c: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011cb5ec28) */
/* WARNING: Removing unreachable block (ram,0x00011cb5ec50) */
/* WARNING: Removing unreachable block (ram,0x00011cb5ec30) */
/* WARNING: Removing unreachable block (ram,0x00011cb5ec58) */

void F_19D820(uint2 param_1)

{
  xunknown8 xVar1;
  int8 iVar2;
  bool bVar3;
  xunknown1 xVar4;
  char cVar5;
  int2 iVar6;
  int2 iVar7;
  xunknown2 xVar8;
  uint4 uVar9;
  uint2 *puVar10;
  char cVar11;
  uint4 uVar12;
  uint4 uVar13;
  int2 *piVar14;
  
  param_1 = param_1 & 0xff;
  *(xunknown8 *)(iRam000000011cbd3a00 + 8) = xRam000000011cbd3a08;
  iVar2 = iRam000000011cbd3a18;
  puVar10 = puRam000000011cbd3a10;
  cVar5 = '\x01';
  do {
    cVar11 = cVar5;
    if ((*puVar10 == 0xffff) || (*puVar10 == param_1)) break;
    cVar11 = cVar5 + '\x01';
    if ((char)puVar10[1] != '\x04') {
      cVar11 = cVar5;
    }
    puVar10 = puVar10 + 8;
    cVar5 = cVar11;
  } while (puVar10 != puRam000000011cbd3a10 + 0x7fff8);
  *(char *)(iRam000000011cbd3a18 + 0xe1a) = cVar11;
  xVar4 = func_0x00011ccd3980(puRam000000011cbd3a10);
  *(xunknown1 *)(iVar2 + 0xe19) = xVar4;
  func_0x00011cfaec40(*(xunknown1 *)(iVar2 + 0xdd0),param_1,iVar2 + 0xe0d,*(uint2 *)(iVar2 + 0xe24) - 1);
  xVar4 = func_0x00011cfab4f0(param_1,*(uint2 *)(iVar2 + 0xe24) - 1);
  *(xunknown1 *)(iVar2 + 0xe17) = xVar4;
  func_0x00011cfadc00();
  func_0x00011cb44ff0(*(xunknown1 *)(iVar2 + 0xdd0));
  func_0x00011cb45600(*(xunknown1 *)(iVar2 + 0xdd0),*(xunknown1 *)(iVar2 + 0xe0c),*(xunknown1 *)(iVar2 + 0xe17));
  func_0x00011cb5e490(*(xunknown1 *)(iVar2 + 0xe0c),*(xunknown1 *)(iVar2 + 0xe17));
  cVar5 = func_0x00011d0405b0();
  if (cVar5 == '\0') {
    func_0x00011cb4ff30();
    func_0x00011cb44920(1);
    iVar7 = F_1589B0();
    if (iVar7 == 0x1003) goto code_r0x00011cbd3970;
code_r0x00011cbd3928:
    iVar2 = iRam000000011cbd3a18;
    cVar5 = func_0x00011cfa8650(*(xunknown1 *)(iRam000000011cbd3a18 + 0xdd0));
    xVar1 = xRam000000011cbd3a08;
    if (cVar5 == '\0') {
      xVar4 = *(xunknown1 *)(iVar2 + 0x4bdc);
    }
    else {
      cVar5 = func_0x00011ccd34d0(xRam000000011cbd3a08,*(xunknown2 *)(iVar2 + 0x4bdc));
      if (cVar5 == '\0') {
        xVar8 = func_0x00011ccd3900(xVar1,*(xunknown2 *)(iVar2 + 0x4bdc),1,0);
        *pxRam000000011cbd3a20 = xVar8;
        *(xunknown2 *)(iVar2 + 0x4bdc) = xVar8;
      }
      else {
        xVar8 = *(xunknown2 *)(iVar2 + 0x4bdc);
      }
      xVar4 = func_0x00011cfa8730(xVar8);
      iVar2 = iRam000000011cbd3a18;
      *(xunknown1 *)(iRam000000011cbd3a18 + 0xe16) = xVar4;
      xVar4 = *(xunknown1 *)(iVar2 + 0x4bdc);
    }
  }
  else {
    func_0x00011cb50020();
    func_0x00011cb44960();
    iVar7 = F_1589B0();
    if (iVar7 != 0x1003) goto code_r0x00011cbd3928;
code_r0x00011cbd3970:
    *(xunknown2 *)(iRam000000011cbd3a18 + 0x4bdc) = 10;
    xVar4 = 10;
  }
  xVar1 = xRam000000011cbd3810;
  uVar9 = func_0x00011ccd3e00(xRam000000011cbd3810);
  uVar9 = uVar9 & 0xffff;
  uVar12 = uVar9 / 6;
  if (uVar9 % 6 != 0) {
    uVar12 = uVar9 / 6 + 1;
  }
  uVar9 = func_0x00011ccd3ea0(xVar1,xVar4);
  iVar2 = iRam000000011cbd3818;
  uVar9 = uVar9 & 0xffff;
  uVar13 = uVar9 / 6;
  if (uVar9 % 6 != 0) {
    uVar13 = uVar9 / 6 + 1;
  }
  if (uVar12 < 2) {
    bVar3 = false;
  }
  else {
    iVar7 = *(int2 *)(iRam000000011cbd3818 + 0x4bdc);
    if (uVar13 < uVar12) {
      func_0x00011ccd5be0(xVar1,iVar7,6,0);
      bVar3 = false;
      if (uVar13 < 2) goto code_r0x00011cb5ec00;
      iVar7 = *(int2 *)(iVar2 + 0x4bdc);
    }
    iVar6 = func_0x00011ccd5dd0(xRam000000011cbd3810,iVar7,6,0);
    bVar3 = iVar7 != iVar6;
  }
code_r0x00011cb5ec00:
  piVar14 = piRam000000011cb5ec70;
  if (bVar3) {
    xVar4 = 4;
  }
  else {
    xVar4 = 1;
  }
  func_0x00011d3c1440(piRam000000011cb5ec70 != (int2 *)0x0,xRam000000011ccd3a50,0x284);
  iVar7 = *piVar14;
  while( true ) {
    if (iVar7 == -1) {
      return;
    }
    if (iVar7 == 0x161a) break;
    piVar14 = piVar14 + 8;
    iVar7 = *piVar14;
  }
  if ((char)piVar14[1] == '\0') {
    return;
  }
  *(xunknown1 *)(piVar14 + 1) = xVar4;
  return;
}
