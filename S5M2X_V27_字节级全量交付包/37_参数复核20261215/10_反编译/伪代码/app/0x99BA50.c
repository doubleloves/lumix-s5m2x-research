
uint4 F_99BA50(int8 param_1)

{
  int4 iVar1;
  int2 iVar2;
  xunknown8 xVar3;
  
  xVar3 = xRam000000011d3d1af0;
  func_0x00011d3c1460((uint4)~(int4)*(int2 *)(param_1 + 0x30) >> 0x1f,(int8)*(int2 *)(param_1 + 0x30),
                      xRam000000011d3d1af0,0x6d2);
  func_0x00011d3c1460((*(uint2 *)(param_1 + 0x30) & 0xff) == 0,(int8)(int2)*(uint2 *)(param_1 + 0x30),xVar3,0x6d3);
  iVar2 = *(int2 *)(param_1 + 0x30);
  iVar1 = iVar2 + 0xff;
  if (-1 < iVar2) {
    iVar1 = (int4)iVar2;
  }
  iVar2 = (int2)-(iVar1 >> 8);
  if (iVar2 < 0) {
    func_0x00011d3c1460(0,(int8)iVar2,xVar3,0x6d7);
    return 0;
  }
  return -(iVar1 >> 8) & 0xffff;
}
