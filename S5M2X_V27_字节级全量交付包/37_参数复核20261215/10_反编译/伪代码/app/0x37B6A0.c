
void F_37B6A0(uint1 *param_1,xunknown8 *param_2)

{
  int8 iVar1;
  uint1 uVar2;
  int8 iVar3;
  xunknown8 xVar4;
  
  uVar2 = *param_1;
  xVar4 = *param_2;
  *piRam000000011cdb16f8 = *piRam000000011cdb16f8 + 1;
  *puRam000000011cdb1700 = uVar2;
  iVar3 = (uint8)uVar2 * 0x10;
  iVar1 = iRam000000011cdb1708 + iVar3;
  *(xunknown8 *)(iRam000000011cdb1708 + iVar3) = xVar4;
  *(xunknown8 *)(iVar1 + 8) = param_2[1];
  *pxRam000000011cdb1710 = 1;
  return;
}
