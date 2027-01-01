
xunknown8 F_9837E0(xunknown8 param_1,uint4 *param_2)

{
  uint2 uVar1;
  int8 iVar2;
  xunknown8 xVar3;
  int8 iStack_8;
  
  if (param_2 == (uint4 *)0x0) {
    func_0x00011d3c1440(0,xRam000000011d3b98c0,0x769);
    return 1;
  }
  func_0x00011d3ae230(param_1,&iStack_8);
  uVar1 = *(uint2 *)(iStack_8 + 0x90);
  *param_2 = (uint4)uVar1;
  param_2[1] = (uint4)*(uint2 *)(iStack_8 + 0x92);
  param_2[2] = (uint4)*(uint2 *)(iStack_8 + 0x94);
  param_2[3] = (uint4)*(uint2 *)(iStack_8 + 0x96);
  param_2[4] = (uint4)*(uint2 *)(iStack_8 + 0x98);
  iVar2 = iRam000000011d3b98c8;
  xVar3 = 0;
  if (-1 < (int2)*(uint2 *)(iRam000000011d3b98c8 + 0x4bc0)) {
    return xVar3;
  }
  if ((*(uint2 *)(iRam000000011d3b98c8 + 0x4bc0) & 1) == 0) {
    *(uint2 *)(iRam000000011d3b98c8 + 0x4bc2) = uVar1;
    *(int2 *)(iVar2 + 0x4bc4) = (int2)param_2[1];
    *(int2 *)(iVar2 + 0x4bc6) = (int2)param_2[2];
    *(int2 *)(iVar2 + 0x4bc8) = (int2)param_2[3];
    *(int2 *)(iVar2 + 0x4bca) = (int2)param_2[4];
    return xVar3;
  }
  *param_2 = (uint4)*(uint2 *)(iRam000000011d3b98c8 + 0x4bc2);
  param_2[1] = (uint4)*(uint2 *)(iVar2 + 0x4bc4);
  param_2[2] = (uint4)*(uint2 *)(iVar2 + 0x4bc6);
  param_2[3] = (uint4)*(uint2 *)(iVar2 + 0x4bc8);
  param_2[4] = (uint4)*(uint2 *)(iVar2 + 0x4bca);
  return xVar3;
}
