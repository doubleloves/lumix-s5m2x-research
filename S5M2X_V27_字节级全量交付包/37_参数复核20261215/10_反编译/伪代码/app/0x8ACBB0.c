
void F_8ACBB0(int4 param_1,int4 *param_2,int8 param_3)

{
  int4 *piVar1;
  xunknown8 *pxVar2;
  int4 *piVar3;
  uint2 uVar4;
  xunknown8 xVar5;
  xunknown8 *pxVar6;
  xunknown8 *pxVar7;
  xunknown4 xVar8;
  xunknown4 xVar9;
  int4 *piVar10;
  int8 iVar11;
  uint8 uVar12;
  int8 iVar13;
  int4 iVar14;
  int4 iVar15;
  uint8 in_stack_ffffffffffffec08;
  uint8 in_stack_ffffffffffffec10;
  xunknown8 xStack_1358;
  xunknown1 axStack_134c [8];
  int4 iStack_1344;
  int4 iStack_1340;
  xunknown1 axStack_133c [12];
  xunknown8 xStack_1330;
  xunknown8 xStack_1328;
  xunknown8 xStack_1320;
  xunknown8 xStack_1318;
  xunknown8 xStack_1310;
  xunknown8 xStack_1308;
  xunknown4 xStack_12f8;
  xunknown4 xStack_12f4;
  xunknown1 xStack_12ef;
  xunknown1 axStack_127c [8];
  uint4 uStack_1274;
  uint4 uStack_1270;
  xunknown4 xStack_126c;
  uint4 uStack_1264;
  int4 iStack_1260;
  uint4 uStack_125c;
  int4 iStack_1258;
  uint4 uStack_1228;
  int4 iStack_1224;
  int4 iStack_1218;
  uint4 uStack_1204;
  int4 iStack_1200;
  xunknown1 axStack_1158 [8];
  xunknown8 xStack_1150;
  xunknown1 axStack_1140 [8];
  xunknown8 xStack_1138;
  xunknown1 axStack_1128 [8];
  int8 iStack_1120;
  int8 iStack_1118;
  xunknown1 axStack_1108 [8];
  int8 iStack_1100;
  int8 iStack_10f8;
  int8 iStack_10a0;
  int8 iStack_1098;
  xunknown8 xStack_1088;
  xunknown8 xStack_1080;
  int8 iStack_1068;
  int8 iStack_1060;
  xunknown8 xStack_1020;
  xunknown1 axStack_1018 [264];
  xunknown8 *pxStack_f10;
  xunknown8 *pxStack_f08;
  xunknown4 *pxStack_f00;
  xunknown1 *pxStack_ef8;
  xunknown4 xStack_ef0;
  xunknown1 *pxStack_ee8;
  xunknown4 xStack_ee0;
  int4 iStack_edc;
  int4 iStack_ed8;
  xunknown8 xStack_ecc;
  xunknown1 axStack_ea8 [160];
  xunknown1 axStack_e08 [196];
  xunknown8 xStack_d44;
  xunknown8 xStack_d3c;
  xunknown8 xStack_d34;
  xunknown8 xStack_d2c;
  int4 aiStack_d20 [2];
  xunknown1 xStack_d17;
  xunknown8 xStack_d10;
  int4 iStack_d08;
  xunknown1 axStack_cf8 [348];
  int4 iStack_b9c;
  int4 iStack_b98;
  uint2 uStack_b90;
  uint2 uStack_b8e;
  uint2 uStack_b8c;
  uint2 uStack_b8a;
  xunknown1 xStack_298;
  xunknown1 axStack_290 [104];
  xunknown8 xStack_228;
  int4 iStack_220;
  int4 iStack_21c;
  xunknown4 axStack_218 [9];
  xunknown1 xStack_1f4;
  xunknown1 xStack_1f2;
  xunknown1 axStack_1f0 [116];
  xunknown8 xStack_17c;
  int4 *piStack_158;
  xunknown8 xStack_150;
  xunknown4 xStack_148;
  char acStack_144 [4];
  xunknown4 xStack_140;
  xunknown4 xStack_13c;
  int4 iStack_138;
  int4 iStack_134;
  int4 iStack_130;
  int4 iStack_12c;
  xunknown4 xStack_124;
  char cStack_120;
  char cStack_fc;
  xunknown8 xStack_f8;
  int4 iStack_f0;
  int4 iStack_ec;
  int4 iStack_e8;
  char cStack_dc;
  char cStack_ac;
  char cStack_9c;
  xunknown1 axStack_3c [32];
  xunknown4 xStack_1c;
  
  piVar10 = (int4 *)F_896280();
  func_0x00011ca3625c(axStack_127c,0,0x124);
  iVar11 = func_0x00011d336410();
  if (param_2 == (int4 *)0x0) {
    return;
  }
  piVar3 = param_2 + 0x7c;
  if (param_1 != 0xd) {
    piVar3 = (int4 *)0x0;
  }
  piVar1 = param_2 + 4;
  iStack_1344 = 0;
  iStack_1340 = 0;
  func_0x00011d2eb730();
  xStack_1330 = 0;
  iVar14 = (int4)*(xunknown8 *)(param_2 + 0x5b) -
           ((uint4)*(uint2 *)(param_2 + 0x5e) + (uint4)*(uint2 *)((int8)param_2 + 0x17a));
  iVar15 = (int4)((uint8)*(xunknown8 *)(param_2 + 0x5b) >> 0x20) -
           ((uint4)*(uint2 *)(param_2 + 0x5f) + (uint4)*(uint2 *)((int8)param_2 + 0x17e));
  xStack_1328 = CONCAT44(iVar15,iVar14);
  if (param_1 == 0xd) {
    iStack_1344 = iVar14;
    iStack_1340 = iVar15;
    if (piVar10 == (int4 *)0x0) goto code_r0x00011d2e2c5c;
code_r0x00011d2e2e44:
    iVar14 = *param_2;
    *piVar10 = param_1;
    piVar10[1] = 0;
    iVar15 = F_896BF0(1);
    piVar10[2] = iVar14;
    piVar10[3] = iVar15;
    piVar10[4] = 0;
    uVar12 = func_0x00011d300420();
    func_0x00011d2835c0(uVar12,&xStack_1020);
    func_0x00011d304b60(uVar12 & 0xffffffff,0,aiStack_d20);
    F_896D00(piVar10[3],piVar10[2],param_1,&xStack_1330,&iStack_1344,param_2 + 0x5e,aiStack_d20,xStack_1020,piVar3,
             in_stack_ffffffffffffec08 & 0xffffffffffffff00,in_stack_ffffffffffffec10 & 0xffffffffffffff00,0,0,0,0);
    func_0x00011ca3625c(aiStack_d20,0,0xd20);
    xStack_d17 = 1;
    aiStack_d20[0] = param_2[1];
    iVar14 = *piVar10;
    if (iVar14 == 0xb) {
      iStack_d08 = (param_2[6] == 4) + 9;
      xStack_d10 = xRam000000011d2e3798;
      func_0x00011ca370a4(axStack_cf8,piVar1,0x178);
      iStack_220 = iStack_b9c - ((uint4)uStack_b8e + (uint4)uStack_b90);
      iStack_21c = iStack_b98 - ((uint4)uStack_b8c + (uint4)uStack_b8a);
    }
    else if (iVar14 == 0xc) {
      xStack_d10 = xRam000000011d2e3798;
      iStack_d08 = 5;
      func_0x00011ca370a4(axStack_cf8,piVar1,0x178);
      uVar4 = uStack_b8e;
      uStack_b8e = uStack_b90;
code_r0x00011d2e3300:
      iStack_220 = iStack_b9c - ((uint4)uVar4 + (uint4)uStack_b8e);
      iStack_21c = iStack_b98 - ((uint4)uStack_b8c + (uint4)uStack_b8a);
    }
    else {
      iStack_21c = 0;
      iStack_220 = 0;
      if (iVar14 == 0xd) {
        xStack_d10 = xRam000000011d2e3798;
        iStack_d08 = 7;
        func_0x00011ca370a4(axStack_cf8,piVar1,0x178);
        if ((char)param_2[0x9c] != '\0') {
          xStack_298 = 1;
          func_0x00011ca370a4(axStack_290,param_2 + 0x82,0x40);
          uVar4 = uStack_b90;
          goto code_r0x00011d2e3300;
        }
        iStack_220 = iStack_b9c - ((uint4)uStack_b90 + (uint4)uStack_b8e);
        iStack_21c = iStack_b98 - ((uint4)uStack_b8a + (uint4)uStack_b8c);
      }
    }
    if (param_1 != 0xb) {
      if (param_1 == 0xc) {
        axStack_218[0] = 3;
      }
      else if (param_1 == 0xd) {
        xStack_1f2 = 1;
        xStack_1f4 = (xunknown1)param_2[0x9c];
      }
    }
    xStack_150 = xRam000000011d2e37a0;
    xStack_148 = 1;
    iVar14 = *piVar10;
    if (iVar14 == 0xb) {
      acStack_144[0] = '\x01';
      xStack_124 = 0;
      if (param_2[6] == 4) {
        xStack_124 = 2;
      }
      xStack_13c = 7;
      if (param_2[6] == 4) {
        xStack_13c = 8;
      }
      xStack_140 = 1;
      iStack_138 = param_2[0x65];
      iStack_12c = param_2[0x68];
      iStack_134 = param_2[0x66];
      iStack_130 = param_2[0x67];
    }
    else if (iVar14 == 0xc) {
      cStack_ac = '\x01';
      cStack_9c = '\x01';
    }
    else if (iVar14 == 0xd) {
      cStack_fc = *(char *)((int8)param_2 + 0x271);
      iStack_f0 = param_2[0x77];
      iStack_e8 = param_2[0x79];
      xStack_f8 = xRam000000011d2e37a8;
      iStack_ec = param_2[0x78];
    }
    piStack_158 = piVar10;
    func_0x00011d3015a0(piVar10 + 2,0,0,0,0,aiStack_d20);
    xStack_1c = 0;
    if (param_1 != 0xc) goto code_r0x00011d2e2c6c;
code_r0x00011d2e2fa0:
    xVar5 = xRam000000011d2e37b0;
    xStack_1320 = xStack_228;
    xStack_1318 = CONCAT44(iStack_21c,iStack_220);
    xVar8 = func_0x00011d27ac00(xRam000000011d2e37b0);
    xStack_1310 = 0;
    xStack_1308 = 0;
    func_0x00011d2ebb90(&xStack_1320,param_2 + 0x71,&xStack_1310);
    func_0x00011d300420();
    xVar9 = func_0x00011d283310();
    func_0x00011d2e4410(0,xVar8,xVar9,xVar5,&xStack_1310,&xStack_12f8);
    func_0x00011d2e4420(&xStack_12f8,&xStack_1020);
    xVar9 = func_0x00011d2ebb60(&xStack_1310,&xStack_228);
    func_0x00011d2e4690(0,xVar9,xVar8,xVar5,&xStack_1310,&xStack_1020,axStack_1158);
    func_0x00011d2e48b0(axStack_1158,iRam000000011d2e37b8);
    func_0x00011d2e46b0(&xStack_1320,&xStack_1320,&xStack_1020);
    func_0x00011d2e4770(xVar5,&xStack_228,&xStack_228,0,0);
    iVar14 = func_0x00011d301110(2,aiStack_d20,&xStack_12f8);
  }
  else {
    if (piVar10 != (int4 *)0x0) goto code_r0x00011d2e2e44;
code_r0x00011d2e2c5c:
    if (param_1 == 0xc) goto code_r0x00011d2e2fa0;
code_r0x00011d2e2c6c:
    iVar14 = func_0x00011d301110(2,aiStack_d20,&xStack_12f8);
  }
  if (iVar14 != 0) goto code_r0x00011d2e3088;
  *(xunknown1 *)((int8)piStack_158 + 0x15) = xStack_12ef;
  func_0x00011ca3625c(&xStack_1020,0,0x300);
  func_0x00011ca370a4(axStack_1018,acStack_144,0x108);
  iVar13 = iRam000000011d2e37b8;
  pxStack_f10 = &xStack_d10;
  pxStack_f08 = &xStack_228;
  pxStack_f00 = axStack_218;
  pxStack_ef8 = axStack_1f0;
  xStack_ef0 = xStack_148;
  pxStack_ee8 = axStack_3c;
  xStack_ee0 = xStack_1c;
  if (param_1 == 0xb) {
    iStack_edc = iStack_b9c;
    iStack_ed8 = iStack_b98;
    xStack_d3c = 0;
    xStack_d44 = 0;
    xStack_d2c = 0;
    xStack_d34 = 0;
    iVar14 = func_0x00011d301150(&xStack_1020,axStack_127c);
    if (iVar14 != 0) goto code_r0x00011d2e3088;
    if (acStack_144[0] == '\0') {
      func_0x00011d2e7970(axStack_1158);
    }
    else {
      if ((uint4)param_2[100] < uStack_1274) goto code_r0x00011d2e3088;
      xStack_1150 = *(xunknown8 *)(param_2 + 0x62);
    }
    if (cStack_120 == '\0') {
      func_0x00011d2e7970(axStack_1140);
    }
    else {
      if ((uint4)param_2[100] < uStack_1270) goto code_r0x00011d2e3088;
      xStack_1138 = *(xunknown8 *)(param_2 + 0x62);
    }
    xVar5 = xStack_1150;
    pxVar2 = pxRam000000011d2e37c8;
    pxVar6 = pxRam000000011d2e37c0;
    if (acStack_144[0] != '\0') {
      *pxRam000000011d2e37c0 = 0;
      func_0x00011ca3625c(pxVar2,0,0x300);
      *pxVar2 = CONCAT44(xStack_12f4,xStack_12f8);
      iVar13 = func_0x00011ca370a4(pxVar2 + 2,axStack_cf8,0x178);
      pxVar2[2] = CONCAT44(iStack_134,iStack_138);
      pxVar2[4] = xVar5;
      *(uint8 *)(iVar13 + 8) = CONCAT44(iStack_12c,iStack_130);
      *(xunknown4 *)(pxVar2 + 0x2d) = xStack_126c;
      xVar5 = xRam000000011d2e37d8;
      pxVar7 = pxRam000000011d2e37d0;
      *pxRam000000011d2e37d0 = pxVar6;
      pxVar7[1] = xVar5;
      iVar13 = iRam000000011d2e37e0;
      pxVar6[1] = iVar11;
      iVar14 = func_0x00011d301160(3,pxVar2,iVar13);
joined_r0x00011d2e3294:
      if (iVar14 != 0) {
code_r0x00011d2e3298:
        func_0x00011d301040(2,xStack_12f8,xStack_12f4,acStack_144);
        goto code_r0x00011d2e30a8;
      }
    }
code_r0x00011d2e2d9c:
    func_0x00011d2eb610(3,iVar11,&xStack_12f8,axStack_134c,&xStack_1310,&xStack_1320);
    func_0x00011d302c30();
    iVar14 = func_0x00011d301210(2,axStack_134c,axStack_133c,&xStack_1320);
    if ((iVar14 == 0) && (xVar8 = func_0x00011d2eb530(acStack_144,0), iVar11 != 0)) {
      func_0x00011d300cf0(iVar11,xVar8,0,10000);
    }
  }
  else {
    if (param_1 == 0xd) {
      xStack_ecc = xStack_17c;
      iVar14 = func_0x00011d301150(&xStack_1020,axStack_127c);
      if (iVar14 == 0) {
        if (cStack_fc == '\0') {
          func_0x00011d2e7980(axStack_1128);
        }
        else {
          if ((uint4)param_2[0x76] < uStack_1264 + iStack_1260) goto code_r0x00011d2e3088;
          iStack_1120 = *(int8 *)(param_2 + 0x74);
          iStack_1118 = iStack_1120 + (uint8)uStack_1264;
        }
        if (cStack_dc == '\0') {
          func_0x00011d2e7980(axStack_1108);
        }
        else {
          if ((uint4)param_2[0x76] < uStack_125c + iStack_1258) goto code_r0x00011d2e3088;
          iStack_1100 = *(int8 *)(param_2 + 0x74);
          iStack_10f8 = iStack_1100 + (uint8)uStack_125c;
        }
        pxVar6 = pxRam000000011d2e3810;
        if (cStack_fc != '\0') {
          pxVar2 = pxRam000000011d2e37c8 + 0x60;
          *pxRam000000011d2e3810 = 0;
          pxVar6[1] = 0;
          pxVar6[2] = 0;
          func_0x00011d301b70(iStack_1120,iStack_1118,0,aiStack_d20,&xStack_12f8,&xStack_1020,axStack_127c,pxVar2);
          pxVar7 = pxRam000000011d2e3818;
          xVar5 = xRam000000011d2e37d8;
          *pxRam000000011d2e3818 = pxVar6;
          pxVar7[1] = xVar5;
          *(xunknown4 *)pxVar6 = 0;
          pxVar6[1] = iVar11;
          *(xunknown4 *)(pxVar6 + 2) = 3;
          iVar14 = func_0x00011d301170(3,pxVar2,iRam000000011d2e3820);
          goto joined_r0x00011d2e3294;
        }
        goto code_r0x00011d2e2d9c;
      }
    }
    else if (param_1 == 0xc) {
      func_0x00011ca370a4(axStack_ea8,iRam000000011d2e37b8,0xa0);
      func_0x00011ca370a4(axStack_e08,iVar13 + 0xa0);
      iVar14 = func_0x00011d301150(&xStack_1020,axStack_127c);
      if (iVar14 == 0) {
        if (cStack_ac != '\0') {
          if ((uint4)param_2[0x6c] < uStack_1228 + iStack_1224) goto code_r0x00011d2e3088;
          iStack_10a0 = *(int8 *)(param_2 + 0x6a);
          iStack_1098 = iStack_10a0 + (uint8)uStack_1228;
        }
        if (iStack_1218 == 0) {
          func_0x00011d2e7970(&xStack_1088);
        }
        else {
          func_0x00011d2e80a0(iStack_1218,&xStack_1088);
        }
        pxVar6 = pxRam000000011d2e37e8;
        if (cStack_9c != '\0') {
          if ((uint4)param_2[0x70] < uStack_1204 + iStack_1200) goto code_r0x00011d2e3088;
          iStack_1068 = *(int8 *)(param_2 + 0x6e);
          iStack_1060 = iStack_1068 + (uint8)uStack_1204;
        }
        if (cStack_ac != '\0') {
          pxVar2 = pxRam000000011d2e37c8 + 0x78;
          *pxRam000000011d2e37e8 = 0;
          pxVar6[1] = 0;
          pxVar6[2] = 0;
          func_0x00011d301c30(aiStack_d20,&xStack_12f8,axStack_127c,iStack_10a0,iStack_1098,xStack_1080,pxVar2);
          *(xunknown4 *)pxVar6 = 0;
          pxVar6[1] = iVar11;
          pxVar6[2] = xStack_1088;
          pxVar7 = pxRam000000011d2e37f0;
          xVar5 = xRam000000011d2e37d8;
          *pxRam000000011d2e37f0 = pxVar6;
          pxVar7[1] = xVar5;
          iVar14 = func_0x00011d301180(pxVar2,iRam000000011d2e37f8);
          if (iVar14 == 0) goto code_r0x00011d2e3234;
          goto code_r0x00011d2e3298;
        }
code_r0x00011d2e3234:
        pxVar6 = pxRam000000011d2e3800;
        iVar13 = iRam000000011d2e37b8;
        if (cStack_9c != '\0') {
          pxVar2 = pxRam000000011d2e37c8 + 0x89;
          *pxRam000000011d2e3800 = 0;
          pxVar6[1] = 0;
          func_0x00011d301d00(&xStack_12f8,0,iStack_1068,iStack_1060,iVar13,pxVar2);
          pxVar7 = pxRam000000011d2e37f0;
          xVar5 = xRam000000011d2e37d8;
          *pxRam000000011d2e37f0 = pxVar6;
          pxVar7[1] = xVar5;
          xVar5 = xRam000000011d2e3808;
          *(xunknown4 *)pxVar6 = 0;
          pxVar6[1] = iVar11;
          iVar14 = func_0x00011d3011a0(pxVar2,xVar5);
          goto joined_r0x00011d2e3294;
        }
        goto code_r0x00011d2e2d9c;
      }
    }
    else {
      xStack_d3c = 0;
      xStack_d44 = 0;
      xStack_d2c = 0;
      xStack_d34 = 0;
      func_0x00011d301150(&xStack_1020,axStack_127c);
    }
code_r0x00011d2e3088:
    func_0x00011d301040(2,xStack_12f8,xStack_12f4,acStack_144);
  }
code_r0x00011d2e30a8:
  func_0x00011d3364c0(iVar11);
  func_0x00011d2eb760();
  xStack_1358 = 0;
  func_0x00011cf145a0(3,xRam000000011d2e3828,0x1b9,aiStack_d20,&xStack_12f8,&xStack_1020,axStack_127c,
                      pxRam000000011d2e37c8,&xStack_1358,axStack_134c,axStack_133c);
  iVar11 = iRam000000011d2e37f8;
  if (param_3 == 0) {
    if (param_1 != 0xd) {
      return;
    }
  }
  else {
    if (param_1 == 0xb) {
      func_0x00011ca370a4(param_3,iRam000000011d2e37e0 + 8,0x178);
      return;
    }
    if (param_1 == 0xc) {
      func_0x00011ca370a4(param_3 + 0x178,iRam000000011d2e37f8 + 8,0x40);
      *(xunknown4 *)(param_3 + 0x1b8) = *(xunknown4 *)(iVar11 + 0x48);
      *(xunknown2 *)(param_3 + 0x1bc) = *(xunknown2 *)(iVar11 + 0x4c);
      func_0x00011ca370a4(param_3 + 0x1c0,xRam000000011d2e3808,0x3b0);
      func_0x00011d1fea20(iStack_1068,0);
      iVar14 = func_0x00011d1feca0();
      *(bool *)(param_3 + 0x570) = iVar14 != 0;
      func_0x00011d1fea20(iStack_1060,0);
      iVar14 = func_0x00011d1feca0();
      *(bool *)(param_3 + 0x571) = iVar14 != 0;
      return;
    }
    if (param_1 != 0xd) {
      return;
    }
    func_0x00011ca370a4(param_3 + 0x578,iRam000000011d2e3820 + 8,0x58);
  }
  func_0x00011d303770(iRam000000011d2e3820,iRam000000011d2e37f8);
  return;
}
