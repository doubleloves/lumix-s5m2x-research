
int8 F_9D5790(int2 param_1,int4 param_2)

{
  code *pcVar1;
  int8 iVar2;
  
  if ((((*puRam000000011d40b840 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d40b848 >> 3 & 1) != 0)) &&
     (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
    iVar2 = iRam000000011d40b850 + (int8)param_1 * 0x2d0;
    (*pcVar1)(xRam000000011d40b868,xRam000000011d40b860,0x1d94,xRam000000011d40b858,*(xunknown4 *)(iVar2 + 0x7c),
              param_2,(int8)*(int2 *)(iVar2 + 4));
  }
  return (uint8)(param_2 != *(int4 *)(iRam000000011d40b850 + (int8)param_1 * 0x2d0 + 0x7c)) << 2;
}
