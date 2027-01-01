
void F_3E7980(xunknown4 param_1,xunknown4 param_2,int4 param_3,xunknown4 param_4)

{
  char cVar1;
  uint1 uVar2;
  xunknown2 xVar3;
  xunknown4 xVar4;
  xunknown4 xVar5;
  char cStack_2e;
  xunknown1 xStack_2d;
  xunknown4 xStack_2c;
  xunknown4 xStack_28;
  xunknown4 xStack_24;
  xunknown4 xStack_20;
  xunknown4 xStack_1c;
  xunknown4 xStack_18;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  xunknown4 xStack_c;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  cStack_2e = '\0';
  xStack_2c = 0;
  xStack_28 = 0;
  xStack_24 = 0;
  xStack_20 = 0;
  xStack_1c = 0;
  xStack_18 = 0;
  xStack_14 = 0;
  xStack_10 = 0;
  xStack_c = 0;
  xStack_8 = 0;
  xStack_4 = 0;
  xStack_2d = 0;
  func_0x00011ce3f3c0(1,xRam000000011ce1dac8,param_1,param_2,param_3,param_4);
  func_0x00011ce1d6e0(1,0);
  xVar4 = func_0x00011ce1df20();
  xVar5 = func_0x00011ce20950();
  xVar3 = func_0x00011ce02710(xVar4,xVar5);
  func_0x00011ce029e0(&cStack_2e,&xStack_2d);
  xVar5 = func_0x00011ca37a4c(5);
  xVar4 = xStack_24;
  if (param_3 < 0) {
    param_3 = 0;
  }
  xStack_24._3_1_ = SUB41(xVar4,3);
  xStack_24._0_3_ = CONCAT12(xStack_2d,CONCAT11(2,(char)param_3));
  xStack_2c = param_1;
  xStack_28 = param_2;
  cVar1 = func_0x00011ce06040(1);
  xStack_24 = CONCAT13(cVar1,(unkbyte3)xStack_24);
  xStack_20 = CONCAT31(xStack_20._1_3_,cStack_2e);
  uVar2 = 0;
  if (cVar1 == '\0' && cStack_2e == '\0') {
    uVar2 = func_0x00011ce06020();
    uVar2 = uVar2 ^ 1;
  }
  xStack_20 = (uint4)CONCAT11(uVar2,(xunknown1)xStack_20);
  xStack_1c = CONCAT31(xStack_1c._1_3_,1);
  xStack_8 = CONCAT22(xStack_8._2_2_,xVar3);
  xStack_18 = 0;
  xStack_14 = 0;
  xStack_10 = param_1;
  xStack_c = param_2;
  xStack_4 = param_4;
  func_0x00011ca36c9c(5,xVar5);
  func_0x00011ce1e110(&xStack_2c);
  return;
}
