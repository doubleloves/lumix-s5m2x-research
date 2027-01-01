
void F_7A8C00(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  int8 iVar3;
  uint1 uVar4;
  
  iVar3 = iRam000000011d1decd8;
  func_0x00011ca3625c(*(xunknown8 *)(iRam000000011d1decd8 + 0x90),0,0x2800);
  iVar3 = *(int8 *)(iVar3 + 0x10);
  if (*(int2 *)(iRam000000011d1dece0 + 0x7c) == 0x6003) {
    *(uint1 *)(iVar3 + 0x87) = *(uint1 *)(iVar3 + 0x87) & 0xfd;
    uVar4 = 0;
  }
  else {
    uVar4 = *(uint1 *)(iVar3 + 0x87) >> 1 & 1;
  }
  iVar1 = iRam000000011d1decd8;
  cVar2 = func_0x00011d1d92f0(0x10a,uVar4,*(xunknown4 *)(iVar3 + 200),*(xunknown4 *)(iVar3 + 0xcc),
                              *(xunknown8 *)(iRam000000011d1decd8 + 0x90),param_1);
  if (cVar2 == '\0') {
    iVar3 = *(int8 *)(iVar1 + 0x10);
    if (((*(uint1 *)(iVar3 + 0x87) >> 1 & 1) != 0) && (*(int4 *)(iRam000000011d1dece0 + 0x78) == 0x101)) {
      func_0x00011d3c1450(0,xRam000000011d1decf0,xRam000000011d1dece8,0xd85);
      iVar3 = *(int8 *)(iVar1 + 0x10);
    }
    *(uint1 *)(iVar3 + 0x87) = *(uint1 *)(iVar3 + 0x87) & 0xfd;
  }
  return;
}
