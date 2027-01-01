
xunknown8 F_19DF0(int8 *param_1,xunknown2 param_2,xunknown8 *param_3,uint4 *param_4,int8 *param_5,uint4 *param_6)

{
  uint4 uVar1;
  uint4 uVar2;
  int8 iVar3;
  
  uVar2 = (*(uint4 *)param_1[2] & 0xff) << 8;
  uVar1 = uVar2 | 1;
  if (*(int2 *)((int8)param_1 + 0x74) != 1) {
    uVar1 = uVar2;
  }
  uVar2 = uVar1 | 2;
  if ((*(uint4 *)(*param_1 + 0x2bd8) & 0xffff) == 0) {
    uVar2 = uVar1;
  }
  uVar1 = uVar2 | 4;
  if ((int2)param_1[0x12] != 1) {
    uVar1 = uVar2;
  }
  if (param_1[0x3bf] == 0) {
    return 0;
  }
  iVar3 = func_0x00011edda9a0(param_1[0x3bf],param_2,0,0,uVar1,0);
  if (iVar3 == 0) {
    return 0;
  }
  *param_3 = *(xunknown8 *)(iVar3 + 0x10);
  *param_4 = (uint4)*(uint2 *)(iVar3 + 8);
  *param_5 = *(int8 *)(iVar3 + 0x10) + (int8)*(int4 *)(*(int8 *)(param_1[0x3bf] + 0x28) + 0x14);
  *param_6 = (uint4)*(uint2 *)(iVar3 + 10);
  return 1;
}
