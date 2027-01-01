
bool F_187580(void)

{
  uint2 uVar1;
  int8 iVar2;
  
  iVar2 = func_0x00011eea3360();
  uVar1 = *(uint2 *)(iVar2 + 4);
  if (uVar1 < 0x62) {
    if ((uVar1 < 0x60) && (uVar1 != 0x37)) {
      if (uVar1 < 0x38) {
        if ((uVar1 != 10) && (uVar1 != 0xe)) goto code_r0x00011ef3d5f4;
      }
      else if ((uVar1 != 0x4b) && ((uVar1 != 0x50 && (uVar1 != 0x3f)))) {
code_r0x00011ef3d5f4:
        iVar2 = func_0x00011eea3360();
        return *(int2 *)(iVar2 + 0x4dd8) != 0;
      }
    }
  }
  else if (uVar1 != 0x223) {
    if (uVar1 < 0x224) {
      if (((uVar1 != 0x17e) && (uVar1 != 0x1ce)) && (uVar1 != 0x9c)) goto code_r0x00011ef3d5f4;
    }
    else if (uVar1 != 0x24c) {
      if (uVar1 < 0x24d) {
        if (uVar1 != 0x23c) goto code_r0x00011ef3d5f4;
      }
      else if ((uVar1 != 0x29e) && (uVar1 != 0x2be)) goto code_r0x00011ef3d5f4;
    }
  }
  return true;
}
