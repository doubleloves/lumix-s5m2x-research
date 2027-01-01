
void F_4EBDA0(int8 param_1,char param_2,xunknown4 param_3)

{
  int8 iVar1;
  int8 iVar2;
  int8 iVar3;
  uint1 uVar4;
  uint1 uVar5;
  xunknown1 xVar6;
  char cVar7;
  char cVar8;
  xunknown4 xVar9;
  xunknown4 xVar10;
  int4 iVar11;
  xunknown8 xVar12;
  uint1 uVar13;
  xunknown4 xVar14;
  uint1 auStack_d0 [44];
  xunknown4 xStack_a4;
  char cStack_94;
  xunknown4 xStack_88;
  
  iVar1 = param_1 + 0x78;
  xVar6 = func_0x00011d211d80();
  *(xunknown1 *)(param_1 + 0x301) = xVar6;
  func_0x00011d27b220(param_1);
  func_0x00011d27b0f0();
  func_0x00011d27a060(param_1);
  func_0x00011d279520(param_1);
  func_0x00011cf14d60(iVar1,*(xunknown1 *)(param_1 + 0x72));
  if (param_2 == '\0') {
    xVar9 = 0x67;
    if (*(char *)(param_1 + 0x73) != '\0') {
      xVar9 = 100;
    }
    xVar14 = *(xunknown4 *)(param_1 + 0x108);
  }
  else if (*(char *)(param_1 + 0x73) == '\0') {
    xVar9 = 0x67;
    xVar14 = *(xunknown4 *)(param_1 + 0x108);
  }
  else {
    xVar14 = 0;
    xVar9 = 100;
  }
  xVar10 = func_0x00011d27ad30(param_1);
  func_0x00011d278820(param_2);
  xVar6 = func_0x00011d27ad40(param_1,xVar14,xVar10);
  *(xunknown1 *)(param_1 + 0x304) = xVar6;
  if (*pcRam000000011cf22170 == '\0') {
    func_0x00011d215a80(xVar10,xVar14,param_1 + 0x2f0);
    iVar2 = param_1 + 0x270;
    func_0x00011d27a2a0(xVar10,iVar1,param_1 + 0x260,iVar2,param_1 + 0x280);
    func_0x00011d27a580();
    func_0x00011d27a750(iVar1,iVar2,param_1 + 0x2b0,param_1 + 0x2c0,param_1 + 0x290,param_1 + 0x2a0,
                        *(xunknown2 *)(param_1 + 0x110));
    func_0x00011d27b430(iVar2,param_1 + 0x2d0);
    func_0x00011d27b460(param_1 + 0x280,param_1 + 0x2e0);
  }
  func_0x00011cf186c0(0);
  xVar10 = func_0x00011cf22470(param_3);
  F_4EBA20(0,xVar10,param_1,xVar9,auStack_d0);
  cVar8 = param_2;
  xStack_a4 = xVar14;
  if (param_2 == '\0') {
    cVar8 = func_0x00011d2d0eb0();
    if (cVar8 != '\0') {
      cVar8 = '\0';
      goto code_r0x00011cf21e88;
    }
    cVar8 = '\0';
    if (auStack_d0[0] == 0) goto code_r0x00011cf21f7c;
    cVar7 = func_0x00011d27eb90();
    if ((cVar7 == '\0') && (cVar7 = func_0x00011d2722a0(iVar1), cVar7 == '\0')) {
      xStack_88 = *(xunknown4 *)(param_1 + 0x11c);
    }
    else {
      xStack_88 = 0;
    }
    cStack_94 = func_0x00011d2dce70();
  }
  else {
code_r0x00011cf21e88:
    auStack_d0[0] = 0;
    xStack_88 = 0;
    if ((param_2 == '\0') || (cStack_94 = param_2, *(char *)(param_1 + 0x164) != '\0')) {
code_r0x00011cf21f7c:
      xStack_88 = 0;
      cStack_94 = func_0x00011d2dce70();
    }
  }
  func_0x00011d2dceb0();
  xVar12 = func_0x00011d2762f0(auStack_d0,param_1 + 0x161);
  func_0x00011ca370a4(param_1 + 0x168,xVar12,0xf8);
  iVar1 = param_1 + 600;
  iVar11 = func_0x00011d36e3e0();
  iVar2 = param_1 + 0xd8;
  cVar7 = func_0x00011d272230(iVar2);
  if ((((cVar7 == '\0') && (cVar7 = func_0x00011d2721f0(iVar2), cVar7 == '\0')) || (iVar11 != 0)) ||
     (uVar13 = 1, *(char *)(param_1 + 0x10c) != '\0')) {
    uVar13 = 0;
  }
  cVar7 = func_0x00011d2720f0(iVar2);
  iVar3 = param_1 + 0xa8;
  if (((cVar7 == '\0') || (cVar7 = func_0x00011d272110(iVar3), cVar7 == '\0')) || (*(char *)(param_1 + 0x10c) != '\0')
     ) {
    cVar7 = func_0x00011d272110(iVar2);
    uVar4 = 0;
    if (cVar7 != '\0') {
      cVar7 = func_0x00011d2720f0(iVar3);
      uVar4 = 0;
      uVar5 = 0;
      if (cVar7 != '\0') goto code_r0x00011cf220b4;
    }
code_r0x00011cf21f28:
    cVar7 = func_0x00011d272180(iVar3);
    if (cVar7 != '\0' || (bool)(uVar13 | iVar11 - 2U < 5 | uVar4)) goto code_r0x00011cf21fb8;
code_r0x00011cf21f44:
    cVar7 = func_0x00011d2dcee0(iVar1);
    if (cVar7 != '\0') {
code_r0x00011cf21fcc:
      uVar13 = 1;
      goto code_r0x00011cf21fd0;
    }
  }
  else {
    cVar7 = func_0x00011d272110(iVar2);
    if ((cVar7 != '\0') && (cVar7 = func_0x00011d2720f0(iVar3), cVar7 != '\0')) {
      uVar5 = 1;
code_r0x00011cf220b4:
      uVar4 = uVar5;
      if (*(char *)(param_1 + 0x10c) != '\0') goto code_r0x00011cf21f28;
    }
    func_0x00011d272180(iVar3);
code_r0x00011cf21fb8:
    cVar7 = func_0x00011cf32c40();
    if (cVar7 != '\0') goto code_r0x00011cf21f44;
    if (*(char *)(param_1 + 0x10c) != '\0') goto code_r0x00011cf21fcc;
    cVar7 = func_0x00011d2dcee0(iVar1);
    uVar13 = 5;
    if (cVar7 != '\0') goto code_r0x00011cf21fd0;
    cVar7 = func_0x00011d2dcf00(iVar1,5);
    uVar13 = 2;
    if (cVar7 != '\0') goto code_r0x00011cf21fd0;
    cVar7 = func_0x00011d2dcef0(iVar1,2);
    if (cVar7 != '\0') {
      cVar7 = func_0x00011d2dcf00(iVar1);
      uVar13 = 3;
      if (cVar7 == '\0') goto code_r0x00011cf21fd0;
    }
  }
  uVar13 = auStack_d0[0] ^ 1;
code_r0x00011cf21fd0:
  func_0x00011d277ba0(param_1,uVar13,cVar8);
  func_0x00011d263290(param_1);
  func_0x00011d279410(param_1);
  return;
}
