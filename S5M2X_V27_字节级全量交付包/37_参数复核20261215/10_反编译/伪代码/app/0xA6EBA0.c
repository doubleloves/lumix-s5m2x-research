
xunknown8 F_A6EBA0(uint4 param_1,int2 param_2)

{
  uint4 uVar1;
  code *pcVar2;
  xunknown8 xVar3;
  uint8 uVar4;
  
  uVar4 = (uint8)param_2;
  uVar1 = *(uint4 *)(iRam000000011d4a7650 + uVar4 * 0x2d0 + 8);
  if (uVar1 < 2) {
    if (param_1 < 0x25) {
                    /* WARNING: Could not recover jumptable at 0x00011d4a4cb8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      xVar3 = (*(code *)((int8)*(int2 *)(iRam000000011d4a7688 + (uint8)param_1 * 2) * 4 + 0x11d4a4cbc))();
      return xVar3;
    }
    if ((((*puRam000000011d4a7658 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a7660 >> 2 & 1) == 0)) ||
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 == (code *)0x0)) {
      xVar3 = 1;
    }
    else {
      (*pcVar2)(xRam000000011d4a78a0,0x2a0,xRam000000011d4a7678,xRam000000011d4a7670,0x2a0,xRam000000011d4a7668,
                param_1,(int8)*(int2 *)(iRam000000011d4a7650 + uVar4 * 0x2d0 + 4));
      xVar3 = 1;
    }
  }
  else {
    if ((((*puRam000000011d4a7658 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a7660 >> 2 & 1) != 0)) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d4a7680,400,xRam000000011d4a7678,xRam000000011d4a7670,400,xRam000000011d4a7668,
                uVar4 & 0xffffffff,param_1,uVar1);
    }
    xVar3 = 2;
  }
  return xVar3;
}
