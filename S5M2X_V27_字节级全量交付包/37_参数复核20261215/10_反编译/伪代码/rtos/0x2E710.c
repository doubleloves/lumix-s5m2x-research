
int4 F_2E710(uint4 param_1,int4 param_2)

{
  uint4 uVar1;
  int8 iVar2;
  xunknown8 xVar3;
  int4 iVar4;
  code *pcVar5;
  xunknown8 xVar6;
  
  if (param_1 < 0x15) {
    if (-2 < param_2) {
      iVar4 = func_0x00010f955430();
      if (iVar4 != 0) {
        if (((*(uint2 *)*pxRam000000010f954a58 >> 2 & 1) != 0) &&
           (pcVar5 = (code *)func_0x00010f94ed80(), pcVar5 != (code *)0x0)) {
          (*pcVar5)(xRam000000010f954a78,100,xRam000000010f954a60,iVar4);
        }
        return 1;
      }
      if (*piRam000000010f954a80 == 0) {
        if (param_1 != 0x14) {
          iVar4 = func_0x00010f956df0();
          if (iVar4 == 0) {
            *(uint4 *)(iRam000000010f954a90 + 0x20a4) =
                 *(uint4 *)(iRam000000010f954a90 + 0x20a4) & 0xffff0000 |
                 *(uint4 *)(iRam000000010f954a90 + 0x20a4) & 0x3fff | 0x8000;
            func_0x00010f9568c0(param_1,1);
            iVar4 = func_0x00010f956e70(0);
            if (iVar4 == 0) {
              return 0;
            }
            if (((*(uint2 *)*pxRam000000010f954a58 >> 2 & 1) != 0) &&
               (pcVar5 = (code *)func_0x00010f94ed80(), pcVar5 != (code *)0x0)) {
              (*pcVar5)(xRam000000010f954a98,0x7b,xRam000000010f954a60,iVar4,param_1);
            }
          }
          else if (((*(uint2 *)*pxRam000000010f954a58 >> 2 & 1) != 0) &&
                  (pcVar5 = (code *)func_0x00010f94ed80(), pcVar5 != (code *)0x0)) {
            (*pcVar5)(xRam000000010f954a88,0x6f,xRam000000010f954a60,iVar4,param_1);
          }
          func_0x00010f955540(param_1);
          return iVar4;
        }
        iVar4 = func_0x00010f956df0(1);
        xVar3 = xRam000000010f954aa8;
        iVar2 = iRam000000010f954aa0;
        if (iVar4 != 0) {
          if (((*(uint2 *)*pxRam000000010f954a58 >> 2 & 1) != 0) &&
             (pcVar5 = (code *)func_0x00010f94ed80(), pcVar5 != (code *)0x0)) {
            (*pcVar5)(xRam000000010f954a88,0x84,xRam000000010f954a60,iVar4,0x14);
          }
          func_0x00010f955540(0x14);
          return iVar4;
        }
        uVar1 = *(uint4 *)(iRam000000010f954aa0 + 0x3fe144);
        xVar6 = func_0x00010f94cab0(xRam000000010f954aa8);
        *(uint4 *)(iVar2 + 0x3fe144) = *(uint4 *)(iVar2 + 0x3fe144) & 0xffffff00 | uVar1 >> 0x18 | 1;
        func_0x00010f94cb00(xVar3);
        func_0x00010f94ca18(xVar6);
        func_0x00010f9568c0(0x14,1);
        iVar4 = func_0x00010f956e70(1);
        if (iVar4 != 0) {
          if (((*(uint2 *)*pxRam000000010f954a58 >> 2 & 1) != 0) &&
             (pcVar5 = (code *)func_0x00010f94ed80(), pcVar5 != (code *)0x0)) {
            (*pcVar5)(xRam000000010f954a98,0x93,xRam000000010f954a60,iVar4,0x14);
          }
          func_0x00010f955540(0x14);
          return iVar4;
        }
      }
      return 0;
    }
    if (((*(uint2 *)*pxRam000000010f954a58 >> 2 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00010f94ed80(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000010f954a70,0x5d,xRam000000010f954a60,param_2);
      return 2;
    }
  }
  else if (((*(uint2 *)*pxRam000000010f954a58 >> 2 & 1) != 0) &&
          (pcVar5 = (code *)func_0x00010f94ed80(), pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000010f954a68,0x58,xRam000000010f954a60,param_1);
  }
  return 2;
}
