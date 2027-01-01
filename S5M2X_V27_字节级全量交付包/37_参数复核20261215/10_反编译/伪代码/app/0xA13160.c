
void F_A13160(void)

{
  xunknown4 *pxVar1;
  int4 iVar2;
  code *pcVar3;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  pxVar1 = pxRam000000011d4492c8;
  do {
    do {
      iVar2 = func_0x00011ca363ec(*pxVar1,aiStack_c);
    } while (iVar2 < 1);
    if ((((*puRam000000011d4492d0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4492d8 >> 3 & 1) != 0)) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011d4492f8,xRam000000011d4492f0,0x8ef,xRam000000011d4492e8,0,*pxVar1,(int8)aiStack_c[0],
                (int8)*(int2 *)(iRam000000011d4492e0 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,iVar2);
    }
    if (iStack_8 == 3) goto code_r0x00011d4491fc;
    iVar2 = func_0x00011d446240(aiStack_c[0]);
  } while (iVar2 == 0);
  if ((((*puRam000000011d4492d0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4492d8 >> 2 & 1) != 0)) &&
     (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
    (*pcVar3)(xRam000000011d449308,0x8fd,xRam000000011d449300,xRam000000011d4492f0,0x8fd,xRam000000011d4492e8,
              *(xunknown4 *)(iRam000000011d4492e0 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
  }
code_r0x00011d4491fc:
  func_0x00011ca36de4();
  return;
}
