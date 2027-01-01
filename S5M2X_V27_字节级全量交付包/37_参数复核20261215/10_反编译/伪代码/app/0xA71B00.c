
void F_A71B00(void)

{
  int8 iVar1;
  int8 iVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar2 = iRam000000011d4a7d00;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*(xunknown4 *)(iVar2 + 4),aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d4a7d08 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a7d10 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4a7d18 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4a7d18;
    }
    else {
      (*pcVar4)(xRam000000011d4a7d30,xRam000000011d4a7d28,0x14e1,xRam000000011d4a7d20,1,*(xunknown4 *)(iVar2 + 4),
                (int8)aiStack_c[0],(int8)*(int2 *)(iRam000000011d4a7d18 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,
                iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4a7d18 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4a7d18;
    }
    iRam000000011d4a7d18 = iVar1;
    if (iVar3 != 1) {
      if ((((*puRam000000011d4a7d08 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a7d10 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4a7d40,0x14e4,xRam000000011d4a7d38,xRam000000011d4a7d28,0x14e4,xRam000000011d4a7d20,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
      }
      goto code_r0x00011d4a7c04;
    }
    if (iStack_8 == 3) goto code_r0x00011d4a7c04;
    iVar3 = F_A67D80(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d4a7d08 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a7d10 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d4a7d48,0x14f4,xRam000000011d4a7d38,xRam000000011d4a7d28,0x14f4,xRam000000011d4a7d20,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
  }
code_r0x00011d4a7c04:
  func_0x00011ca36de4();
  return;
}
