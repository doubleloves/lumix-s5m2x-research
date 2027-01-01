
xunknown8 F_108C390(int8 param_1,uint1 *param_2)

{
  xunknown4 xVar1;
  xunknown4 xVar2;
  xunknown4 xVar3;
  uint4 uVar4;
  
  uVar4 = *(uint4 *)(param_1 + 0x20);
  *(uint4 *)(param_1 + 0x20) =
       uVar4 & 0xff000000 |
       uVar4 & 0xfe000 |
       uVar4 & 0xc00 |
       uVar4 & 0xe0 |
       uVar4 & 8 |
       *(uint4 *)(param_2 + 4) & 1 | (*(uint4 *)(param_2 + 8) & 1) << 1 | (*(uint4 *)(param_2 + 0xc) & 1) << 2 |
       (*(uint4 *)(param_2 + 0x10) & 1) << 4 | (*(uint4 *)(param_2 + 0x14) & 3) << 8 |
       (*(uint4 *)(param_2 + 0x18) & 1) << 0xc | (*(uint4 *)(param_2 + 0x1c) & 1) << 0x14 |
       (*(uint4 *)(param_2 + 0x20) & 3) << 0x15 | (*(uint4 *)(param_2 + 0x24) & 1) << 0x17;
  *(uint4 *)(param_1 + 0x18) = (uint4)*param_2;
  *(uint4 *)(param_1 + 0x2ac) = *(uint4 *)(param_2 + 0x34) & 1;
  *(uint4 *)(param_1 + 0x24) = *(uint2 *)(param_2 + 0x28) & 0x3fff;
  *(uint8 *)(param_1 + 0x28) =
       (uint8)*(uint2 *)(param_2 + 0x2a) & 0x3fff | ((uint8)*(uint2 *)(param_2 + 0x2c) & 0x3fff) << 0x10 |
       ((uint8)*(uint2 *)(param_2 + 0x2e) & 0x3fff) << 0x20 | ((uint8)*(uint2 *)(param_2 + 0x30) & 0x3fff) << 0x30;
  *(uint4 *)(param_1 + 0x34c) = *(uint4 *)(param_2 + 0x38) & 1 | (*(uint4 *)(param_2 + 0x3c) & 1) << 4;
  xVar2 = *(xunknown4 *)(param_2 + 0x44);
  xVar1 = *(xunknown4 *)(param_2 + 0x48);
  xVar3 = *(xunknown4 *)(param_2 + 0x4c);
  *(xunknown4 *)(param_1 + 0x490) = *(xunknown4 *)(param_2 + 0x40);
  *(xunknown4 *)(param_1 + 0x494) = xVar2;
  *(xunknown4 *)(param_1 + 0x498) = xVar1;
  *(xunknown4 *)(param_1 + 0x49c) = xVar3;
  *(xunknown4 *)(param_1 + 0x4a0) = *(xunknown4 *)(param_2 + 0x50);
  return 0;
}
