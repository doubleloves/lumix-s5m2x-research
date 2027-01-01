
void F_3D0F00(char param_1,int4 param_2)

{
  int4 iVar1;
  xunknown1 *pxVar2;
  xunknown1 xVar3;
  uint1 uVar4;
  char cVar5;
  xunknown4 xVar6;
  int4 iVar7;
  xunknown1 axStack_6 [6];
  
  func_0x00011ce3f3c0(1,xRam000000011ce07088,param_1,param_2);
  if (param_1 == '\0') {
    if (*piRam000000011ce07098 == param_2) {
      uVar4 = 0;
    }
    else {
      uVar4 = func_0x00011ce06b00();
      uVar4 = uVar4 ^ 1;
    }
    *piRam000000011ce07098 = param_2;
  }
  else {
    if (*piRam000000011ce07090 == param_2) {
      uVar4 = 0;
    }
    else {
      uVar4 = func_0x00011ce06b00();
    }
    *piRam000000011ce07090 = param_2;
  }
  xVar3 = func_0x00011ce06b00();
  iVar7 = *piRam000000011ce07090;
  iVar1 = *piRam000000011ce07098;
  xVar6 = func_0x00011ce22390();
  func_0x00011ce3f3c0(1,xRam000000011ce070a0,xVar3,iVar7,iVar1,uVar4,xVar6);
  if ((uVar4 == 0) ||
     (((iVar7 = func_0x00011ce22390(), iVar7 != 0 && (iVar7 = func_0x00011ce22390(), iVar7 != 4)) &&
      (iVar7 = func_0x00011ce22390(), iVar7 != 5)))) {
    return;
  }
  cVar5 = func_0x00011ce06b00();
  if (cVar5 == '\0') {
    iVar7 = *piRam000000011ce07098;
  }
  else {
    iVar7 = *piRam000000011ce07090;
  }
  func_0x00011ce3f3c0(2,xRam000000011ce242b8,iVar7,param_1);
  pxVar2 = pxRam000000011ce242c0;
  func_0x00011ce240e0(iVar7,*pxRam000000011ce242c8,*pxRam000000011ce242c0);
  cVar5 = func_0x00011ce06b00();
  if (cVar5 == '\0') {
    xVar3 = func_0x00011ce23fc0();
    iVar7 = func_0x00011ce06160(*pxVar2);
    func_0x00011ce3f3c0(2,xRam000000011ce09cf8,xRam000000011ce09cf0,xVar3,iVar7 != 0,1);
    *pxRam000000011ce09d00 = xVar3;
    *(bool *)xRam000000011ce09d08 = iVar7 != 0;
    func_0x00011ce09a10(0,axStack_6 + -0x22);
    return;
  }
  return;
}
