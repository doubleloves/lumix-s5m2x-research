
xunknown8 F_3E4190(int4 param_1,xunknown8 *param_2)

{
  xunknown8 xVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 uVar5;
  xunknown4 *pxVar6;
  xunknown8 axStack_a8 [5];
  xunknown2 axStack_80 [2];
  xunknown2 xStack_7c;
  xunknown2 xStack_78;
  xunknown2 xStack_74;
  xunknown2 xStack_70;
  xunknown2 xStack_6c;
  xunknown2 xStack_68;
  xunknown2 xStack_64;
  xunknown2 xStack_60;
  xunknown2 xStack_5e;
  xunknown2 xStack_5c;
  xunknown2 xStack_58;
  xunknown2 xStack_54;
  xunknown2 xStack_50;
  xunknown2 xStack_4c;
  xunknown2 xStack_48;
  xunknown2 xStack_44;
  xunknown4 axStack_40 [16];
  
  axStack_a8[0] = 0;
  if (param_1 == 2) {
    uVar3 = 0;
    uVar2 = func_0x00011ca36bbc(param_2[1],axStack_a8,0x10);
  }
  else {
    if (param_1 < 3) {
      func_0x00011d12f490(xRam000000011ce1a490,*param_2);
      return 1;
    }
    uVar2 = func_0x00011ca36bbc(param_2[1],axStack_a8,0x10);
    uVar3 = func_0x00011ca36bbc(param_2[2],axStack_a8,0x10);
  }
  if ((uVar2 < 0xe201050) && (0xffffff < uVar2 || 0xffffff < uVar3)) {
    func_0x00011d12f490(xRam000000011ce1a498);
    return 1;
  }
  uVar2 = uVar2 & 0xfffffff0;
  pxVar6 = pxRam000000011ce1a4a0;
  if (uVar2 != 0xe201050) {
code_r0x00011ce1a228:
    do {
      if (uVar2 < 0x3000) {
        func_0x00011d17e460();
        uVar4 = func_0x00011d17eab0(uVar2,axStack_80,0x10);
        func_0x00011d17e4d0();
        if (uVar4 == 0) {
          func_0x00011d12f490(xStack_60,xStack_5e,xRam000000011ce1a4c8,uVar2,axStack_80[0],xStack_7c,xStack_78,
                              xStack_74,xStack_70,xStack_6c,xStack_68,xStack_64,xStack_60,xStack_5c,xStack_58,
                              xStack_54,xStack_50,xStack_4c,xStack_48,xStack_44);
          uVar2 = uVar2 + 0x10;
          if (uVar3 <= uVar2) goto code_r0x00011ce1a40c;
          goto code_r0x00011ce1a228;
        }
        func_0x00011d12f490(xStack_60,xStack_5e,xRam000000011ce1a4d0,uVar4 & 0xffff);
      }
      else {
        func_0x00011d17e460();
        uVar4 = func_0x00011d17eab0(uVar2,axStack_40,0x10);
        func_0x00011d17e4d0();
        xVar1 = xRam000000011ce1a4b8;
        if (uVar4 == 0) {
          uVar4 = uVar2 + 0x20;
          pxVar6 = axStack_40;
          uVar5 = uVar2;
          do {
            uVar2 = uVar5 + 0x10;
            func_0x00011d12f490(xVar1,uVar5,*pxVar6,pxVar6[1],pxVar6[2],pxVar6[3],pxVar6[4],pxVar6[5],pxVar6[6],
                                pxVar6[7]);
            pxVar6 = pxVar6 + 8;
            uVar5 = uVar2;
          } while (uVar4 != uVar2);
        }
        else {
          func_0x00011d12f490(xRam000000011ce1a4c0,uVar4 & 0xffff);
        }
      }
      if (uVar3 <= uVar2) goto code_r0x00011ce1a40c;
      pxVar6 = pxRam000000011ce1a4a0;
    } while (uVar2 != 0xe201050);
  }
  do {
    *pxVar6 = xRam000000000e201058;
    pxVar6[1] = xRam000000000e20105c;
    pxVar6[2] = xRam000000000e202058;
    pxVar6[3] = xRam000000000e20205c;
    pxVar6[4] = xRam000000000e203058;
    xVar1 = xRam000000011ce1a4a8;
    pxVar6[5] = xRam000000000e20305c;
    func_0x00011d12f490(xVar1);
  } while (0xe201050 < uVar3);
code_r0x00011ce1a40c:
  func_0x00011d12f2d0(xRam000000011ce1a4b0);
  return 0;
}
