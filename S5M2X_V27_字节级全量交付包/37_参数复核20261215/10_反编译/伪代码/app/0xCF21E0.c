
xunknown8 F_CF21E0(uint4 *param_1)

{
  uint4 uVar1;
  int8 iVar2;
  xunknown8 xVar3;
  int4 iVar4;
  int8 iVar5;
  uint4 *puVar6;
  
  if (param_1 == (uint4 *)0x0) {
    return 4;
  }
  xVar3 = 3;
  if (*param_1 < 2) {
    func_0x00011ca370a4(iRam000000011d7282f0 + (uint8)*param_1 * 0x90,param_1);
    puVar6 = param_1 + 0x1a;
    iVar5 = 0;
    do {
      iVar2 = iRam000000011d7282f0;
      uVar1 = *param_1;
      iVar4 = (int4)iVar5;
      if (*(int8 *)puVar6 == 0) {
        *(xunknown8 *)(iRam000000011d7282f0 + ((uint8)uVar1 * 0x12 + (int8)iVar4) * 8 + 0x68) = 0;
      }
      else {
        *(uint8 *)(iRam000000011d7282f0 + ((int8)iVar4 + (uint8)uVar1 * 0x12) * 8 + 0x68) =
             iRam000000011d7282f8 + (iVar5 + (uint8)uVar1 * 4) * 0x200;
        func_0x00011ca370a4(*(xunknown8 *)(iVar2 + ((int8)iVar4 + (uint8)*param_1 * 0x12) * 8 + 0x68),
                            *(xunknown8 *)puVar6,0x200);
      }
      iVar5 = iVar5 + 1;
      puVar6 = puVar6 + 2;
    } while (iVar5 != 4);
    *(xunknown1 *)(iRam000000011d728300 + (uint8)*param_1) = 1;
    xVar3 = 0;
  }
  return xVar3;
}
