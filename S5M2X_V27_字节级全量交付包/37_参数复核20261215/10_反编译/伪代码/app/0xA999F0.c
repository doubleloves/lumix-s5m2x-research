
xunknown8 F_A999F0(int2 param_1)

{
  int8 iVar1;
  int8 iVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint8 uVar5;
  code *pcVar6;
  xunknown8 xVar7;
  int8 iVar8;
  uint8 uVar9;
  xunknown8 xStack_138;
  xunknown1 axStack_130 [12];
  int4 iStack_124;
  int4 aiStack_120 [9];
  xunknown4 xStack_fc;
  int4 iStack_f8;
  xunknown1 axStack_d4 [212];
  
  xStack_138 = 0;
  uVar4 = *(uint4 *)(iRam000000011d4cfcd8 + (int8)param_1 * 0x2d0 + 8);
  uVar3 = uVar4 & 0xff;
  iVar8 = (int8)(int4)uVar3;
  func_0x00011ca37254(*(xunknown4 *)(iRam000000011d4cfce0 + iVar8 * 4),axStack_130);
  if (iStack_124 != 0xf) {
    return 0;
  }
  uVar5 = func_0x00011dac73e0(axStack_d4);
  uVar9 = uVar5 & 0xffffffff;
  if ((int4)uVar5 == 0) {
    uVar5 = func_0x00011dacda60(uVar3,&xStack_fc);
    iVar2 = iRam000000011d4cfd18;
    uVar9 = uVar5 & 0xffffffff;
    if ((int4)uVar5 == 0) {
      iVar1 = iRam000000011d4cfd18 + iVar8 * 0x8000;
      *(uint8 *)(iVar1 + 0x100010) = *(uint8 *)(iVar1 + 0x100010) | 0x11;
      iVar2 = iVar2 + (iVar8 + 0x40) * 0x8000;
      xStack_fc = 1;
      iStack_f8 = 1;
      *(uint4 *)(iVar2 + 8) = *(uint4 *)(iVar2 + 8) & 0xfffffffe;
      uVar5 = func_0x00011dab52f0(uVar3,aiStack_120);
      uVar9 = uVar5 & 0xffffffff;
      if ((int4)uVar5 == 0) {
        if ((iStack_f8 != 1) || (aiStack_120[0] != 0)) {
          return 0;
        }
        uVar4 = uVar4 & 0xff;
        *(uint4 *)(iVar1 + 0x200088) = *(uint4 *)(iVar1 + 0x200088) | 1;
        xStack_138 = 0x100000001;
        if ((uVar4 == 0) || (uVar5 = 2, uVar4 != 1)) {
          func_0x00011da82360(uVar5,&xStack_138);
        }
        else {
          func_0x00011da82360(1,&xStack_138);
        }
        uVar5 = func_0x00011dab6140(uVar3,0);
        uVar9 = uVar5 & 0xffffffff;
        if ((int4)uVar5 == 0) {
          uVar5 = func_0x00011dacdf20(uVar3,1,5);
          uVar9 = uVar5 & 0xffffffff;
          if ((int4)uVar5 == 0) {
            return 0;
          }
          if ((*puRam000000011d4cfce8 & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d4cfcf0 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar6 = (code *)func_0x00011ca368dc();
          if (pcVar6 == (code *)0x0) {
            return 2;
          }
          xVar7 = 0x1e64;
        }
        else {
          if ((*puRam000000011d4cfce8 & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d4cfcf0 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar6 = (code *)func_0x00011ca368dc();
          if (pcVar6 == (code *)0x0) {
            return 2;
          }
          xVar7 = 0x1e60;
        }
      }
      else {
        if ((*puRam000000011d4cfce8 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4cfcf0 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar6 = (code *)func_0x00011ca368dc();
        if (pcVar6 == (code *)0x0) {
          return 2;
        }
        xVar7 = 0x1e47;
      }
    }
    else {
      if ((*puRam000000011d4cfce8 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4cfcf0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar6 = (code *)func_0x00011ca368dc();
      if (pcVar6 == (code *)0x0) {
        return 2;
      }
      xVar7 = 0x1e30;
    }
  }
  else {
    if ((*puRam000000011d4cfce8 & 1) == 0) {
      return 2;
    }
    if ((*(uint2 *)*pxRam000000011d4cfcf0 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar6 = (code *)func_0x00011ca368dc();
    if (pcVar6 == (code *)0x0) {
      return 2;
    }
    xVar7 = 0x1de5;
  }
  (*pcVar6)(xRam000000011d4cfd10,xVar7,xRam000000011d4cfd08,xRam000000011d4cfd00,xVar7,xRam000000011d4cfcf8,uVar9);
  return 2;
}
