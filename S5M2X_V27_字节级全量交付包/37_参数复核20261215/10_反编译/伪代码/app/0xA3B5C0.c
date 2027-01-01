
xunknown8 F_A3B5C0(int2 param_1)

{
  code *pcVar1;
  int8 iVar2;
  xunknown1 axStack_10 [12];
  int4 iStack_4;
  
  iVar2 = iRam000000011d4716e8 + (int8)param_1 * 0x2d0;
  if (*(int4 *)(iVar2 + 0x7c) != 7) {
    if ((((*puRam000000011d4716f0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4716f8 >> 2 & 1) != 0)) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011d471718,0xa11,xRam000000011d471710,xRam000000011d471708,0xa11,xRam000000011d471700,
                (int8)*(int2 *)(iVar2 + 4),*(xunknown4 *)(iVar2 + 0x7c));
    }
    return 4;
  }
  func_0x00011ca37254(*(xunknown4 *)(iRam000000011d471720 + (uint8)*(uint1 *)(iVar2 + 8) * 4),axStack_10);
  if (((iStack_4 != 0xf) && ((*puRam000000011d4716f0 >> 2 & 1) != 0)) &&
     (((*(uint2 *)*pxRam000000011d4716f8 >> 3 & 1) != 0 &&
      (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)))) {
    (*pcVar1)(xRam000000011d471728,xRam000000011d471708,0xa18,xRam000000011d471700,(int8)*(int2 *)(iVar2 + 4),iStack_4
             );
  }
  return 0;
}
