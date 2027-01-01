
void F_82AA60(int8 param_1)

{
  int4 iVar1;
  xunknown4 xVar2;
  int8 iVar3;
  
  iVar3 = *(int8 *)(param_1 + 0x118);
  if (iVar3 != 0) {
    xVar2 = func_0x00011ca37a4c(0xb);
    if ((*(int4 *)(iVar3 + 0x1c) != 0) &&
       (iVar1 = *(int4 *)(iVar3 + 0x1c) + -1, *(int4 *)(iVar3 + 0x1c) = iVar1, iVar1 == 0)) {
      func_0x00011d2533a0(iVar3);
    }
    func_0x00011ca36c9c(0xb,xVar2);
  }
  *(xunknown8 *)(param_1 + 0x118) = 0;
  return;
}
