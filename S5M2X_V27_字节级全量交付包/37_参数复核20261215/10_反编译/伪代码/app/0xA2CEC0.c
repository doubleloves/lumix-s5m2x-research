
xunknown8 F_A2CEC0(int2 param_1)

{
  code *pcVar1;
  int8 iVar2;
  
  iVar2 = iRam000000011d462fb0 + (int8)param_1 * 0x2d0;
  if (*(int4 *)(iVar2 + 0x7c) == 7) {
    if ((((*puRam000000011d462fa8 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462fb8 >> 3 & 1) != 0)) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011d462fe0,xRam000000011d462fc8,0xe15,xRam000000011d462fc0,(int8)*(int2 *)(iVar2 + 4));
    }
    return 0;
  }
  if ((((*puRam000000011d462fa8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462fb8 >> 2 & 1) != 0)) &&
     (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
    (*pcVar1)(xRam000000011d462fd8,0xe11,xRam000000011d462fd0,xRam000000011d462fc8,0xe11,xRam000000011d462fc0,
              (int8)*(int2 *)(iVar2 + 4),*(xunknown4 *)(iVar2 + 0x7c));
  }
  return 4;
}
