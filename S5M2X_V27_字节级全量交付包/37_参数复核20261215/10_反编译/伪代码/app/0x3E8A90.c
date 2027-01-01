
void F_3E8A90(void)

{
  uint2 uVar1;
  int2 iVar2;
  int2 iVar3;
  uint2 uVar4;
  char *pcVar5;
  char cVar6;
  uint8 uVar7;
  
  cVar6 = func_0x00011d3c45a0();
  if (((cVar6 != '\0') && (*(int2 *)(iRam000000011ce1ebf8 + 0x1ad64) != 0)) &&
     (uVar7 = func_0x00011ce06270(), (uint4)uVar7 < 0x14)) {
    uVar7 = 1L << (uVar7 & 0x3f);
    if ((uVar7 & 0xfbe00) == 0) {
      if ((uVar7 & 0x4100) == 0) goto code_r0x00011ce1eabc;
      iVar2 = *piRam000000011ce1ec00;
      iVar3 = *piRam000000011ce1ec08;
    }
    else {
      iVar2 = *piRam000000011ce1ec10;
      iVar3 = *piRam000000011ce1ec18;
    }
    if ((iVar2 == 1) && (iVar3 == 1)) {
      *pxRam000000011ce1ec20 = 1;
      uVar4 = *(uint2 *)(iRam000000011ce1ebf8 + 0x1ad64);
      if (((uVar4 <= *puRam000000011ce1ec28) ||
          (uVar1 = *puRam000000011ce1ec28 + 1, *puRam000000011ce1ec28 = uVar1, uVar4 <= uVar1)) &&
         (pcVar5 = pcRam000000011ce1ec38, *(uint2 *)(iRam000000011ce1ebf8 + 0x1ad66) <= *puRam000000011ce1ec30)) {
        if (*pcRam000000011ce1ec38 == '\0') {
          func_0x00011ce3f3c0(2,xRam000000011ce1ec40,2,1,1,0,0);
          func_0x00011d3c3f50();
          *pcVar5 = '\x01';
          return;
        }
        return;
      }
      goto code_r0x00011ce1eacc;
    }
  }
code_r0x00011ce1eabc:
  *pxRam000000011ce1ec20 = 0;
  *puRam000000011ce1ec28 = 0;
code_r0x00011ce1eacc:
  *pcRam000000011ce1ec38 = '\0';
  return;
}
