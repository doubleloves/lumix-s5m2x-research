
xunknown8 F_A66300(int2 param_1)

{
  code *pcVar1;
  int8 iVar2;
  xunknown1 axStack_10 [12];
  int4 iStack_4;
  
  iVar2 = iRam000000011d49c478 + (int8)param_1 * 0x2d0;
  if (*(int4 *)(iVar2 + 0x7c) != 7) {
    if ((((*puRam000000011d49c480 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49c488 >> 2 & 1) != 0)) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011d49c4a8,0xfa5,xRam000000011d49c4a0,xRam000000011d49c498,0xfa5,xRam000000011d49c490,
                (int8)*(int2 *)(iVar2 + 4),*(xunknown4 *)(iVar2 + 0x7c));
    }
    return 4;
  }
  func_0x00011ca37254(*(xunknown4 *)(iRam000000011d49c4b0 + (uint8)*(uint4 *)(iVar2 + 8) * 4),axStack_10);
  if (iStack_4 == 0xf) {
    if ((((*puRam000000011d49c480 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49c488 >> 3 & 1) != 0)) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      (*pcVar1)(xRam000000011d49c4c0,xRam000000011d49c498,0xfae,xRam000000011d49c490,(int8)*(int2 *)(iVar2 + 4));
    }
  }
  else if ((((*puRam000000011d49c480 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49c488 >> 3 & 1) != 0)) &&
          (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
    (*pcVar1)(xRam000000011d49c4b8,xRam000000011d49c498,0xfab,xRam000000011d49c490,(int8)*(int2 *)(iVar2 + 4),iStack_4
             );
    return 0;
  }
  return 0;
}
