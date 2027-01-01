
void F_7A8B40(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1debd8;
  iVar3 = *(int8 *)(iRam000000011d1debd8 + 0xc0);
  cVar2 = func_0x00011d1d92f0(0x114,*(uint1 *)(iVar3 + 0x11c) >> 4 & 1,*(xunknown4 *)(iVar3 + 0x140),
                              *(xunknown4 *)(iVar3 + 0x144),xRam000000011d1debe0,param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0xc0);
    if (((*(uint1 *)(iVar3 + 0x11c) >> 4 & 1) != 0) && (*(int4 *)(iRam000000011d1debe8 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1debf8,xRam000000011d1debf0,0xd49);
      iVar3 = *(int8 *)(iVar1 + 0xc0);
    }
    *(uint1 *)(iVar3 + 0x11c) = *(uint1 *)(iVar3 + 0x11c) & 0xef;
  }
  return;
}
