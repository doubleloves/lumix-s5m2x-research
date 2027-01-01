
void F_19D70(int8 *param_1,xunknown8 param_2,xunknown4 param_3)

{
  uint2 uVar1;
  uint2 uVar2;
  xunknown4 xStack_18;
  uint2 uStack_14;
  xunknown2 xStack_12;
  xunknown4 xStack_10;
  xunknown8 xStack_8;
  
  uVar2 = (uint2)((*(uint4 *)param_1[2] & 0xff) << 8);
  uVar1 = uVar2 | 1;
  if (*(int2 *)((int8)param_1 + 0x74) != 1) {
    uVar1 = uVar2;
  }
  uVar2 = uVar1 | 2;
  if ((*(uint4 *)(*param_1 + 0x2bd8) & 0xffff) == 0) {
    uVar2 = uVar1;
  }
  uStack_14 = uVar2 | 4;
  if ((int2)param_1[0x12] != 1) {
    uStack_14 = uVar2;
  }
  xStack_12 = 0;
  xStack_18 = 0;
  xStack_8 = 0;
  xStack_10 = param_3;
  func_0x00011edda5e0(param_1 + 0x3c5,param_2,0,0,&xStack_18);
  return;
}
