
void F_896D00(uint4 param_1,xunknown4 param_2,int4 param_3,int4 *param_4,int4 *param_5,uint2 *param_6,
             xunknown4 *param_7,xunknown8 param_8,xunknown8 param_9,xunknown1 param_10,xunknown1 param_11,
             xunknown1 param_12,xunknown1 param_13,xunknown1 param_14,xunknown1 param_15)

{
  xunknown4 xVar1;
  int8 iVar2;
  xunknown1 axStack_44 [4];
  xunknown1 axStack_40 [4];
  int4 iStack_3c;
  xunknown1 axStack_38 [2];
  xunknown1 xStack_36;
  int4 iStack_30;
  int4 iStack_2c;
  int4 *piStack_28;
  xunknown8 xStack_20;
  int4 iStack_c;
  int4 iStack_8;
  
  if (param_1 < 0x44) {
    iVar2 = iRam000000011d2cd078 + (uint8)param_1 * 0x1b88;
  }
  else {
    iVar2 = iRam000000011d2cd078;
  }
  func_0x00011ca3625c(iVar2,0,0x1b88);
  func_0x00011d303cd0(param_3,param_10,param_12,param_7,param_4 + 2,iVar2 + 100);
  func_0x00011d303d20(param_3,iVar2 + 0x54,param_7);
  func_0x00011d303d70(param_3,iVar2 + 0x5c);
  func_0x00011d303db0(param_3,iVar2 + 0x70);
  func_0x00011d303de0(param_3,iVar2 + 0x78,param_4,param_6);
  func_0x00011d303e30(param_3,iVar2 + 0xa8);
  func_0x00011d303df0(param_3,iVar2 + 0x44,iVar2 + 0x8d8,param_4,param_6,param_7,param_8,param_2);
  func_0x00011d303e60(param_3,iVar2 + 0xaa);
  func_0x00011d304830(param_3,iVar2 + 0xaa,iVar2 + 0x8d8);
  func_0x00011d3ae2c0(*(xunknown8 *)(param_7 + 2),axStack_38);
  xVar1 = *param_7;
  func_0x00011d3ae2e0(xVar1,&iStack_30);
  func_0x00011d3ae2f0(xVar1,(int8)&xStack_20 + 4);
  iStack_c = *param_4 - (uint4)*param_6;
  iStack_8 = param_4[1] - (uint4)param_6[2];
  func_0x00011d303ec0(param_3,param_10,param_11,&iStack_30,xStack_36,iVar2 + 0xc4);
  func_0x00011d304090(param_3,param_13,iVar2 + 0xf4);
  func_0x00011d304140(param_3,*(xunknown1 *)(iVar2 + 0xc5),&iStack_30,param_4,param_6,param_2,xStack_36,param_13,
                      param_14,iVar2 + 0xf8);
  func_0x00011d3048f0(param_3,iVar2 + 0xc4,iVar2 + 0x1318);
  func_0x00011d303e80(param_3,iVar2 + 0xb0,iVar2 + 0x1318,param_4,param_6,param_7,param_8,param_2);
  func_0x00011d3b7170(param_3,param_7,param_4,param_6,&iStack_30,iVar2 + 300);
  func_0x00011d304340(param_3,iVar2 + 0x6c8);
  func_0x00011d304360(param_3,iVar2 + 0x6cc);
  func_0x00011d23a220(param_2,param_3,param_6,param_10);
  func_0x00011d23a4c0(param_3,param_2,*(xunknown8 *)(param_7 + 2));
  if (param_5 == (int4 *)0x0) {
    iStack_30 = param_4[2];
    *(int4 *)(iVar2 + 0x6f0) = iStack_30;
    iStack_2c = param_4[3];
    *(int4 *)(iVar2 + 0x6f4) = iStack_2c;
  }
  else {
    iStack_30 = *param_5;
    *(int4 *)(iVar2 + 0x6f0) = iStack_30;
    iStack_2c = param_5[1];
    *(int4 *)(iVar2 + 0x6f4) = iStack_2c;
  }
  func_0x00011d23a510(param_2,param_4 + 2,&iStack_30);
  iStack_3c = param_3;
  iStack_30 = param_3;
  piStack_28 = param_4;
  xStack_20 = param_7;
  func_0x00011d2285d0(axStack_44,iVar2 + 0x880);
  func_0x00011d228510(&iStack_3c,iVar2 + 0x7b4);
  func_0x00011d227b60(&iStack_30,iVar2 + 0x7e8);
  func_0x00011d228440(axStack_40,iVar2 + 0x6f8);
  func_0x00011d228650(axStack_38,iVar2 + 0x898);
  if (*(char *)(param_7 + 0x1b) == '\0') {
    func_0x00011d304790(param_3,param_10,param_9,iVar2 + 0x8c8);
  }
  *(xunknown1 *)(iVar2 + 0x6ec) = param_15;
  *(xunknown1 *)(iVar2 + 0x6ed) = param_15;
  return;
}
