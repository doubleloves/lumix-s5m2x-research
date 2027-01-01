
xunknown8 F_1078930(uint4 param_1,int8 param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == 0) {
    if (((*(uint2 *)*pxRam000000011daaea08 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaea10);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011daaea20 + (uint8)(param_1 & 0xff) * 0x2000;
      *(uint4 *)(iVar1 + 0xbe0) =
           *(uint1 *)(param_2 + 0x14) & 1 | 0xe00 | (*(uint1 *)(param_2 + 0x16) & 0xf) << 0x10 |
           (*(uint1 *)(param_2 + 0x17) & 7) << 0x18;
      *(uint4 *)(iVar1 + 0xbe8) = (uint4)*(uint1 *)(param_2 + 0x18);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daaea08 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaea18);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
