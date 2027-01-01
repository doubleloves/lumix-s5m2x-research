
xunknown4 F_19CE0(int8 *param_1,xunknown2 param_2)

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
  if (param_1[0x3cf] == 0) {
    return 0;
  }
  iVar3 = func_0x00011edda9a0(param_1[0x3cf],param_2,0,0,uVar1,0);
  if (iVar3 == 0) {
    return 0;
  }
  return *(xunknown4 *)(iVar3 + 8);
}
