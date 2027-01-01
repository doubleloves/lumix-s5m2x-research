
uint1 F_843FE0(int8 param_1)

{
  char cVar1;
  
  cVar1 = func_0x00011cf150f0();
  if (((cVar1 != '\0') && (cVar1 = func_0x00011d2eb7b0(), cVar1 == '\0')) &&
     (cVar1 = func_0x00011cf1d380(), cVar1 != '\0')) {
    if (*(uint1 *)(param_1 + 0x75) != 0) {
      return *(uint1 *)(param_1 + 0x75);
    }
    if ((((*(uint4 *)(param_1 + 0x7c) & 0xfffffffd) != 1) && (*(char *)(param_1 + 0x162) != '\0')) &&
       ((*(char *)(param_1 + 0x163) != '\0' &&
        ((cVar1 = func_0x00011d27eb00(), cVar1 == '\0' && (*(char *)(param_1 + 0x74) == '\0')))))) {
      return *(uint1 *)(param_1 + 0x10c) ^ 1;
    }
  }
  return 0;
}
