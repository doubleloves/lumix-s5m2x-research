
void F_3E70B0(xunknown4 param_1,xunknown4 param_2,int4 param_3,xunknown8 param_4,xunknown4 param_5,xunknown4 param_6,
             xunknown4 param_7,xunknown8 param_8)

{
  xunknown1 xVar1;
  uint1 uVar2;
  char cVar3;
  xunknown4 xVar4;
  int4 iVar5;
  uint4 uVar6;
  xunknown4 xVar7;
  xunknown8 xStack_50;
  xunknown8 xStack_48;
  xunknown8 xStack_40;
  xunknown8 xStack_38;
  xunknown4 xStack_2c;
  xunknown4 xStack_28;
  xunknown4 xStack_24;
  uint4 uStack_20;
  uint4 uStack_1c;
  xunknown4 xStack_18;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  uint4 uStack_8;
  xunknown4 xStack_4;
  
  xStack_50 = 0;
  xStack_48 = 0;
  xStack_40 = 0;
  xStack_38 = 0;
  xStack_2c = 0;
  xStack_28 = 0;
  xStack_24 = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  xStack_18 = 0;
  xStack_14 = 0;
  xStack_10 = 0;
  xStack_c = 0;
  uStack_8 = 0;
  xStack_4 = 0;
  xVar4 = func_0x00011ce65f00();
  func_0x00011ce3f3c0(1,xRam000000011ce1d3c0,param_1,param_2,param_3,param_4,param_5,param_6,param_8,xVar4);
  iVar5 = func_0x00011ce65f00();
  if (iVar5 == 4) {
    return;
  }
  iVar5 = func_0x00011ce65f00();
  if ((iVar5 == 2) || (iVar5 = func_0x00011ce65f00(), iVar5 == 3)) {
    func_0x00011ce1d6e0(1,0);
    func_0x00011ce223f0(5);
    xVar4 = func_0x00011ca37a4c(5);
    iVar5 = func_0x00011ce65f00();
    if (iVar5 != 2) goto code_r0x00011ce1d1a0;
code_r0x00011ce1d2bc:
    iVar5 = func_0x00011ce22640();
    if (iVar5 == 1) {
      xStack_2c = *pxRam000000011ce1d3c8;
      xStack_28 = *pxRam000000011ce1d3d0;
      goto code_r0x00011ce1d1b4;
    }
  }
  else {
    func_0x00011ce223f0(5);
    xVar4 = func_0x00011ca37a4c(5);
    iVar5 = func_0x00011ce65f00();
    if (iVar5 == 2) goto code_r0x00011ce1d2bc;
code_r0x00011ce1d1a0:
    iVar5 = func_0x00011ce65f00();
    if (iVar5 == 3) goto code_r0x00011ce1d2bc;
  }
  xStack_2c = param_1;
  xStack_28 = param_2;
code_r0x00011ce1d1b4:
  uVar6 = xStack_24 >> 0x10;
  xVar1 = 4;
  if (param_3 != 4) {
    xVar1 = 2;
  }
  xStack_24._0_2_ = CONCAT11(2,xVar1);
  xStack_24 = CONCAT22((int2)uVar6,(xunknown2)xStack_24) & 0xff00ffff;
  xVar1 = func_0x00011ce06040(0);
  xStack_24 = CONCAT13(xVar1,(unkbyte3)xStack_24);
  uVar2 = func_0x00011ce06520();
  uStack_20 = (uint4)uVar2;
  uStack_1c = uStack_1c & 0xffffff00;
  cVar3 = func_0x00011ce1cc40();
  if (cVar3 == '\0') {
    uVar6 = func_0x00011ce06270();
    if (uVar6 < 0x14) {
                    /* WARNING: Could not recover jumptable at 0x00011ce1d328. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int8)*(char *)(iRam000000011ce1d3d8 + (uint8)uVar6) * 4 + 0x11ce1d32c))();
      return;
    }
    xVar7 = func_0x00011ce06270();
    func_0x00011d3c1460(0,xVar7,xRam000000011ce1d3e0,0xf2);
    xStack_18 = 0;
  }
  else {
    iVar5 = func_0x00011ce65f00();
    if ((iVar5 == 2) || (iVar5 = func_0x00011ce65f00(), iVar5 == 3)) {
      xStack_18 = 6;
    }
    else {
      xStack_18 = 0;
    }
  }
  uStack_8 = uStack_8 & 0xffff0000;
  xStack_14 = 6;
  xStack_10 = param_1;
  xStack_c = param_2;
  xStack_4 = param_7;
  func_0x00011ca36c9c(5,xVar4);
  func_0x00011ce1e110(&xStack_2c);
  xVar4 = func_0x00011ca37a4c(5);
  xStack_40 = CONCAT71(xStack_40._1_7_,1);
  xStack_48 = CONCAT44(param_6,param_5);
  xStack_50 = param_4;
  xStack_38 = param_8;
  func_0x00011ca36c9c(5,xVar4);
  func_0x00011ce1e310(&xStack_50);
  return;
}
