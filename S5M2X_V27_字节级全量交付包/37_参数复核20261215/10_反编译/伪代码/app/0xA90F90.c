
xunknown8 F_A90F90(uint4 param_1,int2 param_2)

{
  xunknown8 xVar1;
  code *pcVar2;
  
  if (param_1 < 0x27) {
                    /* WARNING: Could not recover jumptable at 0x00011d4c6ff0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    xVar1 = (*(code *)((int8)*(int2 *)(iRam000000011d4c99d0 + (uint8)param_1 * 2) * 4 + 0x11d4c6ff4))();
    return xVar1;
  }
  if ((((*puRam000000011d4c99e8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4c99f0 >> 2 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d4c9c18,0x220,xRam000000011d4c9a18,xRam000000011d4c9b38,0x220,xRam000000011d4c99f8,param_1,
              (int8)*(int2 *)(iRam000000011d4c99d8 + (int8)(int4)param_2 * 0x2d0 + 4));
  }
  return 1;
}
