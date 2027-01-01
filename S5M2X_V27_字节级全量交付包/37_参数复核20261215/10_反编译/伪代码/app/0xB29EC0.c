
uint8 F_B29EC0(int8 param_1,int8 param_2)

{
  uint4 uVar1;
  int4 iVar2;
  uint8 uVar3;
  xunknown8 xVar4;
  uint8 uStack_20;
  uint4 uStack_18;
  int4 iStack_14;
  xunknown1 axStack_10 [4];
  xunknown8 xStack_c;
  
  if (*(int4 *)(param_1 + 0xd0) == 0) {
    if (param_2 == 0) {
      return 0xffffffff;
    }
    uVar3 = func_0x00011d568690(*(xunknown8 *)(param_1 + 0x10),param_2,&uStack_20);
    if ((int4)uVar3 < 0) {
      return uVar3;
    }
    func_0x00011d56a8a0(*(xunknown8 *)(param_1 + 0x10),uStack_20,&uStack_20);
    uVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x400,
                                uStack_20 & 0xffffffff);
    if ((int4)uVar3 < 0) {
      return uVar3;
    }
    uVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x410,
                                uStack_20 & 0xffffffff);
    if ((int4)uVar3 < 0) {
      return uVar3;
    }
    uVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x404,
                                uStack_20 & 0xffffffff);
    if ((int4)uVar3 < 0) {
      return uVar3;
    }
    uVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x408,
                                uStack_20 & 0xffffffff);
    if ((int4)uVar3 < 0) {
      return uVar3;
    }
    uVar1 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x40c,
                                uStack_20 & 0xffffffff);
    if (0 < (int4)uVar1) {
      uVar1 = 0;
    }
    return (uint8)uVar1;
  }
  if ((*(int4 *)(param_1 + 0x80) != 0) && (*(int4 *)(param_1 + 0x8c) != 2)) {
    uStack_18 = 0;
    if (*(int4 *)(param_1 + 0x8c) == 1) {
      uVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x388,&uStack_18);
      iVar2 = (int4)uVar3;
    }
    else {
      uVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x18c,&uStack_18);
      iVar2 = (int4)uVar3;
    }
    if (iVar2 < 0) {
      return uVar3;
    }
    if ((~uStack_18 & 1) != 0) {
      *(xunknown4 *)(param_1 + 0xb8) = *(xunknown4 *)(param_1 + 0x18c);
      *(int4 *)(*(int8 *)(param_1 + 400) + 4) = *(int4 *)(param_1 + 0x228) + 1;
      if (*(int4 *)(param_1 + 0x8c) == 1) {
        xVar4 = *(xunknown8 *)(*(int8 *)(*(int8 *)(param_1 + 8) + 0x38) + 0x50);
        uVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x38c,
                                    *(xunknown4 *)(param_1 + 0x280));
        if ((int4)uVar3 < 0) {
          return uVar3;
        }
        uVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x390,
                                    *(xunknown4 *)(param_1 + 0x284));
        if ((int4)uVar3 < 0) {
          return uVar3;
        }
        uVar3 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x394,1);
        if ((int4)uVar3 < 0) {
          return uVar3;
        }
        uVar3 = func_0x00011d568690(*(xunknown8 *)(param_1 + 0x10),xVar4,&uStack_20);
        if ((int4)uVar3 < 0) {
          return uVar3;
        }
        func_0x00011d56a8a0(*(xunknown8 *)(param_1 + 0x10),uStack_20,&uStack_20);
        if ((uStack_20 & 0x3f) != 0) {
          return 0xffffffec;
        }
        if ((uStack_20 >> 0x20 & 0xffffff00) != 0) {
          return 0xfffffff3;
        }
        func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x39c,uStack_20 & 0xffffffff
                           );
        func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x398,uStack_20 & 0xffffffff
                           );
        func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x3a0,0xffffffff);
      }
      uVar3 = F_B23D30(param_1,*(xunknown4 *)(param_1 + 0x178),*(xunknown4 *)(param_1 + 0x188));
      if ((int4)uVar3 < 0) {
        return uVar3;
      }
      func_0x00011d569d30(axStack_10);
      uVar1 = 0;
      uStack_18 = *(uint4 *)(param_1 + 0x178);
      iStack_14 = *(int4 *)(param_1 + 0x188) + uStack_18;
      iVar2 = 1;
      xStack_c = 0;
      func_0x00011d545da0(param_1 + 0x100,&uStack_18);
      while( true ) {
        func_0x00011d568c30(*(xunknown8 *)(param_1 + 0x10),iVar2);
        uVar3 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),4,&uStack_18);
        if ((int4)uVar3 < 0) {
          return uVar3;
        }
        uVar1 = uVar1 + iVar2;
        iVar2 = iVar2 * 2;
        if (*(uint4 *)(*(int8 *)(param_1 + 8) + 0xf0) <= uVar1) break;
        if ((uStack_18 & 1) != 0) {
          if (*(int4 *)(param_1 + 0x8c) == 1) {
            uVar1 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x388);
            if (0 < (int4)uVar1) {
              uVar1 = 0;
            }
            return (uint8)uVar1;
          }
          uVar1 = func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x18c,1);
          if (0 < (int4)uVar1) {
            uVar1 = 0;
          }
          return (uint8)uVar1;
        }
      }
      F_B29320(param_1);
      func_0x00011d54bf00(*(xunknown8 *)(*(int8 *)(param_1 + 8) + 0x20));
      return 0xffffffe5;
    }
  }
  return 0;
}
