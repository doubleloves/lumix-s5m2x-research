
xunknown8 F_1078C20(uint4 param_1,int8 param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == 0) {
    if (((*(uint2 *)*pxRam000000011daaed00 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaed08);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011daaed18 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x8d8) = (uint4)*(uint1 *)(param_2 + 0x10);
      *(uint4 *)(iVar1 + 0x8f8) =
           *(uint1 *)(param_2 + 0x11) & 1 | (*(uint1 *)(param_2 + 0x12) & 0xf) << 8 |
           (*(uint1 *)(param_2 + 0x13) & 0xf) << 0x10 | (*(uint1 *)(param_2 + 0x14) & 7) << 0x18;
      *(uint4 *)(iVar1 + 0x8fc) = (uint4)*(uint1 *)(param_2 + 0x15);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daaed00 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaed10);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
