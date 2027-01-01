
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void F_132040(void)

{
  uint4 uVar1;
  xunknown4 xVar2;
  uint2 uVar3;
  xunknown8 xVar4;
  bool bVar5;
  char cVar6;
  int4 iVar7;
  
  uVar1 = *puRam000000011cb683c0;
  if (uVar1 == 3) {
    func_0x00011cb67cd0();
    func_0x00011ca36aec(*pxRam000000011cb683e8,4);
    func_0x00011ca36e54();
    return;
  }
  if (3 < uVar1) {
    if (uVar1 == 4) {
      xVar2 = *pxRam000000011cb683e8;
      func_0x00011ca36aec(xVar2,8);
      func_0x00011d200400(0x2000,0xffffffff);
      func_0x00011ca36b0c(0,0x72);
      cVar6 = func_0x00011d22d250();
      uVar3 = *puRam000000011cb683c8;
      if ((cVar6 == '\0') || (bVar5 = true, uVar3 != uRam00000004036ffffc)) {
        iVar7 = func_0x00011d2089a0();
        bVar5 = iVar7 == 0;
        uRam00000004036ffffc = (uint4)uVar3;
      }
      func_0x00011ca36b0c(0,0);
      func_0x00011d3c1450(bVar5,xRam000000011cb683f0,xRam000000011cb683d0,0x48c);
      func_0x00011cb67db0();
      func_0x00011ca36aec(xVar2,0x10);
      func_0x00011ca36e54();
      return;
    }
    if (uVar1 == 5) {
      func_0x00011cb67d30();
      func_0x00011ca36aec(*pxRam000000011cb683e8,0x20);
    }
    goto code_r0x00011cb68088;
  }
  if (uVar1 != 0) goto code_r0x00011cb68088;
  cVar6 = func_0x00011d22d250();
  if (cVar6 == '\0') {
    func_0x00011ca3625c(0x400080c08,0,8);
  }
  else {
    iVar7 = F_131F90();
    if (iVar7 != 0) goto code_r0x00011cb6838c;
  }
  func_0x00011cb679a0();
  cVar6 = func_0x00011d22d250();
  if ((cVar6 == '\0') || (*puRam000000011cb683c8 != uRam00000004001ffffc)) {
    iVar7 = func_0x00011d2087e0();
    if (iVar7 == 0) {
      uRam00000004001ffffc = (uint4)*puRam000000011cb683c8;
      goto code_r0x00011cb681d8;
    }
  }
  else {
code_r0x00011cb681d8:
    cVar6 = func_0x00011d22d250();
    if ((cVar6 == '\0') || (*puRam000000011cb683c8 != uRam000000040129fffc)) {
      iVar7 = func_0x00011d2088c0();
      if (iVar7 != 0) goto code_r0x00011cb68370;
      uRam000000040129fffc = (uint4)*puRam000000011cb683c8;
    }
    cVar6 = func_0x00011d22d250();
    if ((cVar6 == '\0') || (*puRam000000011cb683c8 != uRam000000040128fffc)) {
      iVar7 = func_0x00011d208850();
      if (iVar7 != 0) goto code_r0x00011cb68370;
      uRam000000040128fffc = (uint4)*puRam000000011cb683c8;
    }
    uVar1 = uRam000000040128fffc;
    cVar6 = func_0x00011d22d250();
    if (((cVar6 != '\0') && (uRam000000040169fffc == uVar1)) ||
       (iVar7 = func_0x00011d208930(), uRam000000040169fffc = uVar1, iVar7 == 0)) {
      cVar6 = func_0x00011d22d250();
      *pcRam000000011cb683e0 = (cVar6 != '\0') + '\x01';
      iVar7 = func_0x00011d208a10();
      xVar4 = xRam000000011cb683d0;
      func_0x00011d3c1460(iVar7 == 0,(int8)iVar7,xRam000000011cb683d0,0x441);
      func_0x00011d3c1460(_Reset == 0x58000040,_Reset,xVar4,0x442);
      func_0x00011d3c1460(iRam0000000000000004 == -0x29e10000,iRam0000000000000004,xVar4,0x443);
      func_0x00011d2003c0(7);
      func_0x00011ca36aec(*pxRam000000011cb683e8,2);
code_r0x00011cb68088:
      func_0x00011ca36e54();
      return;
    }
  }
code_r0x00011cb68370:
  func_0x00011d3c1450(0,xRam000000011cb683d8,xRam000000011cb683d0,0x417);
code_r0x00011cb6838c:
  func_0x00011d2003c0(7);
  func_0x00011ca36e54();
  return;
}
