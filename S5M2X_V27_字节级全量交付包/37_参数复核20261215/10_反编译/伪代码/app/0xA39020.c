
void F_A39020(void)

{
  char cVar1;
  char cVar2;
  int8 iVar3;
  int4 iVar4;
  code *pcVar5;
  int8 iVar6;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar3 = iRam000000011d46f238;
  do {
    do {
      iVar4 = func_0x00011ca363ec(*(xunknown4 *)(iVar3 + 0xc),aiStack_c);
    } while (iVar4 < 1);
    if ((((*puRam000000011d46f240 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46f248 >> 3 & 1) != 0)) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d46f268,xRam000000011d46f260,0x1400,xRam000000011d46f258,3,*(xunknown4 *)(iVar3 + 0xc),
                (int8)aiStack_c[0],(int8)*(int2 *)(iRam000000011d46f250 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,
                iVar4);
    }
    iVar6 = (int8)aiStack_c[0] * 0x2d0;
    iVar4 = *(int4 *)(iRam000000011d46f250 + iVar6);
    cVar1 = *(char *)(iRam000000011d46f250 + iVar6 + 8);
    if (iVar4 == 0xb) {
      cVar2 = cVar1 * '\x02';
    }
    else {
      cVar2 = cVar1 * '\x02' + '\x01';
      if (iVar4 != 0xc) {
        cVar2 = cVar1;
      }
    }
    if (cVar2 != '\x03') {
      if ((((*puRam000000011d46f240 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46f248 >> 2 & 1) != 0)) &&
         (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
        (*pcVar5)(xRam000000011d46f278,0x1405,xRam000000011d46f270,xRam000000011d46f260,0x1405,xRam000000011d46f258,
                  (int8)aiStack_c[0],3,cVar2);
      }
      goto code_r0x00011d46f150;
    }
    if (iStack_8 == 3) goto code_r0x00011d46f150;
    iVar4 = F_A32720((int8)aiStack_c[0]);
  } while (iVar4 == 0);
  if ((((*puRam000000011d46f240 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46f248 >> 2 & 1) != 0)) &&
     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000011d46f280,0x1415,xRam000000011d46f270,xRam000000011d46f260,0x1415,xRam000000011d46f258,
              *(xunknown4 *)(iRam000000011d46f250 + (int8)aiStack_c[0] * 0x2d0 + 8),3);
  }
code_r0x00011d46f150:
  func_0x00011ca36de4();
  return;
}
