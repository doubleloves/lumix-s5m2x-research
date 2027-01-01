
uint8 F_37BF50(int4 param_1,int8 param_2,int4 param_3)

{
  uint4 uVar1;
  uint8 uVar2;
  uint4 uVar3;
  uint8 uVar4;
  uint8 uVar5;
  float8 fVar6;
  float8 fVar7;
  
  uVar5 = (param_2 * 4 - (int8)param_1 * (int8)param_1) + 8 >> 4;
  func_0x00011d3c1440(~uVar5 >> 0x3f,xRam000000011cdb2088,0x22d);
  fVar7 = (float8)(int8)uVar5;
  fVar6 = (float8)func_0x00011cb1fef8(fVar7);
  if (fVar6 < 0.0) {
    fVar6 = (float8)func_0x00011cb1fef8(fVar7);
    fVar6 = fVar6 * 65536.0 + -0.5;
  }
  else {
    fVar6 = (float8)func_0x00011cb1fef8(fVar7);
    fVar6 = fVar6 * 65536.0 + 0.5;
  }
  uVar3 = (uint4)fVar6;
  uVar1 = param_3 * 10;
  if (uVar1 == 0) {
    uVar1 = 0x7fffffff;
    if ((int4)uVar3 < 0) {
      uVar1 = 0x80000000;
    }
    return (uint8)uVar1;
  }
  if ((int4)uVar1 < 1) {
    uVar5 = -(uint8)(-uVar3 >> 0x1f);
    uVar4 = uVar5 & 0xffff000000000000 | (uint8)-uVar3 << 0x10;
    uVar2 = (uint8)(param_3 * -10);
    if (-1 < (int8)uVar5) {
      uVar5 = 0;
      if (uVar2 != 0) {
        uVar5 = (int8)(((uint4)(param_3 * -10) >> 1) + uVar4) / (int8)uVar2;
      }
      return uVar5;
    }
    uVar1 = param_3 * -10 + 1;
  }
  else {
    uVar4 = -(uint8)(uVar3 >> 0x1f) & 0xffff000000000000 | (uint8)uVar3 << 0x10;
    uVar2 = (uint8)(int4)uVar1;
    if (-1 < (int8)-(uint8)(uVar3 >> 0x1f)) {
      uVar5 = 0;
      if (uVar2 != 0) {
        uVar5 = (uVar4 + (int8)((int4)uVar1 >> 1)) / uVar2;
      }
      return uVar5;
    }
  }
  uVar5 = 0;
  if (uVar2 != 0) {
    uVar5 = (int8)(uVar4 - (int8)(int4)((uVar1 >> 1) - 1)) / (int8)uVar2;
  }
  return uVar5;
}
