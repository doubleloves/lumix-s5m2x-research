
xunknown8 F_108EA80(int8 param_1,uint4 *param_2)

{
  bool bVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 uVar5;
  
  uVar4 = *(uint4 *)(param_1 + 0x1c);
  uVar2 = *param_2;
  bVar1 = (uVar2 & 1) != 0;
  if (bVar1) {
    uVar4 = uVar4 | 1;
  }
  uVar5 = (uint4)bVar1;
  uVar3 = param_2[1];
  if ((uVar3 & 1) != 0) {
    uVar5 = 1;
    uVar4 = uVar4 & 0xfffffffe;
  }
  if ((uVar2 >> 4 & 1) != 0) {
    uVar5 = uVar5 | 0x10;
    uVar4 = uVar4 | 0x10;
  }
  if ((uVar3 >> 4 & 1) != 0) {
    uVar5 = uVar5 | 0x10;
    uVar4 = uVar4 & 0xffffffef;
  }
  if ((uVar2 >> 8 & 1) != 0) {
    uVar5 = uVar5 | 0x100;
    uVar4 = uVar4 | 0x100;
  }
  if ((uVar3 >> 8 & 1) != 0) {
    uVar5 = uVar5 | 0x100;
    uVar4 = uVar4 & 0xfffffeff;
  }
  *(uint4 *)(param_1 + 0x20) = uVar5;
  *(uint4 *)(param_1 + 0x1c) = uVar4;
  return 0;
}
