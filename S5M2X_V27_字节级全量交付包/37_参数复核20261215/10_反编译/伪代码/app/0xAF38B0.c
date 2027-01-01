
xunknown4 F_AF38B0(uint4 param_1)

{
  uint4 uVar1;
  int8 iVar2;
  xunknown4 *pxVar3;
  int4 iVar4;
  int4 iVar5;
  code *pcVar6;
  xunknown4 xVar7;
  
  pxVar3 = pxRam000000011d529d08;
  if (0x1f < param_1) {
    if ((*(uint2 *)*pxRam000000011d529ce0 >> 2 & 1) == 0) {
      return 0x20001;
    }
    pcVar6 = (code *)func_0x00011ca368dc();
    if (pcVar6 == (code *)0x0) {
      return 0x20001;
    }
    (*pcVar6)(xRam000000011d529cf8,0xc5,xRam000000011d529cf0,xRam000000011d529ce8);
    return 0x20001;
  }
  uVar1 = 1 << (uint8)(param_1 & 0x1f);
  if ((uVar1 & *(uint4 *)(iRam000000011d529d00 + 0x3ff018)) != 0) {
    return 0;
  }
  if (param_1 - 0x19 < 2) {
    iVar4 = func_0x00011ca3667c(*pxRam000000011d529d08,500);
    if (iVar4 != 0) {
      if (((*(uint2 *)*pxRam000000011d529ce0 >> 2 & 1) != 0) &&
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        (*pcVar6)(xRam000000011d529d38,0xd5,xRam000000011d529cf0,param_1,0,iVar4);
      }
code_r0x00011d529aa8:
      if (iVar4 == -0x32) {
        return 0x20013;
      }
      return 0x20001;
    }
    iVar4 = func_0x00011ca3667c(pxVar3[1],500);
    if (iVar4 != 0) {
      if (((*(uint2 *)*pxRam000000011d529ce0 >> 2 & 1) != 0) &&
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        (*pcVar6)(xRam000000011d529d38,0xd5,xRam000000011d529cf0,param_1,1,iVar4);
      }
      func_0x00011ca372f4(*pxRam000000011d529d08);
      goto code_r0x00011d529aa8;
    }
  }
  iVar4 = func_0x00011ca3667c(*pxRam000000011d529d10,0x14);
  iVar2 = iRam000000011d529d00;
  if (iVar4 == 0) {
    iVar4 = 100;
    *(uint4 *)(iRam000000011d529d00 + 0x3ff020) = uVar1;
    *(uint4 *)(iVar2 + 0x3ff010) = *(uint4 *)(iVar2 + 0x3ff010) | 0x10;
    *(uint4 *)(iVar2 + 0x3ff000) = *(uint4 *)(iVar2 + 0x3ff000) | 0xaa01;
    do {
      if ((*(uint4 *)(iVar2 + 0x3ff00c) >> 4 & 1) != 0) break;
      func_0x00011ca377ec(10000);
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    xVar7 = 0;
    if ((*(uint4 *)(iRam000000011d529d00 + 0x3ff00c) >> 4 & 1) == 0) {
      if (((*(uint2 *)*pxRam000000011d529ce0 >> 2 & 1) != 0) &&
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        (*pcVar6)(xRam000000011d529d20,0x10b,xRam000000011d529cf0,xRam000000011d529ce8);
      }
      xVar7 = 0x20013;
    }
    *(uint4 *)(iRam000000011d529d00 + 0x3ff010) = *(uint4 *)(iRam000000011d529d00 + 0x3ff010) | 0x10;
    iVar4 = func_0x00011ca372f4(*pxRam000000011d529d10);
    if (iVar4 == 0 || iVar4 == -0x2b) goto code_r0x00011d529a70;
    if (((*(uint2 *)*pxRam000000011d529ce0 >> 2 & 1) != 0) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011d529d28,0x115,xRam000000011d529cf0,param_1,iVar4);
    }
  }
  else if (((*(uint2 *)*pxRam000000011d529ce0 >> 2 & 1) != 0) &&
          (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
    (*pcVar6)(xRam000000011d529d18,0xe3,xRam000000011d529cf0,param_1,iVar4);
    xVar7 = 0x20002;
    goto code_r0x00011d529a70;
  }
  xVar7 = 0x20002;
code_r0x00011d529a70:
  pxVar3 = pxRam000000011d529d08;
  if (param_1 - 0x19 < 2) {
    iVar4 = func_0x00011ca372f4(*pxRam000000011d529d08);
    iVar5 = func_0x00011ca372f4(pxVar3[1]);
    if ((iVar4 != 0 && iVar4 != -0x2b) || (iVar5 != 0 && iVar5 != -0x2b)) {
      if (((*(uint2 *)*pxRam000000011d529ce0 >> 2 & 1) == 0) ||
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) {
        return 0x20001;
      }
      (*pcVar6)(xRam000000011d529d30,0x122,xRam000000011d529cf0,param_1,iVar4,iVar5);
      return 0x20001;
    }
  }
  return xVar7;
}
