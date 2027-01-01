
xunknown8 F_1050760(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da86878 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011da86880);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      iVar1 = iRam000000011da86890 + (uint8)(param_1 & 0xff) * 0x1000;
      *(uint4 *)(iVar1 + 0x880) = *param_2 & 0xf | (param_2[1] & 0xf) << 4 | (param_2[2] & 0xf) << 8;
      *(uint4 *)(iVar1 + 0x884) = param_2[3] & 0xf | (*(uint2 *)(param_2 + 4) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x888) = param_2[6] & 0x1f | (*(uint2 *)(param_2 + 8) & 0xfff) << 0x10;
      *(uint4 *)(iVar1 + 0x88c) = param_2[10] & 7 | (*(uint2 *)(param_2 + 0xc) & 0xfff) << 0x10;
      *(uint4 *)(iVar1 + 0x890) = (uint4)*(uint2 *)(param_2 + 0xe);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da86878 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011da86888);
      return 0x2000001;
    }
  }
  return 0x2000001;
}
