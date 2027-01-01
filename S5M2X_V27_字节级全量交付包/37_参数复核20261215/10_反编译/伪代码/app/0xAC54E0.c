
xunknown8 F_AC54E0(uint8 param_1,xunknown8 *param_2)

{
  xunknown8 *pxVar1;
  xunknown8 xVar2;
  int4 iVar3;
  code *pcVar4;
  uint8 uVar5;
  
  uVar5 = param_1 & 0xffffffff;
  if ((uint4)param_1 < 4) {
    if (param_2 != (xunknown8 *)0x0) {
      pxVar1 = (xunknown8 *)(iRam000000011d4fb678 + uVar5 * 0x20);
      xVar2 = param_2[1];
      *pxVar1 = *param_2;
      pxVar1[1] = xVar2;
      xVar2 = param_2[3];
      pxVar1[2] = param_2[2];
      pxVar1[3] = xVar2;
      iVar3 = func_0x00011daca260(param_1,pxVar1);
      if (iVar3 == 0) {
        return 0;
      }
      if (((*(uint2 *)*pxRam000000011d4fb648 >> 2 & 1) != 0) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4fb680,0x12a1,xRam000000011d4fb660,xRam000000011d4fb658,xRam000000011d4fb650,uVar5,
                  iVar3);
      }
      return 1;
    }
    if (((*(uint2 *)*pxRam000000011d4fb648 >> 2 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d4fb670,0x1299,xRam000000011d4fb660,xRam000000011d4fb658,xRam000000011d4fb650);
      return 2;
    }
  }
  else if (((*(uint2 *)*pxRam000000011d4fb648 >> 2 & 1) != 0) &&
          (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d4fb668,0x1294,xRam000000011d4fb660,xRam000000011d4fb658,xRam000000011d4fb650,uVar5);
  }
  return 2;
}
