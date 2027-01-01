
void F_2898D0(int8 *param_1,int4 *param_2,int4 *param_3)

{
  int4 iVar1;
  uint1 uVar2;
  int4 iVar3;
  uint4 uVar4;
  int8 iVar5;
  uint4 uVar6;
  
  iVar5 = *param_1;
  iVar1 = *(int4 *)(iVar5 + 200);
  *(int4 *)(iVar5 + 200) = iVar1 + 1;
  uVar6 = (uint4)*(uint1 *)(*(int8 *)(iVar5 + 8) + (int8)iVar1);
  *(int4 *)(*param_1 + 0xc4) = *(int4 *)(*param_1 + 0xc4) + -1;
  iVar5 = *param_1;
  iVar1 = *(int4 *)(iVar5 + 200);
  *(int4 *)(iVar5 + 200) = iVar1 + 1;
  uVar2 = *(uint1 *)(*(int8 *)(iVar5 + 8) + (int8)iVar1);
  *(int4 *)(*param_1 + 0xc4) = *(int4 *)(*param_1 + 0xc4) + -1;
  if (uVar6 == 0xff) {
    uVar6 = 0x100;
  }
  uVar4 = (uint4)uVar2;
  if (uVar4 == 0xff) {
    uVar4 = 0x100;
  }
  iVar3 = uVar6 * *(int4 *)((int8)param_1 + 0x78c) - uVar4 * (int4)param_1[0xf2];
  iVar1 = iVar3 + 0xff;
  if (-1 < iVar3) {
    iVar1 = iVar3;
  }
  *param_2 = *(int4 *)((int8)param_1 + 0x77c) + (iVar1 >> 8);
  iVar3 = uVar6 * (int4)param_1[0xf2] + uVar4 * *(int4 *)((int8)param_1 + 0x78c);
  iVar1 = iVar3 + 0xff;
  if (-1 < iVar3) {
    iVar1 = iVar3;
  }
  *param_3 = (int4)param_1[0xf0] + (iVar1 >> 8);
  return;
}
