
xunknown8 F_1D5890(int8 *param_1,xunknown4 *param_2,int8 param_3,xunknown1 param_4)

{
  xunknown1 xVar1;
  char cVar2;
  xunknown4 xVar3;
  int4 iVar4;
  xunknown8 xVar5;
  int8 *piVar6;
  xunknown8 *pxVar7;
  xunknown8 xStack_478;
  xunknown8 xStack_470;
  xunknown1 axStack_468 [8];
  xunknown8 xStack_460;
  xunknown4 xStack_458;
  xunknown4 xStack_454;
  xunknown1 axStack_450 [1104];
  
  xVar5 = func_0x00011f61ca80(param_4);
  func_0x00011f686a90(param_1,0x11f9c6cf8,xVar5);
  if (*(int8 *)(param_2 + 0x22) == 0) {
    xVar5 = 0x51;
  }
  else {
    piVar6 = (int8 *)func_0x00011f5f23e0();
    if (piVar6 == (int8 *)0x0) {
      xVar5 = 0x55;
    }
    else {
      (**(code **)(*piVar6 + 0x18))(piVar6,1,*param_2,param_2[0x76],0x1e,0);
      param_1[9] = 0;
      *(xunknown4 *)((int8)param_1 + 0xc4) = param_2[0x20];
      *(xunknown4 *)((int8)param_1 + 0xcc) = param_2[0x1c];
      xVar1 = func_0x00011f639540(*(xunknown8 *)(param_2 + 0x22));
      *(xunknown1 *)(param_1 + 10) = xVar1;
      *(xunknown4 *)((int8)param_1 + 0xa4) = param_2[5];
      *(xunknown4 *)(param_1 + 0x15) = param_2[7];
      *(bool *)((int8)param_1 + 0x51) = param_2[0x9b] - 1 < 2;
      *(xunknown4 *)((int8)param_1 + 0xac) = param_2[0xa0];
      param_1[0x17] = 0;
      *(xunknown4 *)(param_1 + 0x18) = 0;
      *(xunknown4 *)(param_1 + 0x19) = param_2[0x1b];
      xVar3 = *param_2;
      *(xunknown4 *)(param_1 + 0x1a) = xVar3;
      xVar3 = func_0x00011f5d3080(xVar3,param_2 + 0x24);
      *(xunknown4 *)(param_1 + 0xc) = xVar3;
      cVar2 = func_0x00011f5eb7e0(param_1,param_2);
      if (cVar2 == '\0') {
        xVar5 = 0x6b;
      }
      else {
        if (*(code **)(*param_1 + 0xe8) != (code *)0x11f7e8530) {
          (**(code **)(*param_1 + 0xe8))(param_1,param_2);
        }
        func_0x00011f41611c(axStack_450,0,0x450);
        func_0x00011f41611c(axStack_468,0,0x18);
        func_0x00011f5eb660(param_1,axStack_450,param_2,param_4);
        if (*(code **)(*param_1 + 0x140) != (code *)0x11f7e88a0) {
          (**(code **)(*param_1 + 0x140))(param_1,axStack_450,param_2);
        }
        axStack_468[0] = func_0x00011f7fd7d0(*(xunknown8 *)(param_3 + 0x28));
        pxVar7 = (xunknown8 *)*param_1;
        xStack_454 = 0;
        xStack_458 = *(xunknown4 *)(param_3 + 0x20);
        xStack_460 = *(xunknown8 *)(param_3 + 0x28);
        if ((code *)pxVar7[0x20] != (code *)0x11f7e8550) {
          xStack_454 = (*(code *)pxVar7[0x20])(param_1,param_2);
          pxVar7 = (xunknown8 *)*param_1;
        }
        if ((code *)*pxVar7 == (code *)0x11f7e7610) {
          xVar3 = (xunknown4)param_1[1];
        }
        else {
          xVar3 = (*(code *)*pxVar7)(param_1);
        }
        func_0x00011f66eb30(axStack_450,axStack_468,xVar3);
        iVar4 = func_0x00011f589610(param_1 + 0xb,axStack_450,axStack_468);
        xVar5 = func_0x00011f66e9b0();
        func_0x00011f686a90(param_1,0x11f9c5fd0,xVar5,param_1[0xb]);
        if (iVar4 == 0) {
          xStack_478 = 0;
          if (*(code **)(*param_1 + 0x150) == (code *)0x11f5e8f60) {
            xStack_478 = *(xunknown8 *)(param_3 + 0x10);
          }
          else {
            (**(code **)(*param_1 + 0x150))(param_1,&xStack_478,param_3);
          }
          iVar4 = func_0x00011f5898d0(param_1[0xb],xStack_478);
          func_0x00011f686a90(param_1,0x11f9c6f80,xStack_478,iVar4);
          if (iVar4 == 0) {
            xStack_470 = 0;
            if (*(code **)(*param_1 + 0x158) == (code *)0x11f5e8f70) {
              xStack_470 = *(xunknown8 *)(param_3 + 8);
            }
            else {
              (**(code **)(*param_1 + 0x158))(param_1,&xStack_470,param_3);
            }
            iVar4 = func_0x00011f589860(param_1[0xb],xStack_470);
            func_0x00011f686a90(param_1,0x11f9c6f98,xStack_470,iVar4);
            if (iVar4 == 0) {
              return 0;
            }
            xVar5 = 0x97;
          }
          else {
            xVar5 = 0x8c;
          }
          func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f9695c8,xVar5);
          (**(code **)(*param_1 + 0x30))(param_1);
          return 1;
        }
        xVar5 = 0x82;
      }
    }
  }
  func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f9695c8,xVar5);
  return 1;
}
