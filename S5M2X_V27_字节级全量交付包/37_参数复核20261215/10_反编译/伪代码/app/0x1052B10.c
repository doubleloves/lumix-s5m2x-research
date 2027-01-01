
xunknown8 F_1052B10(char param_1,uint4 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  iVar1 = iRam000000011da88c30;
  if (param_1 == '\0') {
    if (param_2 != (uint4 *)0x0) {
      *(uint4 *)(iRam000000011da88c30 + 0x5d00) =
           *(uint4 *)(iRam000000011da88c30 + 0x5d00) & 0xfffffffe | *param_2 & 1;
      *(uint4 *)(iVar1 + 0x5d04) = param_2[1] & 1 | (param_2[2] & 3) << 4;
      *(uint4 *)(iVar1 + 0x5d20) = (uint2)param_2[3] & 0x3ff | (*(uint2 *)((int8)param_2 + 0xe) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x5d24) = (uint2)param_2[4] & 0x3ff | (*(uint2 *)((int8)param_2 + 0x12) & 0x3ff) << 0x10;
      *(uint4 *)(iVar1 + 0x5d28) = *(uint4 *)(iVar1 + 0x5d28) & 0xffffffe0 | (uint1)param_2[5] & 0x1f;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da88c18 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011da88c28);
    }
  }
  else if (((*(uint2 *)*pxRam000000011da88c18 >> 3 & 1) != 0) &&
          (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011da88c20,param_1);
  }
  return 0x4000001;
}
