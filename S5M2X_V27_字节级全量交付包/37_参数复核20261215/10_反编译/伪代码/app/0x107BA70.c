
xunknown8 F_107BA70(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dab1b58 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab1b60);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011dab1b70 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0x4ac) =
           *(uint4 *)(iVar1 + 0x4ac) & 0xfffc0000 | *(uint4 *)(iVar1 + 0x4ac) & 0x1ffff | (*param_2 & 1) << 0x11;
      *(uint4 *)(iVar1 + 0x42c) = *(uint2 *)(param_2 + 2) & 0x7ff;
      *(uint4 *)(iVar1 + 0x4ac) = *(uint4 *)(iVar1 + 0x4ac) & 0xfcffffbf | 0xf10030;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dab1b58 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011dab1b68);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
