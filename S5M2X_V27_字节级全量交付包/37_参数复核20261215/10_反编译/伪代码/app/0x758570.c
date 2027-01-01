
xunknown8 F_758570(xunknown8 param_1,int8 *param_2,xunknown4 *param_3)

{
  uint8 uVar1;
  int8 iVar2;
  uint4 *puVar3;
  xunknown2 xVar4;
  int2 iVar5;
  uint2 uVar6;
  int4 iVar7;
  uint4 uVar8;
  xunknown4 xVar9;
  int8 iVar10;
  uint8 uVar11;
  int8 iVar12;
  uint8 uVar13;
  
  iVar10 = func_0x00011d18e2e0(param_1,0xffffffd8);
  if ((iVar10 != 0) && (iVar10 = func_0x00011d18e2e0(iVar10,0xffffffe1), iVar10 != 0)) {
    uVar11 = func_0x00011d18e220(iVar10,0x4d4d);
    iVar12 = 0;
    do {
      if (*(char *)(iVar10 + iVar12 + 2) != *(char *)(iVar12 + iRam000000011d18e7d0)) {
        return 0xffffffff;
      }
      iVar12 = iVar12 + 1;
    } while (iVar12 != 6);
    xVar4 = func_0x00011d18e220(iVar10 + 8,0x4d4d);
    iVar5 = func_0x00011d18e220(iVar10 + 10,xVar4);
    if (iVar5 == 0x2a) {
      iVar7 = func_0x00011d18e1a0(iVar10 + 0xc,xVar4);
      puVar3 = puRam000000011d18e7d8;
      uVar8 = iVar7 + 0xc;
      *puRam000000011d18e7d8 = uVar8;
      if (uVar8 < 0x10001) {
        iVar12 = iVar10 + -4;
        uVar8 = func_0x00011d18e220(iVar12 + (uint8)uVar8,xVar4);
        iVar7 = func_0x00011d18e1a0(iVar12 + (uint8)*puVar3 + (uint8)((uVar8 & 0xffff) * 0xc + 2),xVar4);
        if (iVar7 != 0) {
          iVar2 = iVar12 + (uint8)(iVar7 + 0xc);
          uVar6 = func_0x00011d18e220(iVar2,xVar4);
          uVar1 = iVar2 + 2;
          if ((uVar6 != 0) && (uVar11 = iVar10 + (uVar11 & 0xffff), uVar1 <= uVar11)) {
            iVar10 = (uint8)(uVar6 - 1) * 0xc;
            uVar13 = uVar1;
            do {
              iVar5 = func_0x00011d18e220(uVar13,xVar4);
              if (iVar5 == 0x202) {
                xVar9 = func_0x00011d18e1a0(uVar13 + 8,xVar4);
                *param_3 = xVar9;
              }
              if (uVar13 == uVar1 + iVar10) {
                uVar13 = uVar1;
                while( true ) {
                  iVar5 = func_0x00011d18e220(uVar13,xVar4);
                  if (iVar5 == 0x201) {
                    iVar7 = func_0x00011d18e1a0(uVar1 + (uVar13 - iVar2) + 6,xVar4);
                    iVar12 = iVar12 + (uint8)(iVar7 + 0xc);
                    iVar5 = func_0x00011d18e220(iVar12,0x4d4d);
                    if (iVar5 == -0x28) {
                      *param_2 = iVar12;
                      return 0;
                    }
                    return 0xffffffff;
                  }
                  if (iVar2 + iVar10 + 2 == uVar13) break;
                  uVar13 = uVar13 + 0xc;
                  if (uVar11 < uVar13) {
                    return 0xffffffff;
                  }
                }
                return 0xffffffff;
              }
              uVar13 = uVar13 + 0xc;
            } while (uVar13 <= uVar11);
          }
        }
      }
    }
  }
  return 0xffffffff;
}
