
void F_A54390(void)

{
  int8 iVar1;
  int8 iVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar2 = iRam000000011d48a590;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*(xunknown4 *)(iVar2 + 4),aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d48a598 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d48a5a0 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d48a5a8 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d48a5a8;
    }
    else {
      (*pcVar4)(xRam000000011d48a5c0,xRam000000011d48a5b8,0xe2d,xRam000000011d48a5b0,1,*(xunknown4 *)(iVar2 + 4),
                (int8)aiStack_c[0],(int8)*(int2 *)(iRam000000011d48a5a8 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,
                iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d48a5a8 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d48a5a8;
    }
    iRam000000011d48a5a8 = iVar1;
    if (iVar3 != 1) {
      if ((((*puRam000000011d48a598 & 1) != 0) && ((*(uint2 *)*pxRam000000011d48a5a0 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d48a5d0,0xe30,xRam000000011d48a5c8,xRam000000011d48a5b8,0xe30,xRam000000011d48a5b0,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
      }
      goto code_r0x00011d48a494;
    }
    if (iStack_8 == 3) goto code_r0x00011d48a494;
    iVar3 = func_0x00011d486630(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d48a598 & 1) != 0) && ((*(uint2 *)*pxRam000000011d48a5a0 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d48a5d8,0xe4a,xRam000000011d48a5c8,xRam000000011d48a5b8,0xe4a,xRam000000011d48a5b0,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
  }
code_r0x00011d48a494:
  func_0x00011ca36de4();
  return;
}
