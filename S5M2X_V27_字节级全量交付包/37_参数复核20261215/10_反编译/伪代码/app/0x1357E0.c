
xunknown8 F_1357E0(int8 param_1,uint4 *param_2)

{
  xunknown8 xVar1;
  uint8 uVar2;
  int8 *piVar3;
  
  uVar2 = (uint8)(*param_2 >> 0xc) & 0xf;
  if (7 < (uint4)uVar2) {
    return 1;
  }
  xVar1 = 1;
  if ((*(int4 *)(param_1 + ((uint8)param_2[3] + ((int8)(int4)param_2[2] + (int8)(int4)param_2[1] * 0xb) * 4) * 4 + 8)
       != 0) && (piVar3 = *(int8 **)(param_1 + (uVar2 + 0x2e) * 8), piVar3 != (int8 *)0x0)) {
    (**(code **)(*piVar3 + 8))(piVar3);
    uVar2 = (uint8)(*param_2 >> 0xc) & 0xf;
    if ((uint4)uVar2 < 8) {
      *(xunknown8 *)(param_1 + (uVar2 + 0x2e) * 8) = 0;
    }
    xVar1 = 0;
    *(xunknown4 *)
     (param_1 + ((uint8)param_2[3] + ((int8)(int4)param_2[2] + (int8)(int4)param_2[1] * 0xb) * 4) * 4 + 8) = 0;
    *param_2 = 0;
  }
  return xVar1;
}
