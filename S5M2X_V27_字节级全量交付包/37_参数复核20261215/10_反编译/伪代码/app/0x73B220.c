
void F_73B220(char param_1,xunknown8 param_2,int8 param_3,int8 param_4,uint4 param_5,uint4 param_6,xunknown8 param_7,
             xunknown8 param_8,xunknown8 param_9,xunknown2 param_10,xunknown1 param_11,xunknown1 param_12,
             uint4 param_13)

{
  xunknown4 xVar1;
  uint4 uVar2;
  uint4 uVar3;
  int4 iVar4;
  xunknown8 xVar5;
  int2 iVar6;
  uint8 uVar7;
  int4 iStack_3c;
  xunknown1 axStack_28 [40];
  
  uVar7 = 0;
  iStack_3c = (int4)((uint8)param_8 >> 0x20);
  uVar3 = func_0x00011d2c0c20(param_10);
  *pxRam000000011d171418 = 1;
  uVar2 = 0;
  if (param_13 != 0) {
    uVar2 = (iStack_3c * param_6) / param_13;
  }
  uVar2 = uVar2 + 0x1ff & 0xfffffe00;
  iVar6 = 0;
  do {
    xVar5 = func_0x00011d269900(param_3 + uVar7,iVar6,uVar2,param_7,
                                CONCAT44(iStack_3c,(param_6 >> 7) * (uVar3 & 0xffff)),param_9,param_10,param_11,
                                param_12,param_13);
    uVar7 = (uint8)(uint4)((int4)uVar7 + (int4)xVar5);
    iVar6 = iVar6 + 1;
  } while ((int4)xVar5 != 0);
  xVar1 = *pxRam000000011d171420;
  if (param_1 == '\0') {
    func_0x00011ca3665c(xVar1);
    iVar4 = func_0x00011d1fd1d0(axStack_28,param_2,1);
    if (iVar4 == 0) {
      func_0x00011d1fceb0(axStack_28,param_3,uVar7);
      if (param_13 != 0) {
code_r0x00011d171390:
        uVar3 = 0;
        do {
          func_0x00011d1fceb0(axStack_28,param_4,uVar2);
          param_4 = param_4 + (uint8)param_5;
          uVar3 = uVar3 + 1;
        } while (uVar3 != param_13);
        func_0x00011d1fd190(axStack_28);
        func_0x00011ca36c3c(xVar1);
        if (param_1 == '\0') goto code_r0x00011d171328;
        goto code_r0x00011d1713d0;
      }
      func_0x00011d1fd190(axStack_28);
    }
    func_0x00011ca36c3c(xVar1);
  }
  else {
    func_0x00011ca36b0c(xVar5,0x33);
    func_0x00011ca3665c(xVar1);
    iVar4 = func_0x00011d1fd1d0(axStack_28,param_2,1);
    if (iVar4 == 0) {
      func_0x00011d1fceb0(axStack_28,param_3,uVar7);
      if (param_13 != 0) goto code_r0x00011d171390;
      func_0x00011d1fd190(axStack_28);
    }
    func_0x00011ca36c3c(xVar1);
code_r0x00011d1713d0:
    func_0x00011ca36b0c(0,0);
  }
code_r0x00011d171328:
  *pxRam000000011d171418 = 0;
  return;
}
