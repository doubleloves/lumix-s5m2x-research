
xunknown8 F_10B1470(uint4 param_1,int4 *param_2)

{
  uint4 uVar1;
  
  if (param_2 == (int4 *)0x0) {
    return 2;
  }
  uVar1 = (uint4)(*param_2 == 2);
  if ((param_1 & 0xfffffffd) == 0) {
    *piRam000000011dae7520 = *param_2;
    uRam0000000016303b08 = (*(uint2 *)((int8)param_2 + 6) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 1) & 0x7ff;
    uRam0000000016303b0c = uVar1;
  }
  if (param_1 - 1 < 2) {
    piRam000000011dae7520[1] = *param_2;
    uRam0000000016383b0c = uVar1;
    uRam0000000016383b08 = (*(uint2 *)((int8)param_2 + 6) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 1) & 0x7ff;
    return 0;
  }
  return 0;
}
