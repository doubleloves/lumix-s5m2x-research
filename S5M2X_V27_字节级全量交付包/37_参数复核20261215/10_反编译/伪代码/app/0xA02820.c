
void F_A02820(void)

{
  int8 iVar1;
  int8 iVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar2 = iRam000000011d438a20;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*(xunknown4 *)(iVar2 + 4),aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d438a28 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d438a30 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d438a38 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d438a38;
    }
    else {
      (*pcVar4)(xRam000000011d438a50,xRam000000011d438a48,0x1151,xRam000000011d438a40,1,*(xunknown4 *)(iVar2 + 4),
                (int8)aiStack_c[0],(int8)*(int2 *)(iRam000000011d438a38 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,
                iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d438a38 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d438a38;
    }
    iRam000000011d438a38 = iVar1;
    if (iVar3 != 1) {
      if ((((*puRam000000011d438a28 & 1) != 0) && ((*(uint2 *)*pxRam000000011d438a30 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d438a60,0x1154,xRam000000011d438a58,xRam000000011d438a48,0x1154,xRam000000011d438a40,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
      }
      goto code_r0x00011d438924;
    }
    if (iStack_8 == 3) goto code_r0x00011d438924;
    iVar3 = func_0x00011d434e70(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d438a28 & 1) != 0) && ((*(uint2 *)*pxRam000000011d438a30 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d438a68,0x116e,xRam000000011d438a58,xRam000000011d438a48,0x116e,xRam000000011d438a40,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
  }
code_r0x00011d438924:
  func_0x00011ca36de4();
  return;
}
