
xunknown8 F_10B1D60(uint4 param_1,uint1 *param_2)

{
  uint4 uVar1;
  xunknown8 xVar2;
  uint1 *puVar3;
  int4 iVar4;
  
  if (param_2 == (uint1 *)0x0) {
    return 2;
  }
  iVar4 = 0;
  puVar3 = param_2;
  do {
    iVar4 = iVar4 + (uint4)*puVar3 + (uint4)puVar3[1] + (uint4)puVar3[2] + (uint4)puVar3[3];
    puVar3 = puVar3 + 4;
  } while (param_2 + 0x14 != puVar3);
  xVar2 = 1;
  if (iVar4 != 0) {
    uVar1 = 0;
    if (iVar4 * 2 != 0) {
      uVar1 = 0x4000 / (uint4)(iVar4 * 2);
    }
    iVar4 = *(int4 *)(param_2 + 0x44);
    if (iVar4 == 2) {
      iVar4 = 1;
    }
    else if (iVar4 == 3) {
      iVar4 = 2;
    }
    else {
      if (iVar4 != 1) {
        return 1;
      }
      iVar4 = 0;
    }
    if ((param_1 & 0xfffffffd) == 0) {
      uRam0000000016303d00 =
           (param_2[1] & 0xf) << 4 | (param_2[2] & 0xf) << 8 | *param_2 & 0xf | (uint4)param_2[7] << 0x1c |
           (param_2[3] & 0xf) << 0xc | (param_2[4] & 0xf) << 0x10 |
           (param_2[5] & 0xf) << 0x14 | (param_2[6] & 0xf) << 0x18;
      uRam0000000016303d04 =
           (param_2[9] & 0xf) << 4 | (param_2[10] & 0xf) << 8 | param_2[8] & 0xf | (uint4)param_2[0xf] << 0x1c |
           (param_2[0xb] & 0xf) << 0xc | (param_2[0xc] & 0xf) << 0x10 |
           (param_2[0xd] & 0xf) << 0x14 | (param_2[0xe] & 0xf) << 0x18;
      uRam0000000016303d08 =
           (param_2[0x11] & 0xf) << 4 | (param_2[0x12] & 0xf) << 8 |
           (param_2[0x13] & 0xf) << 0xc | param_2[0x10] & 0xf;
      uRam0000000016303d10 =
           (param_2[0x15] & 0xf) << 4 | (param_2[0x16] & 0xf) << 8 |
           param_2[0x14] & 0xf | (uint4)param_2[0x1b] << 0x1c |
           (param_2[0x17] & 0xf) << 0xc | (param_2[0x18] & 0xf) << 0x10 |
           (param_2[0x19] & 0xf) << 0x14 | (param_2[0x1a] & 0xf) << 0x18;
      uRam0000000016303d14 =
           (param_2[0x1d] & 0xf) << 4 | (param_2[0x1e] & 0xf) << 8 |
           param_2[0x1c] & 0xf | (uint4)param_2[0x23] << 0x1c |
           (param_2[0x1f] & 0xf) << 0xc | (param_2[0x20] & 0xf) << 0x10 |
           (param_2[0x21] & 0xf) << 0x14 | (param_2[0x22] & 0xf) << 0x18;
      uRam0000000016303d1c = uVar1 & 0x3fff;
      uRam0000000016303d50 = (*(uint2 *)(param_2 + 0x26) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 0x24) & 0x3ff;
      uRam0000000016303d54 = (*(uint2 *)(param_2 + 0x2a) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 0x28) & 0x3ff;
      uRam0000000016303d58 = (*(uint2 *)(param_2 + 0x2e) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 0x2c) & 0x3ff;
      uRam0000000016303d5c = (*(uint2 *)(param_2 + 0x32) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 0x30) & 0x3ff;
      uRam0000000016303d18 = (uint4)param_2[0x34];
      uRam0000000016303d60 = *(uint2 *)(param_2 + 0x3c) & 0x3ff;
      uRam0000000016303d64 = (*(uint4 *)(param_2 + 0x40) & 1) << 4 | *(uint4 *)(param_2 + 0x38) & 1 | iVar4 << 8;
      uRam0000000016303d24 =
           (param_2[0x49] & 0xf) << 4 | (param_2[0x4a] & 0xf) << 8 |
           (param_2[0x4b] & 0xf) << 0xc | (param_2[0x4c] & 0xf) << 0x10 | param_2[0x48] & 0xf;
      uRam0000000016303d30 = (*(uint2 *)(param_2 + 0x50) & 0x7ff) << 0x10 | *(uint2 *)(param_2 + 0x4e) & 0x7ff;
      uRam0000000016303d34 = (*(uint2 *)(param_2 + 0x54) & 0x7ff) << 0x10 | *(uint2 *)(param_2 + 0x52) & 0x7ff;
      uRam0000000016303d38 = *(uint2 *)(param_2 + 0x56) & 0x7ff;
      uRam0000000016303d40 = *(uint2 *)(param_2 + 0x58) & 0x7ff;
      uRam0000000016303d20 = (param_2[0x5b] & 0xf) << 4 | param_2[0x5a] & 0xf;
      uRam0000000016303d80 =
           (*(uint4 *)(param_2 + 0x68) & 1) << 4 | (*(uint4 *)(param_2 + 0x74) & 1) << 8 |
           *(uint4 *)(param_2 + 0x5c) & 1;
      uRam0000000016303d68 =
           (param_2[0x61] & 0x1f) << 8 | (param_2[0x62] & 0x1f) << 0x10 |
           (param_2[99] & 0x1f) << 0x18 | param_2[0x60] & 0x1f;
      uRam0000000016303d6c = (param_2[0x65] & 7) << 4 | (param_2[0x66] & 7) << 8 | param_2[100] & 7;
      uRam0000000016303d70 =
           (param_2[0x6d] & 0x1f) << 8 | (param_2[0x6e] & 0x1f) << 0x10 |
           (param_2[0x6f] & 0x1f) << 0x18 | param_2[0x6c] & 0x1f;
      uRam0000000016303d74 = (param_2[0x71] & 7) << 4 | (param_2[0x72] & 7) << 8 | param_2[0x70] & 7;
      uRam0000000016303d78 =
           (param_2[0x79] & 0x1f) << 8 | (param_2[0x7a] & 0x1f) << 0x10 |
           (param_2[0x7b] & 0x1f) << 0x18 | param_2[0x78] & 0x1f;
      uRam0000000016303d7c = (param_2[0x7d] & 7) << 4 | (param_2[0x7e] & 7) << 8 | param_2[0x7c] & 7;
    }
    xVar2 = 0;
    if (param_1 - 1 < 2) {
      uRam0000000016383d00 =
           (param_2[1] & 0xf) << 4 | (param_2[2] & 0xf) << 8 | *param_2 & 0xf | (uint4)param_2[7] << 0x1c |
           (param_2[3] & 0xf) << 0xc | (param_2[4] & 0xf) << 0x10 |
           (param_2[5] & 0xf) << 0x14 | (param_2[6] & 0xf) << 0x18;
      uRam0000000016383d04 =
           (param_2[9] & 0xf) << 4 | (param_2[10] & 0xf) << 8 | param_2[8] & 0xf | (uint4)param_2[0xf] << 0x1c |
           (param_2[0xb] & 0xf) << 0xc | (param_2[0xc] & 0xf) << 0x10 |
           (param_2[0xd] & 0xf) << 0x14 | (param_2[0xe] & 0xf) << 0x18;
      uRam0000000016383d08 =
           (param_2[0x11] & 0xf) << 4 | (param_2[0x12] & 0xf) << 8 |
           (param_2[0x13] & 0xf) << 0xc | param_2[0x10] & 0xf;
      uRam0000000016383d10 =
           (param_2[0x15] & 0xf) << 4 | (param_2[0x16] & 0xf) << 8 |
           param_2[0x14] & 0xf | (uint4)param_2[0x1b] << 0x1c |
           (param_2[0x17] & 0xf) << 0xc | (param_2[0x18] & 0xf) << 0x10 |
           (param_2[0x19] & 0xf) << 0x14 | (param_2[0x1a] & 0xf) << 0x18;
      uRam0000000016383d14 =
           (param_2[0x1d] & 0xf) << 4 | (param_2[0x1e] & 0xf) << 8 |
           param_2[0x1c] & 0xf | (uint4)param_2[0x23] << 0x1c |
           (param_2[0x1f] & 0xf) << 0xc | (param_2[0x20] & 0xf) << 0x10 |
           (param_2[0x21] & 0xf) << 0x14 | (param_2[0x22] & 0xf) << 0x18;
      uRam0000000016383d1c = uVar1 & 0x3fff;
      uRam0000000016383d50 = (*(uint2 *)(param_2 + 0x26) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 0x24) & 0x3ff;
      uRam0000000016383d54 = (*(uint2 *)(param_2 + 0x2a) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 0x28) & 0x3ff;
      uRam0000000016383d58 = (*(uint2 *)(param_2 + 0x2e) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 0x2c) & 0x3ff;
      uRam0000000016383d5c = (*(uint2 *)(param_2 + 0x32) & 0x3ff) << 0x10 | *(uint2 *)(param_2 + 0x30) & 0x3ff;
      uRam0000000016383d18 = (uint4)param_2[0x34];
      uRam0000000016383d60 = *(uint2 *)(param_2 + 0x3c) & 0x3ff;
      uRam0000000016383d64 = (*(uint4 *)(param_2 + 0x40) & 1) << 4 | *(uint4 *)(param_2 + 0x38) & 1 | iVar4 << 8;
      uRam0000000016383d24 =
           (param_2[0x4b] & 0xf) << 0xc | (param_2[0x4c] & 0xf) << 0x10 |
           (param_2[0x49] & 0xf) << 4 | (param_2[0x4a] & 0xf) << 8 | param_2[0x48] & 0xf;
      uRam0000000016383d30 = (*(uint2 *)(param_2 + 0x50) & 0x7ff) << 0x10 | *(uint2 *)(param_2 + 0x4e) & 0x7ff;
      uRam0000000016383d34 = (*(uint2 *)(param_2 + 0x54) & 0x7ff) << 0x10 | *(uint2 *)(param_2 + 0x52) & 0x7ff;
      uRam0000000016383d38 = *(uint2 *)(param_2 + 0x56) & 0x7ff;
      uRam0000000016383d40 = *(uint2 *)(param_2 + 0x58) & 0x7ff;
      uRam0000000016383d20 = (param_2[0x5b] & 0xf) << 4 | param_2[0x5a] & 0xf;
      uRam0000000016383d80 =
           (*(uint4 *)(param_2 + 0x68) & 1) << 4 | (*(uint4 *)(param_2 + 0x74) & 1) << 8 |
           *(uint4 *)(param_2 + 0x5c) & 1;
      uRam0000000016383d68 =
           (param_2[0x61] & 0x1f) << 8 | (param_2[0x62] & 0x1f) << 0x10 |
           (param_2[99] & 0x1f) << 0x18 | param_2[0x60] & 0x1f;
      uRam0000000016383d6c = (param_2[0x65] & 7) << 4 | (param_2[0x66] & 7) << 8 | param_2[100] & 7;
      uRam0000000016383d70 =
           (param_2[0x6d] & 0x1f) << 8 | (param_2[0x6e] & 0x1f) << 0x10 |
           (param_2[0x6f] & 0x1f) << 0x18 | param_2[0x6c] & 0x1f;
      uRam0000000016383d74 = (param_2[0x71] & 7) << 4 | (param_2[0x72] & 7) << 8 | param_2[0x70] & 7;
      uRam0000000016383d78 =
           (param_2[0x79] & 0x1f) << 8 | (param_2[0x7a] & 0x1f) << 0x10 |
           (param_2[0x7b] & 0x1f) << 0x18 | param_2[0x78] & 0x1f;
      uRam0000000016383d7c = (param_2[0x7d] & 7) << 4 | (param_2[0x7e] & 7) << 8 | param_2[0x7c] & 7;
      return xVar2;
    }
  }
  return xVar2;
}
