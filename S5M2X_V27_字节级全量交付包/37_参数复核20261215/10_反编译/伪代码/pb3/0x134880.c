
void F_134880(xunknown8 *param_1,int8 param_2)

{
  uint4 uVar1;
  char cVar2;
  xunknown4 xVar3;
  int4 iVar4;
  xunknown8 xVar5;
  uint4 uVar6;
  uint4 uVar7;
  int8 iVar8;
  xunknown8 xVar9;
  xunknown8 *pxVar10;
  uint4 *puVar11;
  int8 iVar12;
  int8 *piVar13;
  uint8 uVar14;
  uint4 *puVar15;
  uint8 uVar16;
  xunknown8 *pxVar17;
  xunknown1 axStack_320 [184];
  xunknown1 xStack_268;
  xunknown1 xStack_267;
  xunknown1 xStack_266;
  xunknown1 xStack_265;
  xunknown4 xStack_264;
  xunknown1 xStack_260;
  xunknown1 xStack_25f;
  xunknown1 xStack_25e;
  xunknown1 xStack_25d;
  xunknown1 xStack_25c;
  xunknown1 xStack_25b;
  xunknown2 xStack_25a;
  xunknown8 xStack_258;
  xunknown4 xStack_250;
  xunknown1 axStack_248 [24];
  xunknown8 axStack_230 [2];
  xunknown8 xStack_220;
  xunknown4 xStack_218;
  xunknown8 xStack_210;
  xunknown8 xStack_1f0;
  xunknown4 xStack_1e8;
  uint4 uStack_1e4;
  xunknown8 xStack_1c8;
  xunknown8 xStack_1c0;
  xunknown4 xStack_1b8;
  xunknown8 xStack_1b0;
  uint4 uStack_1a8;
  xunknown8 axStack_180 [5];
  xunknown2 axStack_152 [2];
  xunknown1 axStack_14e [2];
  xunknown8 axStack_14c [41];
  
  if (param_2 == 0) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f937ff8,0x33f);
    return;
  }
  func_0x00011f41611c(axStack_230,0,0xa8);
  func_0x00011f41611c(axStack_248,0,0x18);
  func_0x00011f41611c(axStack_180,0,0x180);
  func_0x00011f5497f0(param_1,axStack_248);
  func_0x00011f8b45e0(axStack_248,axStack_180);
  func_0x00011f548ec0(param_1,axStack_180);
  uVar7 = *(uint4 *)(param_2 + 8);
  if (*(uint4 *)((int8)param_1 + 0x704) < *(uint4 *)(param_2 + 8)) {
    uVar7 = *(uint4 *)((int8)param_1 + 0x704);
  }
  if (uVar7 == 0) {
    uStack_1e4 = 0;
  }
  else {
    pxVar10 = axStack_180;
    uVar16 = 0;
    do {
      iVar8 = uVar16 * 0x138;
      uVar14 = uVar16 & 0xffffffff;
      iVar12 = *(int8 *)(param_2 + 0x38) + iVar8;
      if (((uVar7 < 2 & *(uint1 *)((int8)param_1 + 0x54)) != 0) && (*(char *)(param_2 + 0xd) == '\0')) {
        cVar2 = func_0x00011f5617f0(*(xunknown4 *)(iVar12 + 0x3c));
        if (cVar2 == '\0') {
          iVar12 = *(int8 *)(param_2 + 0x38);
          *(uint8 *)(iVar12 + iVar8) = *(int8 *)(iVar12 + iVar8) + (uint8)*(uint4 *)(iVar12 + iVar8 + 8);
          iVar12 = *(int8 *)(param_2 + 0x38) + iVar8;
          *(uint8 *)(iVar12 + 0x10) = *(int8 *)(iVar12 + 0x10) + (uint8)*(uint4 *)(iVar12 + 0x18);
        }
        iVar12 = *(int8 *)(param_2 + 0x38) + iVar8;
        *(int4 *)(iVar12 + 8) = *(int4 *)(iVar12 + 8) * 2;
        iVar12 = *(int8 *)(param_2 + 0x38) + iVar8;
        *(int4 *)(iVar12 + 0x18) = *(int4 *)(iVar12 + 0x18) * 2;
        iVar12 = *(int8 *)(param_2 + 0x38) + iVar8;
      }
      func_0x00011f561670(axStack_320,pxVar10[4]);
      func_0x00011f41615c(iVar12 + 0x40,axStack_320,0xa4);
      xVar3 = func_0x00011f547a70(param_1,*(xunknown4 *)(param_1 + 0xe1));
      iVar12 = *(int8 *)(param_2 + 0x38);
      xVar5 = func_0x00011f547bf0(param_1,xVar3);
      *(xunknown8 *)(iVar12 + iVar8 + 0xe8) = xVar5;
      *(xunknown8 *)(*(int8 *)(param_2 + 0x38) + iVar8 + 0x100) = pxVar10[2];
      *(xunknown4 *)(*(int8 *)(param_2 + 0x38) + iVar8 + 0x108) = *(xunknown4 *)(pxVar10 + 3);
      *(xunknown8 *)(*(int8 *)(param_2 + 0x38) + iVar8 + 0xf0) = *pxVar10;
      *(xunknown8 *)(*(int8 *)(param_2 + 0x38) + iVar8 + 0x118) = 0;
      cVar2 = func_0x00011f547b30(param_1);
      if (cVar2 != '\0') {
        xVar9 = param_1[0xff];
        xVar3 = func_0x00011f547a70(param_1,*(xunknown4 *)(param_1 + 0xe1));
        xVar5 = func_0x00011f547bf0(param_1,xVar3);
        cVar2 = func_0x00011f547c60(param_1,xVar9,xVar5);
        if ((cVar2 == '\0') &&
           ((*(char *)((int8)param_1 + 0x54) == '\0' ||
            (cVar2 = func_0x00011f56eef0(*(xunknown4 *)(param_1 + 0xe1)), cVar2 != '\0')))) {
          iVar12 = uVar14 * 0x40;
          xVar5 = func_0x00011f5857b0(axStack_180[uVar14 * 8 + 5]);
          xStack_260 = (xunknown1)xVar5;
          xStack_25f = (xunknown1)((uint8)xVar5 >> 8);
          xStack_25e = (xunknown1)((uint8)xVar5 >> 0x10);
          xStack_25d = (xunknown1)((uint8)xVar5 >> 0x18);
          xStack_25c = (xunknown1)((uint8)xVar5 >> 0x20);
          xStack_25b = (xunknown1)((uint8)xVar5 >> 0x28);
          xVar5 = func_0x00011f585800((uint8)CONCAT14(axStack_14e[iVar12],
                                                      CONCAT22(*(xunknown2 *)(axStack_14e + iVar12 + -2),
                                                               *(xunknown2 *)(axStack_14e + iVar12 + -4))));
          xStack_268 = (xunknown1)xVar5;
          xStack_267 = (xunknown1)((uint8)xVar5 >> 8);
          xStack_266 = (xunknown1)((uint8)xVar5 >> 0x10);
          xStack_265 = (xunknown1)((uint8)xVar5 >> 0x18);
          xStack_264 = CONCAT31(xStack_264._1_3_,(char)((uint8)xVar5 >> 0x20));
          xVar5 = func_0x00011f585930(axStack_14c[uVar14 * 8]);
          func_0x00011f54a770(param_1,CONCAT26(xStack_25a,
                                               CONCAT15(xStack_25b,
                                                        CONCAT14(xStack_25c,
                                                                 CONCAT13(xStack_25d,
                                                                          CONCAT12(xStack_25e,
                                                                                   CONCAT11(xStack_25f,xStack_260)))))
                                              ),
                              CONCAT44(xStack_264,
                                       CONCAT13(xStack_265,CONCAT12(xStack_266,CONCAT11(xStack_267,xStack_268)))),
                              xVar5,*(xunknown4 *)(*(int8 *)(param_2 + 0x18) + uVar16 * 4));
        }
      }
      iVar4 = *(int4 *)(param_1 + 0xe1);
      if ((iVar4 == 0) || (*(int4 *)(param_1 + 0x105) != 0)) {
        func_0x00011f54a820(param_1);
        iVar4 = *(int4 *)(param_1 + 0xe1);
      }
      *(int4 *)(param_1 + 0xe1) = iVar4 + 1;
      uVar16 = uVar16 + 1;
      pxVar10 = pxVar10 + 8;
    } while ((uint4)uVar16 < uVar7);
    uStack_1e4 = uVar7;
    if (uVar7 == 1) {
      uStack_1e4 = 0;
    }
  }
  xVar3 = xRam000000011e7f1f14;
  xStack_1e8 = 1;
  xStack_1f0 = 0;
  xStack_210 = 0;
  xStack_218 = 0;
  xStack_220 = 0;
  xStack_1b8 = 0;
  xStack_1b0 = 0;
  xStack_1c0 = 0;
  xStack_1c8 = 0;
  func_0x00011f58b0e0(&xStack_258);
  xStack_258 = 0x11f9bce18;
  xStack_250 = xVar3;
  iVar4 = func_0x00011f58b560(xVar3);
  if (iVar4 != 0) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f937e00,0x1c);
  }
  if (*(int4 *)(param_1 + 0xe8) == 0) {
code_r0x00011f54ad20:
    xStack_258 = 0x11f9bce18;
    uVar6 = *(uint4 *)(param_1 + 0xdf);
    uVar7 = *(int4 *)((int8)param_1 + 0x6fc) + 1;
    uVar1 = 0;
    if (uVar6 != 0) {
      uVar1 = uVar7 / uVar6;
    }
    *(uint4 *)((int8)param_1 + 0x6fc) = uVar7 - uVar1 * uVar6;
    iVar4 = func_0x00011f58b570(xStack_250);
    if (iVar4 != 0) {
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f937ce8,0x24);
    }
    goto code_r0x00011f54ae34;
  }
  if (param_1[3] != 0) {
    pxVar10 = (xunknown8 *)(param_2 + 0x38);
    puVar15 = (uint4 *)(param_2 + 0x50);
    uVar6 = 0;
    puVar11 = puVar15;
    piVar13 = param_1 + 5;
    pxVar17 = pxVar10;
    do {
      func_0x00011f547960(param_1,param_1 + 10,*(xunknown8 *)(param_2 + 0x38),uVar6,uVar7,*pxVar17);
      uVar1 = uVar6 | *(int4 *)((int8)param_1 + 0x6fc) << 0x10;
      *puVar11 = uVar1;
      uVar6 = uVar6 + 1;
      func_0x00011f546f70(param_1,*pxVar17,uVar1,*(xunknown4 *)(param_1 + 0xe0));
      if (*(uint4 *)(param_1 + 0xe8) <= uVar6) {
        if (*(uint4 *)(param_1 + 0xe8) == 0) goto code_r0x00011f54ad20;
        if (param_1[3] == 0) goto code_r0x00011f54ae9c;
        pxVar17 = param_1;
        uVar7 = 0;
        goto code_r0x00011f54ac9c;
      }
      iVar12 = *piVar13;
      puVar11 = puVar11 + 1;
      piVar13 = piVar13 + 2;
      pxVar17 = pxVar17 + 1;
    } while (iVar12 != 0);
  }
  xVar5 = 0x38f;
  goto code_r0x00011f54ade4;
  while( true ) {
    piVar13 = pxVar17 + 5;
    pxVar17 = pxVar17 + 2;
    uVar7 = uVar7 + 1;
    if (*piVar13 == 0) break;
code_r0x00011f54ac9c:
    uStack_1a8 = *puVar15;
    axStack_230[0] = *pxVar10;
    puVar15 = puVar15 + 1;
    pxVar10 = pxVar10 + 1;
    func_0x00011f548ed0(param_1,axStack_230,uVar7,*(xunknown4 *)(param_1 + 0xe0));
    iVar4 = (*(code *)pxVar17[3])(1,1,pxVar17[2],axStack_230);
    if (iVar4 < 0) {
      func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9b78e0,0x11f937ff8,0x39c);
      uVar6 = *(uint4 *)(param_1 + 0xe8);
    }
    else {
      uVar6 = *(uint4 *)(param_1 + 0xe8);
    }
    if (uVar6 <= uVar7 + 1) goto code_r0x00011f54ad20;
  }
code_r0x00011f54ae9c:
  xVar5 = 0x397;
code_r0x00011f54ade4:
  func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f937ff8,xVar5);
  xStack_258 = 0x11f9bce18;
  iVar4 = func_0x00011f58b570(xStack_250);
  if (iVar4 != 0) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f937ce8,0x24);
  }
code_r0x00011f54ae34:
  func_0x00011f58b0d0(&xStack_258);
  return;
}
