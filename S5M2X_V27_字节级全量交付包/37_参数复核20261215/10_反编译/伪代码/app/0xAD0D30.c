
xunknown8 F_AD0D30(uint4 param_1,int4 *param_2)

{
  int4 iVar1;
  code *pcVar2;
  xunknown8 xStack_50;
  xunknown8 xStack_48;
  xunknown4 xStack_40;
  xunknown4 xStack_3c;
  xunknown4 xStack_38;
  xunknown1 xStack_34;
  int4 iStack_30;
  xunknown8 xStack_2c;
  xunknown8 xStack_24;
  xunknown8 xStack_1c;
  xunknown8 xStack_14;
  xunknown2 xStack_c;
  xunknown2 xStack_a;
  xunknown2 xStack_8;
  xunknown2 xStack_6;
  xunknown2 xStack_4;
  xunknown2 xStack_2;
  
  if (7 < param_1) {
    if ((*(uint2 *)*pxRam000000011d5071e0 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar2 = (code *)func_0x00011ca368dc();
    if (pcVar2 == (code *)0x0) {
      return 2;
    }
    (*pcVar2)(xRam000000011d5071f0,0x1c6e,xRam000000011d5071e8,param_1);
    return 2;
  }
  if (*param_2 == 0) {
    xStack_40 = 0;
  }
  else {
    if (*param_2 != 1) {
      if ((*(uint2 *)*pxRam000000011d5071e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar2 = (code *)func_0x00011ca368dc();
      if (pcVar2 == (code *)0x0) {
        return 2;
      }
      (*pcVar2)(xRam000000011d5071f8,0x1c7a,xRam000000011d5071e8,*param_2);
      return 2;
    }
    xStack_40 = 1;
  }
  if (param_2[1] == 1) {
    iVar1 = param_2[2];
    xStack_3c = 1;
  }
  else {
    if (param_2[1] != 0) {
      if ((*(uint2 *)*pxRam000000011d5071e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar2 = (code *)func_0x00011ca368dc();
      if (pcVar2 == (code *)0x0) {
        return 2;
      }
      (*pcVar2)(xRam000000011d507200,0x1c85,xRam000000011d5071e8,param_2[1]);
      return 2;
    }
    xStack_3c = 0;
    iVar1 = param_2[2];
  }
  if (iVar1 == 0) {
    xStack_38 = 0;
  }
  else {
    if (iVar1 != 1) {
      if ((*(uint2 *)*pxRam000000011d5071e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar2 = (code *)func_0x00011ca368dc();
      if (pcVar2 == (code *)0x0) {
        return 2;
      }
      (*pcVar2)(xRam000000011d507208,0x1c90,xRam000000011d5071e8,param_2[2]);
      return 2;
    }
    xStack_38 = 1;
  }
  xStack_34 = (xunknown1)param_2[3];
  iVar1 = func_0x00011dac5ea0(param_1,&xStack_40);
  if (iVar1 == 0) {
    iStack_30 = param_2[4];
    if (iStack_30 == 0) {
      iStack_30 = 0;
    }
    else if ((iStack_30 != 1) && (iStack_30 != 2)) {
      if ((*(uint2 *)*pxRam000000011d5071e0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar2 = (code *)func_0x00011ca368dc();
      if (pcVar2 == (code *)0x0) {
        return 2;
      }
      (*pcVar2)(xRam000000011d507218,0x1ca8,xRam000000011d5071e8,param_2[4]);
      return 2;
    }
    xStack_2c = 0x100000000;
    if (param_2[5] == 1) {
      xStack_2c = 1;
    }
    xStack_1c = 0x100;
    if (param_2[7] != 1) {
      xStack_1c = 0x10000000000;
    }
    xStack_c = (xunknown2)param_2[8];
    xStack_a = (xunknown2)param_2[6];
    xStack_8 = *(xunknown2 *)((int8)param_2 + 0x1a);
    xStack_24 = 0x10;
    if (param_2[9] != 1) {
      xStack_24 = 0x1000000000;
    }
    xStack_14 = 0x1000;
    if (param_2[0xb] != 1) {
      xStack_14 = 0x100000000000;
    }
    xStack_6 = (xunknown2)param_2[0xc];
    xStack_4 = (xunknown2)param_2[10];
    xStack_2 = *(xunknown2 *)((int8)param_2 + 0x2a);
    iVar1 = func_0x00011dac5f60(param_1,&iStack_30);
    if (iVar1 == 0) {
      xStack_50 = xRam000000011d507228;
      xStack_48 = xRam000000011d507230;
      iVar1 = func_0x00011dabc900(&xStack_50);
      if (iVar1 == 0) {
        xStack_50 = xRam000000011d507240;
        xStack_48 = xRam000000011d507248;
        iVar1 = func_0x00011dabca10(&xStack_50);
        if (iVar1 == 0) {
          xStack_50 = xRam000000011d507258;
          xStack_48 = xRam000000011d507260;
          iVar1 = func_0x00011dabcb20(&xStack_50);
          if (iVar1 == 0) {
            return 0;
          }
          if (((*(uint2 *)*pxRam000000011d5071e0 >> 2 & 1) != 0) &&
             (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
            (*pcVar2)(xRam000000011d507268,0x1cf3,xRam000000011d5071e8,iVar1);
            return 2;
          }
        }
        else if (((*(uint2 *)*pxRam000000011d5071e0 >> 2 & 1) != 0) &&
                (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
          (*pcVar2)(xRam000000011d507250,0x1cea,xRam000000011d5071e8,iVar1);
          return 2;
        }
      }
      else if (((*(uint2 *)*pxRam000000011d5071e0 >> 2 & 1) != 0) &&
              (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
        (*pcVar2)(xRam000000011d507238,0x1ce1,xRam000000011d5071e8,iVar1);
        return 2;
      }
    }
    else if (((*(uint2 *)*pxRam000000011d5071e0 >> 2 & 1) != 0) &&
            (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d507220,0x1cd8,xRam000000011d5071e8,iVar1);
      return 2;
    }
  }
  else if (((*(uint2 *)*pxRam000000011d5071e0 >> 2 & 1) != 0) &&
          (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d507210,0x1c9a,xRam000000011d5071e8,iVar1);
    return 2;
  }
  return 2;
}
