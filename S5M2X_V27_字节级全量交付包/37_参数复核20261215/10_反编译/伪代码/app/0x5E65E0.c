
uint1 F_5E65E0(void)

{
  char cVar1;
  uint1 uVar2;
  xunknown4 xVar3;
  int4 iVar4;
  int8 iVar5;
  
  xVar3 = func_0x00011d03aec0(0);
  iVar5 = func_0x00011d06d860();
  cVar1 = func_0x00011d041860();
  if ((cVar1 == '\0') &&
     ((*(char *)(iRam000000011d01c758 + 0x5a91) != '\x01' || (*(uint2 *)(iRam000000011d01c758 + 0x5a92) < 0x3d)))) {
    iVar4 = func_0x00011d38e260();
    if (iVar4 == 1) {
      if (6 < *(uint4 *)(iVar5 + 0xc)) {
        return 0;
      }
    }
    else {
      iVar4 = func_0x00011d38e260();
      if (iVar4 == 2) {
        if (5 < *(uint4 *)(iVar5 + 0xc)) {
          return 0;
        }
      }
      else if (8 < *(uint4 *)(iVar5 + 0xc)) {
        return 0;
      }
    }
    cVar1 = func_0x00011d00e4b0();
    if ((((((cVar1 != '\0') && (cVar1 = func_0x00011cff50e0(xVar3), cVar1 == '\0')) &&
          (cVar1 = func_0x00011d033ea0(), cVar1 == '\0')) && (uVar2 = func_0x00011cff8550(), uVar2 != 0)) &&
        (((cVar1 = func_0x00011d06c330(), cVar1 == '\0' || (1 < *(int4 *)(iVar5 + 8) - 5U)) &&
         (((*(uint1 *)(iRam000000011d01c758 + 0x58fd) >> 2 & 1) != 0 || (cVar1 = func_0x00011d06c330(), cVar1 != '\0')
          ))))) &&
       ((*(char *)(iRam000000011d01c758 + 0x6a0a) != '\x01' || (cVar1 = func_0x00011d071990(), cVar1 == '\0')))) {
      if (*(char *)(iRam000000011d01c758 + 0x5f1e) == '\0') {
        uVar2 = func_0x00011d071a60(xVar3);
        return uVar2 ^ 1;
      }
      return uVar2;
    }
  }
  return 0;
}
