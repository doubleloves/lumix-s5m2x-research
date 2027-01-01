
bool F_952450(void)

{
  if (*(char *)(iRam000000011d388480 + 0x10c) == '\t') {
    return *(char *)(iRam000000011d388480 + 0x1ff) == '\x03';
  }
  return false;
}
