
xunknown4 F_AF3610(uint4 param_1)

{
  uint4 uVar1;
  int8 iVar2;
  int4 iVar3;
  code *pcVar4;
  xunknown4 xVar5;
  
  iVar2 = iRam000000011d529880;
  if (param_1 < 0x20) {
    uVar1 = 1 << (uint8)(param_1 & 0x1f);
    if ((uVar1 & *(uint4 *)(iRam000000011d529880 + 0x3ff018)) == 0) {
      return 0;
    }
    iVar3 = func_0x00011ca3667c(*pxRam000000011d529888,0x14);
    if (iVar3 == 0) {
      iVar3 = 100;
      *(uint4 *)(iVar2 + 0x3ff040) = uVar1;
      *(uint4 *)(iVar2 + 0x3ff010) = *(uint4 *)(iVar2 + 0x3ff010) | 0x20;
      *(uint4 *)(iVar2 + 0x3ff000) = *(uint4 *)(iVar2 + 0x3ff000) | 0xaa02;
      do {
        if ((*(uint4 *)(iVar2 + 0x3ff00c) >> 5 & 1) != 0) break;
        func_0x00011ca377ec(10000);
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      xVar5 = 0;
      if ((*(uint4 *)(iRam000000011d529880 + 0x3ff00c) >> 5 & 1) == 0) {
        if (((*(uint2 *)*pxRam000000011d529860 >> 2 & 1) != 0) &&
           (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
          (*pcVar4)(xRam000000011d529898,0xa4,xRam000000011d529870,xRam000000011d529868);
        }
        xVar5 = 0x20013;
      }
      *(uint4 *)(iRam000000011d529880 + 0x3ff010) = *(uint4 *)(iRam000000011d529880 + 0x3ff010) | 0x20;
      iVar3 = func_0x00011ca372f4(*pxRam000000011d529888);
      if (iVar3 == 0 || iVar3 == -0x2b) {
        return xVar5;
      }
      if (((*(uint2 *)*pxRam000000011d529860 >> 2 & 1) != 0) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d5298a0,0xae,xRam000000011d529870,param_1,iVar3);
      }
    }
    else if (((*(uint2 *)*pxRam000000011d529860 >> 2 & 1) != 0) &&
            (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d529890,0x81,xRam000000011d529870,param_1,iVar3);
      return 0x20002;
    }
    xVar5 = 0x20002;
  }
  else {
    if (((*(uint2 *)*pxRam000000011d529860 >> 2 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d529878,0x70,xRam000000011d529870,xRam000000011d529868);
    }
    xVar5 = 0x20001;
  }
  return xVar5;
}
