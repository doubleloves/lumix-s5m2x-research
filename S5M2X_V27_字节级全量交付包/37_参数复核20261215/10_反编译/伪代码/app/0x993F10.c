
void F_993F10(int4 *param_1,xunknown8 param_2)

{
  uint2 uVar1;
  char cVar2;
  xunknown2 xVar3;
  int8 iVar4;
  uint4 uVar5;
  xunknown1 axStack_af0 [4];
  int4 iStack_aec;
  char cStack_8ec;
  
  uVar1 = *(uint2 *)((int8)param_1 + 10);
  func_0x00011ceec6b0();
  if ((*param_1 != 0) || (cVar2 = func_0x00011d352470(), cVar2 != '\0')) {
    return;
  }
  F_992750(axStack_af0,param_1,0,0,0,0,param_1 + 200,param_2);
  func_0x00011d239a20(axStack_af0);
  iVar4 = 0x11d3ca000;
  xVar3 = 0;
  if (*(int2 *)(iRam000000011d3ca048 + 0xc4) == 0) {
    xVar3 = func_0x00011d3c7a80(*(xunknown8 *)(param_1 + 0xc6),(char)param_1[9]);
  }
  iVar4 = *(int8 *)(iVar4 + 0x48);
  *(xunknown2 *)(iVar4 + 0x25c) = xVar3;
  *(xunknown2 *)(iVar4 + 0x25e) = 0;
  iVar4 = iRam000000011d3ca050;
  if (iStack_aec == 2) {
    if (cStack_8ec == '\0') {
      *(xunknown1 *)(iRam000000011d3ca050 + 0xbdc) = 0;
      *(xunknown1 *)(iVar4 + 0xbdd) = 0;
    }
    else {
      *(xunknown1 *)(iRam000000011d3ca050 + 0xbdc) = 1;
      *(xunknown1 *)(iVar4 + 0xbdd) = 0;
    }
  }
  uVar5 = (uint4)uVar1;
  if (*(char *)(iRam000000011d3ca058 + (int4)uVar5) == '\0') {
    *(xunknown1 *)(iRam000000011d3ca058 + (int4)(uint4)uVar1) = 1;
    *(uint2 *)(iRam000000011d3ca060 + (int8)(int4)uVar5 * 2) =
         (uint2)*(uint1 *)(iRam000000011d3ca050 + 0x71c) | *(uint2 *)(iRam000000011d3ca060 + (int8)(int4)uVar5 * 2);
  }
  *puRam000000011d3ca068 = uVar1;
  return;
}
