
bool F_83EA80(xunknown8 param_1)

{
  int4 iVar1;
  xunknown4 xVar2;
  xunknown1 axStack_18 [24];
  
  iVar1 = F_83B280();
  func_0x00011d274780(param_1,axStack_18);
  xVar2 = func_0x00011ca379fc();
  if (*piRam000000011d274b10 == iVar1) {
    iVar1 = func_0x00011ca36d24(axStack_18,xRam000000011d274b18,0x18);
    func_0x00011ca37034(xVar2);
    return iVar1 == 0;
  }
  func_0x00011ca37034(xVar2);
  return false;
}
