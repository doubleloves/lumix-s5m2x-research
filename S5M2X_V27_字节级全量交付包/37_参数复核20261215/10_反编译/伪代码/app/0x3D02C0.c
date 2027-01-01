
void F_3D02C0(void)

{
  uint4 uVar1;
  xunknown4 xVar2;
  int4 iVar3;
  uint4 uVar4;
  
  if (*pcRam000000011ce064c8 == '\0') {
    if (*pcRam000000011ce064f8 == '\0') {
      uVar4 = 0;
      if ((*pcRam000000011ce064d8 != '\0') && (uVar4 = 7, *piRam000000011ce064e0 != 2)) {
        uVar4 = *puRam000000011ce064e8;
      }
      goto code_r0x00011ce06360;
    }
    uVar4 = 0xe;
    if (((*pcRam000000011ce064d0 == '\0') || (uVar4 = 0xf, *pcRam000000011ce064d8 == '\0')) ||
       (uVar4 = 0x13, *piRam000000011ce064e0 == 2)) goto code_r0x00011ce06360;
    uVar1 = *puRam000000011ce064e8;
    if (uVar1 == 3) {
      uVar4 = 0x11;
      goto code_r0x00011ce06360;
    }
    if (uVar1 < 4) {
      uVar4 = 0x10;
      if (uVar1 == 1) goto code_r0x00011ce06360;
      if (uVar1 != 2) goto code_r0x00011ce0642c;
    }
    else if (5 < uVar1) {
      uVar4 = 0x12;
      if (uVar1 == 6) goto code_r0x00011ce06360;
code_r0x00011ce0642c:
      func_0x00011d3c1460(0,0,xRam000000011ce064f0,0x211);
    }
    uVar4 = 0xe;
    goto code_r0x00011ce06360;
  }
  uVar4 = 8;
  if (((*pcRam000000011ce064d0 == '\0') || (uVar4 = 9, *pcRam000000011ce064d8 == '\0')) ||
     (uVar4 = 0xd, *piRam000000011ce064e0 == 2)) goto code_r0x00011ce06360;
  uVar1 = *puRam000000011ce064e8;
  if (uVar1 == 3) {
    uVar4 = 0xb;
    goto code_r0x00011ce06360;
  }
  if (uVar1 < 4) {
    uVar4 = 10;
    if (uVar1 == 1) goto code_r0x00011ce06360;
    if (uVar1 != 2) goto code_r0x00011ce06340;
  }
  else if (5 < uVar1) {
    uVar4 = 0xc;
    if (uVar1 == 6) goto code_r0x00011ce06360;
code_r0x00011ce06340:
    func_0x00011d3c1460(0,0,xRam000000011ce064f0,0x1e1);
  }
  uVar4 = 8;
code_r0x00011ce06360:
  xVar2 = func_0x00011ce22640();
  func_0x00011ce3f3c0(2,xRam000000011ce06508,xRam000000011ce06500,uVar4,xVar2);
  iVar3 = func_0x00011ce22640();
  if (iVar3 != 1) {
    *puRam000000011ce06510 = uVar4;
  }
  *puRam000000011ce06518 = uVar4;
  return;
}
