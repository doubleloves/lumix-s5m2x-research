
void F_1DDB70(void)

{
  int4 iVar1;
  int8 *piVar2;
  int8 iVar3;
  int8 unaff_x19;
  int8 unaff_x21;
  int8 unaff_x22;
  xunknown1 xStack0000000000000048;
  
  func_0x00011f60edc0();
  iVar3 = func_0x00011f686a10(0x88,0x11ecabee8);
  if (iVar3 == 0) {
    *(xunknown8 *)(unaff_x19 + 200) = 0;
  }
  else {
    func_0x00011f5f63b0(iVar3,&xStack0000000000000048,1);
    *(int8 *)(unaff_x19 + 200) = iVar3;
  }
  *(xunknown1 *)(unaff_x19 + 0xdf) = 1;
  if ((*(int4 *)(unaff_x21 + 0x10) - 6U < 2) || (piVar2 = *(int8 **)(unaff_x19 + 200), piVar2 == (int8 *)0x0)) {
code_r0x00011f5f39a0:
    func_0x00011f5f8ca0();
    func_0x00011f60ef20();
  }
  else {
    if (*(char *)(unaff_x19 + 0xdd) != '\0') {
      if (*(char *)(unaff_x21 + 0x1c) != '\0') goto code_r0x00011f5f39a0;
      if (*(int8 *)(unaff_x19 + 0xe0) != 0) {
        func_0x00011f682100(0xffffffff,0x11f9c3c98,unaff_x22 + 0x8f0,0xf8);
        if (*(int8 **)(unaff_x19 + 0xe0) != (int8 *)0x0) {
          (**(code **)(**(int8 **)(unaff_x19 + 0xe0) + 0x10))();
        }
      }
      iVar3 = func_0x00011f686a10(0x20,0x11ecabee8);
      if (iVar3 != 0) {
        func_0x00011f66c340();
      }
      *(int8 *)(unaff_x19 + 0xe0) = iVar3;
      iVar1 = (**(code **)(**(int8 **)(unaff_x19 + 200) + 0x28))(*(int8 **)(unaff_x19 + 200));
      if (iVar1 != 0) {
        func_0x00011f6204c0(*(xunknown8 *)(unaff_x19 + 0xb8),*(int8 *)(unaff_x19 + 200) + 0x28);
        if (*(int8 **)(unaff_x19 + 0xe0) != (int8 *)0x0) {
          (**(code **)(**(int8 **)(unaff_x19 + 0xe0) + 0x10))();
        }
        *(xunknown8 *)(unaff_x19 + 0xe0) = 0;
        return;
      }
      func_0x00011f66c110(*(xunknown8 *)(unaff_x19 + 0xe0),0xffffffff);
      if (*(int8 **)(unaff_x19 + 0xe0) != (int8 *)0x0) {
        (**(code **)(**(int8 **)(unaff_x19 + 0xe0) + 0x10))();
      }
      piVar2 = *(int8 **)(unaff_x19 + 200);
      *(xunknown1 *)(unaff_x19 + 0xdd) = 0;
      *(xunknown8 *)(unaff_x19 + 0xe0) = 0;
    }
    iVar1 = (**(code **)(*piVar2 + 0x20))(piVar2,unaff_x21 + 0x10);
    if (iVar1 != 0) {
      func_0x00011f6204c0(*(xunknown8 *)(unaff_x19 + 0xb8),*(int8 *)(unaff_x19 + 200) + 0x28);
    }
  }
  return;
}
