
void F_8A0900(int8 param_1,int8 param_2,xunknown2 param_3,xunknown8 param_4)

{
  xunknown4 xVar1;
  int4 iVar2;
  char cVar3;
  uint1 uVar4;
  int4 *piVar5;
  char cVar6;
  uint4 uVar7;
  xunknown4 xVar8;
  int8 iVar9;
  uint4 auStack_168 [2];
  int8 iStack_160;
  int8 iStack_158;
  xunknown4 xStack_150;
  xunknown8 xStack_148;
  xunknown8 xStack_140;
  xunknown8 xStack_138;
  xunknown8 xStack_130;
  xunknown8 xStack_128;
  int4 *piStack_120;
  xunknown8 xStack_118;
  xunknown1 axStack_110 [12];
  xunknown4 xStack_104;
  int4 iStack_100;
  xunknown8 xStack_88;
  xunknown8 xStack_80;
  int4 iStack_48;
  int4 iStack_44;
  xunknown8 xStack_40;
  xunknown8 xStack_38;
  xunknown8 xStack_30;
  char cStack_28;
  
  cVar3 = *(char *)(param_1 + 0x11c);
  xVar8 = 700;
  xVar1 = *(xunknown4 *)(param_1 + 0x8c);
  iVar2 = *(int4 *)(iRam000000011d2d6be0 + 0xc084);
  cVar6 = func_0x00011d280500();
  if ((cVar6 == '\0') && (*(int4 *)(param_1 + 0x124) != 8)) {
    cVar6 = func_0x00011d280610(param_1);
    xVar8 = 1000;
    if (cVar6 == '\0') {
      cVar6 = func_0x00011d280620(param_1);
      xVar8 = 300;
      if (cVar6 == '\0') {
        xVar8 = 200;
      }
    }
  }
  auStack_168[0] = 0;
  iStack_160 = 0;
  func_0x00011ca3625c(axStack_110,0,0x110);
  iVar9 = func_0x00011d336410();
  auStack_168[0] = func_0x00011d2e5a20(xVar1);
  auStack_168[0] = auStack_168[0] & 0xff;
  if (iVar2 == 0) {
    func_0x00011d2846c0(param_1);
  }
  func_0x00011d2d6770(param_1);
  func_0x00011d282960();
  xStack_104 = func_0x00011d3003b0(xRam000000011d2d6be8);
  iStack_100 = func_0x00011d26cab0();
  func_0x00011d2e8d90(param_1,iVar9,xVar8,param_3,param_4,axStack_110);
  func_0x00011d2e9840(axStack_110,&iStack_158);
  func_0x00011d2e8d10(param_1);
  func_0x00011d2e8d60(param_1);
  if (cVar3 != '\0') {
    func_0x00011d2f2660(*(xunknown4 *)(iStack_158 + 0x18));
  }
  func_0x00011d278eb0(0);
  func_0x00011d2697f0();
  func_0x00011cf1a820();
  func_0x00011d300890();
  func_0x00011d300c00(param_2,auStack_168);
  if (iVar9 == 0) {
code_r0x00011d2d6a44:
    uVar4 = *(uint1 *)(iRam000000011d2d6bf0 + 0x18809);
  }
  else {
    if (*(char *)(iStack_158 + 0x6c) == '\0') {
      func_0x00011d300890();
      func_0x00011d300230(iVar9,xStack_150);
      goto code_r0x00011d2d6a44;
    }
    func_0x00011d300890();
    func_0x00011d3364c0(iVar9);
    uVar4 = *(uint1 *)(iRam000000011d2d6bf0 + 0x18809);
  }
  uVar7 = uVar4 & 0xf;
  if ((uVar4 & 0xf) == 0) {
    *piRam000000011d2d6bf8 = 0;
    xStack_148 = 0;
    xStack_140 = 0;
    xStack_138 = 0;
    xStack_130 = 0;
    xStack_128 = 0;
    piStack_120 = (int4 *)0x0;
    xStack_118 = 0;
    if (iStack_100 == -1) goto code_r0x00011d2d6a64;
    iVar9 = func_0x00011d26cae0();
    piVar5 = piRam000000011d2d6bf8;
    if ((((*(char *)(iVar9 + 0x120) == '\0') || (*(char *)(iVar9 + 0x121) == '\0')) ||
        (*(char *)(iVar9 + 0x122) == '\0')) || (*(char *)(iVar9 + 0x123) == '\0')) goto code_r0x00011d2d6a64;
    xStack_148 = xStack_88;
    xStack_140 = xStack_80;
    if (cStack_28 == '\0') {
      xStack_138 = CONCAT44(iStack_44,iStack_48);
      xStack_130 = xStack_40;
    }
    else {
      xStack_130 = xStack_30;
      xStack_138._4_4_ = (int4)((uint8)xStack_38 >> 0x20);
      xStack_138 = CONCAT44(xStack_138._4_4_ + iStack_44,iStack_48 + (int4)xStack_38);
    }
    xStack_128 = CONCAT44(xStack_104,iStack_100);
    *piRam000000011d2d6bf8 = iStack_100;
    piStack_120 = piVar5;
    xStack_118 = xRam000000011d2d6c00;
    uVar7 = func_0x00011cdc04e0(&xStack_148);
  }
  if (uVar7 == 1) {
    func_0x00011d2e7e50(iStack_100);
  }
code_r0x00011d2d6a64:
  func_0x00011d2f9aa0();
  iStack_160 = iStack_158 + 0x18;
  func_0x00011d300c00(param_2 + 0x10,auStack_168);
  func_0x00011d2d67f0(param_4,param_1);
  func_0x00011d303440(*(xunknown4 *)(iStack_158 + 0x18));
  return;
}
