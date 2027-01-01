
void F_A0C4D0(void)

{
  int8 iVar1;
  int8 iVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar2 = iRam000000011d4426d0;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*(xunknown4 *)(iVar2 + 4),aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d4426d8 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4426e0 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4426e8 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4426e8;
    }
    else {
      (*pcVar4)(xRam000000011d442700,xRam000000011d4426f8,0x97c,xRam000000011d4426f0,1,*(xunknown4 *)(iVar2 + 4),
                (int8)aiStack_c[0],(int8)*(int2 *)(iRam000000011d4426e8 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,
                iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d4426e8 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d4426e8;
    }
    iRam000000011d4426e8 = iVar1;
    if (iVar3 != 1) {
      if ((((*puRam000000011d4426d8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4426e0 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d442710,0x97f,xRam000000011d442708,xRam000000011d4426f8,0x97f,xRam000000011d4426f0,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
      }
      goto code_r0x00011d4425d4;
    }
    if (iStack_8 == 3) goto code_r0x00011d4425d4;
    iVar3 = func_0x00011d43c730(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d4426d8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4426e0 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d442718,0x98b,xRam000000011d442708,xRam000000011d4426f8,0x98b,xRam000000011d4426f0,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),1);
  }
code_r0x00011d4425d4:
  func_0x00011ca36de4();
  return;
}
