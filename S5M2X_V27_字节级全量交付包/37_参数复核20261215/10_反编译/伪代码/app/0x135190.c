
void F_135190(int8 *param_1,int8 param_2,uint4 param_3)

{
  uint4 uVar1;
  int8 iVar2;
  xunknown8 xVar3;
  xunknown8 xStack_200;
  xunknown4 xStack_1f8;
  int8 iStack_1f0;
  uint4 uStack_1e8;
  
  iVar2 = param_1[1];
  if (iVar2 == 0) {
    (**(code **)(*param_1 + 0x18))();
    xStack_1f8 = func_0x00011cb69bc0();
    xStack_200 = xRam000000011cb6b2e0;
    iStack_1f0 = param_2;
    uStack_1e8 = param_3;
    func_0x00011cb66fe0(&xStack_200,0);
    return;
  }
  if (param_2 != 0) {
    *(int8 *)(iVar2 + 0x28) = param_2;
    iVar2 = param_1[1];
  }
  uVar1 = func_0x00011cb6cde0(iVar2);
  if ((uVar1 < param_3) && (uVar1 = func_0x00011cb6cde0(param_1[1]), uVar1 < param_3)) {
    param_3 = param_3 - uVar1;
    iStack_1f0 = *(xunknown8 *)(param_1[1] + 0x28);
    xStack_200 = xRam000000011cb6b2e0;
    xStack_1f8 = 0;
    uStack_1e8 = uVar1;
    func_0x00011cb66fe0(&xStack_200,0);
    func_0x00011cb6cdb0(param_1[1],uVar1);
  }
  xVar3 = *(xunknown8 *)(param_1[1] + 0x28);
  (**(code **)(*param_1 + 0x18))(param_1);
  xStack_1f8 = func_0x00011cb69bc0();
  xStack_200 = xRam000000011cb6b2e0;
  iStack_1f0 = xVar3;
  uStack_1e8 = param_3;
  func_0x00011cb66fe0(&xStack_200,0);
  func_0x00011cb6cdb0(param_1[1],param_3);
  return;
}
