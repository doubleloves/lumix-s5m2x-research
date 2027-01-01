
xunknown8 F_108CA50(int8 param_1,xunknown2 *param_2)

{
  xunknown8 xStack_14;
  xunknown8 xStack_c;
  int4 iStack_4;
  
  xStack_14 = CONCAT26(param_2[2],(unkuint6)(CONCAT22(*param_2,param_2[1]) & 0x1ffffff)) & 0x1ffffffffff01ff;
  xStack_14 = CONCAT26(xStack_14._6_2_,CONCAT24(param_2[3],(xunknown4)xStack_14)) & 0xffff01ffffffffff;
  xStack_c = CONCAT26(param_2[6],(unkuint6)(CONCAT22(param_2[4],param_2[5]) & 0x1ffffff)) & 0x1ffffffffff01ff;
  xStack_c = CONCAT26(xStack_c._6_2_,CONCAT24(param_2[7],(xunknown4)xStack_c)) & 0xffff01ffffffffff;
  iStack_4 = (uint4)(param_2[8] & 0x1ff) << 0x10;
  *(xunknown4 *)(param_1 + 0x160) = (xunknown4)xStack_14;
  *(xunknown4 *)(param_1 + 0x164) = xStack_14._4_4_;
  *(xunknown4 *)(param_1 + 0x168) = (xunknown4)xStack_c;
  *(xunknown4 *)(param_1 + 0x16c) = xStack_c._4_4_;
  *(int4 *)(param_1 + 0x170) = iStack_4;
  *(uint4 *)(param_1 + 0x180) = (uint4)(uint2)param_2[9];
  *(uint8 *)(param_1 + 0x188) =
       ((uint8)(uint2)param_2[10] & 0x3ff) << 0x30 | ((uint8)(uint2)param_2[0xb] & 0x3ff) << 0x20 |
       ((uint8)(uint2)param_2[0xc] & 0x3ff) << 0x10 | (uint8)(uint2)param_2[0xd] & 0x3ff;
  *(uint4 *)(param_1 + 400) = (uint4)(uint2)param_2[0xe];
  *(uint4 *)(param_1 + 0x194) = ((uint2)param_2[0xf] & 0xfff) << 0x10 | (uint2)param_2[0x10] & 0xfff;
  *(uint4 *)(param_1 + 0x198) = (uint4)(uint2)param_2[0x11];
  *(uint4 *)(param_1 + 0x19c) = ((uint2)param_2[0x12] & 0x7ff) << 0x10 | (uint2)param_2[0x13] & 0x7ff;
  *(uint4 *)(param_1 + 0x1a0) = ((uint2)param_2[0x14] & 0x1ff) << 0x10 | (uint2)param_2[0x15] & 0x1ff;
  *(uint4 *)(param_1 + 0x1a4) = ((uint2)param_2[0x16] & 0xfff) << 0x10 | (uint2)param_2[0x17] & 0xfff;
  *(uint8 *)(param_1 + 0x1a8) =
       (uint8)(uint2)param_2[0x18] & 0x7ff | ((uint8)(uint2)param_2[0x19] & 0x7ff) << 0x10 |
       ((uint8)(uint2)param_2[0x1a] & 0x7ff) << 0x20;
  *(uint4 *)(param_1 + 0x1b0) = (*(uint1 *)(param_2 + 0x1b) & 0xf) << 0x10 | (uint2)param_2[0x1c] & 0xfff;
  *(uint4 *)(param_1 + 0x1b4) = (uint2)param_2[0x1d] & 0x1ff;
  *(uint8 *)(param_1 + 0x1b8) =
       ((uint8)(uint2)param_2[0x1e] & 0x3ff) << 0x30 | ((uint8)(uint2)param_2[0x1f] & 0x3ff) << 0x20 |
       ((uint8)(uint2)param_2[0x20] & 0x3ff) << 0x10 | (uint8)(uint2)param_2[0x21] & 0x3ff;
  *(uint4 *)(param_1 + 0x1c0) = (uint4)(uint2)param_2[0x22];
  *(uint4 *)(param_1 + 0x1c4) = ((uint2)param_2[0x23] & 0xfff) << 0x10 | (uint2)param_2[0x24] & 0xfff;
  *(uint4 *)(param_1 + 0x1c8) = (uint2)param_2[0x25] & 0x1ff;
  *(uint4 *)(param_1 + 0x1cc) = ((uint2)param_2[0x26] & 0x7ff) << 0x10 | (uint2)param_2[0x27] & 0x7ff;
  *(uint4 *)(param_1 + 0x1d0) = ((uint2)param_2[0x28] & 0x1ff) << 0x10 | (uint2)param_2[0x29] & 0x1ff;
  *(uint4 *)(param_1 + 0x1d4) = ((uint2)param_2[0x2a] & 0xfff) << 0x10 | (uint2)param_2[0x2b] & 0xfff;
  *(uint8 *)(param_1 + 0x1d8) =
       (uint8)(uint2)param_2[0x2c] & 0x7ff | ((uint8)(uint2)param_2[0x2d] & 0x7ff) << 0x10 |
       ((uint8)(uint2)param_2[0x2e] & 0x7ff) << 0x20;
  *(uint4 *)(param_1 + 0x1e0) = (*(uint1 *)(param_2 + 0x2f) & 0xf) << 0x10 | (uint2)param_2[0x30] & 0xfff;
  return 0;
}
