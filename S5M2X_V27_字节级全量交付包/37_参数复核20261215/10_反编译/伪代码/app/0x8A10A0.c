
bool F_8A10A0(uint8 param_1,xunknown8 param_2,xunknown4 *param_3)

{
  xunknown4 xVar1;
  int8 iVar2;
  
  xVar1 = *pxRam000000011d2d7128;
  func_0x00011ca3656c(xVar1);
  iVar2 = *piRam000000011d2d7130;
  *param_3 = *pxRam000000011d2d7138;
  func_0x00011ca369ac(xVar1);
  if (iVar2 != 0) {
    func_0x00011ca370a4(param_2,iVar2 + (param_1 & 0xffffffff) * 0x186c + 0xaea4);
  }
  return iVar2 != 0;
}
