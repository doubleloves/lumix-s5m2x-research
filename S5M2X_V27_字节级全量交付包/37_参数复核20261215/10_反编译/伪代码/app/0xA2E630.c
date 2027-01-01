
void F_A2E630(uint4 param_1,uint8 param_2,uint4 param_3)

{
  uint4 uVar1;
  uint4 uVar2;
  code *pcVar3;
  
  param_2 = param_2 & 0xffffffff;
  if ((((*puRam000000011d464790 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d464798 >> 3 & 1) != 0)) &&
     (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
    (*pcVar3)(xRam000000011d4647b8,xRam000000011d4647b0,0x1434,xRam000000011d4647a8,
              (int8)*(int2 *)(iRam000000011d4647a0 + (uint8)param_3 * 0x2d0 + 4),param_2,param_1);
  }
  if ((((int4)*(int2 *)(iRam000000011d4647c0 + param_2 * 6) != param_3) && ((*puRam000000011d464790 & 1) != 0)) &&
     (((*(uint2 *)*pxRam000000011d464798 >> 2 & 1) != 0 &&
      (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)))) {
    (*pcVar3)(xRam000000011d4647d0,0x1437,xRam000000011d4647c8,xRam000000011d4647b0,0x1437,xRam000000011d4647a8,
              (int8)*(int2 *)(iRam000000011d4647a0 + (uint8)param_3 * 0x2d0 + 4),param_2,param_1);
  }
  uVar1 = param_1 | 0x200;
  if ((param_1 & 2) == 0) {
    uVar1 = param_1;
  }
  uVar2 = uVar1 | 0x100;
  if ((param_1 & 1) == 0) {
    uVar2 = uVar1;
  }
  func_0x00011ca366bc(*(xunknown4 *)(iRam000000011d4647d8 + param_2 * 4),uVar2);
  return;
}
