
void F_E31D50(int4 param_1,int8 param_2)

{
  char *pcVar1;
  uint2 uVar2;
  code *UNRECOVERED_JUMPTABLE;
  char *pcVar3;
  xunknown4 *pxVar4;
  int8 iVar5;
  
  if (param_2 == 0) {
    return;
  }
  uVar2 = *(uint2 *)*pxRam000000011d867f58;
  if (param_1 == 0) {
    if (((uVar2 & 2) != 0) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d867f70,xRam000000011d867f68,0,xRam000000011d867f60);
    }
    pxVar4 = *(xunknown4 **)(param_2 + 8);
    pcVar1 = pcRam000000011d867f78 + 0xb86;
    iVar5 = 0x172a2000 - (int8)pxVar4;
    pcVar3 = pcRam000000011d867f78;
    do {
      while (((*pcVar3 == '\0' || ((*(uint2 *)*pxRam000000011d867f58 >> 1 & 1) == 0)) ||
             (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE == (code *)0x0))) {
        pxVar4 = pxVar4 + 1;
        pcVar3 = pcVar3 + 0x32;
        if (pcVar3 == pcVar1) {
          return;
        }
      }
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d867f88,xRam000000011d867f80,pcVar3,(int8)pxVar4 + iVar5,*pxVar4,*pxVar4);
      pxVar4 = pxVar4 + 1;
      pcVar3 = pcVar3 + 0x32;
    } while (pcVar3 != pcVar1);
  }
  else if (param_1 == 1) {
    if (((uVar2 & 2) != 0) &&
       (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
      (*UNRECOVERED_JUMPTABLE)(xRam000000011d867f70,xRam000000011d867f90,1,xRam000000011d867f60);
    }
    pxVar4 = *(xunknown4 **)(param_2 + 0x10);
    pcVar1 = pcRam000000011d867f78 + 0xb86;
    iVar5 = 0x172a3000 - (int8)pxVar4;
    pcVar3 = pcRam000000011d867f78;
    do {
      if (((*pcVar3 != '\0') && ((*(uint2 *)*pxRam000000011d867f58 >> 1 & 1) != 0)) &&
         (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
        (*UNRECOVERED_JUMPTABLE)
                  (xRam000000011d867f88,xRam000000011d867f98,pcVar3,(int8)pxVar4 + iVar5,*pxVar4,*pxVar4);
      }
      pxVar4 = pxVar4 + 1;
      pcVar3 = pcVar3 + 0x32;
    } while (pcVar3 != pcVar1);
  }
  else if (((uVar2 & 2) != 0) &&
          (UNRECOVERED_JUMPTABLE = (code *)func_0x00011ca368dc(), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x00011d867e64. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*UNRECOVERED_JUMPTABLE)(xRam000000011d867fa0,param_1);
    return;
  }
  return;
}
