
void F_9920A0(int2 *param_1)

{
  uint4 uVar1;
  char cVar2;
  int8 iVar3;
  int2 *piVar4;
  uint8 uVar5;
  int2 *piVar6;
  int2 iVar7;
  xunknown1 axStack_b40 [4];
  xunknown4 xStack_b3c;
  xunknown4 xStack_b34;
  xunknown1 axStack_af0 [4];
  xunknown4 xStack_aec;
  uint1 uStack_ae8;
  xunknown1 xStack_ae7;
  uint1 uStack_ae6;
  uint1 uStack_ae5;
  xunknown1 xStack_ae4;
  xunknown1 xStack_ae3;
  xunknown1 xStack_ae2;
  xunknown1 xStack_ae1;
  xunknown1 xStack_ae0;
  xunknown1 xStack_adf;
  xunknown1 xStack_ade;
  xunknown1 xStack_add;
  xunknown1 xStack_adc;
  xunknown1 xStack_adb;
  xunknown1 xStack_ada;
  xunknown1 xStack_ad9;
  xunknown1 xStack_ad8;
  int2 iStack_ad6;
  int2 iStack_ad4;
  xunknown2 xStack_ad2;
  xunknown1 xStack_ad0;
  xunknown4 xStack_acc;
  xunknown1 xStack_ac8;
  xunknown1 xStack_ac7;
  xunknown1 xStack_ac6;
  xunknown1 xStack_ac5;
  xunknown1 xStack_ac4;
  xunknown1 axStack_ac2 [208];
  xunknown1 axStack_9f2 [208];
  xunknown1 xStack_922;
  int2 iStack_920;
  int2 iStack_91e;
  int2 iStack_91c;
  int2 iStack_91a;
  char cStack_918;
  xunknown1 xStack_917;
  int2 iStack_916;
  xunknown4 xStack_914;
  xunknown4 xStack_910;
  xunknown1 xStack_90c;
  xunknown4 xStack_908;
  int2 iStack_904;
  int2 iStack_902;
  xunknown1 xStack_900;
  int2 iStack_8fe;
  int2 iStack_8fc;
  int2 iStack_8fa;
  int2 iStack_8f8;
  int2 iStack_8f6;
  int2 iStack_8f4;
  int2 iStack_8f2;
  int2 iStack_8f0;
  xunknown2 xStack_8ee;
  xunknown1 xStack_8ec;
  xunknown1 xStack_8e8;
  xunknown4 xStack_8e4;
  xunknown1 axStack_8e0 [8];
  xunknown2 xStack_8d8;
  int2 iStack_8d6;
  int2 iStack_8d4;
  int2 iStack_8d2;
  int2 iStack_8d0;
  int2 iStack_8ce;
  int2 iStack_8cc;
  xunknown4 xStack_8c8;
  xunknown4 xStack_8c4;
  xunknown4 xStack_8c0;
  xunknown4 xStack_8bc;
  xunknown1 xStack_8b8;
  xunknown1 xStack_8b7;
  xunknown2 axStack_8b6 [8];
  int2 iStack_8a6;
  xunknown1 xStack_8a4;
  xunknown1 xStack_8a3;
  int2 aiStack_8a2 [4];
  int2 aiStack_89a [4];
  int2 aiStack_892 [4];
  int2 iStack_88a;
  xunknown1 xStack_888;
  xunknown1 xStack_887;
  xunknown1 xStack_886;
  xunknown1 xStack_885;
  xunknown1 axStack_884 [2048];
  xunknown1 axStack_84 [4];
  xunknown1 xStack_80;
  xunknown1 xStack_7f;
  xunknown1 xStack_7e;
  xunknown1 xStack_7d;
  xunknown4 xStack_7c;
  xunknown4 xStack_78;
  xunknown4 xStack_74;
  xunknown4 xStack_70;
  xunknown1 xStack_6c;
  xunknown1 xStack_6b;
  xunknown1 xStack_6a;
  xunknown1 xStack_65;
  xunknown1 xStack_64;
  xunknown4 xStack_60;
  xunknown1 axStack_50 [16];
  xunknown4 xStack_40;
  xunknown4 xStack_3c;
  xunknown1 xStack_38;
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown2 xStack_20;
  xunknown8 xStack_18;
  xunknown1 xStack_10;
  xunknown8 xStack_c;
  
  uVar1 = *(uint4 *)(param_1 + 0x124);
  if (uVar1 == 6) {
code_r0x00011d3c85b0:
    iVar7 = 0;
  }
  else if (uVar1 < 7) {
    if (uVar1 == 2) {
      iVar7 = -0x155;
    }
    else if (uVar1 < 3) {
      iVar7 = -0x200;
      if ((uVar1 != 0) && (iVar7 = -0x1ab, uVar1 != 1)) goto code_r0x00011d3c8598;
    }
    else {
      iVar7 = -0x55;
      if (uVar1 < 5) {
        iVar7 = -0x100;
      }
      if (uVar1 == 4) {
        iVar7 = -0xab;
      }
    }
  }
  else if (uVar1 == 9) {
    iVar7 = 0x100;
  }
  else if (uVar1 < 10) {
    iVar7 = 0x55;
    if ((uVar1 != 7) && (iVar7 = 0xab, uVar1 != 8)) goto code_r0x00011d3c8598;
  }
  else {
    iVar7 = 0x1ab;
    if ((uVar1 != 0xb) && ((iVar7 = 0x155, 10 < uVar1 && (iVar7 = 0x200, uVar1 != 0xc)))) {
code_r0x00011d3c8598:
      func_0x00011d3c1460(0,uVar1,xRam000000011d3c8678,0x637);
      goto code_r0x00011d3c85b0;
    }
  }
  iVar7 = iVar7 + *(int2 *)(iRam000000011d3c8680 + 0x3802);
  func_0x00011d36fd20(0,axStack_b40);
  axStack_af0[0] = 9;
  uStack_ae8 = *(uint1 *)(param_1 + 0x116);
  uVar5 = (uint8)uStack_ae8;
  xStack_ae7 = (uint1)(uStack_ae8 - 10) < 2;
  uStack_ae6 = (uint1)(0x402081000 >> (uVar5 & 0x3f)) & 1;
  if (0x22 < uStack_ae8) {
    uStack_ae6 = 0;
  }
  xStack_ae4 = *(xunknown1 *)((int8)param_1 + 0x23d);
  xStack_ae3 = (xunknown1)param_1[0x11f];
  xStack_aec = 0;
  uStack_ae5 = uStack_ae8;
  if ((uint1)(uStack_ae8 - 10) < 2) {
    xStack_ae3 = func_0x00011d3c6eb0();
    xStack_ae0 = func_0x00011d3c6eb0((char)param_1[0x120]);
    uVar5 = (uint8)uStack_ae8;
  }
  else {
    xStack_ae0 = (xunknown1)param_1[0x120];
  }
  if (((uint4)uVar5 < 0x1f) && ((0x42022018UL >> (uVar5 & 0x3f) & 1) != 0)) {
    xStack_ae2 = 10;
    xStack_adf = *(xunknown1 *)((int8)param_1 + 0x241);
    xStack_ade = 10;
    xStack_ae1 = *(xunknown1 *)((int8)param_1 + 0x23f);
  }
  else {
    xStack_ae1 = 10;
    xStack_adf = 0;
    xStack_ade = (xunknown1)param_1[0x121];
    xStack_ae2 = *(xunknown1 *)((int8)param_1 + 0x23f);
  }
  xStack_add = 2;
  xStack_adc = (xunknown1)param_1[0x11e];
  xStack_adb = (xunknown1)param_1[0x11c];
  xStack_ada = 0xf;
  xStack_ad9 = *(xunknown1 *)((int8)param_1 + 0x181);
  xStack_ad8 = (xunknown1)param_1[0x126];
  iStack_ad6 = param_1[0x127];
  iStack_ad4 = param_1[0x128];
  xStack_ad2 = 0;
  xStack_ad0 = (xunknown1)param_1[0x9a];
  xStack_ac8 = *(xunknown1 *)((int8)param_1 + 0x135);
  xStack_ac7 = (xunknown1)param_1[0x9b];
  xStack_ac6 = (xunknown1)param_1[0x130];
  xStack_ac4 = (xunknown1)param_1[0x6a6];
  xStack_922 = (xunknown1)*(xunknown4 *)(param_1 + 0x6a4);
  xStack_acc = 0;
  xStack_ac5 = xStack_ac6;
  if (param_1[3] < param_1[5]) {
    if (param_1[2] < param_1[4]) {
      iStack_920 = param_1[5] - param_1[3];
      iStack_91e = param_1[4] - param_1[2];
      goto code_r0x00011d3c8254;
    }
  }
  func_0x00011d3c1440(0,xRam000000011d3c8678,0x7a0);
  iStack_920 = *param_1;
  iStack_91e = param_1[1];
code_r0x00011d3c8254:
  iStack_91c = param_1[0x9c];
  iStack_91a = param_1[0x9d];
  cStack_918 = (char)param_1[0x9e];
  xStack_917 = 0;
  if (cStack_918 != '\0') {
    xStack_917 = func_0x00011d3c7520(xStack_ac5,(char)param_1[0xc0]);
  }
  iStack_916 = param_1[0x9f];
  xStack_914 = *(xunknown4 *)(param_1 + 0xa0);
  xStack_910 = *(xunknown4 *)(param_1 + 0xa2);
  xStack_90c = (xunknown1)param_1[0xa4];
  xStack_908 = *(xunknown4 *)(param_1 + 0xa6);
  iStack_904 = param_1[0xa8];
  iStack_902 = param_1[0xa9];
  xStack_900 = (xunknown1)param_1[0xaa];
  iStack_8fe = param_1[0xab];
  iStack_8fc = param_1[0xac];
  iStack_8fa = param_1[0xad];
  iStack_8f8 = param_1[0xae];
  iStack_8f6 = iVar7 + param_1[0xaf];
  if (-1 < iVar7) {
    iStack_8f6 = param_1[0xaf];
  }
  iStack_8f4 = param_1[0xb2];
  iStack_8f2 = param_1[0xb3];
  xStack_38 = 1;
  iStack_8f0 = iVar7 + iStack_8f4;
  xStack_8ee = 0;
  xStack_8e8 = (xunknown1)param_1[0xb4];
  xStack_8e4 = 0x10000;
  func_0x00011cd2ac40(axStack_8e0);
  xStack_8d8 = func_0x00011cd50040(0x100,(int4)iVar7);
  cVar2 = (char)param_1[0x11c];
  iStack_8d6 = iVar7;
  if (cVar2 == '\x01') {
    xStack_8ec = 1;
  }
  else {
    xStack_8ec = 0;
    if (((cVar2 != '\0') && (xStack_8ec = 2, cVar2 != '\x02')) && (xStack_8ec = 3, cVar2 != '\x03')) {
      func_0x00011d3c1460(0,cVar2,xRam000000011d3c8678,0x654);
      xStack_8ec = 0;
    }
  }
  iStack_8d4 = param_1[0x8a8];
  iStack_8d2 = param_1[0x8a9];
  iStack_8d0 = param_1[0x8aa];
  iStack_8ce = param_1[0x8ab];
  iStack_8cc = param_1[0x8ac];
  xStack_8c8 = *(xunknown4 *)(param_1 + 0x108);
  xStack_8c4 = *(xunknown4 *)(param_1 + 0x10a);
  xStack_8c0 = *(xunknown4 *)(param_1 + 0x10c);
  xStack_8bc = *(xunknown4 *)(param_1 + 0x10e);
  xStack_8b8 = *(xunknown1 *)((int8)param_1 + 0x169);
  xStack_8b7 = (xunknown1)param_1[0xb5];
  iVar3 = 0;
  do {
    *(xunknown2 *)((int8)axStack_8b6 + iVar3) = *(xunknown2 *)((int8)param_1 + iVar3 + 0x16c);
    iVar3 = iVar3 + 2;
  } while (iVar3 != 0x10);
  iStack_8a6 = param_1[0xbf];
  xStack_8a4 = (xunknown1)param_1[0xc0];
  xStack_8a3 = (xunknown1)param_1[0xc1];
  piVar4 = param_1 + 0xc2;
  piVar6 = aiStack_8a2;
  do {
    *piVar6 = *piVar4;
    piVar6[4] = piVar4[4];
    piVar6[8] = piVar4[8];
    piVar4 = piVar4 + 1;
    piVar6 = piVar6 + 1;
  } while (param_1 + 0xc6 != piVar4);
  iStack_88a = param_1[0xce];
  xStack_888 = (xunknown1)param_1[0xcf];
  xStack_886 = (xunknown1)param_1[0xd0];
  xStack_887 = *(xunknown1 *)((int8)param_1 + 0x19f);
  xStack_885 = *(xunknown1 *)((int8)param_1 + 0x1a1);
  xStack_80 = 0;
  xStack_7f = 0;
  xStack_7e = 0;
  xStack_7d = 0;
  xStack_6c = 0;
  xStack_6b = 0;
  xStack_6a = 0;
  xStack_65 = 0;
  xStack_64 = 0;
  xStack_7c = 8;
  xStack_78 = xStack_b3c;
  xStack_74 = xStack_b34;
  xStack_70 = 1;
  xStack_60 = 0xffffffff;
  func_0x00011ce744a0(0,0,0,param_1 + 0x9a,axStack_50);
  xStack_40 = 0x107;
  xStack_3c = func_0x00011d3c7ad0(*(xunknown4 *)(param_1 + 0x8b2),0,0,xStack_ac4,0);
  xStack_20 = 0;
  xStack_10 = 0;
  xStack_30 = 0;
  xStack_28 = 0x3f800000;
  xStack_18 = *(xunknown8 *)(param_1 + 300);
  xStack_c = 0;
  func_0x00011d3c71d0(axStack_af0,param_1 + 0x134,axStack_ac2,axStack_9f2,axStack_884,axStack_84);
  func_0x00011d239a20(axStack_af0);
  return;
}
