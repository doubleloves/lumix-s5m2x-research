
void F_AA9740(void)

{
  int8 iVar1;
  int8 iVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar2 = iRam000000011d4df940;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*(xunknown4 *)(iVar2 + 4),aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d4df948 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4df950 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4df958 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4df958;
    }
    else {
      (*pcVar4)(xRam000000011d4df970,xRam000000011d4df968,0x1861,xRam000000011d4df960,1,*(xunknown4 *)(iVar2 + 4),
                (int8)aiStack_c[0],(int8)*(int2 *)(iRam000000011d4df958 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,
                iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4df958 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4df958;
    }
    iRam000000011d4df958 = iVar1;
    if (iVar3 != 1) {
      if ((((*puRam000000011d4df948 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4df950 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4df980,0x1864,xRam000000011d4df978,xRam000000011d4df968,0x1864,xRam000000011d4df960,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
      }
      goto code_r0x00011d4df844;
    }
    if (iStack_8 == 3) goto code_r0x00011d4df844;
    iVar3 = func_0x00011d4cd900(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d4df948 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4df950 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d4df988,0x187e,xRam000000011d4df978,xRam000000011d4df968,0x187e,xRam000000011d4df960,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
  }
code_r0x00011d4df844:
  func_0x00011ca36de4();
  return;
}
