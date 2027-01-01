
void F_89B050(int8 param_1,int8 param_2)

{
  int8 iVar1;
  
  iVar1 = 0;
  do {
    if ((*(char *)(param_2 + iVar1 + 0x3c) != '\0') && (*(char *)(param_1 + iVar1) == '\0')) {
      *(xunknown1 *)(param_2 + iVar1 + 0x3c) = 0;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 4);
  iVar1 = *(int8 *)(param_1 + 0x118);
  if ((*(char *)(param_2 + 0x40) != '\0') && (*(char *)(iVar1 + 0x50) == '\0')) {
    *(xunknown1 *)(param_2 + 0x40) = 0;
  }
  if ((*(char *)(param_2 + 0x41) != '\0') && (*(char *)(iVar1 + 0xc0) == '\0')) {
    *(xunknown1 *)(param_2 + 0x41) = 0;
  }
  if ((*(char *)(param_2 + 0x42) != '\0') && (*(char *)(iVar1 + 0x120) == '\0')) {
    *(xunknown1 *)(param_2 + 0x42) = 0;
  }
  if ((*(char *)(param_2 + 0x43) != '\0') && (*(char *)(iVar1 + 0x198) == '\0')) {
    *(xunknown1 *)(param_2 + 0x43) = 0;
  }
  return;
}
