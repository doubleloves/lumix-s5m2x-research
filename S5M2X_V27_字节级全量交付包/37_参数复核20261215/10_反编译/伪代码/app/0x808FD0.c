
void F_808FD0(int8 param_1,uint2 *param_2,int8 param_3,int8 *param_4,int4 *param_5,int4 *param_6)

{
  uint4 uVar1;
  uint2 uVar2;
  int4 iVar3;
  
  *(uint4 *)(param_3 + 0x34) = (uint4)*(uint2 *)(param_1 + 8);
  *(uint4 *)(param_3 + 0x38) = (uint4)*(uint2 *)(param_1 + 10);
  *(uint4 *)(param_3 + 0x10) = (uint4)*(uint2 *)(param_1 + 6);
  *(uint4 *)(param_3 + 0x74) = (uint4)*(uint2 *)(param_1 + 0xc);
  *(uint4 *)(param_3 + 0x78) = (uint4)param_2[1];
  *(uint4 *)(param_3 + 0x130) = (uint4)*param_2;
  *(xunknown2 *)(param_3 + 0x134) = *(xunknown2 *)(param_1 + 2);
  *(uint4 *)(param_3 + 0xe8) = (uint4)*(uint2 *)(param_1 + 4);
  *(uint2 *)(param_3 + 0x7c) = (uint2)(uint1)param_2[2];
  *(uint2 *)(param_3 + 0x7e) = (uint2)*(uint1 *)((int8)param_2 + 5);
  *(uint2 *)(param_3 + 0x80) = (uint2)(uint1)param_2[3];
  *(uint2 *)(param_3 + 0x82) = (uint2)*(uint1 *)((int8)param_2 + 7);
  *(uint2 *)(param_3 + 0x84) = (uint2)(uint1)param_2[4];
  *(uint2 *)(param_3 + 0x86) = (uint2)*(uint1 *)((int8)param_2 + 9);
  *(uint2 *)(param_3 + 0x88) = (uint2)(uint1)param_2[5];
  *(uint2 *)(param_3 + 0x8a) = (uint2)*(uint1 *)((int8)param_2 + 0xb);
  *(uint2 *)(param_3 + 0x8c) = (uint2)(uint1)param_2[6];
  *(uint2 *)(param_3 + 0x8e) = (uint2)*(uint1 *)((int8)param_2 + 0xd);
  *(uint2 *)(param_3 + 0x90) = (uint2)(uint1)param_2[7];
  *(uint2 *)(param_3 + 0x92) = (uint2)*(uint1 *)((int8)param_2 + 0xf);
  *(uint2 *)(param_3 + 0x94) = (uint2)(uint1)param_2[8];
  *(uint2 *)(param_3 + 0x96) = (uint2)*(uint1 *)((int8)param_2 + 0x11);
  *(uint2 *)(param_3 + 0x98) = (uint2)(uint1)param_2[9];
  *(uint2 *)(param_3 + 0x9a) = (uint2)*(uint1 *)((int8)param_2 + 0x13);
  *(uint2 *)(param_3 + 0x9c) = (uint2)(uint1)param_2[10];
  uVar2 = param_2[0xb];
  uVar1 = uVar2 & 0xff;
  iVar3 = (uint4)(uVar2 >> 8) << 9;
  if ((uVar1 != 0x80) && (iVar3 = -1, (uVar2 & 0xff) != 0)) {
    iVar3 = 0;
    if ((uint8)uVar1 != 0) {
      iVar3 = (int4)(((uint8)(uVar2 >> 8) * 0x10000 + (uint8)(uVar1 >> 1)) / (uint8)uVar1);
    }
  }
  *param_5 = iVar3;
  uVar2 = param_2[0xc];
  uVar1 = uVar2 & 0xff;
  iVar3 = (uint4)(uVar2 >> 8) << 9;
  if ((uVar1 != 0x80) && (iVar3 = -1, (uVar2 & 0xff) != 0)) {
    iVar3 = 0;
    if ((uint8)uVar1 != 0) {
      iVar3 = (int4)(((uint8)(uVar2 >> 8) * 0x10000 + (uint8)(uVar1 >> 1)) / (uint8)uVar1);
    }
  }
  *param_6 = iVar3;
  *param_4 = param_1 + 0x22;
  *(uint4 *)(param_3 + 0xf4) = (uint4)*(uint2 *)(param_1 + 0x2a);
  *(uint4 *)(param_3 + 0x104) = (uint4)*(uint2 *)(param_1 + 0x2c);
  *(uint4 *)(param_3 + 0x114) = (uint4)*(uint2 *)(param_1 + 0x2e);
  return;
}
