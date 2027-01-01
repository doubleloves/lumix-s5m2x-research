
void F_808D70(uint2 *param_1,int8 param_2,int8 *param_3,xunknown4 *param_4,xunknown4 *param_5)

{
  *(uint4 *)(param_2 + 0x34) = (uint4)param_1[4];
  *(uint4 *)(param_2 + 0x38) = (uint4)param_1[5];
  *(uint4 *)(param_2 + 0x10) = (uint4)param_1[3];
  *(uint4 *)(param_2 + 0x74) = (uint4)param_1[6];
  *(uint4 *)(param_2 + 0x78) = (uint4)param_1[7];
  *(uint4 *)(param_2 + 0x130) = (uint4)*param_1;
  *(uint2 *)(param_2 + 0x134) = param_1[1];
  *(uint4 *)(param_2 + 0xe8) = (uint4)param_1[2];
  *(uint2 *)(param_2 + 0x7c) = (uint2)(uint1)param_1[8];
  *(uint2 *)(param_2 + 0x7e) = (uint2)*(uint1 *)((int8)param_1 + 0x11);
  *(uint2 *)(param_2 + 0x80) = (uint2)(uint1)param_1[9];
  *(uint2 *)(param_2 + 0x82) = (uint2)*(uint1 *)((int8)param_1 + 0x13);
  *(uint2 *)(param_2 + 0x84) = (uint2)(uint1)param_1[10];
  *(uint2 *)(param_2 + 0x86) = (uint2)*(uint1 *)((int8)param_1 + 0x15);
  *(uint2 *)(param_2 + 0x88) = (uint2)(uint1)param_1[0xb];
  *(uint2 *)(param_2 + 0x8a) = (uint2)*(uint1 *)((int8)param_1 + 0x17);
  *(uint2 *)(param_2 + 0x8c) = (uint2)(uint1)param_1[0xc];
  *(uint2 *)(param_2 + 0x8e) = (uint2)*(uint1 *)((int8)param_1 + 0x19);
  *(uint2 *)(param_2 + 0x90) = (uint2)(uint1)param_1[0xd];
  *(uint2 *)(param_2 + 0x92) = (uint2)*(uint1 *)((int8)param_1 + 0x1b);
  *(uint2 *)(param_2 + 0x94) = (uint2)(uint1)param_1[0xe];
  *(uint2 *)(param_2 + 0x96) = (uint2)*(uint1 *)((int8)param_1 + 0x1d);
  *(uint2 *)(param_2 + 0x98) = (uint2)(uint1)param_1[0xf];
  *(uint2 *)(param_2 + 0x9a) = (uint2)*(uint1 *)((int8)param_1 + 0x1f);
  *(uint2 *)(param_2 + 0x9c) = (uint2)(uint1)param_1[0x10];
  *(uint4 *)(param_2 + 0xf4) = (uint4)param_1[0x15];
  *(uint4 *)(param_2 + 0x104) = (uint4)param_1[0x16];
  *(uint4 *)(param_2 + 0x114) = (uint4)param_1[0x17];
  *param_3 = (int8)(param_1 + 0x11);
  *param_4 = 0x10000;
  *param_5 = 0x10000;
  return;
}
