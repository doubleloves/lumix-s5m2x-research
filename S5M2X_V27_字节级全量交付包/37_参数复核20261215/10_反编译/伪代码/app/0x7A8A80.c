
void F_7A8A80(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011d1deb18;
  iVar3 = *(int8 *)(iRam000000011d1deb18 + 0x10);
  cVar2 = func_0x00011d1d92f0(0x109,*(uint1 *)(iVar3 + 0x87) & 1,*(xunknown4 *)(iVar3 + 0xc0),
                              *(xunknown4 *)(iVar3 + 0xc4),xRam000000011d1deb20,param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0x10);
    if (((*(uint1 *)(iVar3 + 0x87) & 1) != 0) && (*(int4 *)(iRam000000011d1deb28 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1deb38,xRam000000011d1deb30,0xd1a);
      iVar3 = *(int8 *)(iVar1 + 0x10);
    }
    *(uint1 *)(iVar3 + 0x87) = *(uint1 *)(iVar3 + 0x87) & 0xfe;
  }
  return;
}
