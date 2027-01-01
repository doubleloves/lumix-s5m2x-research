
void F_7AA400(xunknown8 param_1)

{
  int8 iVar1;
  char cVar2;
  xunknown8 xVar3;
  int8 iVar4;
  int8 iVar5;
  
  iVar1 = iRam000000011d1e0540;
  iVar5 = *(int8 *)(iRam000000011d1e0540 + 0x18);
  cVar2 = func_0x00011d1d92f0(0x11a,*(uint1 *)(iVar5 + 1) & 1,*(xunknown4 *)(iVar5 + 0x44),
                              *(xunknown4 *)(iVar5 + 0x48),xRam000000011d1e0548,param_1);
  iVar5 = iRam000000011d1e0550;
  if (cVar2 != '\0') {
    return;
  }
  xVar3 = func_0x00011d1be990(*(xunknown2 *)(iRam000000011d1e0550 + 0x7c),4);
  cVar2 = func_0x00011d1be920(*(xunknown2 *)(iVar5 + 0x7c),4);
  if (cVar2 != '\0') {
    func_0x00011ca370a4(*(xunknown8 *)(iVar1 + 0x188),xVar3,0xa98);
    *(int8 *)(*(int8 *)(iVar1 + 0x188) + 8) = *(int8 *)(iVar1 + 0x188) + 0x10;
    *(int8 *)(*(int8 *)(iVar1 + 0x188) + 0x38) = *(int8 *)(iVar1 + 0x188) + 0x48;
    *(int8 *)(*(int8 *)(iVar1 + 0x188) + 0x40) = *(int8 *)(iVar1 + 0x188) + 0x728;
    func_0x00011d1d8570();
    *(xunknown1 *)(iVar5 + 0x390) = 1;
    *(uint1 *)(*(int8 *)(iVar1 + 0x18) + 1) = *(uint1 *)(*(int8 *)(iVar1 + 0x18) + 1) | 1;
    return;
  }
  *(xunknown1 *)(iVar5 + 0x390) = 0;
  **(xunknown1 **)(iVar1 + 0x188) = 0;
  iVar4 = *(int8 *)(iVar1 + 0x18);
  if (((*(uint1 *)(iVar4 + 1) & 1) != 0) && (*(int4 *)(iVar5 + 0x78) == 0x101)) {
    func_0x00011d3c1450(0,xRam000000011d1e0560,xRam000000011d1e0558,0x1e69);
    iVar4 = *(int8 *)(iVar1 + 0x18);
  }
  *(uint1 *)(iVar4 + 1) = *(uint1 *)(iVar4 + 1) & 0xfe;
  return;
}
