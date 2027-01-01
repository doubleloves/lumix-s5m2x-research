
xunknown8 F_10787E0(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  uint4 uVar2;
  code *pcVar3;
  
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011daae908 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011daae910);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011daae920 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x820) = (uint4)*param_2;
      uVar2 = *(uint4 *)(iVar1 + 0x8d4);
      *(uint4 *)(iVar1 + 0x8d4) =
           uVar2 & 0xff000000 |
           uVar2 & 0xc0000 |
           uVar2 & 0xfcf8 | uVar2 & 3 | (*(uint1 *)((int8)param_2 + 5) & 1) << 2 | 0xf0 |
           ((uint1)param_2[3] & 3) << 0x10 | ((uint1)param_2[1] & 3) << 0x14 |
           (*(uint1 *)((int8)param_2 + 3) & 1) << 0x16 | ((uint1)param_2[2] & 1) << 0x17;
      *(uint4 *)(iVar1 + 0x898) = (uint4)param_2[6];
      *(uint4 *)(iVar1 + 0x89c) = (uint4)param_2[8];
      *(uint4 *)(iVar1 + 0x8a0) = (uint4)param_2[7];
      *(uint4 *)(iVar1 + 0x8ac) = (uint4)param_2[9];
      if (*(xunknown4 **)(param_2 + 0x10) != (xunknown4 *)0x0) {
        *(xunknown4 *)(iVar1 + 0x8dc) = **(xunknown4 **)(param_2 + 0x10);
        *(int4 *)(iVar1 + 0xbe4) = (int4)*(int2 *)(*(int8 *)(param_2 + 0x10) + 4);
      }
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daae908 >> 3 & 1) != 0) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011daae918);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
