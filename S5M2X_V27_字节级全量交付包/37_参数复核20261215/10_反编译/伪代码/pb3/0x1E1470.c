
xunknown8 F_1E1470(int8 param_1,uint4 param_2,xunknown8 param_3,int8 *param_4,int4 *param_5,xunknown8 *param_6,
                  uint4 *param_7)

{
  uint4 uVar1;
  xunknown8 xVar2;
  char cVar3;
  xunknown8 xVar4;
  int8 iVar5;
  int4 iStack_54;
  int4 iStack_50;
  int4 iStack_4c;
  int4 iStack_48;
  xunknown4 xStack_44;
  int4 iStack_40;
  uint4 uStack_3c;
  int4 iStack_38;
  xunknown1 axStack_30 [16];
  int8 iStack_20;
  
  xVar2 = xRam000000011f9c92f0;
  if (*(int8 *)(param_1 + 0x58) == 0) {
    func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96b7c0,0x39);
    return 1;
  }
  if (*(char *)(param_1 + 0x90) == '\0') {
    func_0x00011f686e80(axStack_30);
    cVar3 = func_0x00011f5f7270(param_1,&iStack_40,axStack_30,param_2,&iStack_54);
    if (cVar3 == '\0') {
      *param_5 = 0;
      *param_7 = 0;
      return 0;
    }
    *param_4 = iStack_20;
    *param_5 = iStack_38;
    uVar1 = (iStack_38 + 0x2bU & 0xffffffe0) + iStack_54;
    *param_7 = uVar1;
    if (param_2 < uVar1) {
      func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96b7c0,0x58);
      func_0x00011f686a90(param_1,0x11f9c9468,param_2,*param_7);
      *param_5 = 0;
      *param_7 = 0;
      xVar4 = 0;
    }
    else if (iStack_40 == 0x1e0) {
      func_0x00011f686a90(param_1,0x11f9c94d0,*(xunknown8 *)(*(int8 *)(param_1 + 0x58) + 0x10),iStack_38,uStack_3c);
      *(xunknown4 *)param_6 = 1;
      *(uint4 *)((int8)param_6 + 4) = (uint4)(*(int4 *)(param_1 + 0x8c) != 0);
      *(uint4 *)(param_6 + 1) = uStack_3c / 0x2d;
      uVar1 = *(int4 *)(param_1 + 0x8c) + 1;
      if (*(uint4 *)(param_1 + 0x88) <= uVar1) {
        uVar1 = 0;
      }
      *(uint4 *)(param_1 + 0x8c) = uVar1;
      iVar5 = func_0x00011f686f60(axStack_30,4);
      *param_4 = iVar5;
      xVar4 = 0;
      *param_5 = *param_5 + -4;
    }
    else if (iStack_40 == 0x1e1) {
      iVar5 = func_0x00011f5f6f30(param_1,&iStack_50,&iStack_4c,&iStack_48,&xStack_44,axStack_30,iStack_38);
      *param_4 = iVar5;
      if (iVar5 == 0) {
        func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96b7c0,0x65);
        xVar4 = 1;
      }
      else {
        func_0x00011f686a90(param_1,0x11f9c9490,*(xunknown8 *)(*(int8 *)(param_1 + 0x58) + 0x10),iStack_38,iStack_54);
        *(xunknown4 *)(param_6 + 1) = 0;
        *param_6 = xRam000000011f9c5578;
        *param_5 = iStack_4c;
        *param_7 = iStack_50 + iStack_48 + iStack_4c + iStack_54 + 0xc;
        *(xunknown1 *)(param_1 + 0x90) = 1;
        *(xunknown4 *)(param_1 + 0x94) = xStack_44;
        xVar4 = 0;
        *(uint4 *)(param_1 + 0x98) = ((iStack_38 + 0x2bU & 0xffffffe0) + iStack_54) - *param_7;
      }
    }
    else if (iStack_40 == 0x1c0) {
      func_0x00011f686a90(param_1,0x11f9c9518,*(xunknown8 *)(*(int8 *)(param_1 + 0x58) + 0x10),iStack_38,uStack_3c);
      xVar4 = 0;
      *param_6 = xRam000000011f9c92f8;
      *(uint4 *)(param_6 + 1) = uStack_3c / 0x2d;
    }
    else {
      func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96b7c0,0x8c);
      func_0x00011f686a90(param_1,0x11f9c9560,*(xunknown8 *)(*(int8 *)(param_1 + 0x58) + 0x10),iStack_40);
      xVar4 = 0;
    }
  }
  else {
    *param_4 = *(int8 *)(*(int8 *)(param_1 + 0x58) + 0x10);
    xVar4 = 0;
    *param_5 = *(int4 *)(param_1 + 0x94);
    *param_7 = *(uint4 *)(param_1 + 0x98);
    *(xunknown1 *)(param_1 + 0x90) = 0;
    *(xunknown4 *)(param_6 + 1) = 0;
    *param_6 = xVar2;
  }
  return xVar4;
}
