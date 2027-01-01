
xunknown8 F_10CDBB0(void)

{
  if (*piRam000000011db03be0 == 0) {
    *piRam000000011db03be0 = 1;
    return 0x1000000;
  }
  return 0x1000001;
}
