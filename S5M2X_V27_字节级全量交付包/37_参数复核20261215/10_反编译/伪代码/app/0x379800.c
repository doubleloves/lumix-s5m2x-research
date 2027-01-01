
void F_379800(xunknown4 *param_1)

{
  uint2 uVar1;
  int4 iVar2;
  int4 iVar3;
  xunknown8 xVar4;
  xunknown2 xVar5;
  int2 iVar6;
  uint2 uVar7;
  uint4 uVar8;
  xunknown4 xVar9;
  xunknown4 xVar10;
  uint4 uVar11;
  uint4 uVar12;
  int8 iVar13;
  int8 iVar14;
  int8 iVar15;
  int8 iVar16;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  iVar13 = func_0x00011d26c890(*(xunknown4 *)(*(int8 *)(param_1 + 4) + 0x6c));
  iVar14 = func_0x00011cdb1650();
  if (iVar14 == 0) {
    func_0x00011cdb1720();
    return;
  }
  *(xunknown4 *)(iVar14 + 0xc) = *param_1;
  *(xunknown4 *)(iVar14 + 4) = 1;
  *(xunknown4 *)(iVar14 + 200) = *(xunknown4 *)(*(int8 *)(param_1 + 4) + 0x6c);
  *(xunknown4 *)(iVar14 + 0xcc) = *(xunknown4 *)(*(int8 *)(param_1 + 4) + 0x70);
  *(xunknown1 *)(iVar14 + 0xd0) = *(xunknown1 *)(param_1 + 2);
  *(xunknown2 *)(iVar14 + 0xd2) = *(xunknown2 *)(param_1 + 6);
  *(xunknown2 *)(iVar14 + 0xd4) = *(xunknown2 *)((int8)param_1 + 0x1a);
  *(xunknown2 *)(iVar14 + 0xd6) = *(xunknown2 *)(param_1 + 7);
  *(xunknown1 *)(iVar14 + 0xd8) = *(xunknown1 *)(param_1 + 1);
  iVar16 = iRam000000011cdafab8;
  if (*(char *)(param_1 + 2) == '\0') {
    *(xunknown2 *)(iVar14 + 0xb0) = *(xunknown2 *)(iVar13 + 0x604);
    xVar5 = F_356AC0(*(xunknown2 *)(iVar13 + 0x604));
    *(xunknown2 *)(iVar14 + 0xb2) = xVar5;
    xVar5 = func_0x00011cd2d1a0(iRam000000011cdafac8,xRam000000011cdafac0);
    *(xunknown2 *)(iVar14 + 0xb4) = xVar5;
    uVar7 = *(uint2 *)(iVar14 + 0xb2);
    *(xunknown4 *)(iVar14 + 0xbc) = *(xunknown4 *)(iVar13 + 0x600);
  }
  else {
    *(xunknown2 *)(iVar14 + 0xb0) = *(xunknown2 *)(*(int8 *)(iRam000000011cdafab8 + 0x3070) + 0x28);
    uVar7 = F_356AC0(*(xunknown2 *)(*(int8 *)(iVar16 + 0x3070) + 0x28));
    *(uint2 *)(iVar14 + 0xb2) = uVar7;
    *(xunknown2 *)(iVar14 + 0xb4) = *(xunknown2 *)(*(int8 *)(iVar16 + 0x3070) + 0x2c);
    *(xunknown4 *)(iVar14 + 0xbc) = 0x7fffffff;
  }
  iVar13 = iRam000000011cdafac8;
  iVar6 = 0;
  if (*(char *)(iRam000000011cdafac8 + 0x2d6) != '\x02') {
    iVar2 = *(uint1 *)(iRam000000011cdafac8 + 0x2d7) - 0x15;
    if (*(uint1 *)(iRam000000011cdafac8 + 0x2d7) == 0) {
      iVar2 = 0;
    }
    if ((*(char *)(iRam000000011cdafac8 + 0x2d6) == '\x01') && (*(char *)(iRam000000011cdafac8 + 0x2d8) != '\0')) {
      uVar11 = func_0x00011d1e6760();
      uVar8 = func_0x00011d1e6770();
      uVar8 = uVar8 & 0xffff;
      uVar12 = func_0x00011d1e6780();
      iVar16 = 0;
      if (uVar8 != (uVar12 & 0xffff)) {
        iVar15 = (int8)((int2)(*(uint1 *)(iVar13 + 0x2d8) - 0x15) - iVar2) * (int8)(int4)((uVar11 & 0xffff) - uVar8);
        iVar3 = (uVar12 & 0xffff) - uVar8;
        iVar13 = (int8)iVar3;
        if (iVar15 < 0) {
          iVar16 = 0;
          if (iVar13 != 0) {
            iVar16 = (iVar15 - ((iVar13 + 1) / 2 + -1)) / iVar13;
          }
        }
        else {
          iVar16 = 0;
          if (iVar13 != 0) {
            iVar16 = (iVar15 + iVar3 / 2) / iVar13;
          }
        }
        iVar16 = (int2)iVar2 + iVar16;
      }
    }
    else {
      iVar16 = (int8)(int2)iVar2;
    }
    uVar1 = *(uint2 *)(iRam000000011cdafad0 + 24000);
    uVar8 = F_356AC0(*(xunknown2 *)(iRam000000011cdafab8 + 0x144a));
    iVar6 = 0;
    if ((uint8)uVar7 != 0) {
      iVar6 = (int2)(((int4)((uVar8 & 0xffff) * (uint4)uVar1) * iVar16) / (int8)(uint8)uVar7);
    }
    iVar6 = -iVar6;
  }
  *(int2 *)(iVar14 + 0xc4) = iVar6;
  *(xunknown2 *)(iVar14 + 0xb6) = 0;
  iVar13 = iRam000000011cdafab8;
  xVar10 = *(xunknown4 *)(iRam000000011cdafab8 + 0xb94);
  xVar9 = func_0x00011d1e6630();
  xVar10 = func_0x00011d1ce4b0(xVar10,xVar9);
  xVar4 = xRam000000011cdafab0;
  *(xunknown4 *)(iVar14 + 0xb8) = xVar10;
  *(bool *)(iVar14 + 0xc0) = *(char *)(iVar13 + 0xaa0) != '\b';
  xStack_10 = *(xunknown8 *)(param_1 + 4);
  xStack_8 = xRam000000011cdafaa8;
  if (*(char *)(param_1 + 2) == '\0') {
    xStack_8 = xVar4;
  }
  func_0x00011cdb16a0(iVar14,&xStack_10);
  return;
}
