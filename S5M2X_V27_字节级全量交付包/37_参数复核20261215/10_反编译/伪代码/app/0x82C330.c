
void F_82C330(char *param_1,int8 param_2)

{
  xunknown4 xVar1;
  bool bVar2;
  char cVar3;
  int2 iVar4;
  uint4 uVar5;
  uint4 uVar6;
  int8 iVar7;
  xunknown2 *pxVar8;
  xunknown8 *pxVar9;
  xunknown8 *pxVar10;
  xunknown4 *pxVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint4 uVar14;
  float8 fVar15;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown2 xStack_8;
  xunknown1 axStack_6 [6];
  
  uVar13 = *(uint4 *)(param_1 + 0xa7c) & 0x7f;
  uVar5 = *(uint4 *)(param_1 + 0xa7c) >> 8 & 0x7f;
  xVar1 = *(xunknown4 *)(param_2 + -0x6754);
  if ((*(int4 *)(param_1 + 0xa74) == 6) || (*(int4 *)(param_1 + 0xa74) == 8)) {
    if (*param_1 != '\t') {
code_r0x00011d2623c4:
      iVar7 = 0;
      bVar2 = false;
      goto code_r0x00011d2623cc;
    }
    iVar7 = 0;
code_r0x00011d2625c8:
    iVar4 = func_0x00011d3d1a30();
  }
  else {
    if (*param_1 == '\x01') {
      iVar7 = func_0x00011cee1e00(xVar1);
    }
    else {
      iVar7 = func_0x00011cee1e60();
      func_0x00011d261840(iVar7 + 4);
    }
    if (*param_1 == '\t') goto code_r0x00011d2625c8;
    if (iVar7 == 0) goto code_r0x00011d2623c4;
    iVar4 = *(int2 *)(iVar7 + 0x1c);
  }
  bVar2 = iVar4 == 0x58c;
code_r0x00011d2623cc:
  func_0x00011d261320(*(xunknown4 *)(param_1 + 0xa90),0,0,uVar13,uVar5,param_2 + 0x128);
  func_0x00011d261500(*(xunknown4 *)(param_1 + 0xa90),param_1[0x28],bVar2,0,0,uVar13,uVar5,param_2 + 0x130,
                      param_2 + 0x131,param_2 + 0x128);
  cVar3 = func_0x00011d2618e0(iVar7);
  if (cVar3 == '\0') {
    *(xunknown4 *)(param_2 + 0x20) = 0;
    pxVar9 = &xStack_28;
    pxVar11 = (xunknown4 *)(param_2 + 0x34);
    do {
      *pxVar11 = 0x10000;
      pxVar10 = (xunknown8 *)((int8)pxVar9 + 2);
      *(xunknown2 *)pxVar9 = 0x2000;
      pxVar9 = pxVar10;
      pxVar11 = pxVar11 + 1;
    } while (pxVar10 != (xunknown8 *)axStack_6);
    *(xunknown2 *)(param_2 + 0x134) = 0;
    *(xunknown4 *)(param_2 + 0x2c) = 0x10000;
    *(xunknown4 *)(param_2 + 0xb0) = 0x10000;
    *(xunknown4 *)(param_2 + 0xb4) = 0x10000;
    *(xunknown4 *)(param_2 + 0x124) = 0x10000;
    *(xunknown4 *)(param_2 + 0x128) = 0x10000;
    *(xunknown4 *)(param_2 + 300) = 0x10000;
    *(xunknown4 *)(param_2 + 0x138) = 0x10000;
    *(xunknown4 *)(param_2 + 0x13c) = 0x10000;
    xStack_30 = 0;
  }
  else {
    *(xunknown4 *)(param_2 + 0x20) = 1;
    if (*param_1 == '\t') {
      func_0x00011d3d19c0(&xStack_30);
      func_0x00011d1e7480(&xStack_30,&xStack_28);
    }
    else if (*(int4 *)(param_1 + 0xa74) == 6) {
      func_0x00011d2616b0(*(xunknown8 *)(param_1 + 0xa98),&xStack_28,&xStack_30);
    }
    else {
      func_0x00011d261950(iVar7);
    }
    func_0x00011d2611e0(&xStack_28,&xStack_30,param_2);
  }
  iVar7 = iRam000000011d262610;
  *(xunknown8 *)(iRam000000011d262610 + 0x3c2) = xStack_28;
  *(xunknown8 *)(iVar7 + 0x3ca) = xStack_20;
  *(xunknown8 *)(iVar7 + 0x3d2) = xStack_18;
  *(xunknown8 *)(iVar7 + 0x3da) = xStack_10;
  *(xunknown2 *)(iVar7 + 0x3e2) = xStack_8;
  if (*(int4 *)(param_1 + 0xa74) == 0) {
    uVar13 = *(uint4 *)(param_1 + 0xa7c) & 0x7f;
    uVar14 = *(uint4 *)(param_1 + 0xa7c) >> 8 & 0x7f;
    uVar5 = 2000;
    if (bVar2 != false) {
      uVar5 = 0x530;
    }
    uVar6 = 3000;
    if (bVar2 != false) {
      uVar6 = 0x7c8;
    }
    pxVar8 = (xunknown2 *)func_0x00011cee1f80(xVar1);
    uVar12 = uVar6;
    if ((uVar13 != 0) && (uVar12 = 0, uVar13 != 0)) {
      uVar12 = uVar6 / uVar13;
    }
    uVar13 = uVar5;
    if ((uVar14 != 0) && (uVar13 = 0, uVar14 != 0)) {
      uVar13 = uVar5 / uVar14;
    }
    if (param_1[0x28] != '\0') {
      uVar12 = uVar12 * 2;
      uVar13 = uVar13 * 2;
    }
    func_0x00011cb1fef8((float8)(uVar13 * uVar13 + uVar12 * uVar12));
    fVar15 = (float8)func_0x00011cb1eeb0();
    *pxVar8 = (int2)(int4)fVar15;
    pxVar8[1] = (xunknown2)xStack_30;
    pxVar8[2] = xStack_30._2_2_;
    pxVar8[3] = xStack_30._4_2_;
    pxVar8[4] = xStack_30._6_2_;
    *(char *)(pxVar8 + 5) = cVar3;
  }
  *(char *)(param_2 + 0x11c) = *param_1;
  *(xunknown4 *)(param_2 + 0x120) = *(xunknown4 *)(param_1 + 0xa74);
  return;
}
