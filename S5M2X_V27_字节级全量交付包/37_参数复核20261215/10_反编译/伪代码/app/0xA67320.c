
xunknown8 F_A67320(int2 param_1,int4 param_2)

{
  int8 iVar1;
  uint4 uVar2;
  int4 iVar3;
  uint4 uVar4;
  uint4 uVar5;
  int8 iVar6;
  code *pcVar7;
  uint8 uVar8;
  int8 iVar9;
  
  iVar9 = (int8)param_1;
  iVar6 = iRam000000011d49d6a8 + iVar9 * 0x2d0;
  uVar5 = *(uint4 *)(iVar6 + 8);
  uVar2 = uVar5 & 0xff;
  if (param_2 != 0) {
    uVar5 = func_0x00011dae6e10(uVar2,param_2);
    uVar4 = func_0x00011dae31c0(uVar2);
    uVar2 = func_0x00011dae5d10(uVar2,1);
    uVar2 = uVar4 | uVar5 | uVar2;
code_r0x00011d49d514:
    if (uVar2 == 0) {
      if ((((*puRam000000011d49d6b8 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49d6c0 >> 3 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d49d708,xRam000000011d49d6d0,0xf7d,xRam000000011d49d6c8,
                  (int8)*(int2 *)(iRam000000011d49d6a8 + iVar9 * 0x2d0 + 4),param_2);
      }
      return 0;
    }
    if ((((*puRam000000011d49d6b8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49d6c0 >> 2 & 1) != 0)) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d49d700,0xf79,xRam000000011d49d6d8,xRam000000011d49d6d0,0xf79,xRam000000011d49d6c8,
                (int8)*(int2 *)(iRam000000011d49d6a8 + iVar9 * 0x2d0 + 4));
    }
    return 4;
  }
  if (*(int4 *)(iVar6 + 0x78) == 2) {
    uVar4 = func_0x00011dae6e10(uVar2,0);
    uVar2 = func_0x00011dae73e0(uVar2);
    iVar6 = iRam000000011d49d6b0;
    uVar2 = uVar2 | uVar4;
    iVar3 = func_0x00011ca3784c(*(xunknown4 *)(iRam000000011d49d6b0 + (uint8)uVar5 * 4),0xffffffff);
    iVar1 = iRam000000011d49d6e8;
  }
  else {
    uVar2 = func_0x00011dae31c0(uVar2);
    iVar6 = iRam000000011d49d6b0;
    iVar3 = func_0x00011ca3784c(*(xunknown4 *)(iRam000000011d49d6b0 + (uint8)uVar5 * 4),0xffffffff);
    iVar1 = iRam000000011d49d6e8;
  }
  iRam000000011d49d6e8 = iVar1;
  if (iVar3 == 0) {
    uVar8 = (uint8)uVar5;
    if (*(int2 *)(iVar1 + uVar8 * 2) == -1) {
      iVar3 = func_0x00011ca3772c(*(xunknown4 *)(iVar6 + uVar8 * 4));
      if (iVar3 == 0) goto code_r0x00011d49d514;
      if ((((*puRam000000011d49d6b8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49d6c0 >> 2 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d49d6f8,0xf6a,xRam000000011d49d6d8,xRam000000011d49d6d0,0xf6a,xRam000000011d49d6c8,
                  (int8)*(int2 *)(iRam000000011d49d6a8 + iVar9 * 0x2d0 + 4),iVar3);
      }
    }
    else if ((((*puRam000000011d49d6b8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49d6c0 >> 2 & 1) != 0)) &&
            (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d49d6f0,0xf48,xRam000000011d49d6d8,xRam000000011d49d6d0,0xf48,xRam000000011d49d6c8,
                (int8)*(int2 *)(iVar1 + uVar8 * 2),(int8)*(int2 *)(iRam000000011d49d6a8 + iVar9 * 0x2d0 + 4));
    }
  }
  else if ((((*puRam000000011d49d6b8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49d6c0 >> 2 & 1) != 0)) &&
          (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
    (*pcVar7)(xRam000000011d49d6e0,0xf40,xRam000000011d49d6d8,xRam000000011d49d6d0,0xf40,xRam000000011d49d6c8,
              (int8)*(int2 *)(iRam000000011d49d6a8 + iVar9 * 0x2d0 + 4),iVar3);
  }
  return 1;
}
