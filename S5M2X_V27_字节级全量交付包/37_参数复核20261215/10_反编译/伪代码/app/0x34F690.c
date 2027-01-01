
void F_34F690(xunknown8 param_1)

{
  int4 iVar1;
  
  iVar1 = func_0x00011d1f19e0(param_1,xRam000000011cd85768);
  if (iVar1 == 0) {
    if (*piRam000000011cd85770 == 1) {
      *(uint1 *)(iRam000000011cd85778 + 0x6fb) = *(uint1 *)(iRam000000011cd85778 + 0x6fb) | 2;
      iVar1 = func_0x00011d272ca0(xRam000000011cd85780);
      if (((iVar1 == 0x78) && (iVar1 = func_0x00011d272ca0(xRam000000011cd85788), iVar1 == 0x78)) &&
         ((*(uint4 *)(iRam000000011cd85790 + 0xb7c) & 0xff00ff) == 0)) {
        *(xunknown1 *)(iRam000000011cd85790 + 0x16a2) = 1;
      }
    }
    else if (*(char *)(iRam000000011cd85790 + 0xaa0) == '\x06') {
      *(uint1 *)(iRam000000011cd85778 + 0x6fb) = *(uint1 *)(iRam000000011cd85778 + 0x6fb) | 2;
      return;
    }
  }
  else {
    *(uint1 *)(iRam000000011cd85778 + 0x6fb) = *(uint1 *)(iRam000000011cd85778 + 0x6fb) & 0xfd;
  }
  return;
}
