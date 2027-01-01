
xunknown1 F_1E1270(xunknown8 param_1,int4 *param_2,int8 param_3,uint4 param_4,xunknown4 *param_5)

{
  char cVar1;
  int4 iVar2;
  xunknown8 xVar3;
  int8 iVar4;
  
  func_0x00011f41611c(param_2,0,0xc);
  *param_5 = 0;
  if (param_4 < 0xc) {
    xVar3 = 0xdc;
  }
  else {
    iVar4 = *(int8 *)(param_3 + 0x10);
    if (iVar4 != 0) {
      iVar2 = func_0x00011f5f6e80(param_1,iVar4,*(xunknown8 *)(param_3 + 0x18),*(xunknown4 *)(param_3 + 0x20),0);
      *param_2 = iVar2;
      if ((0x21 < iVar2 - 0x1c0U) || ((1L << ((uint8)(iVar2 - 0x1c0U) & 0x3f) & 0x300000001U) == 0)) {
        func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96b750,0xee);
        cVar1 = func_0x00011f5f70c0(param_1,*(xunknown8 *)(param_3 + 0x10),param_4,*(xunknown8 *)(param_3 + 0x18),
                                    *(xunknown4 *)(param_3 + 0x20),param_5);
        if (cVar1 == '\0') {
          func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96b750,0xf0);
          return 0;
        }
        iVar4 = func_0x00011f686f60(param_3,*param_5);
      }
      iVar2 = func_0x00011f5f6e80(param_1,iVar4,*(xunknown8 *)(param_3 + 0x18),*(xunknown4 *)(param_3 + 0x20),0);
      *param_2 = iVar2;
      xVar3 = func_0x00011f686f60(param_3,4);
      iVar2 = func_0x00011f5f6e80(param_1,xVar3,*(xunknown8 *)(param_3 + 0x18),*(xunknown4 *)(param_3 + 0x20),0);
      param_2[1] = iVar2;
      xVar3 = func_0x00011f686f60(param_3,4);
      iVar2 = func_0x00011f5f6e80(param_1,xVar3,*(xunknown8 *)(param_3 + 0x18),*(xunknown4 *)(param_3 + 0x20),0);
      param_2[2] = iVar2;
      func_0x00011f686f60(param_3,4);
      return 1;
    }
    xVar3 = 0xe2;
  }
  func_0x00011f682100(0xffffffff,0x11f9c3c98,0x11f96b750,xVar3);
  return 0;
}
