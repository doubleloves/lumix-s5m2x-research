
xunknown8 F_104C360(uint4 param_1,uint4 *param_2)

{
  if (param_2 == (uint4 *)0x0) {
    return 2;
  }
  if ((param_1 & 0xfffffffd) == 0) {
    uRam00000000172a2030 = (param_2[1] & 1) << 4 | *param_2 & 1;
  }
  if (param_1 - 1 < 2) {
    uRam00000000172a3030 = (param_2[1] & 1) << 4 | *param_2 & 1;
    return 0;
  }
  return 0;
}
