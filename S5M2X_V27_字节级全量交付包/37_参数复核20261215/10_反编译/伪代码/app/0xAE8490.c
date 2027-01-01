
xunknown8 F_AE8490(uint8 param_1,int8 param_2,int4 param_3)

{
  code *pcVar1;
  int8 iVar2;
  
  param_1 = param_1 & 0xff;
  if ((uint4)param_1 < 9) {
    if (param_2 == 0) {
      if (((*(uint2 *)*pxRam000000011d51e5c0 >> 3 & 1) != 0) &&
         (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
        (*pcVar1)(xRam000000011d51e5d0);
      }
    }
    else {
      if (param_3 != 0) {
        if ((*(uint1 *)(*(int8 *)(iRam000000011d51e5e0 + param_1 * 8) + 2) & 7) == 4) {
          *(int8 *)(iRam000000011d51e5e8 + param_1 * 0x50 + 8) = param_2;
        }
        else {
          *(int8 *)(iRam000000011d51e5e8 + param_1 * 0x50) = param_2;
        }
        iVar2 = iRam000000011d51e5e8 + param_1 * 0x50;
        *(int4 *)(iVar2 + 0x20) = param_3;
        *(xunknown4 *)(iVar2 + 0x28) = 0;
        *(xunknown1 *)(iVar2 + 0x3d) = 0;
        return 0;
      }
      if (((*(uint2 *)*pxRam000000011d51e5c0 >> 3 & 1) != 0) &&
         (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
        (*pcVar1)(xRam000000011d51e5d8,0);
        return 0x200001;
      }
    }
  }
  else if (((*(uint2 *)*pxRam000000011d51e5c0 >> 3 & 1) != 0) &&
          (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
    (*pcVar1)(xRam000000011d51e5c8,param_1);
    return 0x200001;
  }
  return 0x200001;
}
