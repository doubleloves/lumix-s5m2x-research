
xunknown8 F_DC8B90(int8 param_1,xunknown4 *param_2)

{
  if (param_1 == 0 || param_2 == (xunknown4 *)0x0) {
    return 0xd;
  }
  if (*(char *)(param_1 + 0xbdc) == '\0') {
    if (*(char *)(param_1 + 0xc24) == '\0') {
      if (*(int4 *)(param_1 + 0xc04) == 2) {
        *param_2 = 0x1c;
        return 0;
      }
      *param_2 = 0x1b;
      return 0;
    }
    if (*(int4 *)(param_1 + 0xc28) == 2) {
      *param_2 = 0x1e;
      return 0;
    }
    *param_2 = 0x1d;
    return 0;
  }
  if (*(char *)(param_1 + 0xc24) != '\0') {
    if (*(char *)(param_1 + 0xc74) == '\0') {
      *param_2 = 5;
      return 0;
    }
    *param_2 = 6;
    return 0;
  }
  if (*(char *)(param_1 + 0xc74) != '\0') {
    *param_2 = 4;
    return 0;
  }
  if ((((((*(int4 *)(param_1 + 0xb08) == 3) || (*(int4 *)(param_1 + 0xb0c) - 3U < 2)) ||
        (*(int4 *)(param_1 + 0xb10) - 3U < 2)) ||
       ((*(int4 *)(param_1 + 0xb14) - 3U < 2 || (*(int4 *)(param_1 + 0xb18) - 3U < 2)))) ||
      ((*(int4 *)(param_1 + 0xb1c) - 3U < 2 ||
       ((*(int4 *)(param_1 + 0xb20) - 3U < 2 || (*(int4 *)(param_1 + 0xb24) - 3U < 2)))))) ||
     (*(int4 *)(param_1 + 0xb28) - 3U < 2)) {
    *param_2 = 3;
    return 0;
  }
  if (*(int4 *)(param_1 + 0xc08) == 3) {
    *param_2 = 2;
    return 0;
  }
  *param_2 = 1;
  return 0;
}
