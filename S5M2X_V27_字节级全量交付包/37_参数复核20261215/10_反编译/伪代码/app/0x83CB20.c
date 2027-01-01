
char F_83CB20(int8 param_1,int4 *param_2,int4 *param_3)

{
  int4 *piVar1;
  int4 iVar2;
  int4 iVar3;
  uint4 uVar4;
  xunknown8 *pxVar5;
  int4 *piVar6;
  char cVar7;
  uint8 uVar8;
  int4 *piVar9;
  
  iVar2 = *(int4 *)(param_1 + 0x1c);
  iVar3 = *(int4 *)(param_1 + 0x20);
  cVar7 = func_0x00011d272380();
  if (cVar7 != '\0') {
    uVar4 = iVar2 - 0x4f;
    if (uVar4 < 9) {
      uVar8 = (uint8)*(uint4 *)(iRam000000011d272c10 + (uint8)uVar4 * 4);
      piVar9 = (int4 *)pxRam000000011d272c18[uVar8 * 2];
      pxVar5 = pxRam000000011d272c18 + uVar8 * 2;
    }
    else {
      piVar9 = (int4 *)*pxRam000000011d272c18;
      pxVar5 = pxRam000000011d272c18;
    }
    if ((piVar9 != (int4 *)0x0) && (*(int4 *)(pxVar5 + 1) != 0)) {
      if (*piVar9 != iVar3) {
        piVar1 = piVar9 + 3;
        piVar6 = piVar1;
        do {
          piVar9 = piVar6;
          if (piVar1 + (uint8)(*(int4 *)(pxVar5 + 1) - 1) * 3 == piVar9) {
            return '\0';
          }
          piVar6 = piVar9 + 3;
        } while (*piVar9 != iVar3);
      }
      *param_2 = piVar9[1];
      *param_3 = piVar9[2];
      return cVar7;
    }
  }
  return '\0';
}
