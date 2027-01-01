
void F_3D1120(uint1 param_1)

{
  uint1 uVar1;
  int4 iVar2;
  uint1 uVar3;
  uint1 uStack_2;
  xunknown1 xStack_1;
  
  func_0x00011ce3f3c0(1,xRam000000011ce07208,param_1);
  *puRam000000011ce07210 = param_1;
  iVar2 = func_0x00011ce22390();
  if (((iVar2 != 2) && (iVar2 = func_0x00011ce22390(), iVar2 != 4)) && (iVar2 = func_0x00011ce22390(), iVar2 != 5)) {
    return;
  }
  uStack_2 = 0;
  xStack_1 = 0;
  iVar2 = func_0x00011ce22390();
  if (iVar2 == 2) {
    func_0x00011ce029e0(&uStack_2,&xStack_1);
    iVar2 = func_0x00011ce06540();
    uVar1 = iVar2 == 0 & (uStack_2 ^ 1);
  }
  else {
    uStack_2 = param_1;
    iVar2 = func_0x00011ce06540();
    uVar1 = iVar2 == 0 & (uStack_2 ^ 1);
  }
  uVar3 = 0;
  if (uVar1 != 0) {
    uVar3 = *puRam000000011ce07210 ^ 1;
  }
  func_0x00011ce1cc10();
  func_0x00011ce15a50(uStack_2,uVar3);
  return;
}
