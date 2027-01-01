
void F_A38B40(void)

{
  char cVar1;
  char cVar2;
  int8 iVar3;
  int4 iVar4;
  code *pcVar5;
  int8 iVar6;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar3 = iRam000000011d46ed58;
  do {
    do {
      iVar4 = func_0x00011ca363ec(*(xunknown4 *)(iVar3 + 4),aiStack_c);
    } while (iVar4 < 1);
    if ((((*puRam000000011d46ed60 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46ed68 >> 3 & 1) != 0)) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d46ed88,xRam000000011d46ed80,0x1371,xRam000000011d46ed78,1,*(xunknown4 *)(iVar3 + 4),
                (int8)aiStack_c[0],(int8)*(int2 *)(iRam000000011d46ed70 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,
                iVar4);
    }
    iVar6 = (int8)aiStack_c[0] * 0x2d0;
    iVar4 = *(int4 *)(iRam000000011d46ed70 + iVar6);
    cVar1 = *(char *)(iRam000000011d46ed70 + iVar6 + 8);
    if (iVar4 == 0xb) {
      cVar2 = cVar1 * '\x02';
    }
    else {
      cVar2 = cVar1 * '\x02' + '\x01';
      if (iVar4 != 0xc) {
        cVar2 = cVar1;
      }
    }
    if (cVar2 != '\x01') {
      if ((((*puRam000000011d46ed60 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46ed68 >> 2 & 1) != 0)) &&
         (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
        (*pcVar5)(xRam000000011d46ed98,0x1376,xRam000000011d46ed90,xRam000000011d46ed80,0x1376,xRam000000011d46ed78,
                  (int8)aiStack_c[0],1,cVar2);
      }
      goto code_r0x00011d46ec70;
    }
    if (iStack_8 == 3) goto code_r0x00011d46ec70;
    iVar4 = F_A32720((int8)aiStack_c[0]);
  } while (iVar4 == 0);
  if ((((*puRam000000011d46ed60 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46ed68 >> 2 & 1) != 0)) &&
     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000011d46eda0,0x1386,xRam000000011d46ed90,xRam000000011d46ed80,0x1386,xRam000000011d46ed78,
              *(xunknown4 *)(iRam000000011d46ed70 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
  }
code_r0x00011d46ec70:
  func_0x00011ca36de4();
  return;
}
