
void F_992750(xunknown1 *param_1,int8 param_2,uint4 *param_3,int8 param_4,uint4 *param_5,uint4 *param_6,
             xunknown1 *param_7,xunknown4 *param_8)

{
  int4 iVar1;
  uint1 uVar2;
  uint2 uVar3;
  uint2 uVar4;
  uint2 uVar5;
  xunknown1 axVar6 [16];
  xunknown8 xVar7;
  bool bVar8;
  uint1 uVar9;
  xunknown1 xVar10;
  xunknown1 xVar11;
  char cVar12;
  char cVar13;
  xunknown1 xVar14;
  xunknown1 xVar15;
  uint2 uVar16;
  xunknown2 xVar17;
  int2 iVar18;
  int2 iVar19;
  xunknown4 xVar20;
  uint4 uVar21;
  uint4 uVar22;
  uint4 uVar23;
  int4 iVar24;
  uint4 uVar25;
  uint4 uVar26;
  int8 iVar27;
  xunknown2 *pxVar28;
  int8 iVar29;
  xunknown2 *pxVar31;
  xunknown2 *pxVar30;
  xunknown1 xVar32;
  xunknown2 *pxVar33;
  xunknown1 xVar34;
  uint4 uVar35;
  uint4 uVar36;
  int8 iVar37;
  int8 iVar38;
  xunknown1 xVar39;
  uint8 uVar40;
  xunknown1 xVar41;
  int4 iVar42;
  int4 iVar43;
  uint2 *puVar44;
  int4 iVar45;
  int8 iVar46;
  int2 *piVar47;
  int2 *piVar48;
  int8 iVar49;
  uint4 uStack_104;
  xunknown1 xStack_f8;
  xunknown1 xStack_f0;
  uint4 uStack_ec;
  xunknown1 *pxStack_e0;
  uint4 uStack_d8;
  bool bStack_cc;
  uint4 uStack_c8;
  uint4 uStack_a8;
  xunknown1 *pxStack_a0;
  xunknown2 xStack_56;
  xunknown2 xStack_54;
  xunknown2 xStack_52;
  xunknown1 axStack_50 [4];
  uint4 uStack_4c;
  xunknown4 xStack_44;
  xunknown4 xStack_40;
  xunknown1 axStack_30 [48];
  
  xVar7 = xRam000000011d3c9e78;
  F_98B440(param_7 != (xunknown1 *)0x0,xRam000000011d3c9e78,0xaa4);
  if (param_2 == 0) {
    if (param_5 == (uint4 *)0x0) {
      if (param_6 == (uint4 *)0x0) {
        F_98B440(param_3 != (uint4 *)0x0,xVar7,0xad8);
        uStack_104 = *param_3;
        iVar46 = *(int8 *)(param_3 + 2);
        *(xunknown4 *)(param_1 + 4) = 2;
        xVar11 = *(xunknown1 *)((int8)param_3 + 0x46b);
        func_0x00011d36fd20(param_3[0x116],axStack_50);
        uStack_c8 = param_3[0x11b];
        uStack_ec = param_3[0x137];
        uVar25 = param_3[0x134];
        bVar8 = uStack_c8 == 1;
        uVar16 = 0;
      }
      else {
        bVar8 = false;
        uStack_104 = *param_6;
        iVar46 = *(int8 *)(param_6 + 4);
        *(xunknown4 *)(param_1 + 4) = 0;
        func_0x00011d36fd20(param_6[2],axStack_50);
        uStack_ec = param_6[1];
        uVar16 = 0;
        xVar11 = 0;
        uStack_c8 = 0;
        uVar25 = param_6[6];
      }
    }
    else {
      bVar8 = false;
      uStack_104 = *param_5;
      iVar46 = *(int8 *)(param_5 + 4);
      *(xunknown4 *)(param_1 + 4) = 0;
      func_0x00011d36fd20(param_5[2],axStack_50);
      uStack_ec = param_5[1];
      xVar11 = 0;
      uStack_c8 = 0;
      uVar25 = param_5[6];
      uVar16 = (uint2)(uint1)param_5[0x10];
    }
    iVar49 = func_0x00011cee22f0(uStack_104);
    xStack_f0 = *(xunknown1 *)(iVar49 + 0x48);
    *param_1 = 1;
    iVar27 = func_0x00011cee1e00(uStack_104);
    pxStack_e0 = (xunknown1 *)func_0x00011cee1ec0(uStack_104);
    func_0x00011ce744a0(0,bVar8,iVar49,0,param_1 + 0xaa0);
    uStack_d8 = uStack_ec - 0xe;
    bStack_cc = uStack_ec == 8;
    cVar13 = '\0';
  }
  else {
    uVar16 = *(uint2 *)(param_2 + 10);
    xStack_f0 = *(xunknown1 *)(iRam000000011d3c9e80 + 0x3bd);
    iVar46 = *(int8 *)(param_2 + 0x318);
    *param_1 = 0;
    *(xunknown4 *)(param_1 + 4) = 1;
    uStack_104 = (uint4)uVar16;
    cVar13 = *(char *)(param_2 + 0x24);
    iVar27 = func_0x00011cee1e60(uStack_104);
    pxStack_e0 = (xunknown1 *)func_0x00011cee1f20(uVar16);
    xVar11 = *(xunknown1 *)(param_2 + 0xea0);
    func_0x00011ca370a4(axStack_50,param_2 + 0x178,0x50);
    uVar16 = (uint2)*(uint1 *)(param_2 + 0x24);
    if ((((uVar16 == 0) && (uVar16 = 1, *(char *)(*(int8 *)(param_2 + 0x318) + 0x10a) != '\x01')) &&
        (*(char *)(param_2 + 800) != '\r')) && (uVar16 = 0, *(char *)(param_2 + 0x13da) != '\0')) {
      uVar16 = *(uint2 *)(iRam000000011d3c9e88 + 0x380a) & 1;
    }
    xVar20 = func_0x00011d272180(axStack_30);
    iVar49 = 0;
    func_0x00011ce744a0(1,xVar20,0,0,param_1 + 0xaa0);
    uStack_ec = 0;
    uStack_d8 = 0xfffffff2;
    bStack_cc = false;
    uStack_c8 = 0;
    uVar25 = 0;
  }
  pxStack_a0 = param_1 + 0xaa0;
  uVar9 = func_0x00011cee5220(*param_7,xStack_f0);
  param_1[0xa8a] = cVar13;
  cVar12 = *(char *)(iVar46 + 0xbf);
  param_1[8] = cVar12;
  param_1[9] = (uint1)(cVar12 - 10U) < 2;
  xVar10 = func_0x00011ceeef20(iVar46);
  param_1[10] = xVar10;
  param_1[0xb] = *(xunknown1 *)(iVar46 + 0xbf);
  if (param_7[0xaec] == '\x16') {
    uVar26 = uVar9 - 2;
    if (uVar26 < 0x45) {
                    /* WARNING: Could not recover jumptable at 0x00011d3c94cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int8)*(int2 *)(iRam000000011d3c9e90 + (uint8)uVar26 * 2) * 4 + 0x11d3c94d0))();
      return;
    }
    uVar2 = *(uint1 *)(iVar46 + 0xbf);
    xVar10 = *(xunknown1 *)(iVar46 + 0xb6);
    xVar14 = *(xunknown1 *)(iVar46 + 0xb7);
    if (param_1[9] == '\0') {
      xVar15 = *(xunknown1 *)(iVar46 + 0xb9);
    }
    else {
      xVar14 = func_0x00011d3c6eb0(xVar14);
      xVar15 = func_0x00011d3c6eb0(*(xunknown1 *)(iVar46 + 0xb9));
    }
    if (uVar2 < 0x1f) {
      xVar39 = *(xunknown1 *)(iVar46 + 0xb8);
      if ((0x42022018UL >> ((uint8)uVar2 & 0x3f) & 1) != 0) {
        xVar41 = *(xunknown1 *)(iVar46 + 0xba);
        xVar32 = 10;
        xVar34 = 10;
        goto code_r0x00011d3c88e8;
      }
      xVar34 = xVar39;
    }
    else {
      xVar34 = *(xunknown1 *)(iVar46 + 0xb8);
    }
    xVar32 = *(xunknown1 *)(iVar46 + 0xbb);
    xVar41 = 0;
    xVar39 = 10;
  }
  else {
    xVar32 = 10;
    xVar41 = 0;
    xVar15 = 10;
    xVar39 = 10;
    xVar34 = 10;
    if (param_7[0xaec] == '\x05') {
      xVar14 = 8;
      xVar10 = 10;
    }
    else {
      xVar14 = 10;
      xVar10 = 10;
    }
  }
code_r0x00011d3c88e8:
  param_1[0xc] = xVar10;
  param_1[0xd] = xVar14;
  param_1[0xe] = xVar34;
  param_1[0xf] = xVar39;
  param_1[0x10] = xVar15;
  param_1[0x11] = xVar41;
  param_1[0x12] = xVar32;
  param_1[0x13] = *(xunknown1 *)(iVar46 + 0x137);
  param_1[0x14] = *(xunknown1 *)(iVar46 + 0xc9);
  param_1[0x15] = *(xunknown1 *)(iVar46 + 0x100);
  param_1[0x16] = *(xunknown1 *)(iVar46 + 0x177);
  param_1[0x17] = *(xunknown1 *)(iVar46 + 0x1f5);
  if (param_2 == 0) {
    *(xunknown2 *)(param_1 + 0x18) = *(xunknown2 *)(iVar49 + 0x56);
    *(xunknown2 *)(param_1 + 0x1a) = *(xunknown2 *)(iVar49 + 0x58);
    *(xunknown2 *)(param_1 + 0x1c) = *(xunknown2 *)(iVar49 + 0x5a);
    param_1[0x1e] = *(xunknown1 *)(iVar46 + 0x176);
    param_1[0x1f] = *(xunknown1 *)(iVar46 + 0x2be);
    param_1[0xa88] = *(xunknown1 *)(iVar46 + 0x10a);
    param_1[0xa89] = *(xunknown1 *)(iVar46 + 0x111);
    xVar10 = func_0x00011cd2e850(iVar46,param_7,cVar13);
    param_1[0x20] = xVar10;
    if (uStack_c8 == 1) {
      param_1[0x28] = 0;
      param_1[0x29] = 1;
    }
    else if ((uStack_c8 == 0) || (4 < uStack_c8)) {
      param_1[0x28] = 0;
      param_1[0x29] = 0;
    }
    else {
      param_1[0x28] = 1;
      param_1[0x29] = 0;
    }
  }
  else {
    pxVar28 = (xunknown2 *)func_0x00011ceecb00();
    *(xunknown2 *)(param_1 + 0x18) = *pxVar28;
    *(xunknown2 *)(param_1 + 0x1a) = pxVar28[1];
    *(xunknown2 *)(param_1 + 0x1c) = pxVar28[2];
    param_1[0x1e] = *(xunknown1 *)(iVar46 + 0x176);
    param_1[0x1f] = *(xunknown1 *)(iVar46 + 0x2be);
    param_1[0xa88] = *(xunknown1 *)(iVar46 + 0x10a);
    param_1[0xa89] = *(xunknown1 *)(iVar46 + 0x111);
    param_1[0x20] = 0;
    param_1[0x28] = 0;
    param_1[0x29] = 0;
  }
  if (uStack_d8 < 4) {
    xVar20 = 2;
    if (*(char *)(iVar46 + 0x261) != '\x01') {
      xVar20 = 1;
    }
    *(xunknown4 *)(param_1 + 0x24) = xVar20;
  }
  else {
    *(xunknown4 *)(param_1 + 0x24) = 0;
  }
  param_1[0x2a] = *param_7;
  param_1[0x2b] = uVar9;
  param_1[0x2c] = param_7[0xaec];
  param_1[0x1ce] = (char)*(xunknown4 *)(param_7 + 0xae8);
  iVar38 = iRam000000011d3c9e80;
  if (param_2 == 0) {
    if (param_5 == (uint4 *)0x0) {
      if (param_6 == (uint4 *)0x0) {
        *(int2 *)(param_1 + 0x1d0) = (int2)param_3[0x121];
        *(int2 *)(param_1 + 0x1d2) = (int2)param_3[0x122];
      }
      else {
        *(xunknown4 *)(param_1 + 0x1d0) = 0xfa01770;
      }
    }
    else {
      *(xunknown4 *)(param_1 + 0x1d0) = 0x7d00bb8;
    }
    *(xunknown2 *)(param_1 + 0x1d4) = *(xunknown2 *)(iVar27 + 0xc);
    *(xunknown2 *)(param_1 + 0x1d6) = *(xunknown2 *)(iVar27 + 0xe);
    cVar12 = *(char *)(iVar27 + 0x22);
    param_1[0x1d8] = cVar12;
    xVar10 = 0;
    if (cVar12 != '\0') {
      xVar10 = func_0x00011d3c7520(uVar9,xVar11);
    }
    param_1[0x1d9] = xVar10;
  }
  else {
    *(xunknown2 *)(param_1 + 0x1d0) = *(xunknown2 *)(iRam000000011d3c9e80 + 0x248);
    *(xunknown2 *)(param_1 + 0x1d2) = *(xunknown2 *)(iVar38 + 0x24a);
    *(xunknown2 *)(param_1 + 0x1d4) = *(xunknown2 *)(iVar27 + 0xc);
    *(xunknown2 *)(param_1 + 0x1d6) = *(xunknown2 *)(iVar27 + 0xe);
    param_1[0x1d8] = 0;
    param_1[0x1d9] = 0;
  }
  *(xunknown2 *)(param_1 + 0x1da) = *(xunknown2 *)(iVar27 + 0x24);
  *(xunknown4 *)(param_1 + 0x1dc) = *(xunknown4 *)(iVar27 + 4);
  *(xunknown4 *)(param_1 + 0x1e0) = *(xunknown4 *)(iVar27 + 8);
  param_1[0x1e4] = *(char *)(iVar27 + 0x12) == '\x01';
  *(xunknown4 *)(param_1 + 0x1e8) = *(xunknown4 *)(iVar27 + 0x14);
  *(xunknown2 *)(param_1 + 0x1ec) = *(xunknown2 *)(iVar27 + 0x18);
  *(xunknown2 *)(param_1 + 0x1ee) = *(xunknown2 *)(iVar27 + 0x1a);
  param_1[0x1f0] = *(xunknown1 *)(iVar27 + 0x13);
  *(xunknown2 *)(param_1 + 0x1f2) = *(xunknown2 *)(iVar27 + 0x1c);
  iVar38 = iRam000000011d3c9e80;
  if (param_2 == 0) {
    *(xunknown2 *)(param_1 + 500) = *(xunknown2 *)(iVar49 + 0x24);
    param_1[0xab8] = 1;
    if (uStack_c8 == 1) {
      *(xunknown2 *)(param_1 + 0x1f6) = *(xunknown2 *)(iVar49 + 4);
      *(xunknown2 *)(param_1 + 0x1f8) = *(xunknown2 *)(iVar49 + 10);
      xVar17 = func_0x00011d3c7ea0(*(xunknown2 *)(iVar49 + 0x10),iVar46,param_7);
      *(xunknown2 *)(param_1 + 0x1fa) = xVar17;
      param_1[0x208] = *(xunknown1 *)(iVar49 + 0x30);
      xVar20 = func_0x00011d3c7f10(*(xunknown2 *)(iVar49 + 0x18));
      *(xunknown4 *)(param_1 + 0x20c) = xVar20;
      *(xunknown2 *)(param_1 + 0x210) = *(xunknown2 *)(iVar49 + 0x2a);
      *(xunknown2 *)(param_1 + 0x212) = *(xunknown2 *)(iVar49 + 0x2c);
      *(xunknown2 *)(param_1 + 0x214) = *(xunknown2 *)(iVar49 + 0x2e);
      *(xunknown2 *)(param_1 + 0x216) = *(xunknown2 *)(iVar49 + 0x30);
    }
    else {
      *(xunknown2 *)(param_1 + 0x1f6) = *(xunknown2 *)(iVar49 + 8);
      if (param_5 == (uint4 *)0x0) {
        if (param_6 == (uint4 *)0x0) {
          F_98B440((int2)param_3[0x117] != 0,xRam000000011d3c9e78,0xc32);
          uVar26 = *(uint4 *)(iRam000000011d3c9e80 + 0xcc);
          xVar17 = (xunknown2)param_3[0x117];
        }
        else {
          F_98B440(*(int2 *)((int8)param_6 + 0x7a) != 0,xRam000000011d3c9e78,0xc2e);
          xVar17 = *(xunknown2 *)((int8)param_6 + 0x7a);
          uVar26 = param_6[0x1b];
        }
        xVar17 = func_0x00011d3c7710(*(xunknown2 *)(iVar49 + 0xc),iVar46,param_7,uVar26,xVar17);
        *(xunknown2 *)(param_1 + 0x1f8) = xVar17;
      }
      else {
        *(xunknown2 *)(param_1 + 0x1f8) = *(xunknown2 *)(iVar49 + 0xc);
      }
      xVar17 = func_0x00011d3c7ea0(*(xunknown2 *)(iVar49 + 0x14),iVar46,param_7);
      *(xunknown2 *)(param_1 + 0x1fa) = xVar17;
      param_1[0x208] = *(xunknown1 *)(iVar49 + 0x38);
      xVar20 = func_0x00011d3c7f10(*(xunknown2 *)(iVar49 + 0x16));
      *(xunknown4 *)(param_1 + 0x20c) = xVar20;
      *(xunknown2 *)(param_1 + 0x210) = *(xunknown2 *)(iVar49 + 0x32);
      *(xunknown2 *)(param_1 + 0x212) = *(xunknown2 *)(iVar49 + 0x34);
      *(xunknown2 *)(param_1 + 0x214) = *(xunknown2 *)(iVar49 + 0x36);
      *(xunknown2 *)(param_1 + 0x216) = *(xunknown2 *)(iVar49 + 0x38);
    }
    *(xunknown4 *)(param_1 + 0x1fc) = 0;
    *(xunknown4 *)(param_1 + 0x200) = 0;
    *(xunknown4 *)(param_1 + 0x218) = 0x100;
    param_1[0x204] = *(xunknown1 *)(iVar49 + 0x40);
    if ((param_5 == (uint4 *)0x0) || (uVar16 == 0)) {
      *(xunknown2 *)(param_1 + 0x206) = 0;
    }
    else {
      *(xunknown2 *)(param_1 + 0x206) = *(xunknown2 *)(iRam000000011d3c9e80 + 0x254);
    }
    if (param_3 == (uint4 *)0x0) {
      func_0x00011ce75e90(param_7,iVar27,iVar49,iVar46,pxStack_a0,uVar25,&xStack_56,param_1 + 0x224);
      *(xunknown2 *)(param_1 + 0x21c) = xStack_52;
      *(xunknown2 *)(param_1 + 0x21e) = xStack_54;
      *(xunknown2 *)(param_1 + 0x220) = xStack_54;
      *(xunknown2 *)(param_1 + 0x222) = xStack_56;
    }
    else {
      *(xunknown2 *)(param_1 + 0x21c) = *(xunknown2 *)(param_4 + 8);
      *(xunknown2 *)(param_1 + 0x21e) = *(xunknown2 *)(param_4 + 6);
      *(xunknown2 *)(param_1 + 0x220) = *(xunknown2 *)(param_4 + 6);
      *(xunknown2 *)(param_1 + 0x222) = *(xunknown2 *)(param_4 + 4);
      *(xunknown2 *)(param_1 + 0x224) = *(xunknown2 *)(param_4 + 10);
    }
    param_1[0x238] = *(char *)(iVar49 + 0x41) == '\x01';
    param_1[0x239] = *(uint1 *)(iVar49 + 0x3e) >> 5 & 1;
    iVar27 = iRam000000011d3c9e80;
    if (pxRam000000011d3c9ed8 < param_1 + 0x242 && param_1 + 0x23a < pxRam000000011d3c9ed8 + 4) {
      pxVar28 = (xunknown2 *)(iRam000000011d3c9e80 + 0x278);
      pxVar30 = pxRam000000011d3c9ed8;
      pxVar33 = (xunknown2 *)(param_1 + 0x23a);
      do {
        pxVar31 = pxVar30 + 1;
        *pxVar33 = *pxVar30;
        pxVar30 = pxVar31;
        pxVar33 = pxVar33 + 1;
      } while (pxVar31 != pxVar28);
    }
    else {
      *(xunknown8 *)(param_1 + 0x23a) = *(xunknown8 *)(iRam000000011d3c9e80 + 0x268);
      *(xunknown8 *)(param_1 + 0x242) = *(xunknown8 *)(iVar27 + 0x270);
    }
  }
  else {
    *(xunknown2 *)(param_1 + 500) = *(xunknown2 *)(iRam000000011d3c9e80 + 0xa8);
    if (*(char *)(param_2 + 0xc) == '\0') {
      *(xunknown2 *)(param_1 + 0x1f6) = *pxRam000000011d3c9e98;
      *(xunknown2 *)(param_1 + 0x1f8) = *pxRam000000011d3c9ea0;
      *(xunknown2 *)(param_1 + 0x1fa) = *pxRam000000011d3c9ea8;
      *(xunknown2 *)(param_1 + 0x218) = *pxRam000000011d3c9eb0;
      *(xunknown4 *)(param_1 + 0x20c) = *pxRam000000011d3c9eb8;
      *(xunknown2 *)(param_1 + 0x1da) = *pxRam000000011d3c9ec0;
      *(xunknown8 *)(param_1 + 0x210) = *pxRam000000011d3c9ec8;
    }
    else {
      *(xunknown2 *)(param_1 + 0x1f6) = *(xunknown2 *)(iVar38 + 0xba);
      *(xunknown2 *)(param_1 + 0x1f8) = *(xunknown2 *)(iVar38 + 0xb2);
      xVar17 = func_0x00011d3c7e10(*(xunknown2 *)(iVar38 + 0xe0),iVar46,param_7,*(xunknown2 *)(iVar38 + 0x134),
                                   axStack_50);
      *(xunknown2 *)(param_1 + 0x1fa) = xVar17;
      *(xunknown2 *)(param_1 + 0x218) = *(xunknown2 *)(iVar38 + 0x134);
      xVar20 = func_0x00011d3c7f10(*(xunknown2 *)(iVar38 + 0x104));
      *(xunknown2 *)(param_1 + 0x210) = *(xunknown2 *)(iVar38 + 0xea);
      *(xunknown2 *)(param_1 + 0x212) = *(xunknown2 *)(iVar38 + 0xec);
      *(xunknown2 *)(param_1 + 0x214) = *(xunknown2 *)(iVar38 + 0xee);
      *(xunknown2 *)(param_1 + 0x216) = *(xunknown2 *)(iVar38 + 0xf0);
      *pxRam000000011d3c9e98 = *(xunknown2 *)(param_1 + 0x1f6);
      *pxRam000000011d3c9ea0 = *(xunknown2 *)(param_1 + 0x1f8);
      *pxRam000000011d3c9ea8 = *(xunknown2 *)(param_1 + 0x1fa);
      *pxRam000000011d3c9eb0 = *(xunknown2 *)(param_1 + 0x218);
      *pxRam000000011d3c9eb8 = xVar20;
      *(xunknown4 *)(param_1 + 0x20c) = xVar20;
      *pxRam000000011d3c9ec0 = *(xunknown2 *)(param_1 + 0x1da);
      *pxRam000000011d3c9ec8 = *(xunknown8 *)(param_1 + 0x210);
    }
    param_1[0xab8] = *(xunknown1 *)(param_2 + 0xc);
    param_1[0x208] = param_1[0x216];
    *(xunknown2 *)(param_1 + 0x21a) = 0;
    *(xunknown4 *)(param_1 + 0x1fc) = 0;
    *(xunknown4 *)(param_1 + 0x200) = 0;
    xVar10 = func_0x00011cd29510(0);
    param_1[0x204] = xVar10;
    iVar27 = iRam000000011d3c9e80;
    *(xunknown2 *)(param_1 + 0x206) = *(xunknown2 *)(iRam000000011d3c9e80 + 0x254);
    axVar6._8_8_ = *(xunknown8 *)(iVar27 + 0x1e4);
    axVar6._0_8_ = *(xunknown8 *)(iVar27 + 0x1e4);
    xVar7 = a64_TBL(ZEXT816(0),axVar6,xRam000000011d3c9ed0);
    xVar17 = *(xunknown2 *)(iVar27 + 0x1ec);
    *(xunknown8 *)(param_1 + 0x21c) = xVar7;
    xVar17 = func_0x00011ce795c0(xVar17);
    *(xunknown2 *)(param_1 + 0x224) = xVar17;
    param_1[0x238] = 0;
    param_1[0x239] = 0;
    if ((xunknown2 *)(iVar27 + 0x288) < param_1 + 0x242 && param_1 + 0x23a < (xunknown2 *)(iVar27 + 0x290)) {
      pxVar28 = (xunknown2 *)(iVar27 + 0x288);
      pxVar30 = (xunknown2 *)(param_1 + 0x23a);
      do {
        pxVar33 = pxVar28 + 1;
        *pxVar30 = *pxVar28;
        pxVar28 = pxVar33;
        pxVar30 = pxVar30 + 1;
      } while (pxVar33 != (xunknown2 *)(iVar27 + 0x298));
    }
    else {
      *(xunknown8 *)(param_1 + 0x23a) = *(xunknown8 *)(iVar27 + 0x288);
      *(xunknown8 *)(param_1 + 0x242) = *(xunknown8 *)(iVar27 + 0x290);
    }
  }
  if (param_8 == (xunknown4 *)0x0) {
    *(xunknown8 *)(param_1 + 0x228) = 0;
    *(xunknown8 *)(param_1 + 0x230) = 0;
  }
  else {
    *(xunknown4 *)(param_1 + 0x228) = *param_8;
    *(xunknown4 *)(param_1 + 0x22c) = param_8[1];
    *(xunknown4 *)(param_1 + 0x230) = param_8[2];
    *(xunknown4 *)(param_1 + 0x234) = param_8[3];
  }
  if ((param_1[0x1e4] == '\0') || (cVar12 = func_0x00011d1c4200(), cVar12 == '\0')) {
    param_1[0x24d] = 0;
    func_0x00011ca3625c(param_1 + 0x24e,0,0x1e);
  }
  else {
    xVar10 = func_0x00011d1c4200();
    param_1[0x24d] = xVar10;
    iVar27 = func_0x00011d1c4220();
    cVar12 = func_0x00011d1e9490();
    if (cVar12 == '\0') {
      uVar25 = *(uint4 *)(param_1 + 0x1dc);
      uVar26 = *(uint4 *)(param_1 + 0x1e0);
    }
    else {
      uVar25 = func_0x00011d1ec150();
      uVar25 = uVar25 & 0xff;
      uVar26 = func_0x00011d1ec170();
      uVar26 = uVar26 & 0xff;
    }
    uVar2 = *(uint1 *)(iVar27 + 2);
    uVar35 = (uint4)uVar2;
    uVar23 = uVar2 - 1;
    uVar3 = *(uint2 *)(iVar27 + 4);
    uStack_a8 = uVar23 & 0xff;
    if ((int4)(uint4)uVar3 < (int4)uVar25) {
      uVar21 = (uint4)*(uint1 *)(iVar27 + 1);
      uVar36 = uVar21 - 1 & 0xff;
      iVar38 = iVar27 + (uint8)(uint1)(uVar21 - 1) * 2;
      uVar4 = *(uint2 *)(iVar38 + 4);
      if ((int4)uVar25 < (int4)(uint4)uVar4) {
        if (1 < uVar21) {
          uVar5 = *(uint2 *)(iVar27 + 6);
          if ((int4)uVar25 <= (int4)(uint4)uVar5) {
            uVar36 = 1;
            bVar8 = false;
            goto code_r0x00011d3c9744;
          }
          iVar29 = 2;
          puVar44 = (uint2 *)(iVar27 + 8);
          while( true ) {
            uVar22 = (uint4)iVar29;
            if (iVar29 == ((uint8)(uVar21 - 2) & 0xffff) + 2) break;
            uVar5 = *puVar44;
            iVar29 = iVar29 + 1;
            if ((int4)uVar25 <= (int4)(uint4)uVar5) {
              uVar3 = *(uint2 *)(iVar27 + (int8)(int4)(uVar22 - 1) * 2 + 4);
              uVar35 = uVar2 * uVar22 & 0xff;
              bVar8 = false;
              uVar36 = uVar22 & 0xffff;
              goto code_r0x00011d3c9744;
            }
            puVar44 = puVar44 + 1;
          }
        }
        uVar35 = uVar36 * uVar2 & 0xff;
        bVar8 = false;
        uVar5 = uVar4;
        uVar3 = *(uint2 *)(iVar38 + 2);
      }
      else {
        uVar35 = uVar36 * uVar2 & 0xff;
        bVar8 = true;
        uVar5 = 0;
        uVar3 = 0;
      }
    }
    else {
      uVar36 = 0;
      uVar35 = 0;
      bVar8 = true;
      uVar5 = 0;
      uVar3 = 0;
    }
code_r0x00011d3c9744:
    cVar12 = func_0x00011d1e9490();
    iVar38 = iVar27 + (int8)(int4)uVar35 * 4;
    if (cVar12 == '\0') {
      if (*(int4 *)(iVar38 + 0x24) <= (int4)uVar26) goto code_r0x00011d3c97fc;
      uVar40 = (uint8)uVar23 & 0xff;
      iVar29 = iVar27 + (int8)(int4)(uStack_a8 + uVar35) * 4;
      iVar43 = *(int4 *)(iVar29 + 0x24);
      if ((int4)uVar26 <= iVar43) goto code_r0x00011d3c9800;
      iVar45 = *(int4 *)(iVar29 + 0x20);
      if (*(uint1 *)(iVar27 + 2) < 2) {
        iVar24 = uStack_a8 - 1;
      }
      else {
        iVar42 = uVar35 + 1;
        if ((int4)uVar26 < *(int4 *)(iVar38 + 0x28)) {
          uVar23 = 1;
          iVar24 = uVar35 + 2;
          do {
            iVar42 = iVar24;
            uVar23 = uVar23 + 1 & 0xffff;
            if (uVar23 == *(uint1 *)(iVar27 + 2)) {
              iVar24 = uStack_a8 - 1;
              goto code_r0x00011d3c9958;
            }
            iVar1 = *(int4 *)(iVar27 + (int8)iVar42 * 4 + 0x24);
            iVar24 = iVar42 + 1;
          } while ((int4)uVar26 < iVar1);
          uVar40 = (uint8)uVar23;
          iVar24 = uVar23 - 1;
          iVar43 = iVar1;
        }
        else {
          iVar24 = 0;
          uVar40 = 1;
          iVar43 = *(int4 *)(iVar38 + 0x28);
        }
        iVar45 = *(int4 *)(iVar27 + (int8)(iVar42 + -1) * 4 + 0x24);
      }
code_r0x00011d3c9958:
      if (uVar26 == 0) {
        uVar26 = 0x7fffffff;
      }
      else {
        uVar35 = 0;
        if (uVar26 != 0) {
          uVar35 = 0x7fffffff / (int4)uVar26;
        }
        uVar26 = uVar35;
      }
      iVar42 = 0x7fffffff;
      if ((iVar45 != 0) && (iVar42 = 0, iVar45 != 0)) {
        iVar42 = 0x7fffffff / iVar45;
      }
      iVar45 = 0x7fffffff;
      if ((iVar43 != 0) && (iVar45 = 0, iVar43 != 0)) {
        iVar45 = 0x7fffffff / iVar43;
      }
code_r0x00011d3c998c:
      if (bVar8) {
        iVar38 = (int8)(int4)uVar36 * 0xf + 0x2a;
        piVar47 = (int2 *)(iVar27 + (iVar38 + iVar24) * 8);
        piVar48 = (int2 *)(iVar27 + (iVar38 + (int4)uVar40) * 8);
        pxVar28 = (xunknown2 *)(param_1 + 0x256);
        do {
          xVar17 = func_0x00011d3d1e40(uVar26,iVar42,iVar45,(int8)*piVar47,(int8)*piVar48);
          *pxVar28 = xVar17;
          xVar17 = func_0x00011d3d1e40(uVar26,iVar42,iVar45,(int8)piVar47[900],(int8)piVar48[900]);
          pxVar28[4] = xVar17;
          piVar47 = piVar47 + 1;
          piVar48 = piVar48 + 1;
          pxVar28 = pxVar28 + 1;
        } while (pxVar28 != (xunknown2 *)(param_1 + 0x25e));
      }
      else {
        iVar38 = (int8)iVar24;
        iVar29 = (int8)(int4)(uVar36 - 1) * 0xf;
        piVar47 = (int2 *)(iVar27 + (iVar29 + 0x2a + iVar38) * 8);
        pxVar28 = (xunknown2 *)(param_1 + 0x256);
        piVar48 = (int2 *)(iVar27 + (iVar29 + 0x10b + iVar38) * 8);
        iVar29 = (int8)(int4)(uVar36 - 1);
        iVar27 = (int8)(int4)uVar36;
        do {
          iVar18 = func_0x00011d3d1e40(uVar25,uVar3,uVar5,(int8)*piVar47,(int8)piVar47[iVar29 * -0x3c + iVar27 * 0x3c]
                                      );
          iVar19 = func_0x00011d3d1e40(uVar25,uVar3,uVar5,(int8)piVar47[uVar40 * 4 + iVar38 * -4],
                                       (int8)piVar47[iVar38 * -4 + uVar40 * 4 + iVar29 * -0x3c + iVar27 * 0x3c]);
          piVar47 = piVar47 + 1;
          xVar17 = func_0x00011d3d1e40(uVar26,iVar42,iVar45,(int4)iVar18,(int4)iVar19);
          *pxVar28 = xVar17;
          iVar18 = func_0x00011d3d1e40(uVar25,uVar3,uVar5,(int8)*piVar48,(int8)piVar48[iVar29 * -0x3c + iVar27 * 0x3c]
                                      );
          iVar19 = func_0x00011d3d1e40(uVar25,uVar3,uVar5,(int8)piVar48[uVar40 * 4 + iVar38 * -4],
                                       (int8)piVar48[iVar38 * -4 + uVar40 * 4 + iVar29 * -0x3c + iVar27 * 0x3c]);
          piVar48 = piVar48 + 1;
          xVar17 = func_0x00011d3d1e40(uVar26,iVar42,iVar45,(int4)iVar18,(int4)iVar19);
          pxVar28[4] = xVar17;
          pxVar28 = pxVar28 + 1;
        } while (pxVar28 != (xunknown2 *)(param_1 + 0x25e));
      }
    }
    else {
      if (*(int4 *)(iVar38 + 0x24) < (int4)uVar26) {
        uVar40 = (uint8)uVar23 & 0xff;
        iVar29 = iVar27 + (int8)(int4)(uStack_a8 + uVar35) * 4;
        iVar45 = *(int4 *)(iVar29 + 0x24);
        if ((int4)uVar26 < iVar45) {
          iVar42 = *(int4 *)(iVar29 + 0x20);
          if (*(uint1 *)(iVar27 + 2) < 2) {
            iVar24 = uStack_a8 - 1;
          }
          else {
            iVar43 = uVar35 + 1;
            iVar1 = *(int4 *)(iVar38 + 0x28);
            if ((int4)uVar26 < iVar1) {
              uVar40 = 1;
              iVar24 = 0;
            }
            else {
              uVar23 = 1;
              iVar24 = uVar35 + 2;
              do {
                iVar43 = iVar24;
                uVar23 = uVar23 + 1 & 0xffff;
                if (uVar23 == *(uint1 *)(iVar27 + 2)) {
                  iVar24 = uStack_a8 - 1;
                  goto code_r0x00011d3c998c;
                }
                iVar1 = *(int4 *)(iVar27 + (int8)iVar43 * 4 + 0x24);
                iVar24 = iVar43 + 1;
              } while (iVar1 <= (int4)uVar26);
              uVar40 = (uint8)uVar23;
              iVar24 = uVar23 - 1;
            }
            iVar42 = *(int4 *)(iVar27 + (int8)(iVar43 + -1) * 4 + 0x24);
            iVar45 = iVar1;
          }
          goto code_r0x00011d3c998c;
        }
      }
      else {
code_r0x00011d3c97fc:
        uStack_a8 = 0;
      }
code_r0x00011d3c9800:
      if (bVar8) {
        iVar29 = (int8)(int4)uVar36 * 0xf;
        iVar37 = (int8)(int4)uStack_a8;
        pxVar28 = (xunknown2 *)(param_1 + 0x256);
        iVar38 = (iVar37 + iVar29) * 8;
        if (pxVar28 < (xunknown2 *)(iVar27 + (iVar29 + 0x2b + iVar37) * 8) &&
            (xunknown1 *)(iVar27 + iVar38 + 0x150) < param_1 + 0x266 ||
            pxVar28 < (xunknown2 *)(iVar27 + (iVar29 + 0x10c + iVar37) * 8) &&
            (xunknown1 *)(iVar27 + iVar38 + 0x858) < param_1 + 0x266) {
          pxVar30 = (xunknown2 *)(iVar27 + (iVar29 + 0x2a + iVar37) * 8);
          do {
            *pxVar28 = *pxVar30;
            pxVar28[4] = pxVar30[900];
            pxVar30 = pxVar30 + 1;
            pxVar28 = pxVar28 + 1;
          } while (pxVar28 != (xunknown2 *)(param_1 + 0x25e));
        }
        else {
          *(xunknown8 *)(param_1 + 0x256) = *(xunknown8 *)(iVar27 + iVar38 + 0x150);
          *(xunknown8 *)(param_1 + 0x25e) = *(xunknown8 *)(iVar27 + iVar38 + 0x858);
        }
      }
      else {
        iVar38 = (int8)(int4)(uVar36 - 1) * 0xf;
        piVar47 = (int2 *)(iVar27 + (iVar38 + 0x2a + (int8)(int4)uStack_a8) * 8);
        piVar48 = (int2 *)(iVar27 + (iVar38 + 0x39 + (int8)(int4)uStack_a8) * 8);
        pxVar28 = (xunknown2 *)(param_1 + 0x256);
        do {
          xVar17 = func_0x00011d3d1e40(uVar25,uVar3,uVar5,(int8)*piVar47,(int8)*piVar48);
          *pxVar28 = xVar17;
          xVar17 = func_0x00011d3d1e40(uVar25,uVar3,uVar5,(int8)piVar47[900],(int8)piVar48[900]);
          pxVar28[4] = xVar17;
          piVar47 = piVar47 + 1;
          piVar48 = piVar48 + 1;
          pxVar28 = pxVar28 + 1;
        } while (pxVar28 != (xunknown2 *)(param_1 + 0x25e));
      }
    }
    iVar18 = func_0x00011d1c8820();
    func_0x00011d3c75b0(param_1 + 0x24e,iVar18 == 0x58c);
  }
  if (param_2 == 0) {
    *(xunknown2 *)(param_1 + 0x24a) = *(xunknown2 *)(iVar49 + 0x3a);
    param_1[0x24c] = xVar11;
    iVar27 = iRam000000011d3c9ee0;
    param_1[0xa70] = *(xunknown1 *)(iRam000000011d3c9ee0 + 0x2f47);
    param_1[0xa71] = *(uint1 *)(iVar27 + 0x2f4c) >> 6 & 1;
    param_1[0xa72] = xStack_f0;
    param_1[0xa73] = 0;
    func_0x00011d272de0(axStack_30);
    xVar17 = func_0x00011d273660();
    *(xunknown2 *)(param_1 + 0xad2) = xVar17;
    *(xunknown4 *)(param_1 + 0xad4) = xStack_40;
    if (param_5 == (uint4 *)0x0) goto code_r0x00011d3c9320;
code_r0x00011d3c8c18:
    if (uVar16 == 0) {
      *(xunknown4 *)(param_1 + 0xa74) = 4;
      goto code_r0x00011d3c8c2c;
    }
  }
  else {
    *(xunknown2 *)(param_1 + 0x24a) = *(xunknown2 *)(param_2 + 0x13d8);
    param_1[0x24c] = xVar11;
    iVar27 = iRam000000011d3c9ee0;
    param_1[0xa70] = *(xunknown1 *)(iRam000000011d3c9ee0 + 0x2f47);
    param_1[0xa71] = *(uint1 *)(iVar27 + 0x2f4c) >> 6 & 1;
    param_1[0xa72] = xStack_f0;
    if ((cVar13 == '\0') && (*(char *)(iVar46 + 0x10a) != '\x01' && uVar9 != 0xd)) {
      param_1[0xa73] = 0;
    }
    else {
      param_1[0xa73] = 1;
    }
    func_0x00011d272de0(axStack_30);
    xVar17 = func_0x00011d273660();
    *(xunknown2 *)(param_1 + 0xad2) = xVar17;
    *(xunknown4 *)(param_1 + 0xad4) = xStack_40;
    if (param_5 != (uint4 *)0x0) goto code_r0x00011d3c8c18;
code_r0x00011d3c9320:
    if (param_6 != (uint4 *)0x0 || param_3 != (uint4 *)0x0) {
      *(xunknown4 *)(param_1 + 0xa74) = 0;
      goto code_r0x00011d3c8c2c;
    }
    if (uVar16 == 0) {
      if (uStack_4c == 5) {
code_r0x00011d3c9c30:
        *(xunknown4 *)(param_1 + 0xa74) = 3;
      }
      else {
        if (uStack_4c < 6) {
          if (uStack_4c != 0) {
            if (uStack_4c < 3) {
              *(xunknown4 *)(param_1 + 0xa74) = 2;
              goto code_r0x00011d3c8c2c;
            }
            if (uStack_4c == 3) goto code_r0x00011d3c9c30;
          }
        }
        else {
          if (uStack_4c < 9) {
            *(xunknown4 *)(param_1 + 0xa74) = 5;
            goto code_r0x00011d3c8c2c;
          }
          if (uStack_4c == 9) {
            *(xunknown4 *)(param_1 + 0xa74) = 4;
            goto code_r0x00011d3c8c2c;
          }
        }
        *(xunknown4 *)(param_1 + 0xa74) = 1;
      }
      goto code_r0x00011d3c8c2c;
    }
  }
  xVar20 = F_991790(*(xunknown1 *)(iVar46 + 0x10c),*(xunknown1 *)(iVar46 + 0x117),iVar46 + 0x1b4,
                    *(xunknown1 *)(iVar46 + 0x1f9),axStack_50);
  *(xunknown4 *)(param_1 + 0xa74) = xVar20;
code_r0x00011d3c8c2c:
  *(uint4 *)(param_1 + 0xa78) = uStack_4c;
  *(xunknown4 *)(param_1 + 0xa7c) = xStack_44;
  if (param_2 == 0) {
    param_1[0xa84] = 0;
    param_1[0xa85] = 0;
    *(xunknown4 *)(param_1 + 0xa80) = 1;
    param_1[0xa86] = *(char *)(iVar46 + 0x528) != '\0';
    xVar11 = func_0x00011d272110(axStack_30);
    param_1[0xa87] = xVar11;
    iVar27 = iRam000000011d3c9ee0;
    param_1[0xa8b] = *(xunknown1 *)(iRam000000011d3c9ee0 + 0x8d8);
    param_1[0xa8c] = *(xunknown1 *)(iVar27 + 0x9a1);
    bVar8 = false;
    *(xunknown4 *)(param_1 + 0xa90) = 0xffffffff;
    *(xunknown8 *)(param_1 + 0xa98) = 0;
    *(uint4 *)(param_1 + 0xab0) = uStack_104;
  }
  else {
    xVar20 = func_0x00011cd2cc00(param_2);
    *(xunknown4 *)(param_1 + 0xa80) = xVar20;
    bVar8 = false;
    if (param_1[0x15] == '\x05') {
      cVar13 = func_0x00011cd2f9b0(iVar46);
      bVar8 = cVar13 == '\x03';
    }
    param_1[0xa84] = bVar8;
    param_1[0xa85] = *(xunknown1 *)(param_2 + 0x13da);
    param_1[0xa86] = *(char *)(iVar46 + 0x528) != '\0';
    xVar11 = func_0x00011d272110(axStack_30);
    param_1[0xa87] = xVar11;
    iVar27 = iRam000000011d3c9ee0;
    cVar13 = '\0';
    if ((*(char *)(iRam000000011d3c9ee0 + 0x8d8) != '\0') &&
       (cVar13 = func_0x00011d3c8690(axStack_30), cVar13 == '\0')) {
      cVar13 = *(char *)(iVar27 + 0x8d9);
    }
    param_1[0xa8b] = cVar13;
    bVar8 = true;
    *(xunknown4 *)(param_1 + 0xa90) = *(xunknown4 *)(param_2 + 0x3c);
    *(xunknown8 *)(param_1 + 0xa98) = 0;
    param_1[0xa8c] = *(xunknown1 *)(iRam000000011d3c9ee0 + 0x9a0);
    *(uint4 *)(param_1 + 0xab0) = uStack_104;
    if ((*(char *)(iVar46 + 0x2be) != '\x01') && (bVar8 = false, *(char *)(iVar46 + 0x10c) == '\t')) {
      bVar8 = *(char *)(iVar46 + 0x1ff) == '\x03';
    }
  }
  xStack_f8 = (xunknown1)uVar16;
  xVar20 = func_0x00011d3c7ad0(uStack_ec,xStack_f8,bVar8,param_1[0x2c],param_7[0xaf8]);
  *(xunknown4 *)(param_1 + 0xab4) = xVar20;
  *(xunknown8 *)(param_1 + 0xac0) = 0;
  *(xunknown4 *)(param_1 + 0xac8) = 0x3f800000;
  if (param_6 == (uint4 *)0x0) {
    *(xunknown2 *)(param_1 + 0xad0) = 0;
    *(xunknown4 *)(param_1 + 0xacc) = 0;
    *(xunknown8 *)(param_1 + 0xad8) = *(xunknown8 *)(iVar46 + 0x4e8);
    param_1[0xae0] = bStack_cc & param_7[0xaf8];
  }
  else {
    iVar18 = 0;
    *(uint4 *)(param_1 + 0xacc) = param_6[0x1c];
    if (1 < param_6[0x1c]) {
      if ((uint4)(uint2)param_6[0x1e] == (param_6[0x1c] - 1 & 0xffff)) {
        iVar18 = (int2)param_6[0x1b] - (uint2)param_6[0x1e] * (int2)param_6[0x1d];
        F_98B440(0 < iVar18,xRam000000011d3c9e78,600);
        if (iVar18 < 1) {
          iVar18 = 1;
        }
        iVar18 = func_0x00011cd4f9d0((int4)iVar18,*(xunknown2 *)((int8)param_6 + 0x7a));
        iVar18 = -iVar18;
      }
      else {
        iVar18 = func_0x00011cd4f9d0(param_6[0x1d],*(xunknown2 *)((int8)param_6 + 0x7a));
        iVar18 = -iVar18;
      }
    }
    *(int2 *)(param_1 + 0xad0) = iVar18;
    *(xunknown8 *)(param_1 + 0xad8) = *(xunknown8 *)(iVar46 + 0x4e8);
    param_1[0xae0] = bStack_cc & param_7[0xaf8];
  }
  if (param_2 == 0) {
    *(xunknown8 *)(param_1 + 0xae4) = 0;
  }
  else {
    *(xunknown4 *)(param_1 + 0xae4) = *(xunknown4 *)(param_2 + 0x13f4);
    *(uint4 *)(param_1 + 0xae8) = (uint4)(*(int4 *)(param_2 + 0x13f8) * 100) >> 10;
  }
  func_0x00011d3c71d0(param_1,param_7 + 8,param_1 + 0x2e,param_1 + 0xfe,param_1 + 0x26c,param_1 + 0xa6c);
  *pxStack_e0 = param_1[0xa71];
  *(xunknown2 *)(pxStack_e0 + 2) = *(xunknown2 *)(param_1 + 0x1fa);
  *(xunknown2 *)(pxStack_e0 + 4) = *(xunknown2 *)(param_1 + 0x1ee);
  pxStack_e0[6] = param_1[9];
  return;
}
