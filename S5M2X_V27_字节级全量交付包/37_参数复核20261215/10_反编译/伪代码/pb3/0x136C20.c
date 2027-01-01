
xunknown8 * F_136C20(xunknown8 *param_1)

{
  int8 iVar1;
  uint8 uVar2;
  uint8 uVar3;
  
  *param_1 = 0x11f9b7990;
  func_0x00011f58acd0(param_1 + 0x105,1);
  func_0x00011f58acd0(param_1 + 0x10b,1);
  func_0x00011f58afb0(param_1 + 0x10b);
  func_0x00011f58afb0(param_1 + 0x105);
  *param_1 = 0x11f9b7650;
  func_0x00011f546bf0(param_1,1);
  func_0x00011f585e00(param_1 + 0xed);
  uVar2 = 0;
  do {
    iVar1 = uVar2 * 8;
    uVar3 = uVar2 & 0xffffffff;
    uVar2 = uVar2 + 1;
    if (param_1 == *(xunknown8 **)(iVar1 + 0x121fd7f70)) {
      *(xunknown8 *)(uVar3 * 8 + 0x121fd7f70) = 0;
      break;
    }
  } while (uVar2 != 0xe);
  func_0x00011f597c20(param_1 + 0xfc);
  func_0x00011f58afb0(param_1 + 0xf6);
  func_0x00011f586330(param_1 + 0xed);
  return param_1;
}
