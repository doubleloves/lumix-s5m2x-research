
xunknown8 F_10B2770(uint4 param_1,uint4 *param_2)

{
  if (param_2 == (uint4 *)0x0) {
    return 2;
  }
  if ((param_1 & 0xfffffffd) == 0) {
    uRam0000000016303dc0 = (param_2[1] & 1) << 4 | (param_2[2] & 1) << 8 | *param_2 & 1;
    uRam0000000016303d90 = (*(uint2 *)((int8)param_2 + 0xe) & 0x3ff) << 0x10 | (uint2)param_2[3] & 0x3ff;
    uRam0000000016303d94 = (*(uint2 *)((int8)param_2 + 0x12) & 0x3ff) << 0x10 | (uint2)param_2[4] & 0x3ff;
    uRam0000000016303d98 = (*(uint2 *)((int8)param_2 + 0x16) & 0x3ff) << 0x10 | (uint2)param_2[5] & 0x3ff;
    uRam0000000016303d9c = (*(uint2 *)((int8)param_2 + 0x1a) & 0x3ff) << 0x10 | (uint2)param_2[6] & 0x3ff;
    uRam0000000016303da0 = param_2[7] & 3;
    uRam0000000016303da8 =
         (*(uint1 *)((int8)param_2 + 0x21) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x22) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x23) & 0x1f) << 0x18 | (uint1)param_2[8] & 0x1f;
    uRam0000000016303dac =
         (*(uint1 *)((int8)param_2 + 0x25) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x26) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x27) & 0x1f) << 0x18 | (uint1)param_2[9] & 0x1f;
    uRam0000000016303db0 =
         (*(uint1 *)((int8)param_2 + 0x29) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x2a) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x2b) & 0x1f) << 0x18 | (uint1)param_2[10] & 0x1f;
    uRam0000000016303db4 =
         (*(uint1 *)((int8)param_2 + 0x2d) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x2e) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x2f) & 0x1f) << 0x18 | (uint1)param_2[0xb] & 0x1f;
    uRam0000000016303db8 =
         (*(uint1 *)((int8)param_2 + 0x31) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x32) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x33) & 0x1f) << 0x18 | (uint1)param_2[0xc] & 0x1f;
    uRam0000000016303dbc =
         (*(uint1 *)((int8)param_2 + 0x35) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x36) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x37) & 0x1f) << 0x18 | (uint1)param_2[0xd] & 0x1f;
  }
  if (param_1 - 1 < 2) {
    uRam0000000016383dc0 = (param_2[1] & 1) << 4 | (param_2[2] & 1) << 8 | *param_2 & 1;
    uRam0000000016383d90 = (*(uint2 *)((int8)param_2 + 0xe) & 0x3ff) << 0x10 | (uint2)param_2[3] & 0x3ff;
    uRam0000000016383d94 = (*(uint2 *)((int8)param_2 + 0x12) & 0x3ff) << 0x10 | (uint2)param_2[4] & 0x3ff;
    uRam0000000016383d98 = (*(uint2 *)((int8)param_2 + 0x16) & 0x3ff) << 0x10 | (uint2)param_2[5] & 0x3ff;
    uRam0000000016383d9c = (*(uint2 *)((int8)param_2 + 0x1a) & 0x3ff) << 0x10 | (uint2)param_2[6] & 0x3ff;
    uRam0000000016383da0 = param_2[7] & 3;
    uRam0000000016383da8 =
         (*(uint1 *)((int8)param_2 + 0x21) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x22) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x23) & 0x1f) << 0x18 | (uint1)param_2[8] & 0x1f;
    uRam0000000016383dac =
         (*(uint1 *)((int8)param_2 + 0x25) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x26) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x27) & 0x1f) << 0x18 | (uint1)param_2[9] & 0x1f;
    uRam0000000016383db0 =
         (*(uint1 *)((int8)param_2 + 0x29) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x2a) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x2b) & 0x1f) << 0x18 | (uint1)param_2[10] & 0x1f;
    uRam0000000016383db4 =
         (*(uint1 *)((int8)param_2 + 0x2d) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x2e) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x2f) & 0x1f) << 0x18 | (uint1)param_2[0xb] & 0x1f;
    uRam0000000016383db8 =
         (*(uint1 *)((int8)param_2 + 0x31) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x32) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x33) & 0x1f) << 0x18 | (uint1)param_2[0xc] & 0x1f;
    uRam0000000016383dbc =
         (*(uint1 *)((int8)param_2 + 0x35) & 0x1f) << 8 | (*(uint1 *)((int8)param_2 + 0x36) & 0x1f) << 0x10 |
         (*(uint1 *)((int8)param_2 + 0x37) & 0x1f) << 0x18 | (uint1)param_2[0xd] & 0x1f;
    return 0;
  }
  return 0;
}
