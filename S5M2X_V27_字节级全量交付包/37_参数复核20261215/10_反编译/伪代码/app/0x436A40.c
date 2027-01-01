
void F_436A40(uint8 param_1,uint8 param_2,uint8 param_3,uint8 param_4,uint4 param_5,xunknown2 *param_6,
             xunknown2 *param_7)

{
  xunknown2 xVar1;
  float8 fVar2;
  float8 fVar3;
  float8 fVar4;
  float8 fVar5;
  
  fVar5 = (float8)param_5;
  fVar3 = (float8)param_3 / fVar5;
  fVar4 = (float8)param_4 / fVar5;
  fVar2 = (float8)func_0x00011cb1eeb0(fVar3);
  *param_6 = (int2)(int4)fVar2;
  fVar2 = (float8)func_0x00011cb1eeb0(fVar4);
  param_6[1] = (int2)(int4)fVar2;
  fVar3 = ((float8)param_1 / fVar5 - fVar3 * fVar3) + ((float8)param_2 / fVar5 - fVar4 * fVar4);
  func_0x00011cb1fef8(fVar3);
  fVar2 = (float8)func_0x00011cb1eeb0();
  xVar1 = 0;
  if (0.0 < fVar2) {
    func_0x00011cb1fef8(fVar3);
    fVar2 = (float8)func_0x00011cb1eeb0();
    xVar1 = 0xffff;
    if (fVar2 < 65535.0) {
      func_0x00011cb1fef8(fVar3);
      fVar2 = (float8)func_0x00011cb1eeb0();
      *param_7 = (int2)(int4)fVar2;
      return;
    }
  }
  *param_7 = xVar1;
  return;
}
