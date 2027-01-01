
xunknown8 F_9D5A20(int2 param_1,xunknown4 param_2)

{
  code *pcVar1;
  int8 iVar2;
  int8 iVar3;
  
  iVar3 = (int8)param_1;
  if ((((*puRam000000011d40bae0 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d40bae8 >> 3 & 1) == 0)) ||
     (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 == (code *)0x0)) {
    *(xunknown4 *)(iRam000000011d40baf0 + iVar3 * 0x2d0 + 0x7c) = param_2;
    return 0;
  }
  iVar2 = iRam000000011d40baf0 + iVar3 * 0x2d0;
  (*pcVar1)(xRam000000011d40bb08,xRam000000011d40bb00,0x1dba,xRam000000011d40baf8,(int8)*(int2 *)(iVar2 + 4),
            *(xunknown4 *)(iVar2 + 0x7c),param_2);
  *(xunknown4 *)(iRam000000011d40baf0 + iVar3 * 0x2d0 + 0x7c) = param_2;
  return 0;
}
