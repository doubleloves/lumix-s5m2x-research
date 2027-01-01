
void F_4C1360(uint2 param_1,uint4 *param_2,xunknown4 *param_3)

{
  uint4 uVar1;
  
  *param_3 = 0;
  if (param_1 < 0xa004) {
    if (param_1 < 0xa002) {
      if (param_1 == 0x927c) goto code_r0x00011f8d73e8;
      if (param_1 < 0x927d) {
        if (param_1 != 0x9208) {
          return;
        }
        goto code_r0x00011f8d7454;
      }
      if (param_1 == 0x9286) {
        if (param_2[2] != 0x800a) {
          return;
        }
        goto code_r0x00011f8d73e8;
      }
      if (param_1 != 0xa001) {
        return;
      }
      uVar1 = param_2[2];
      if (uVar1 == 0xc) goto code_r0x00011f8d73e8;
    }
    else {
      uVar1 = param_2[2];
    }
    if (uVar1 == 0x12) {
code_r0x00011f8d7420:
      *param_3 = 2;
      return;
    }
  }
  else {
    if (param_1 == 0xa404) goto code_r0x00011f8d73e8;
    if (param_1 < 0xa405) {
      if (param_1 == 0xa005) {
        if (param_2[2] != 0x12) goto code_r0x00011f8d73e8;
        goto code_r0x00011f8d7420;
      }
      if (param_1 != 0xa403) {
        return;
      }
    }
    else {
      if (param_1 < 0xa408) {
        return;
      }
      if (0xa40a < param_1) {
        if (param_1 != 0xa500) {
          return;
        }
        if ((*param_2 >> 1 & 1) != 0) goto code_r0x00011f8d7420;
        goto code_r0x00011f8d73e8;
      }
    }
code_r0x00011f8d7454:
    if (param_2[2] == 0xc || param_2[2] == 0x12) {
code_r0x00011f8d73e8:
      *param_3 = 1;
      return;
    }
  }
  return;
}
