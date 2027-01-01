
xunknown8 F_ACECC0(uint4 param_1,int4 param_2,int4 param_3)

{
  int4 iVar1;
  code *pcVar2;
  xunknown4 xStack_8;
  xunknown4 xStack_4;
  
  if (param_1 < 4) {
    if (param_2 == 0) {
      xStack_8 = 0;
    }
    else {
      if (param_2 != 1) {
        if ((*(uint2 *)*pxRam000000011d504e48 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar2 = (code *)func_0x00011ca368dc();
        if (pcVar2 == (code *)0x0) {
          return 2;
        }
        (*pcVar2)(xRam000000011d504e60,0xab5,xRam000000011d504e50,param_2);
        return 2;
      }
      xStack_8 = 1;
    }
    if (param_3 == 0) {
      xStack_4 = 0;
    }
    else {
      if (param_3 != 1) {
        if ((*(uint2 *)*pxRam000000011d504e48 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar2 = (code *)func_0x00011ca368dc();
        if (pcVar2 == (code *)0x0) {
          return 2;
        }
        (*pcVar2)(xRam000000011d504e68,0xac3,xRam000000011d504e50,param_3);
        return 2;
      }
      xStack_4 = 1;
    }
    iVar1 = func_0x00011dad2220(param_1,&xStack_8);
    if (iVar1 == 0) {
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011d504e48 >> 2 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d504e70,0xac9,xRam000000011d504e50,iVar1);
    }
  }
  else if (((*(uint2 *)*pxRam000000011d504e48 >> 2 & 1) != 0) &&
          (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d504e58,0xaa6,xRam000000011d504e50,param_1);
    return 2;
  }
  return 2;
}
