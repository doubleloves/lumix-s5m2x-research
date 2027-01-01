
xunknown8 F_6E50E0(int4 param_1,int4 *param_2,uint4 *param_3)

{
  uint4 uVar1;
  xunknown1 xVar2;
  xunknown2 xVar3;
  
  if (param_2 == (int4 *)0x0 || param_3 == (uint4 *)0x0) {
    func_0x00011d3c1440(0,xRam000000011d11b2d0,0x1d);
    return 2;
  }
  func_0x00011ca3625c(param_3,0,0x590);
  uVar1 = 0;
  if (param_1 != 0) {
    uVar1 = (uint4)(*param_2 == 1);
  }
  *param_3 = uVar1;
  param_3[0xd6] = uVar1;
  param_3[0xd7] = (uint4)*(uint2 *)(param_2 + 3);
  param_3[0xd8] = 1;
  param_3[0xd9] = (uint4)*(uint2 *)((int8)param_2 + 0xe);
  param_3[0xda] = 1;
  param_3[0xdb] = (uint4)*(uint2 *)((int8)param_2 + 0x12) + (uint4)*(uint2 *)(param_2 + 4) * 100;
  param_3[0xdc] = 100;
  *(char *)(param_3 + 0xdd) = (char)param_2[1];
  *(xunknown1 *)((int8)param_3 + 0x375) = 0;
  param_3[0xde] = (uint4)*(uint2 *)(param_2 + 7);
  param_3[0xdf] = 1;
  param_3[0xe0] = (uint4)*(uint2 *)((int8)param_2 + 0x1e);
  param_3[0xe1] = 1;
  param_3[0xe2] = (uint4)*(uint2 *)((int8)param_2 + 0x22) + (uint4)*(uint2 *)(param_2 + 8) * 100;
  param_3[0xe3] = 100;
  *(char *)(param_3 + 0xe4) = (char)param_2[5];
  *(xunknown1 *)((int8)param_3 + 0x391) = 0;
  func_0x00011ca377fc((int8)param_3 + 0x49e,xRam000000011d11b2d8,(int2)param_2[9],*(xunknown1 *)((int8)param_2 + 0x26)
                      ,*(xunknown1 *)((int8)param_2 + 0x27));
  param_3[299] = (uint4)*(uint1 *)(param_2 + 10);
  param_3[300] = 1;
  param_3[0x12d] = (uint4)*(uint1 *)((int8)param_2 + 0x29);
  param_3[0x12e] = 1;
  param_3[0x12f] = (uint4)*(uint1 *)((int8)param_2 + 0x2a);
  param_3[0x130] = 1;
  param_3[0x131] = (uint4)(int8)(*(float8 *)(param_2 + 0xe) * 10.0);
  param_3[0x132] = 10;
  func_0x00011ca370a4((int8)param_3 + 0x4cd,xRam000000011d11b2e0,0xe);
  *(xunknown1 *)(param_3 + 0x133) = 0xe;
  func_0x00011ca377fc((int8)param_3 + 0x4db,xRam000000011d11b2e8,(char)param_2[0x1e]);
  xVar2 = 0x41;
  if (*param_2 != 1) {
    xVar2 = 0x56;
  }
  *(xunknown1 *)((int8)param_3 + 0x4de) = xVar2;
  *(xunknown1 *)((int8)param_3 + 0x4df) = 0;
  if (param_2[0x1c] == 1) {
    *(xunknown2 *)(param_3 + 0x138) = 0x32;
  }
  else {
    xVar3 = 0x33;
    if (param_2[0x1c] != 2) {
      xVar3 = 0x30;
    }
    *(xunknown2 *)(param_3 + 0x138) = xVar3;
  }
  func_0x00011ca377fc((int8)param_3 + 0x4e2,xRam000000011d11b2f8,xRam000000011d11b2f0);
  return 0;
}
