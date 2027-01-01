
xunknown8 F_1078D20(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011daaedf8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaee00);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011daaee10 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x884) = (uint4)*param_2;
      *(uint4 *)(iVar1 + 0x880) = (uint4)param_2[3];
      *(uint4 *)(iVar1 + 0x888) = (uint4)param_2[4];
      *(uint4 *)(iVar1 + 0x8b8) =
           *(uint4 *)(iVar1 + 0x8b8) & 0xffffffc0 |
           *(uint4 *)(iVar1 + 0x8b8) & 0xc | (uint1)param_2[5] & 3 | (*(uint1 *)((int8)param_2 + 0xb) & 3) << 4;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daaedf8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaee08);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
