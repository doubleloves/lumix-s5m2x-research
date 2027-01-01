
void F_A298E0(xunknown4 *param_1,uint8 param_2)

{
  int8 iVar1;
  code *UNRECOVERED_JUMPTABLE;
  
  if ((((*puRam000000011d45fa08 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d45fa10 >> 3 & 1) != 0)) &&
     (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d45fa28,xRam000000011d45fa20,0xaa2,xRam000000011d45fa18);
  }
  if (param_1 != (xunknown4 *)0x0) {
    *pxRam000000011d45fa40 = (int2)param_2;
    iVar1 = iRam000000011d45fa48 + (param_2 & 0xffff) * 0x2d0;
    *(char *)(iVar1 + 0x150) = (char)*(xunknown4 *)(iVar1 + 8);
    *(xunknown4 *)(iVar1 + 0x154) = *param_1;
    *(int4 *)(iVar1 + 0x158) = (int4)param_2;
    func_0x00011ca366bc(*pxRam000000011d45fa50,0x100);
    return;
  }
  if ((((*puRam000000011d45fa08 & 1) == 0) || ((*(uint2 *)*pxRam000000011d45fa10 >> 2 & 1) == 0)) ||
     (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE == (code *)0x0)) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00011d45fa00. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (xRam000000011d45fa38,0xaa5,xRam000000011d45fa30,xRam000000011d45fa20,0xaa5,xRam000000011d45fa18);
  return;
}
