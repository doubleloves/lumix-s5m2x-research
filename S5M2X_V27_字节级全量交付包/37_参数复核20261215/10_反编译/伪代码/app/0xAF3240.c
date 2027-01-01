
xunknown8 F_AF3240(uint4 param_1,uint4 param_2,uint4 param_3)

{
  int8 iVar1;
  int8 iVar2;
  uint4 uVar3;
  code *pcVar4;
  int8 iVar5;
  
  param_1 = param_1 & 0xff;
  if (param_1 < 3) {
    param_2 = param_2 & 0xff;
    if (param_2 < 8) {
      uVar3 = param_3 & 0xff;
      if (uVar3 < 0x10) {
        iVar1 = (int8)(int4)param_2 + (int8)(int4)param_1 * 0x20;
        iVar5 = (iVar1 + 2) * 0x80;
        iVar2 = iRam000000011d5294e0 + iVar5;
        if (*(int4 *)(iRam000000011d5294e0 + iVar5) == 0) {
          if (((*(uint2 *)*pxRam000000011d5294c0 >> 3 & 1) != 0) &&
             (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
            (*pcVar4)(xRam000000011d5294e8,param_1,param_2);
            return 0x5012;
          }
        }
        else if ((*(uint4 *)(iVar2 + 8) & 1) == 0) {
          if (((*(uint2 *)*pxRam000000011d5294c0 >> 3 & 1) != 0) &&
             (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
            (*pcVar4)(xRam000000011d5294f0,param_1,param_2);
            return 0x5012;
          }
        }
        else if ((*(uint4 *)(iVar2 + 4) & 7) < 2) {
          if (((*(uint4 *)(iVar2 + 4) & 7) != 1) ||
             ((*(uint4 *)(iRam000000011d5294e0 + iVar1 * 0x80 + 0x138) >> (uint8)(param_3 & 0x1f) & 1) == 0)) {
            *(int4 *)(iRam000000011d5294e0 + ((int8)(int4)param_2 + (int8)(int4)param_1 * 0x20) * 0x80 + 0x130) =
                 1 << (uint8)(param_3 & 0x1f);
            return 0;
          }
          if (((*(uint2 *)*pxRam000000011d5294c0 >> 3 & 1) != 0) &&
             (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
            (*pcVar4)(xRam000000011d529500,param_1,uVar3,param_2);
            return 0x5012;
          }
        }
        else if (((*(uint2 *)*pxRam000000011d5294c0 >> 3 & 1) != 0) &&
                (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
          (*pcVar4)(xRam000000011d5294f8,param_1,param_2);
        }
        return 0x5012;
      }
      if (((*(uint2 *)*pxRam000000011d5294c0 >> 3 & 1) != 0) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d5294d8,uVar3);
        return 0x5001;
      }
    }
    else if (((*(uint2 *)*pxRam000000011d5294c0 >> 3 & 1) != 0) &&
            (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d5294d0,param_2);
      return 0x5001;
    }
  }
  else if (((*(uint2 *)*pxRam000000011d5294c0 >> 3 & 1) != 0) &&
          (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d5294c8,param_1);
  }
  return 0x5001;
}
