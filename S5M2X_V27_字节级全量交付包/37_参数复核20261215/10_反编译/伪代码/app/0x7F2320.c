
void F_7F2320(xunknown4 *param_1,int8 param_2)

{
  if (*(int8 *)(param_1 + 0x1a) == 0) {
    return;
  }
  if ((((param_1[9] == *piRam000000011d228418) && (param_1[10] == *piRam000000011d228420)) &&
      (param_1[0xd] == *piRam000000011d228428)) &&
     (((param_1[0xe] == *piRam000000011d228430 && (*(char *)(param_1 + 0x24) == '\0')) &&
      (*(char *)(param_2 + 0xe8) != '\0')))) {
    return;
  }
  func_0x00011d7281e0();
  *pxRam000000011d228438 = *param_1;
  *piRam000000011d228418 = param_1[9];
  *piRam000000011d228420 = param_1[10];
  *piRam000000011d228428 = param_1[0xd];
  *piRam000000011d228430 = param_1[0xe];
  return;
}
