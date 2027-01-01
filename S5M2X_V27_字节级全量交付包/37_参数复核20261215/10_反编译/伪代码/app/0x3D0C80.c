
/* WARNING: Possible PIC construction at 0x00011ce41030: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011ce41034) */

uint8 F_3D0C80(char param_1)

{
  uint1 uVar1;
  char cVar2;
  xunknown4 xVar3;
  int4 iVar4;
  uint8 uVar5;
  
  if ((*pcRam000000011ce06d30 == param_1) && (*pcRam000000011ce06d38 == '\0')) {
    return 0;
  }
  func_0x00011ce3f3c0(1,xRam000000011ce06d48,xRam000000011ce06d40,param_1);
  xVar3 = func_0x00011ca37a4c(5);
  *pcRam000000011ce06d38 = '\0';
  *pcRam000000011ce06d30 = param_1;
  func_0x00011ce062c0();
  func_0x00011ca36c9c(5,xVar3);
  cVar2 = func_0x00011ce1cbd0();
  if (cVar2 == '\0') {
    uVar5 = func_0x00011ce06b00();
    if ((uVar5 & 0xff) == 0) {
      return uVar5;
    }
    uVar1 = *(uint1 *)(*(int8 *)(iRam000000011ce1be20 + 0x38) + 0x180);
    *puRam000000011ce1be28 = uVar1;
    *puRam000000011ce1be30 = uVar1;
    return (uint8)uVar1;
  }
  func_0x00011ce3f3c0(2,xRam000000011ce1bfe0);
  xVar3 = func_0x00011ca37a4c(5);
  cVar2 = *pcRam000000011ce1bfe8;
  uVar1 = *puRam000000011ce1bff0;
  func_0x00011ca36c9c(5,xVar3);
  func_0x00011ce3f3c0(2,xRam000000011ce1bad0,cVar2,uVar1,1);
  xVar3 = *pxRam000000011ce1bad8;
  func_0x00011ce40f80(xVar3);
  if (((uVar1 & cVar2 == '\0') == 0) &&
     ((uVar1 == 0 || cVar2 != '\x05' || ((iVar4 = func_0x00011ce06270(), iVar4 != 8 && (iVar4 != 0xe)))))) {
    cVar2 = '\0';
    if (*pcRam000000011ce1bae0 == '\0') goto code_r0x00011ce41000;
  }
  else {
    if (*pcRam000000011ce1bae0 != '\0') {
      func_0x00011ce1b4e0(1,0);
      func_0x00011ce1b7b0(1,0);
      func_0x00011ce1b4e0(1);
      func_0x00011ce1b7b0(1);
      goto code_r0x00011ce41000;
    }
    cVar2 = '\x01';
  }
  *pcRam000000011ce1bae0 = cVar2;
  func_0x00011ce1b4e0(0,cVar2);
  func_0x00011ce1b7b0(0,cVar2);
code_r0x00011ce41000:
  iVar4 = func_0x00011ca36c3c(xVar3);
  return (uint8)(iVar4 == 0);
}
