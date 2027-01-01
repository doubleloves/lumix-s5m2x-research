
void F_37AF10(xunknown8 param_1,int4 *param_2)

{
  int8 iVar1;
  uint1 uVar2;
  uint1 uVar3;
  uint1 uVar4;
  uint1 uVar5;
  uint2 uVar6;
  int2 iVar7;
  int4 iVar8;
  code *pcVar9;
  int4 iVar10;
  uint8 uVar11;
  uint8 uVar12;
  uint4 uVar13;
  uint1 *puVar14;
  int8 iVar15;
  int8 iVar16;
  int8 iVar17;
  xunknown8 xStack_f0;
  int8 iStack_e8;
  uint2 auStack_dc [2];
  xunknown4 xStack_d8;
  xunknown1 axStack_2a [10];
  xunknown1 axStack_20 [8];
  int2 iStack_18;
  
  func_0x00011ca370a4(auStack_dc,param_1,0xdc);
  iVar15 = iRam000000011cdb1200;
  xStack_f0 = 0;
  iStack_e8 = 0;
  uVar11 = (uint8)auStack_dc[0];
  if (auStack_dc[0] < 7) {
    iVar16 = (uint8)(uint4)auStack_dc[0] * 0xe2b8;
    if (*param_2 == 0) {
      iVar17 = iRam000000011cdb1200 + uVar11 * 0xe2b8;
      func_0x00011ca370a4(iVar17 + 8,*(xunknown8 *)(param_2 + 2),0xe2b0);
      func_0x00011cdafae0(axStack_2a,axStack_20,iVar15 + iVar16 + 8);
      iVar1 = iRam000000011cdb1208;
      uVar2 = *(uint1 *)(iRam000000011cdb1208 + 0x2f4f);
      if ((uVar2 >> 2 & 1) != 0) {
        if (*(int4 *)(iVar17 + 8) == *piRam000000011cdb1210) {
          func_0x00011cd1e0a0(iVar15 + iVar16 + 0xc);
          *(uint1 *)(iVar1 + 0x2f4f) = *(uint1 *)(iVar1 + 0x2f4f) & 0xfb;
        }
        else {
          uVar6 = *puRam000000011cdb1218;
          *puRam000000011cdb1218 = uVar6 + 1;
          if (0x3c < uVar6) {
            *(uint1 *)(iVar1 + 0x2f4f) = uVar2 & 0xfb;
          }
        }
      }
      iVar15 = iRam000000011cdb1220;
      uVar11 = (uint8)auStack_dc[0];
      *(char *)(iRam000000011cdb1220 + 0x1138) = (char)iStack_18;
      *(char *)(iVar15 + 0x1139) = (char)((uint2)iStack_18 >> 8);
      if (iStack_18 != 0) {
        puVar14 = (uint1 *)(uVar11 * 0xe2b8 + 0xaeb1 + iRam000000011cdb1200);
        iVar15 = 0;
        while( true ) {
          uVar2 = *puVar14;
          uVar3 = puVar14[1];
          uVar4 = puVar14[2];
          uVar5 = puVar14[3];
          if (uVar3 < (uint1)(uVar3 + uVar5)) {
            uVar13 = uVar4 - 1 & 0xff;
            iVar10 = uVar13 + (uint4)uVar3 * 0x29 + uVar2 + 1;
            do {
              iVar16 = iRam000000011cdb1200;
              if ((uint4)uVar2 < ((uint4)uVar2 + (uint4)uVar4 & 0xff)) {
                iVar8 = ~uVar13 + iVar10;
                do {
                  iVar1 = iVar16 + ((int8)(int4)(uint4)auStack_dc[0] * 0x715c + iVar15 * 0xc36 + (int8)iVar8 + 0x5758)
                                   * 2;
                  iVar7 = *(int2 *)(iVar1 + 0xc);
                  if (iVar7 != 0x7fff) {
                    *(int2 *)(iVar1 + 0xc) = iVar7 + iStack_18;
                  }
                  iVar8 = iVar8 + 1;
                } while (iVar10 != iVar8);
              }
              iVar10 = iVar10 + 0x29;
            } while (uVar13 + ((uint4)uVar3 + (uint4)(uint1)(uVar5 - 1)) * 0x29 + uVar2 + 0x2a != iVar10);
          }
          puVar14 = puVar14 + 0x186c;
          if ((int4)iVar15 != 0) break;
          iVar15 = 1;
        }
      }
      uVar12 = (uint8)(int4)(uint4)auStack_dc[0];
      iVar16 = uVar11 * 0xe2b8;
      *(xunknown4 *)(iRam000000011cdb1200 + uVar12 * 0xe2b8) = xStack_d8;
    }
    else {
      uVar12 = (uint8)(int4)(uint4)auStack_dc[0];
      *(int4 *)(iRam000000011cdb1200 + uVar12 * 0xe2b8) = *param_2 + 0x100;
    }
    xStack_f0 = CONCAT44(xStack_f0._4_4_,*param_2);
    iStack_e8 = iVar16 + iRam000000011cdb1200;
  }
  else {
    func_0x00011d3c1440(0,xRam000000011cdb1228,0x4b3);
    uVar12 = (uint8)auStack_dc[0];
    uVar11 = uVar12;
  }
  uVar13 = (uint4)uVar11;
  *pxRam000000011cdb1230 = (char)uVar11;
  pcVar9 = *(code **)(iRam000000011cdb1238 + uVar12 * 0x10 + 8);
  if (pcVar9 != (code *)0x0) {
    (*pcVar9)(*(xunknown8 *)(iRam000000011cdb1238 + uVar12 * 0x10),&xStack_f0);
    uVar13 = (uint4)auStack_dc[0];
  }
  func_0x00011ca370a4(*(int8 *)(param_2 + 2) + 0xc710,iRam000000011cdb1200 + (int8)(int4)uVar13 * 0xe2b8 + 0xc718,
                      0x186c);
  return;
}
