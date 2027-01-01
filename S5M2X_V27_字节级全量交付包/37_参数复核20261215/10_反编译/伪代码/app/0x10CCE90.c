
xunknown8 F_10CCE90(void)

{
  uint1 uVar1;
  char cVar2;
  int8 iVar3;
  xunknown8 xVar4;
  uint4 uStack_4;
  
  iVar3 = *(int8 *)(*(int8 *)(*(int8 *)(*piRam000000011d551ad0 + 0x60) + 0xf8) + 0x18);
  cVar2 = *(char *)(iVar3 + 0x534);
  xVar4 = func_0x00011d563f40(*(xunknown8 *)(*(int8 *)(iVar3 + 8) + 0x10),&uStack_4);
  if (-1 < (int4)xVar4) {
    uStack_4 = uStack_4 & 0xfffffffe;
    if (uStack_4 == 0) {
      return 6;
    }
    uVar1 = cVar2 + 1;
    if (*(uint1 *)(iVar3 + 0x535) == uVar1) {
      iVar3 = iVar3 + (uint8)*(uint1 *)(iVar3 + 0x534) * 4;
      *(uint4 *)(iVar3 + 0x130) = *(uint4 *)(iVar3 + 0x130) | uStack_4;
      return xVar4;
    }
    *(uint1 *)(iVar3 + 0x534) = uVar1;
    *(uint4 *)(iVar3 + (uint8)uVar1 * 4 + 0x130) = uStack_4;
    xVar4 = func_0x00011d56a470(*(xunknown8 *)(iVar3 + 0x10),*(xunknown8 *)(iVar3 + 0x128));
  }
  return xVar4;
}
