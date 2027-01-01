
xunknown8 F_A358C0(uint4 param_1,int2 param_2)

{
  int4 iVar1;
  code *pcVar2;
  xunknown8 xVar3;
  xunknown1 axStack_6a [2];
  char cStack_68;
  
  iVar1 = (int4)param_2;
  if (iVar1 < 0) {
    if ((((*puRam000000011d46e670 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46e678 >> 2 & 1) != 0)) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d46e698,0x161,xRam000000011d46e690,xRam000000011d46e688,0x161,xRam000000011d46e680,iVar1)
      ;
    }
    xVar3 = 2;
  }
  else {
    func_0x00011d462a90(iVar1,axStack_6a);
    if (param_1 < 0x25) {
                    /* WARNING: Could not recover jumptable at 0x00011d46b9c8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      xVar3 = (*(code *)((int8)*(int2 *)(iRam000000011d46e6a0 + (uint8)param_1 * 2) * 4 + 0x11d46b9cc))();
      return xVar3;
    }
    if ((((*puRam000000011d46e670 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46e678 >> 2 & 1) != 0)) &&
       (pcVar2 = (code *)func_0x00011ca368dc(*(uint2 *)*pxRam000000011d46e678,(int8)cStack_68), pcVar2 != (code *)0x0)
       ) {
      (*pcVar2)(xRam000000011d46e8d8,0x2bf,xRam000000011d46e690,xRam000000011d46e688,0x2bf,xRam000000011d46e680,
                param_1,(int8)*(int2 *)(iRam000000011d46e6b0 + (int8)iVar1 * 0x2d0 + 4));
    }
    xVar3 = 1;
  }
  return xVar3;
}
