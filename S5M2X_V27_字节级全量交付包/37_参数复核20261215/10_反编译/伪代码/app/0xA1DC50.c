
xunknown8 F_A1DC50(xunknown2 param_1,int4 param_2,int4 *param_3)

{
  int4 iVar1;
  int4 iVar2;
  int4 *piVar3;
  code *pcVar4;
  xunknown8 xVar5;
  uint2 *puVar6;
  int4 *piVar7;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  if (param_3 == (int4 *)0x0) {
    return 2;
  }
  func_0x00011d4ec770(param_1);
  piVar3 = (int4 *)func_0x00011d4ec7a0();
  iVar1 = *piVar3;
  while( true ) {
    if (iVar1 - 0x16U < 2) {
      if ((((*puRam000000011d453df8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d453e00 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d453e18,0x69d,xRam000000011d453e10,xRam000000011d453e08);
      }
      return 7;
    }
    if (iVar1 == 4) break;
    piVar3 = piVar3 + 0xb4;
    iVar1 = *piVar3;
  }
  xStack_20 = *(xunknown8 *)param_3;
  xStack_18 = *(xunknown8 *)(param_3 + 2);
  xStack_10 = *(xunknown8 *)param_3;
  xStack_8 = *(xunknown8 *)(param_3 + 2);
  puVar6 = (uint2 *)(piVar3 + 0x2a);
  piVar7 = (int4 *)&xStack_20;
  do {
    if (*puVar6 != 0) {
      iVar1 = *param_3;
      iVar2 = iVar1 - (uint4)puVar6[2];
      if (iVar2 < 0) {
        *piVar7 = 0;
      }
      else {
        *piVar7 = iVar2;
      }
      piVar7[1] = param_3[1];
      iVar1 = iVar1 + param_3[2];
      if (iVar1 < (int4)((uint4)puVar6[2] + (uint4)*puVar6)) {
        piVar7[2] = (iVar1 - (uint4)puVar6[2]) - *piVar7;
      }
      else {
        piVar7[2] = (uint4)*puVar6 - *piVar7;
      }
      piVar7[3] = param_3[3];
    }
    puVar6 = puVar6 + 8;
    piVar7 = piVar7 + 4;
  } while (puVar6 != (uint2 *)(piVar3 + 0x32));
  if (param_2 == 0) {
    xVar5 = func_0x00011da813f0(0,&xStack_20);
    return xVar5;
  }
  if (param_2 != 1) {
    if (param_2 != 2) {
      return 0;
    }
    func_0x00011da813f0(0,&xStack_20);
  }
  xVar5 = func_0x00011da813f0(1,&xStack_10);
  return xVar5;
}
