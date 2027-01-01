
xunknown4 F_73D560(uint4 *param_1,char param_2)

{
  uint4 uVar1;
  xunknown1 *pxVar2;
  xunknown1 *pxVar3;
  int8 iVar4;
  int4 iVar5;
  uint4 uVar6;
  uint4 uVar7;
  xunknown8 xVar8;
  xunknown4 xVar9;
  xunknown2 *pxVar10;
  xunknown2 *pxVar11;
  uint4 uVar12;
  
  if (*param_1 == 0) {
code_r0x00011d173610:
    xVar9 = 2;
  }
  else {
    *(uint4 *)(iRam000000011d1737c8 + 0x10) = (uint4)(param_2 != '\0') << 2;
    iVar5 = func_0x00011da3bbc0(0);
    pxVar3 = pxRam000000011d1737c0;
    if (iVar5 == 3) {
      func_0x00011d3c1440(0,xRam000000011d1737d0,0x169);
      xVar9 = 3;
    }
    else {
      if (iVar5 == 5) {
        xVar8 = 0x16e;
      }
      else {
        xVar8 = 0x173;
        if (iVar5 == 0) {
          uVar12 = 0;
          pxVar10 = *(xunknown2 **)(param_1 + 2);
          if (*param_1 != 0) {
            do {
              *pxVar3 = 0x81;
              pxVar3[1] = *(xunknown1 *)((int8)pxVar10 + 1);
              pxVar3[2] = (char)*pxVar10;
              pxVar3[3] = (char)pxVar10[1];
              if (*param_1 - 1 == uVar12) {
                uVar6 = 4;
              }
              else {
                uVar6 = 4;
                pxVar11 = pxVar10;
                pxVar2 = pxVar3;
                uVar7 = uVar12;
                while( true ) {
                  uVar7 = uVar7 + 1;
                  pxVar2[4] = 0x81;
                  pxVar10 = pxVar11 + 2;
                  pxVar2[5] = (char)((uint2)*pxVar10 >> 8);
                  pxVar2[6] = (char)*pxVar10;
                  pxVar2[7] = (char)pxVar11[3];
                  uVar6 = uVar6 + 4;
                  uVar12 = *param_1 - 1;
                  if (uVar12 == uVar7) break;
                  pxVar11 = pxVar10;
                  pxVar2 = pxVar2 + 4;
                  if (uVar6 == 0x2000) goto code_r0x00011d173610;
                }
              }
              xVar8 = func_0x00011d1fe990(pxRam000000011d1737c0);
              iVar4 = iRam000000011d1737d8;
              *(xunknown8 *)(iRam000000011d1737d8 + 0x10) = xVar8;
              *(xunknown8 *)(iVar4 + 0x18) = 0;
              uVar7 = *(int4 *)(iRam000000011d1737c8 + 0xc) + 4U >> 3;
              uVar1 = 0;
              if (uVar7 != 0) {
                uVar1 = uVar6 / uVar7;
              }
              *(uint4 *)(iVar4 + 0x20) = uVar1;
              uVar6 = func_0x00011da3b370(0);
              if (uVar6 == 5) {
                xVar8 = 0x235;
code_r0x00011d17373c:
                func_0x00011d3c1440(0,xRam000000011d1737d0,xVar8);
                xVar9 = 3;
                goto code_r0x00011d1735d4;
              }
              if (5 < uVar6) {
                xVar8 = 0x23a;
                if ((uVar6 != 7) && (xVar8 = 0x23f, uVar6 != 0x10)) {
code_r0x00011d17377c:
                  xVar8 = 0x244;
                }
                goto code_r0x00011d17373c;
              }
              if (uVar6 != 0) {
                xVar8 = 0x230;
                if (uVar6 != 3) goto code_r0x00011d17377c;
                goto code_r0x00011d17373c;
              }
              uVar12 = uVar12 + 1;
            } while (uVar12 < *param_1);
          }
          return 0;
        }
      }
      func_0x00011d3c1440(0,xRam000000011d1737d0,xVar8);
      xVar9 = 3;
    }
  }
code_r0x00011d1735d4:
  func_0x00011ca36aec(*pxRam000000011d1737e0,1);
  return xVar9;
}
